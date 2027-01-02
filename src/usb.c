#include "kernel.h"
#include "hid.h"
/* USB through xHCI controllers (every PC since about 2012) and the older EHCI and UHCI ones (usb2.inc): keyboards, mice and touchpads (HID, hid.c), hubs, and USB storage (bulk-only
   SCSI: sticks, card readers, USB disks), which fs.c can use as the saved-files disk when Willows booted from a USB stick.

   The driver polls: the timer interrupt (1 kHz) calls usb_poll, which reads each controller's event ring; keyboard and mouse reports
   are handled there and their transfers queued again. Commands, control transfers and storage transfers are synchronous: the caller
   queues them and waits, polling, for their completion event. Devices plugged in or out after boot are handled by usb_service (from
   the System process's loop, where waiting is allowed). All controller memory (rings, contexts, buffers) is identity-mapped low
   memory (physical = virtual address), below 4 GB for controllers without 64-bit addressing.

   On a PC booted the BIOS way, the firmware drives USB keyboards itself and makes them look like PS/2 ones (through SMIs); taking
   the controller over (the "BIOS handoff") ends that, and from then on this driver serves them. */

/* ---- small helpers ---- */
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); outl(0xCFC,v); }
static inline u32 rd(volatile u8 *b, u32 o){ return *(volatile u32*)(b+o); }
static inline void wr(volatile u8 *b, u32 o, u32 v){ *(volatile u32*)(b+o)=v; }
static inline void wr64(volatile u8 *b, u32 o, u64 v){ *(volatile u64*)(b+o)=v; }
#define mb() __asm__ volatile("mfence":::"memory")
static u64 phys(const void *p){ return (u64)p; }                        /* identity-mapped low memory and kernel data */
static int irqs_on(void){ u64 f; __asm__ volatile("pushf; pop %0":"=r"(f)); return (f>>9)&1; }
static void mdelay(u32 ms){                                              /* waits ms milliseconds (the timer, or port 0x80 when interrupts are off) */
  if(irqs_on()){ u32 t=ticks; while((u32)(ticks-t)<ms){ usb_poll(); __asm__ volatile("pause"); } }
  else for(u32 i=0;i<ms*1000;i++) inb(0x80);
}
static void *page(void);
static void page_put(void *p);

/* ---- rings: 256 TRBs per 4 KB page; transfer and command rings end in a link TRB back to the start ---- */
#define NTRB 256
struct trb { u32 p0, p1, st, ctl; };
struct ring { struct trb *t; u32 enq, cyc; };
static int ring_init(struct ring *r){ r->t=page(); if(!r->t) return -1; r->enq=0; r->cyc=1; return 0; }
static void ring_push(struct ring *r, u64 p, u32 st, u32 ctl){
  struct trb *t=&r->t[r->enq]; t->p0=(u32)p; t->p1=(u32)(p>>32); t->st=st; mb(); t->ctl=(ctl&~1u)|r->cyc;
  if(++r->enq==NTRB-1){                                                  /* link TRB: toggle cycle; keep the chain bit when a TD goes on */
    struct trb *l=&r->t[NTRB-1]; l->p0=(u32)phys(r->t); l->p1=(u32)(phys(r->t)>>32); l->st=0; mb();
    l->ctl=(6u<<10)|2u|(ctl&0x10)|r->cyc; r->enq=0; r->cyc^=1;
  }
}

/* ---- controllers and devices ---- */
enum { EK_NONE, EK_HID, EK_HUB, EK_BULK };
struct ep { struct ring r; volatile int done; volatile u32 cc, resid; int kind, mps, addr, live, iv, len, burst; u8 *buf; struct hidif *hid; volatile int bad; };   /* len: bytes asked for per transfer; bad: a report failed, usb_service recovers */
struct hc;
struct dev {
  int used; struct hc *h; int slot, addr, speed, rport, depth; u32 route;   /* slot: xHCI's number for it; EHCI and UHCI: its address (addr is 0 until it has been told) */
  struct dev *parent; int pport, tt_slot, tt_port;
  u8 *in, *out, *ctl;                                                    /* input and output contexts; a page for requests and reports */
  struct ep ep[32];                                                      /* by device context index (1 = the control endpoint) */
  int hub, hub_ports, hub_ss; volatile int hub_changed; int hub_dci;
  int msc, bin, bout, msc_ok, small; u32 tag; u64 sectors; char name[48]; int disk_ix;
};
struct hc {
  volatile u8 *cap, *op, *rt; volatile u32 *db; u32 maxslots, nports, csz;
  u64 *dcbaa; struct ring cmd; struct trb *evt; u32 edq, ecyc;
  volatile int cmd_done; volatile u32 cmd_cc, cmd_slot; volatile int port_change;
  u8 proto[256];                                                         /* per root port: 2 = USB 2, 3 = USB 3 */
  u8 fails[256];                                                         /* per root port: rounds of attempts that failed since something was plugged in */
  u8 redone[256];                                                        /* per root port: times the device was set up again because its reports kept failing */
  struct dev *slots[256];
  int kind, io, ncc; u8 *skel; u32 *frames, looked; struct lep *all, *sk[9];   /* EHCI, UHCI: usb2.inc */
};
#define MAXHC 16
#define MAXDEV 64
static struct hc hcs[MAXHC]; static int nhc;
static struct dev devs[MAXDEV];
static struct dev *disks[8]; static int ndisks; static u32 plugs[8], plug_count;      /* plugs: which plugging-in a disk came with (vol.c: is it still the same one?) */
static volatile int in_poll;
static int booted;                                                          /* after usb_init: messages to the serial log only (on the console they */
#define note(...) do{ if(booted) kdbg(__VA_ARGS__); else kprintf(__VA_ARGS__); }while(0)   /* would open a Console window over the desktop, taking the keyboard) */

static void *freepages;
static void *page(void){ void *p; if(freepages){ p=freepages; freepages=*(void**)p; memset(p,0,4096); return p; } return kmalloc(4096,4096); }
static void page_put(void *p){ if(!p) return; *(void**)p=freepages; freepages=p; }

/* ---- keyboards and mice: keys become PS/2 scancode set 1 for keyboard.c; repeat is ours ---- */
#define E 0x100
static const u16 hid2sc[0x66]={
  [0x04]=0x1E,0x30,0x2E,0x20,0x12,0x21,0x22,0x23,0x17,0x24,0x25,0x26,0x32,0x31,0x18,0x19,0x10,0x13,0x1F,0x14,0x16,0x2F,0x11,0x2D,0x15,0x2C,
  [0x1E]=0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,
  [0x28]=0x1C,0x01,0x0E,0x0F,0x39,0x0C,0x0D,0x1A,0x1B,0x2B,0x2B,0x27,0x28,0x29,0x33,0x34,0x35,0x3A,
  [0x3A]=0x3B,0x3C,0x3D,0x3E,0x3F,0x40,0x41,0x42,0x43,0x44,0x57,0x58,
  [0x46]=E|0x37,0x46,0,E|0x52,E|0x47,E|0x49,E|0x53,E|0x4F,E|0x51,E|0x4D,E|0x4B,E|0x50,E|0x48,
  [0x53]=0x45,0x35,0x37,0x4A,0x4E,0x1C,0x4F,0x50,0x51,0x4B,0x4C,0x4D,0x47,0x48,0x49,0x52,0x53,0x56,E|0x5D };
static const u16 modsc[8]={0x1D,0x2A,0x38,E|0x5B,E|0x1D,0x36,E|0x38,E|0x5C};   /* LCtrl LShift LAlt LWin RCtrl RShift RAlt(AltGr) RWin */
static void sc_emit(u16 c, int up){ if(!c) return; if(c&E) keyboard_scancode(0xE0); keyboard_scancode((u8)((c&0x7F)|(up?0x80:0))); }
static u16 rep_code; static u32 rep_next;
/* one HID interface (a keyboard often has several: a plain one, one for more than six keys at once, one for media keys) */
struct hidif {
  struct hid h; int ifn, dlen, boot, tries; u32 retry_at;               /* boot: 1 keyboard, 2 mouse, 0 neither */
  volatile int seen;                                                    /* it has sent a report (2: and the log says so) */
  int nid; u8 id[4], held[4][32], keys[32]; u32 btn;                    /* the keys held according to each report ID, and all together */
  u8 buf[1024] __attribute__((aligned(1024)));
};
_Static_assert(sizeof(struct hidif)<=4096,"struct hidif must fit a page");
static void hid_keys(struct hidif *k, const u8 *now){                   /* what changed since the last report becomes scancodes: modifiers first, then releases, then presses */
  for(int b=0;b<8;b++) if(((now[28]^k->keys[28])>>b)&1) sc_emit(modsc[b],!((now[28]>>b)&1));
  for(int up=1;up>=0;up--) for(int u=4;u<0x66;u++){
    int was=(k->keys[u>>3]>>(u&7))&1, is=(now[u>>3]>>(u&7))&1; if(was==is || is==up) continue;
    u16 c=hid2sc[u]; sc_emit(c,up);
    if(up){ if(c==rep_code) rep_code=0; } else if(c){ rep_code=c; rep_next=ticks+kb_rep_delay; } }
  memcpy(k->keys,now,32);
}
static void hid_report(struct hidif *k, const u8 *r, u32 n){
  static struct hid_event ev; if(!hid_decode(&k->h,r,n,&ev)) return;
  if(ev.has_keys>0){                                                     /* (-1: too many keys held: keep the old state) */
    int s=0; while(s<k->nid && k->id[s]!=ev.id) s++;
    if(s==k->nid){ if(s==4) s=3; else k->nid++; k->id[s]=(u8)ev.id; }
    memcpy(k->held[s],ev.keys,32);
    u8 all[32]; memset(all,0,32); for(s=0;s<k->nid;s++) for(int i=0;i<32;i++) all[i]|=k->held[s][i];
    hid_keys(k,all);
  }
  if(ev.has_btn) k->btn=ev.btn&7;
  if(ev.abs==3) mouse_absolute(ev.x,ev.y,(int)k->btn,-ev.wheel);
  else if(ev.has_btn || ev.has_move) mouse_rel(ev.abs? 0 : ev.x,ev.abs? 0 : ev.y,(int)k->btn,-ev.wheel);   /* (a PS/2 wheel counts the other way) */
}

/* ---- events ---- */
static void l_start(struct dev *d, int dci, void *buf, u32 len); static void l_hc_poll(struct hc *h); static void l_recover(struct dev *d, int dci);      /* usb2.inc */
static u32 l_port(struct hc *h, int p);
static void queue_in(struct dev *d, int dci){
  struct ep *p=&d->ep[dci]; p->done=0; if(d->h->kind){ l_start(d,dci,p->buf,(u32)p->len); return; }
  ring_push(&p->r,phys(p->buf),(u32)p->len,(1u<<10)|(1u<<5)|(1u<<2));      /* Normal, IOC, ISP */
  mb(); d->h->db[d->slot]=dci;
}
static void ep_event(struct dev *d, int dci, u32 cc, u32 resid){             /* a transfer ended */
  struct ep *p=&d->ep[dci]; p->cc=cc; p->resid=resid; p->done=1;
  if(p->kind==EK_HID){
    if(p->live && (p->cc==1 || p->cc==13)){ u32 left=p->resid<(u32)p->len? p->resid : (u32)p->len; p->hid->tries=0; if(!p->hid->seen) p->hid->seen=1; hid_report(p->hid,p->buf,(u32)p->len-left); queue_in(d,dci); }
    else if(p->live) p->bad=1;
  } else if(p->kind==EK_HUB) d->hub_changed=1;
}
static void hc_poll(struct hc *h){
  if(h->kind){ l_hc_poll(h); return; }
  int n=0;
  for(;;){
    struct trb *e=&h->evt[h->edq]; u32 c=e->ctl; if((c&1)!=h->ecyc) break;
    __asm__ volatile("lfence":::"memory");
    u32 type=(c>>10)&63;
    if(type==33){ h->cmd_cc=e->st>>24; h->cmd_slot=c>>24; h->cmd_done=1; }
    else if(type==32){
      u32 slot=c>>24, dci=(c>>16)&31; struct dev *d=h->slots[slot&255];
      if(d && dci) ep_event(d,(int)dci,e->st>>24,e->st&0xFFFFFF);
    }
    else if(type==34) h->port_change=1;
    if(++h->edq==NTRB){ h->edq=0; h->ecyc^=1; }
    n++;
  }
  if(n) wr64(h->rt,0x38,phys(&h->evt[h->edq])|8);                       /* ERDP (interrupter 0), clearing Event Handler Busy */
}
void usb_poll(void){
  if(!nhc || in_poll) return;
  u64 fl; __asm__ volatile("pushf; pop %0; cli":"=r"(fl)); in_poll=1;
  for(int i=0;i<nhc;i++) hc_poll(&hcs[i]);
  if(rep_code && (i32)(ticks-rep_next)>=0){ sc_emit(rep_code,0); rep_next=ticks+kb_rep_every; }   /* typematic repeat: 500 ms, then 30 per second, or as set in Settings */
  in_poll=0; if(fl&0x200) __asm__ volatile("sti");
}
static int wait_flag(volatile int *f, u32 ms){
  u32 t=ticks; u64 spins=0, lim=(u64)ms*20000;
  while(!*f){ usb_poll(); if((u32)(ticks-t)>=ms || ++spins>lim) return 0; __asm__ volatile("pause"); }
  kernel_alive(); return 1;
}

/* ---- commands ---- */
static int command(struct hc *h, u64 p, u32 st, u32 ctl){                /* the completion code (1 = success), -1 on timeout */
  h->cmd_done=0; ring_push(&h->cmd,p,st,ctl); mb(); h->db[0]=0;
  if(!wait_flag(&h->cmd_done,2000)){ kdbg("  [usb!] command %u timed out\n",(ctl>>10)&63); return -1; }
  return (int)h->cmd_cc;
}
static u32 *ctx(struct hc *h, u8 *base, int i){ return (u32*)(base+i*h->csz); }   /* in an input context, index 0 is the control context */
static void slot_ctx(struct dev *d, u32 *s, int entries){
  s[0]=d->route|((u32)d->speed<<20)|((u32)entries<<27)|(d->hub? 1u<<26 : 0);
  s[1]=(u32)d->rport<<16|(d->hub? (u32)d->hub_ports<<24 : 0);
  s[2]=(u32)d->tt_slot|((u32)d->tt_port<<8);
  s[3]=0;
}
static void ep_ctx(struct dev *d, u32 *e, int type, int mps, int interval, struct ring *r){
  e[0]=(u32)interval<<16; e[1]=(3u<<1)|((u32)type<<3)|((u32)mps<<16);
  e[2]=(u32)phys(r->t)|1; e[3]=(u32)(phys(r->t)>>32); e[4]= type==4? 8 : (u32)mps|((type==7||type==3)? (u32)mps<<16 : 0);
  (void)d;
}
/* an endpoint that stalled or failed: reset it in the controller and continue after what was queued */
static void ep_recover(struct dev *d, int dci){
  struct hc *h=d->h; struct ep *p=&d->ep[dci]; if(h->kind){ l_recover(d,dci); return; }
  command(h,0,0,(14u<<10)|((u32)d->slot<<24)|((u32)dci<<16));
  command(h,phys(&p->r.t[p->r.enq])|p->r.cyc,0,(16u<<10)|((u32)d->slot<<24)|((u32)dci<<16));
}

/* Pulled out? Then no answer will come, and waiting for one (10 s, three times, with resets in between) only freezes everything */
static int unplugged(struct dev *d){ if(d->h->kind) return !(l_port(d->h,d->rport)&1); return !(rd(d->h->op+0x400+0x10*(d->rport-1),0)&1); }
static int wait_answer(struct dev *d, volatile int *f, u32 ms){
  for(u32 t=ticks;;){ if(wait_flag(f,20)) return 1; if((u32)(ticks-t)>=ms || unplugged(d)) return 0; }
}

/* ---- control transfers (endpoint 0): data goes through d->ctl (at most 1 KB) ---- */
static int ctrl(struct dev *d, u8 rt, u8 req, u16 val, u16 idx, u16 len);
#include "usb2.inc"
static int ctrl(struct dev *d, u8 rt, u8 req, u16 val, u16 idx, u16 len){
  if(d->h->kind) return l_ctrl(d,rt,req,val,idx,len);
  struct ep *p=&d->ep[1]; int in=rt&0x80; u32 trt= len? (in? 3 : 2) : 0;
  p->done=0;
  ring_push(&p->r,(u64)rt|((u64)req<<8)|((u64)val<<16)|((u64)idx<<32)|((u64)len<<48),8,(2u<<10)|(1u<<6)|(trt<<16));
  if(len) ring_push(&p->r,phys(d->ctl),len,(3u<<10)|(in? 1u<<16 : 0));
  ring_push(&p->r,0,0,(4u<<10)|(1u<<5)|((len && in)? 0 : 1u<<16));
  mb(); d->h->db[d->slot]=1;
  if(!wait_answer(d,&p->done,3000)){ kdbg("  [usb!] slot %d: request %x timed out\n",d->slot,req); return -1; }
  if(p->cc!=1 && p->cc!=13){ if(p->cc==6) ep_recover(d,1); return -1; }
  return 0;
}

/* ---- bulk transfers (storage): split at 64 KB boundaries, chained, one completion ---- */
static void bulk_start(struct dev *d, int dci, void *buf, u32 len){
  struct ep *p=&d->ep[dci]; u64 a=phys(buf); u32 left=len;
  p->done=0; if(d->h->kind){ l_start(d,dci,buf,len); return; }
  while(left){
    u32 n=0x10000-(u32)(a&0xFFFF); if(n>left) n=left; left-=n;
    ring_push(&p->r,a,n,(1u<<10)|(1u<<2)|(left? 1u<<4 : 1u<<5));          /* Normal, ISP, chain or IOC */
    a+=n;
  }
  mb(); d->h->db[d->slot]=dci;
}
static void bulk_abort(struct dev *d, int dci){
  struct ep *p=&d->ep[dci]; kdbg("  [usb!] %s: transfer timed out\n",d->name);
  if(d->h->kind){ l_stop(lep_of(d,dci)); return; }
  command(d->h,0,0,(15u<<10)|((u32)d->slot<<24)|((u32)dci<<16));         /* stop the endpoint, then skip what was queued */
  command(d->h,phys(&p->r.t[p->r.enq])|p->r.cyc,0,(16u<<10)|((u32)d->slot<<24)|((u32)dci<<16));
}
static int bulk(struct dev *d, int dci, void *buf, u32 len){
  struct ep *p=&d->ep[dci]; bulk_start(d,dci,buf,len);
  if(!wait_answer(d,&p->done,10000)){ bulk_abort(d,dci); return -1; }
  if(p->cc==1 || p->cc==13) return 0;
  if(p->cc==6){ ep_recover(d,dci); ctrl(d,0x02,1,0,(u16)p->addr,0); return -2; }   /* stall: clear the halt on both sides */
  return -1;
}

/* ---- device setup ---- */
static void w_forget(struct dev *d);
static void dev_free(struct dev *d){
  struct hc *h=d->h; w_forget(d);
  for(int i=0;i<ndisks;i++) if(disks[i]==d){ disks[i]=0; note("USB: %s removed\n",d->name); }
  for(int i=1;i<32;i++) if(d->ep[i].hid){ d->ep[i].live=0;                 /* keys held while it was unplugged are released */
    u8 none[32]; memset(none,0,32); u64 fl; __asm__ volatile("pushf; pop %0; cli":"=r"(fl)); hid_keys(d->ep[i].hid,none); if(fl&0x200) __asm__ volatile("sti"); }
  for(int i=1;i<32;i++) d->ep[i].live=0;
  if(h->kind) l_close(d);
  for(int i=1;i<32;i++) if(d->ep[i].r.t) page_put(d->ep[i].r.t);
  if(d->slot){ if(!h->kind){ command(h,0,0,(10u<<10)|((u32)d->slot<<24)); h->dcbaa[d->slot]=0; } h->slots[d->slot]=0; }
  for(int i=1;i<32;i++) page_put(d->ep[i].hid);
  page_put(d->in); page_put(d->out); page_put(d->ctl);
  memset(d,0,sizeof *d);
}
static void detach(struct dev *d){                                         /* the device and everything behind it (a hub) */
  for(int i=0;i<MAXDEV;i++) if(devs[i].used && devs[i].parent==d) detach(&devs[i]);
  dev_free(d);
}
static int configure(struct dev *d, int last_dci){                         /* Configure Endpoint with the endpoints set up in d->ep */
  struct hc *h=d->h; if(h->kind){ for(int i=2;i<=last_dci;i++) if(d->ep[i].kind) l_open(d,i); return 0; }
  memset(d->in,0,4096);
  u32 *ic=ctx(h,d->in,0); ic[1]=1;
  for(int i=2;i<=last_dci;i++) if(d->ep[i].kind){ struct ep *p=&d->ep[i];
    int type= p->kind==EK_BULK? ((i&1)? 6 : 2) : 7;
    ep_ctx(d,ctx(h,d->in,i+1),type,p->mps,p->iv,&p->r); ctx(h,d->in,i+1)[1]|=(u32)p->burst<<8; ic[1]|=1u<<i; }
  slot_ctx(d,ctx(h,d->in,1),last_dci);
  return command(h,phys(d->in),0,(12u<<10)|((u32)d->slot<<24))==1? 0 : -1;
}
static int interval_of(int speed, int binterval){                          /* xHCI: 2^n * 125 us */
  if(speed>=3){ int n=binterval-1; return n<0? 0 : n>15? 15 : n; }        /* high/super speed: already an exponent */
  int n=3; while(n<10 && (1<<(n+1))<=binterval*8) n++; return n;           /* full/low speed: milliseconds */
}
static int scsi(struct dev *d, const u8 *cb, int cbn, void *data, u32 len, int in);
static void hub_scan(struct dev *hub);
static struct dev *attach(struct hc *h, struct dev *parent, int rport, int pport, int speed);
static int msc_start(struct dev *d);

/* What an input interface sends: its own descriptor says (the Surface Type Cover's touchpad, keyboards that report more than six
   keys on a second interface). The raw descriptor goes to the kernel log: a device that does not work can be diagnosed from it. */
static void hid_start(struct dev *d, int dci){
  struct ep *p=&d->ep[dci]; struct hidif *k=p->hid; int len=k->dlen>4096? 4096 : k->dlen, got=-1;
  for(int i=0;i<3 && len && got;i++){ if(i) mdelay(20); memset(d->ctl,0,4096); got=ctrl(d,0x81,6,0x2200,(u16)k->ifn,(u16)len); }
  if(got || !len) kdbg("  [usb!] slot %d interface %d: no report descriptor\n",d->slot,k->ifn);
  else { hid_parse(d->ctl,(u32)len,&k->h);
    for(int o=0;o<len;o+=32){ char t[70]; int n=0; for(int i=o;i<len && i<o+32;i++) n+=ksnprintf(t+n,sizeof t-(u32)n,"%02x",d->ctl[i]); kdbg("  [usb] hid %d.%d: %s\n",d->slot,k->ifn,t); } }
  if(!k->h.n && k->boot){                                                  /* unusable: the boot protocol, whose reports are fixed */
    ctrl(d,0x21,0x0B,0,(u16)k->ifn,0); if(k->boot==1) hid_parse(hid_boot_kbd,hid_boot_kbd_len,&k->h); else hid_parse(hid_boot_mouse,hid_boot_mouse_len,&k->h); }
  kdbg("  [usb] slot %d interface %d:%s%s%s, %d fields, reports up to %u bytes%s\n",d->slot,k->ifn,k->h.keys? " keyboard" : "",k->h.mouse? k->h.abs? " tablet" : " mouse" : "",
       k->h.n? "" : " nothing Willows uses",k->h.n,k->h.maxlen,k->h.ids? " with IDs" : "");
  if(!k->h.n) return;
  ctrl(d,0x21,0x0A,0,(u16)k->ifn,0);                                        /* SET_IDLE: report changes only (may stall: fine) */
  int want=(int)k->h.maxlen; if(want<p->mps) want=p->mps; want=(want+p->mps-1)/p->mps*p->mps; if(want>(int)sizeof k->buf) want=sizeof k->buf;
  p->buf=k->buf; p->len=want;
  if(k->h.mouse) mouse_attach_usb();
  if(k->h.keys) note("USB: keyboard connected\n");
  if(k->h.mouse) note("USB: mouse connected\n");
}
static int setup_device(struct dev *d){
  struct hc *h=d->h; u8 *c=d->ctl;
  if(ctrl(d,0x80,6,0x0100,0,8)) return -1;
  int mps0= d->speed>=4? (1<<c[7]) : c[7];
  if(h->kind){ if(mps0 && mps0!=d->ep[1].mps){ d->ep[1].mps=mps0; l_open(d,1); } }
  else if(mps0 && mps0!=(int)((ctx(h,d->out,1)[1])>>16)){                         /* (out: slot = 0, endpoint 0 = 1) */
    memset(d->in,0,4096); u32 *ic=ctx(h,d->in,0); ic[1]=2;
    ep_ctx(d,ctx(h,d->in,2),4,mps0,0,&d->ep[1].r); u32 *e=ctx(h,d->in,2); e[2]=ctx(h,d->out,1)[2]; e[3]=ctx(h,d->out,1)[3];
    command(h,phys(d->in),0,(13u<<10)|((u32)d->slot<<24));                 /* Evaluate Context */
  }
  if(ctrl(d,0x80,6,0x0100,0,18)) return -1;
  u8 dclass=c[4]; u16 vid=c[8]|c[9]<<8, pid=c[10]|c[11]<<8;
  if(ctrl(d,0x80,6,0x0200,0,9)) return -1;
  u32 tot=c[2]|c[3]<<8; if(tot>1024) tot=1024; u8 cfgval=c[5];
  if(ctrl(d,0x80,6,0x0200,0,(u16)tot)) return -1;
  static u8 cfg[1024]; memcpy(cfg,c,tot);
  /* the interfaces we can use (alternate setting 0) and their endpoints */
  int cls=-1, sub=0, proto=0, ifn=0, alt=0, last=1, nhid=0, dlen=0;
  if(dclass==9){ d->hub=1; }
  for(u32 o=0; o+2<=tot && cfg[o]>=2; o+=cfg[o]){
    u8 *x=cfg+o;
    if(x[1]==4 && x[0]>=9){ ifn=x[2]; alt=x[3]; cls=x[5]; sub=x[6]; proto=x[7]; dlen=0;
      kdbg("  [usb] slot %d: interface %d.%d class %02x/%02x/%02x\n",d->slot,ifn,alt,cls,sub,proto); if(cls==9 && !alt) d->hub=1; continue; }
    if(x[1]==0x21 && x[0]>=9 && cls==3 && x[6]==0x22){ dlen=x[7]|x[8]<<8; continue; }    /* HID descriptor: the length of the report descriptor */
    if(x[1]!=5 || x[0]<7 || alt) continue;
    int addr=x[2], at=x[3]&3, mps=(x[4]|x[5]<<8)&0x7FF, dci=(addr&15)*2+((addr&0x80)? 1 : 0); if(dci<2 || dci>31) continue;
    int kind=EK_NONE;
    if(cls==3 && at==3 && (addr&0x80) && !d->hub && mps) kind=EK_HID;
    else if(cls==9 && at==3 && (addr&0x80) && d->hub){ kind=EK_HUB; d->hub_dci=dci; }
    else if(cls==8 && (sub==6 || sub==5 || sub==2) && proto==0x50 && at==2 && !d->msc_ok){ kind=EK_BULK; if(addr&0x80) d->bin=dci; else d->bout=dci; }
    if(!kind || d->ep[dci].kind) continue;
    struct ep *p=&d->ep[dci]; if(ring_init(&p->r)) continue;
    p->kind=kind; p->mps=mps; p->addr=addr; p->iv=at==3? interval_of(d->speed,x[6]) : 0;
    p->buf=d->ctl+2048; p->len=mps>64? 64 : mps;                              /* (hubs: one status endpoint per device) */
    { u32 q=o+x[0]; if(kind==EK_BULK && d->speed>=4 && q+6<=tot && cfg[q]>=6 && cfg[q+1]==0x30) p->burst=cfg[q+2]&15; }   /* USB 3: packets sent back to back (without this, sticks run at a fraction of their speed) */
    if(kind==EK_HID){ p->hid=page(); if(!p->hid){ p->kind=0; continue; } p->hid->ifn=ifn; p->hid->dlen=dlen; p->hid->boot= sub==1 && proto<=2? proto : 0; nhid++; }
    if(dci>last) last=dci;
  }
  if(d->bin && d->bout) d->msc=1; else { if(d->bin) d->ep[d->bin].kind=0; if(d->bout) d->ep[d->bout].kind=0; d->bin=d->bout=0; }
  if(d->hub){                                                               /* hubs: the port count goes into the slot context */
    int ss=d->speed>=4; d->hub_ss=ss;
    if(ctrl(d,0xA0,6,ss? 0x2A00 : 0x2900,0,9)) return -1;
    d->hub_ports=d->ctl[2]; if(d->hub_ports>15) d->hub_ports=15;
  }
  if(last>1 && configure(d,last)){ kdbg("  [usb!] slot %d: configuring the endpoints failed\n",d->slot); return -1; }
  if(ctrl(d,0x00,9,cfgval,0,0)) return -1;                                  /* SET_CONFIGURATION */
  kdbg("  [usb] slot %d: %04x:%04x speed %d port %d%s%s%s%s\n",d->slot,vid,pid,d->speed,d->rport,
       d->hub? " hub" : "", d->msc? " storage" : "", nhid? " HID" : "", (!d->hub && !d->msc && !nhid)? " (not used)" : "");
  for(int i=2;i<=last;i++) if(d->ep[i].kind==EK_HID) hid_start(d,i);
  for(int i=2;i<=last;i++) if(d->ep[i].kind==EK_HID && d->ep[i].hid->h.n){ d->ep[i].live=1; queue_in(d,i); }
  if(d->hub){
    if(d->hub_ss) ctrl(d,0x20,12,(u16)d->depth,0,0);                       /* SET_HUB_DEPTH */
    for(int p=1;p<=d->hub_ports;p++) ctrl(d,0x23,3,8,(u16)p,0);             /* PORT_POWER */
    mdelay(2*d->ctl[5]+100);
    hub_scan(d);
    if(d->hub_dci){ d->ep[d->hub_dci].live=1; queue_in(d,d->hub_dci); }
  }
  if(d->msc) msc_start(d);
  return 0;
}
static struct dev *attach(struct hc *h, struct dev *parent, int rport, int pport, int speed){
  struct dev *d=0; for(int i=0;i<MAXDEV;i++) if(!devs[i].used){ d=&devs[i]; break; }
  if(!d){ kdbg("  [usb!] too many devices\n"); return 0; }
  int cc=1, slot=0;
  if(h->kind){ for(slot=1;slot<127 && h->slots[slot];) slot++; } else { cc=command(h,0,0,9u<<10); slot=(int)h->cmd_slot; }
  if(cc!=1){ kdbg("  [usb!] no device slot (%d)\n",cc); return 0; }
  memset(d,0,sizeof *d); d->used=1; d->h=h; d->slot=slot; d->speed=speed; d->rport=rport; d->parent=parent; d->pport=pport;
  if(parent){ d->depth=parent->depth+1; d->route=parent->route|((u32)(pport>15? 15 : pport)<<(4*parent->depth));
    if(speed<=2 && parent->speed==3){ d->tt_slot=parent->slot; d->tt_port=pport; } else { d->tt_slot=parent->tt_slot; d->tt_port=parent->tt_port; } }
  d->in=page(); d->out=page(); d->ctl=page();
  if(!d->in || !d->out || !d->ctl || ring_init(&d->ep[1].r)){ dev_free(d); return 0; }
  d->ep[1].kind=EK_NONE; h->slots[d->slot]=d;
  if(h->kind){ if(!l_attach(d) && !setup_device(d)) return d; kdbg("  [usb!] port %d: device setup failed\n",rport); dev_free(d); return 0; }
  h->dcbaa[d->slot]=phys(d->out);
  u32 *ic=ctx(h,d->in,0); ic[1]=3;
  slot_ctx(d,ctx(h,d->in,1),1);
  ep_ctx(d,ctx(h,d->in,2),4,speed>=4? 512 : speed==3? 64 : 8,0,&d->ep[1].r);
  cc=command(h,phys(d->in),0,(11u<<10)|((u32)d->slot<<24));               /* Address Device */
  if(cc!=1){ kdbg("  [usb!] port %d: Address Device failed (%d)\n",rport,cc); dev_free(d); return 0; }
  mdelay(10);
  if(setup_device(d)){ kdbg("  [usb!] port %d: device setup failed\n",rport); dev_free(d); return 0; }
  return d;
}

/* ---- ports ---- */
#define PS_KEEP ((1u<<9)|(3u<<14)|(7u<<25))                                  /* PORTSC bits written back as they are: power, indicator, wake */
#define PS_CHG (0x7Fu<<17)
static volatile u8 *portsc(struct hc *h, int p){ return h->op+0x400+0x10*(p-1); }
static u32 port_raw(struct hc *h, int p){ return h->kind==HC_UHCI? u_rd(h,U_PORT(p)) : h->kind? rd(h->op,E_PORT(p)) : rd(portsc(h,p),0); }
static u32 port_state(struct hc *h, int p){ return h->kind? l_port(h,p) : rd(portsc(h,p),0)&3; }      /* bit 0 connected, bit 1 enabled */
static int root_reset(struct hc *h, int p){                                /* the port's speed once enabled, 0 if it did not come up */
  if(h->kind) return l_port_reset(h,p);
  volatile u8 *r=portsc(h,p); u32 v=rd(r,0);
  if(!(v&1)) return 0;
  if(!(v&2) || h->proto[p]!=3){
    wr(r,0,(v&PS_KEEP)|(h->proto[p]==3? 1u<<31 : 1u<<4));                  /* USB 3: warm reset; USB 2: port reset */
    u32 t=ticks; while(!(rd(r,0)&((1u<<21)|(1u<<19))) && (u32)(ticks-t)<500) mdelay(1);
    mdelay(20);
  }
  v=rd(r,0); wr(r,0,(v&PS_KEEP)|(v&PS_CHG));
  if(!(v&1) || !(v&2)) return 0;
  return (v>>10)&15;
}
static struct dev *child_at(struct hc *h, struct dev *parent, int port){
  for(int i=0;i<MAXDEV;i++) if(devs[i].used && devs[i].h==h && devs[i].parent==parent && (parent? devs[i].pport : devs[i].rport)==port) return &devs[i];
  return 0;
}
static void root_scan(struct hc *h){
  for(u32 p=1;p<=h->nports;p++){
    u32 raw=port_raw(h,(int)p), v=port_state(h,(int)p);
    if(h->kind) l_port_clear(h,(int)p); else wr(portsc(h,(int)p),0,(raw&PS_KEEP)|(raw&PS_CHG));
    struct dev *d=child_at(h,0,p);
    if(d && (!(v&1) || !(v&2))){                                             /* unplugged (or replugged: the port is disabled again) */
      kdbg("  [usb] port %u: %s after %u s (%08x)\n",p,(v&1)? "connection interrupted" : "disconnected",ticks/1000,raw); klog_save=1; detach(d); d=0; }
    if(!(v&1)) h->fails[p]=h->redone[p]=0;
    if((v&1) && !d && h->fails[p]<3){                                        /* (each reset is itself a port change, which leads back here: without a limit a broken device would hold up the desktop forever) */
      if(booted) mdelay(100);                                               /* just plugged in: let the contacts settle (USB 2.0, 7.1.7.3) */
      for(int i=0;i<3 && !d && (port_state(h,(int)p)&1);i++){                           /* some devices, keyboards above all, are not ready the first time */
        if(i){ kdbg("  [usb] port %u: trying again\n",p); mdelay(200); }
        int sp=root_reset(h,p); if(sp) d=attach(h,0,(int)p,0,sp); }
      if(d) h->fails[p]=0; else if(++h->fails[p]==3) kdbg("  [usb!] port %u: gave up on this device until it is plugged in again\n",p);
    }
  }
}
static void hub_scan(struct dev *hub){
  for(int p=1;p<=hub->hub_ports;p++){
    if(ctrl(hub,0xA3,0,0,(u16)p,4)) continue;
    u16 st=hub->ctl[0]|hub->ctl[1]<<8, ch=hub->ctl[2]|hub->ctl[3]<<8;
    if(ch&1) ctrl(hub,0x23,1,16,(u16)p,0);                                   /* clear C_PORT_CONNECTION */
    struct dev *d=child_at(hub->h,hub,p);
    if(d && (!(st&1) || !(st&2))){ detach(d); d=0; }
    for(int b=1;b<=4;b++) if(ch&(1<<b)) ctrl(hub,0x23,1,(u16)(16+b),(u16)p,0);   /* the other changes (enable, suspend, over-current, reset) would keep the hub reporting */
    if(ch&8) kdbg("  [usb!] hub port %d: over-current: a device draws more power than the hub has\n",p);
    if(!(st&1) || d) continue;
    mdelay(100);                                                             /* let the contacts settle */
    for(int i=0;i<3 && !d;i++){
    if(i){ kdbg("  [usb] hub port %d: trying again\n",p); mdelay(200); if(ctrl(hub,0xA3,0,0,(u16)p,4) || !(hub->ctl[0]&1)) break; }
    ctrl(hub,0x23,3,4,(u16)p,0);                                             /* PORT_RESET */
    u32 t=ticks; int ok=0;
    while((u32)(ticks-t)<500){ mdelay(10); if(ctrl(hub,0xA3,0,0,(u16)p,4)) break; if((hub->ctl[2]|hub->ctl[3]<<8)&0x10){ ok=1; break; } }
    ctrl(hub,0x23,1,20,(u16)p,0);                                            /* clear C_PORT_RESET */
    if(!ok || ctrl(hub,0xA3,0,0,(u16)p,4)) continue;
    st=hub->ctl[0]|hub->ctl[1]<<8; if(!(st&1)) continue;
    int sp= hub->hub_ss? 4 : (st&(1<<9))? 2 : (st&(1<<10))? 3 : 1;
    mdelay(20);
    d=attach(hub->h,hub,hub->rport,p,sp);
    }
  }
}

/* ---- controller start ---- */
static void handoff(struct hc *h){                                          /* take the controller from the firmware (USB Legacy Support) */
  u32 x=(rd(h->cap,0x10)>>16)<<2;
  while(x){
    volatile u8 *c=h->cap+x; u32 v=rd(c,0);
    if((v&0xFF)==1){
      wr(c,0,v|(1u<<24));
      for(int i=0;i<1000 && (rd(c,0)&(1u<<16));i++) mdelay(1);
      if(rd(c,0)&(1u<<16)){ kdbg("  [usb] firmware did not give up the controller: taken anyway\n"); wr(c,0,rd(c,0)&~(1u<<16)); }
      wr(c,4,(rd(c,4)&0xFFFF1FEEu)|0xE0000000u);                         /* its SMIs off */
    } else if((v&0xFF)==2){                                                 /* Supported Protocol: which ports are USB 2 and which USB 3 */
      u32 major=v>>24, p2=rd(c,8), off=p2&0xFF, cnt=(p2>>8)&0xFF;
      for(u32 p=off;p<off+cnt && p<256;p++) h->proto[p]=(u8)major;
    }
    u32 nx=(v>>8)&0xFF; x= nx? x+nx*4 : 0;
  }
}
static int hc_start(struct hc *h){
  volatile u8 *op=h->op;
  if(!(rd(op,4)&1)){ wr(op,0,rd(op,0)&~1u); for(int i=0;i<100 && !(rd(op,4)&1);i++) mdelay(1); }
  wr(op,0,2);                                                               /* reset */
  for(int i=0;i<1000 && ((rd(op,0)&2) || (rd(op,4)&(1u<<11)));i++) mdelay(1);
  if((rd(op,0)&2) || (rd(op,4)&(1u<<11))){ kdbg("  [usb!] controller reset did not finish\n"); return -1; }
  mdelay(2);
  u32 hcs1=rd(h->cap,4), hcs2=rd(h->cap,8), hcc=rd(h->cap,0x10);
  h->maxslots=hcs1&0xFF; if(h->maxslots>64) h->maxslots=64; h->nports=hcs1>>24; h->csz=(hcc&4)? 64 : 32;
  h->dcbaa=page(); if(!h->dcbaa) return -1;
  u32 nsp=((hcs2>>27)&0x1F)|(((hcs2>>21)&0x1F)<<5);
  if(nsp){ u64 *sp=page(); if(!sp || nsp>512) return -1; for(u32 i=0;i<nsp;i++){ void *pg=page(); if(!pg) return -1; sp[i]=phys(pg); } h->dcbaa[0]=phys(sp); }
  wr(op,0x38,h->maxslots);
  wr64(op,0x30,phys(h->dcbaa));
  if(ring_init(&h->cmd)) return -1;
  wr64(op,0x18,phys(h->cmd.t)|1);
  h->evt=page(); u64 *erst=page(); if(!h->evt || !erst) return -1;
  erst[0]=phys(h->evt); erst[1]=NTRB; h->edq=0; h->ecyc=1;
  wr(h->rt,0x28,1); wr64(h->rt,0x38,phys(h->evt)); wr64(h->rt,0x30,phys(erst));      /* ERSTSZ, ERDP, ERSTBA */
  wr(h->rt,0x20,rd(h->rt,0x20)&~2u);                                        /* no interrupts: polled */
  wr(op,0,1);                                                               /* run */
  for(int i=0;i<100 && (rd(op,4)&1);i++) mdelay(1);
  if(rd(op,4)&1){ kdbg("  [usb!] controller did not start\n"); return -1; }
  if(hcc&8) for(u32 p=1;p<=h->nports;p++){ volatile u8 *r=portsc(h,p); u32 v=rd(r,0); if(!(v&(1u<<9))) wr(r,0,(v&PS_KEEP)|(1u<<9)); }
  return 0;
}
static void legacy_init(u8 b, u8 dv, u8 f, int ehci, u32 id){
  struct hc *h=&hcs[nhc]; memset(h,0,sizeof *h); h->kind= ehci? HC_EHCI : HC_UHCI;
  u32 bar=pci_rd(b,dv,f,ehci? 0x10 : 0x20); pci_wr(b,dv,f,4,(pci_rd(b,dv,f,4)&0xFFFF)|(ehci? 6u : 5u)|(1u<<10));
  if(ehci){ if(!(bar&~0xFu) || (bar&1) || !(h->cap=mm_map_dev(bar&~0xFu,0x1000,0))) return; h->op=h->cap+(rd(h->cap,0)&0xFF); }
  else if(!(bar&1) || !(h->io=(int)(bar&0xFFE0))) return;
  if(ehci? ehci_start(h,b,dv,f) : uhci_start(h,b,dv,f)){ kdbg("  [usb!] controller %02x:%02x.%d not started\n",b,dv,f); return; }
  kdbg("  [usb] %s %04x:%04x at %02x:%02x.%d: %u ports\n",ehci? "EHCI" : "UHCI",id&0xFFFF,id>>16,b,dv,f,h->nports);
  nhc++;
}
void usb_init(void){
  for(int b=0;b<256;b++) for(int dv=0;dv<32;dv++){
    if((pci_rd((u8)b,(u8)dv,0,0)&0xFFFF)==0xFFFF) continue;
    int nf=(pci_rd((u8)b,(u8)dv,0,0x0C)>>16)&0x80? 8 : 1;
    for(int f=0;f<nf && nhc<MAXHC;f++){
      u32 id=pci_rd((u8)b,(u8)dv,(u8)f,0); if((id&0xFFFF)==0xFFFF) continue;
      u32 cls=pci_rd((u8)b,(u8)dv,(u8)f,8)>>8;                             /* serial bus, USB, xHCI (or one of its predecessors) */
      if(cls==0x0C0300 || cls==0x0C0320){ legacy_init((u8)b,(u8)dv,(u8)f,cls==0x0C0320,id); continue; }
      if(cls==0x0C0310) kdbg("  [usb] OHCI controller at %02x:%02x.%d: not supported\n",b,dv,f);
      if(cls!=0x0C0330) continue;
      u32 cmdr=pci_rd((u8)b,(u8)dv,(u8)f,4);
      pci_wr((u8)b,(u8)dv,(u8)f,4,cmdr&~6u);                               /* size BAR0 with decoding off */
      u32 b0=pci_rd((u8)b,(u8)dv,(u8)f,0x10), b1= (b0&6)==4? pci_rd((u8)b,(u8)dv,(u8)f,0x14) : 0;
      pci_wr((u8)b,(u8)dv,(u8)f,0x10,0xFFFFFFFF); u32 sz=~(pci_rd((u8)b,(u8)dv,(u8)f,0x10)&~0xFu)+1; pci_wr((u8)b,(u8)dv,(u8)f,0x10,b0);
      pci_wr((u8)b,(u8)dv,(u8)f,4,(cmdr|6u|(1u<<10)));                     /* memory, bus master; legacy interrupt off */
      u64 base=(b0&~0xFull)|((u64)b1<<32); if(!base || sz<0x1000) continue;
      if((id&0xFFFF)==0x8086){                                             /* Intel 7/8 series: ports start out routed to EHCI */
        pci_wr((u8)b,(u8)dv,(u8)f,0xD8,pci_rd((u8)b,(u8)dv,(u8)f,0xDC)); pci_wr((u8)b,(u8)dv,(u8)f,0xD0,pci_rd((u8)b,(u8)dv,(u8)f,0xD4)); }
      struct hc *h=&hcs[nhc]; memset(h,0,sizeof *h);
      h->cap=mm_map_dev(base,sz,0); if(!h->cap) continue;
      h->op=h->cap+(rd(h->cap,0)&0xFF); h->rt=h->cap+(rd(h->cap,0x18)&~0x1Fu); h->db=(volatile u32*)(h->cap+(rd(h->cap,0x14)&~3u));
      handoff(h);
      if(hc_start(h)){ kdbg("  [usb!] controller %02x:%02x.%d not started\n",b,dv,f); continue; }
      kdbg("  [usb] xHCI %04x:%04x at %02x:%02x.%d: %u ports, %u slots\n",id&0xFFFF,id>>16,b,dv,f,h->nports,h->maxslots);
      nhc++;
    }
  }
  if(!nhc) return;
  { int n[3]={0,0,0}; for(int i=0;i<nhc;i++) n[hcs[i].kind]++; kprintf("USB: %d xHCI, %d EHCI, %d UHCI controller(s)\n",n[HC_XHCI],n[HC_EHCI],n[HC_UHCI]); }
  mdelay(200);                                                              /* devices announce themselves (USB 3 link training, USB 2 debounce) */
  for(int k=HC_XHCI;k<=HC_UHCI;k++) for(int i=0;i<nhc;i++) if(hcs[i].kind==k){ hcs[i].port_change=0; root_scan(&hcs[i]); }      /* (EHCI hands slow devices over to UHCI) */
  u32 t=ticks, quiet=ticks;                                                 /* then until nothing changes for half a second (at most 3 s): the boot stick must be there before fs.c looks */
  while((u32)(ticks-t)<3000 && (u32)(ticks-quiet)<500){
    int ch=0; for(int i=0;i<nhc;i++) if(hcs[i].port_change) ch=1;
    for(int i=0;i<MAXDEV;i++) if(devs[i].used && devs[i].hub_changed) ch=1;
    if(ch){ usb_service(); quiet=ticks; }
    mdelay(10);
  }
  booted=1;
}
/* Once, 3 s after the desktop appeared: keyboards and mice on the PC's own ports that have not sent anything yet are set up again, as if
   they had been unplugged and plugged in, and ports that failed during boot get another chance. A Surface Go's Type Cover stays silent
   when it is set up during boot, but works when it is attached later. One that is merely unused loses nothing by it. */
static void wake_silent(void){
  static u32 since; static int done; if(done || !booted) return;
  if(!since){ since=ticks|1; return; } if((u32)(ticks-since)<3000) return;
  done=1;
  for(int i=0;i<MAXDEV;i++){ struct dev *d=&devs[i]; if(!d->used || d->parent || d->hub || d->msc) continue;
    int nhid=0, seen=0; for(int e=2;e<32;e++) if(d->ep[e].kind==EK_HID){ nhid++; if(d->ep[e].hid->seen) seen=1; }
    if(!nhid || seen) continue;
    kdbg("  [usb] port %d: silent since boot, setting it up again\n",d->rport); d->h->port_change=1; detach(d); }
  for(int i=0;i<nhc;i++) for(u32 p=1;p<=hcs[i].nports;p++) if(hcs[i].fails[p]){ hcs[i].fails[p]=0; hcs[i].port_change=1; }
}
void usb_service(void){
  wake_silent();
  for(int i=0;i<MAXDEV;i++) if(devs[i].used) for(int e=2;e<32;e++){ struct ep *p=&devs[i].ep[e];
    if(p->kind==EK_HID && p->hid->seen==1){ p->hid->seen=2; kdbg("  [usb] slot %d interface %d: first report\n",devs[i].slot,p->hid->ifn); } }
  for(int i=0;i<nhc;i++) if(hcs[i].port_change){ hcs[i].port_change=0; root_scan(&hcs[i]); }
  for(int i=0;i<MAXDEV;i++) for(int e=2;e<32;e++){ struct dev *d=&devs[i]; struct ep *p=&d->ep[e];   /* a failed report: reset the endpoint and go on (interference, a stall) */
    if(!d->used || !p->bad || (i32)(ticks-p->hid->retry_at)<0) continue;
    if(p->hid->tries==30 && !d->parent && !d->hub && !d->msc && d->h->redone[d->rport]<5){   /* resetting the endpoint does not help: set the whole device up again */
      kdbg("  [usb!] port %d: reports keep failing (error %u) after %u s, setting it up again\n",d->rport,p->cc,ticks/1000); klog_save=1;
      d->h->redone[d->rport]++; d->h->port_change=1; detach(d); break; }
    if(p->hid->tries++==30){ kdbg("  [usb!] slot %d endpoint %x: gave up (error %u)\n",d->slot,p->addr,p->cc); p->live=p->bad=0; continue; }
    if(p->hid->tries==1) kdbg("  [usb!] slot %d endpoint %x: error %u, recovering\n",d->slot,p->addr,p->cc);
    p->hid->retry_at=ticks+100; p->bad=0; u32 cc=p->cc; ep_recover(d,e); if(cc==6) ctrl(d,0x02,1,0,(u16)p->addr,0); queue_in(d,e); }
  for(int i=0;i<MAXDEV;i++){ struct dev *d=&devs[i];
    if(d->used && d->hub && d->hub_changed){ d->hub_changed=0; hub_scan(d); if(d->used && d->hub_dci){ d->ep[d->hub_dci].live=1; queue_in(d,d->hub_dci); } } }
}

/* for the saved log (klog_service): every port's state (PORTSC: bit 0 connected, 1 enabled, 5-8 link state, 9 powered, 10-13 speed) and,
   the first time, the PCI devices - what to look at when a built-in keyboard does not turn up on USB at all */
void usb_log_state(void){
  static int once;
  if(!once++) for(int b=0;b<256;b++) for(int dv=0;dv<32;dv++) for(int f=0;f<8;f++){
    u32 id=pci_rd((u8)b,(u8)dv,(u8)f,0); if((id&0xFFFF)==0xFFFF){ if(!f) break; continue; }
    kdbg("  [pci] %02x:%02x.%d %04x:%04x class %06x\n",b,dv,f,id&0xFFFF,id>>16,pci_rd((u8)b,(u8)dv,(u8)f,8)>>8);
    if(!f && !((pci_rd((u8)b,(u8)dv,0,0x0C)>>16)&0x80)) break; }
  for(int i=0;i<nhc;i++) for(u32 p=1;p<=hcs[i].nports;p++){ struct dev *d=child_at(&hcs[i],0,(int)p);
    kdbg("  [usb] controller %d port %u (USB %d): %08x%s\n",i,p,hcs[i].kind==HC_EHCI? 2 : hcs[i].kind? 1 : hcs[i].proto[p],port_raw(&hcs[i],(int)p),d? " in use" : ""); }
}

/* ---- USB storage: bulk-only transport, SCSI commands ---- */
static u8 bounce[512*1024] __attribute__((aligned(65536)));                 /* transfers go through here (callers' buffers may be paged memory) */
#define MSC_MAX 240                                                         /* sectors per command: Linux's default for USB storage (some sticks fail beyond) */
#define MSC_BIG 1024                                                        /* USB 3 reads: bigger commands are faster; a device that refuses one gets MSC_MAX from then on */
static void msc_reset(struct dev *d){
  ctrl(d,0x21,0xFF,0,0,0);                                                  /* Bulk-Only Mass Storage Reset, then clear both halts */
  ep_recover(d,d->bin); ctrl(d,0x02,1,0,(u16)d->ep[d->bin].addr,0);
  ep_recover(d,d->bout); ctrl(d,0x02,1,0,(u16)d->ep[d->bout].addr,0);
}
static u32 msc_command(struct dev *d, const u8 *cb, int cbn, u32 len, int in){                                                             /* the 31 bytes that announce a command, in d->ctl+1024 */
  u8 *cbw=d->ctl+1024; memset(cbw,0,31); u32 tag=++d->tag;
  *(u32*)cbw=0x43425355; *(u32*)(cbw+4)=tag; *(u32*)(cbw+8)=len; cbw[12]= in? 0x80 : 0; cbw[13]=0; cbw[14]=(u8)cbn; memcpy(cbw+15,cb,cbn);
  return tag;
}
static int scsi(struct dev *d, const u8 *cb, int cbn, void *data, u32 len, int in){   /* 0 ok, 1 check condition, -1 failed */
  u8 *cbw=d->ctl+1024, *csw=d->ctl+1088; u32 tag=msc_command(d,cb,cbn,len,in);
  if(bulk(d,d->bout,cbw,31)){ msc_reset(d); return -1; }
  if(len){ int r=bulk(d,in? d->bin : d->bout,data,len); if(r==-1){ msc_reset(d); return -1; } }
  int r=bulk(d,d->bin,csw,13); if(r==-2) r=bulk(d,d->bin,csw,13);
  if(r || *(u32*)csw!=0x53425355 || *(u32*)(csw+4)!=tag){ msc_reset(d); return -1; }
  if(csw[12]==2){ msc_reset(d); return -1; }
  return csw[12]? 1 : 0;
}
/* Which number a new disk gets. One that was used before only when there is no other, and never the number of the disk the files are saved
   on, or one with writes still on their way: what was meant for the old disk must not go to this one. */
static int disk_place(void);
static int msc_start(struct dev *d){
  u8 cb[16], *b=bounce;
  memset(cb,0,16); cb[0]=0x12; cb[4]=36;                                    /* INQUIRY */
  if(scsi(d,cb,6,b,36,1)) { kdbg("  [usb!] storage: INQUIRY failed\n"); return -1; }
  { char *o=d->name; const char *pre="USB drive ("; while(*pre) *o++=*pre++;
    for(int i=8;i<32 && o<d->name+44;i++){ char ch=(char)b[i]; if(ch<32||ch>126) ch=' '; if(ch==' ' && (o[-1]==' '||o[-1]=='(')) continue; *o++=ch; }
    if(o[-1]==' ') o--; *o++=')'; *o=0; }
  if(b[0]&0x1F){ kdbg("  [usb] %s is not a disk (type %d)\n",d->name,b[0]&0x1F); return -1; }
  int ready=0;
  for(int i=0;i<60 && !ready;i++){                                          /* TEST UNIT READY until the medium is there (up to 6 s) */
    memset(cb,0,16); int r=scsi(d,cb,6,0,0,0);
    if(r==0){ ready=1; break; }
    memset(cb,0,16); cb[0]=0x03; cb[4]=18; scsi(d,cb,6,b,18,1);             /* REQUEST SENSE clears the condition */
    if(r<0) break;
    mdelay(100);
  }
  memset(cb,0,16); cb[0]=0x25;                                              /* READ CAPACITY (10) */
  if(scsi(d,cb,10,b,8,1)){ kdbg("  [usb!] %s: no capacity (ready %d)\n",d->name,ready); return -1; }
  u32 last=(u32)b[0]<<24|(u32)b[1]<<16|(u32)b[2]<<8|b[3], bs=(u32)b[4]<<24|(u32)b[5]<<16|(u32)b[6]<<8|b[7];
  if(bs!=512){ note("USB: %s has %u-byte sectors: not used for saved files\n",d->name,bs); return -1; }
  d->sectors=(u64)last+1; d->msc_ok=1;
  int ix=disk_place(); if(ix>=0){ d->disk_ix=ix; disks[ix]=d; plugs[ix]=++plug_count; if(ix>=ndisks) ndisks=ix+1; } else kdbg("  [usb!] no place for another disk\n");
  note("USB: %s, %u MB\n",d->name,(u32)(d->sectors>>11));
  return 0;
}
static int rw(int ix, u32 lba, u32 n, void *buf, int write){
  struct dev *d= ix>=0 && ix<ndisks? disks[ix] : 0; if(!d || !d->msc_ok) return -1;
  u8 *p=buf;
  while(n){
    u32 most= !write && d->speed>=4 && !d->small? MSC_BIG : MSC_MAX, k= n>most? most : n; u8 cb[16]; memset(cb,0,16);
    cb[0]= write? 0x2A : 0x28; cb[2]=(u8)(lba>>24); cb[3]=(u8)(lba>>16); cb[4]=(u8)(lba>>8); cb[5]=(u8)lba; cb[7]=(u8)(k>>8); cb[8]=(u8)k;
    if(write) memcpy(bounce,p,k*512);
    int r=-1; for(int tries=0;tries<3 && r && !unplugged(d);tries++){ r=scsi(d,cb,10,bounce,k*512,!write);
      if(r && k>MSC_MAX){ d->small=1; break; } }
    if(r && k>MSC_MAX && !unplugged(d)){ kdbg("  [usb] %s: big read failed: smaller ones from now on\n",d->name); continue; }
    if(r){ kdbg("  [usb!] %s: %s at sector %u failed\n",d->name,write? "write" : "read",lba); return -1; }
    if(!write) memcpy(p,bounce,k*512);
    p+=k*512; lba+=k; n-=k;
  }
  return 0;
}
/* ---- writing in the background ----
   A stick can take seconds over one write, or over emptying its own cache (a Lexar takes 2.1 s each time, whatever was written), and the
   kernel cannot do anything else while it waits: browsing froze for 2 s after every save. So writes are copied into a queue, and
   usb_write_pump(), called wherever the kernel waits for something, takes one step at a time: announce the command, send the data, read the
   answer. Writes reach the stick in the order they were made. Reads do not wait for all of them: they go in between, as soon as the one
   under way is done, and what is still in the queue is copied over what the stick said (READ_FIRST: so long are reads preferred,
   then the next write gets its turn). The stick is asked to empty its cache at most every 10 s, and before
   the PC is turned off (usb_disk_drain; Linux never asks sticks at all). */
struct wq { struct wq *next; int ix; u32 lba, n; u8 data[]; };
static struct wq *wq_head, *wq_tail; static u32 wq_bytes; static int wq_failed;
static u8 wbuf[MSC_MAX*512] __attribute__((aligned(65536)));               /* (not "bounce": another disk may be plugged in meanwhile, and be asked its name through that) */
static struct { int stage; struct dev *d; u32 k, tag, t, t0; } W;          /* stage: 0 nothing under way, 1 command, 2 data, 3 answer; k: sectors, 0 = emptying the cache */
#define READ_FIRST 1000
static u32 rd_until, wq_since; static int rd_now;                          /* somebody wants to read until then; since when the first write in the queue waits; reading now: no new write */
static int reads_first(void){ return rd_now || ((i32)(rd_until-ticks)>0 && (u32)(ticks-wq_since)<READ_FIRST); }
static u32 sync_set, sync_now, sync_t;                                   /* the disks written to since their caches were last emptied (a bit for each), those that should do it at once, and when the last one did */
static int sync_next(void){ u32 s= sync_set&sync_now? sync_set&sync_now : (u32)(ticks-sync_t)>=10000? sync_set : 0; return s? __builtin_ctz(s) : -1; }
static struct dev *disk(int ix){ struct dev *d= ix>=0 && ix<ndisks? disks[ix] : 0; return d && d->msc_ok? d : 0; }
static int disk_place(void){
  if(ndisks<8) return ndisks;
  for(int i=0;i<8;i++){ int queued= disks[i] || (sync_set>>i&1) || 16+i==fs_disk(); for(struct wq *w=wq_head;w;w=w->next) if(w->ix==i) queued=1; if(!queued) return i; }
  return -1;
}
static void wq_pop(void){ struct wq *w=wq_head; wq_head=w->next; if(!wq_head) wq_tail=0; wq_bytes-=w->n*512; heap_free(w); }
static void w_begin(struct dev *d, const u8 *cb, u32 k){ W.d=d; W.k=k; W.tag=msc_command(d,cb,10,k*512,0); W.t=W.t0=ticks; W.stage=1; bulk_start(d,d->bout,d->ctl+1024,31); }
static void w_done(int ok){                                                /* the answer is in, or it went wrong: then once more, waiting for it */
  u32 ms=ticks-W.t0; static int said; if(ms>700 && said<20){ said++; kdbg("  [usb] %s took %u ms to %s\n",W.d->name,ms,W.k? "write" : "empty its cache"); }
  W.stage=0; wq_since=ticks; if(!W.k){ sync_t=ticks; return; }
  struct wq *w=wq_head; if(!ok && rw(w->ix,w->lba,w->n,w->data,1)) wq_failed|=1<<w->ix;
  sync_set|=1u<<w->ix; wq_pop();
}
static void w_forget(struct dev *d){ if(W.stage && W.d==d) W.stage=0; }      /* unplugged (the writes for it are dropped by the pump) */
void usb_write_pump(void){
  if(!wq_head && !W.stage && !sync_set) return;
  static int busy; if(busy) return; busy=1;
  if(W.stage){ struct dev *d=W.d;
    int dci= W.stage==3? d->bin : d->bout; struct ep *p=&d->ep[dci]; u8 *csw=d->ctl+1088;
    if(!p->done){ if((u32)(ticks-W.t)>(W.k? 10000u : 30000u)){ bulk_abort(d,dci); msc_reset(d); w_done(0); } }
    else if(p->cc!=1 && p->cc!=13){ msc_reset(d); w_done(0); }
    else if(W.stage==1 && W.k){ W.stage=2; W.t=ticks; bulk_start(d,d->bout,wbuf,W.k*512); }
    else if(W.stage<3){ W.stage=3; W.t=ticks; memset(csw,0,13); bulk_start(d,d->bin,csw,13); }
    else if(*(u32*)csw!=0x53425355 || *(u32*)(csw+4)!=W.tag || csw[12]==2){ msc_reset(d); w_done(0); }
    else w_done(!csw[12]);                                                 /* (refusing to empty the cache is fine: it has none, then) */
  }
  if(!W.stage && !reads_first()){ u8 cb[16]; memset(cb,0,16); struct dev *d;
    while(wq_head && !disk(wq_head->ix)){ wq_failed|=1<<wq_head->ix; wq_pop(); }
    if(wq_head){ struct wq *w=wq_head; cb[0]=0x2A; cb[2]=(u8)(w->lba>>24); cb[3]=(u8)(w->lba>>16); cb[4]=(u8)(w->lba>>8); cb[5]=(u8)w->lba; cb[8]=(u8)w->n;   /* (at most 240 sectors) */
      memcpy(wbuf,w->data,w->n*512); w_begin(disk(w->ix),cb,w->n); }
    else { int i=sync_next(); if(i>=0){ d=disk(i); sync_set&=~(1u<<i); sync_now&=~(1u<<i); if(d){ cb[0]=0x35; w_begin(d,cb,0); } } } }
  busy=0;
}
u32 usb_write_queued(void){ return wq_bytes; }                             /* bytes on their way */
int usb_write_busy(void){ return wq_head || W.stage; }
int usb_write_failed(int ix){ int r=wq_failed>>ix&1; wq_failed&=~(1<<ix); return r; }      /* since the last time this was asked */
/* Is everything that was written to this drive on it for good? Asking makes it empty its cache as soon as nothing else is waiting. */
int usb_settled(int ix){
  for(struct wq *w=wq_head;w;w=w->next) if(w->ix==ix) return 0;
  if(!disk(ix)) return 1;
  if(sync_set>>ix&1){ sync_now|=1u<<ix; return 0; }
  return !W.stage || W.d!=disk(ix); }
static void wq_wait(u32 most){ while(wq_bytes>most || (!most && W.stage)){ usb_poll(); usb_write_pump(); __asm__ volatile("pause"); } }
void usb_disk_drain(void){ rd_until=sync_t=ticks; wq_wait(0); for(int i=0;i<8 && sync_set;i++){ sync_now=sync_set; usb_write_pump(); wq_wait(0); } }                 /* everything on the stick for good: before turning off */
int usb_disks(void){ return ndisks; }
int usb_disk_ok(int d){ return disk(d)!=0; }                              /* (0: unplugged) */
int usb_read_ready(void){ rd_until=ticks+200; return !W.stage; }
int usb_disk_read(int d, u32 lba, u32 n, void *buf){
  rd_now=1; while(W.stage){ usb_poll(); usb_write_pump(); __asm__ volatile("pause"); }
  int r=rw(d,lba,n,buf,0); rd_now=0; if(r) return r;
  for(struct wq *w=wq_head;w;w=w->next) if(w->ix==d && w->lba<lba+n && lba<w->lba+w->n){          /* not on the stick yet */
    u32 a= w->lba>lba? w->lba : lba, e= w->lba+w->n<lba+n? w->lba+w->n : lba+n; memcpy((u8*)buf+(u64)(a-lba)*512,w->data+(u64)(a-w->lba)*512,(u64)(e-a)*512); }
  return 0;
}
int usb_disk_write(int ix, u32 lba, u32 n, const void *buf){
  const u8 *p=buf; if(!disk(ix)) return -1;
  while(n){ u32 k= n>MSC_MAX? MSC_MAX : n; wq_wait(16u<<20);                /* (more than that only when everything is saved at once) */
    struct wq *w=heap_alloc(sizeof *w+k*512); if(!w){ wq_wait(0); if(rw(ix,lba,n,(void*)p,1)) return -1; sync_set|=1u<<ix; return 0; }
    w->next=0; w->ix=ix; w->lba=lba; w->n=k; memcpy(w->data,p,k*512); if(wq_tail) wq_tail->next=w; else { wq_head=w; wq_since=ticks; } wq_tail=w; wq_bytes+=k*512;
    p+=k*512; lba+=k; n-=k; }
  return 0;
}
u32 usb_disk_plug(int d){ return usb_disk_ok(d)? plugs[d] : 0; }
u64 usb_disk_sectors(int d){ return d>=0 && d<ndisks && disks[d]? disks[d]->sectors : 0; }
const char *usb_disk_name(int d){ return d>=0 && d<ndisks && disks[d]? disks[d]->name : "USB drive"; }
