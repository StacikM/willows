/* usb2.inc (part of usb.c): the controllers of PCs from before about 2012. EHCI drives high-speed devices (USB 2.0: sticks, hubs), and hands
   every slower one plugged into its ports to a UHCI controller beside it (keyboards, mice); on later PCs without UHCI such devices sit behind
   a built-in high-speed hub, and EHCI reaches them with split transactions. OHCI (older AMD and NVIDIA chipsets) is not supported.

   Both controllers walk lists in memory: a frame list, one entry per millisecond, for interrupt endpoints, and a list for everything else.
   Each endpoint has a page of its own (struct lep, kept in ep.r.t): a queue head, which stays in its list for as long as the device is there,
   and transfer descriptors. One transfer at a time per endpoint; a long one is queued in pieces (l_go). What came of it is reported to usb.c
   with xHCI's completion codes: 1 done, 13 short, 3 babble, 4 no good answer, 6 stall. */
enum { HC_XHCI, HC_EHCI, HC_UHCI };
#define NSK 9                                                             /* lists: 0-7 interrupt endpoints asked every 2^n ms, 8 everything else */
struct lep {
  struct lep *all, *hnext; struct dev *d; int dci, sk; volatile int busy;
  int n, cur, in, setup, status, tog, control; u8 *buf; u32 total, left, got; u8 req[8];
};
_Static_assert(sizeof(struct lep)<=128,"struct lep must end before its queue head");
#define TD_AT 256
static struct lep *lep_of(struct dev *d, int dci){ return (struct lep*)d->ep[dci].r.t; }
static volatile u32 *l_qh(struct lep *l){ return (volatile u32*)((u8*)l+128); }
static volatile u32 *l_td(struct lep *l, int i){ return (volatile u32*)((u8*)l+TD_AT+i*(l->d->h->kind==HC_EHCI? 64 : 32)); }
static int l_max(struct lep *l){ return (4096-TD_AT)/(l->d->h->kind==HC_EHCI? 64 : 32)-1; }   /* (EHCI: the one after them is where a short answer ends) */
static volatile u32 *sk_qh(struct hc *h, int k){ return (volatile u32*)(h->skel+k*128); }
static u64 cli(void){ u64 f; __asm__ volatile("pushf; pop %0; cli":"=r"(f)); return f; }
static void sti_if(u64 f){ if(f&0x200) __asm__ volatile("sti"); }
static u16 u_rd(struct hc *h, int r){ u16 v; __asm__ volatile("inw %1,%0":"=a"(v):"Nd"((u16)(h->io+r))); return v; }
static void u_wr(struct hc *h, int r, u16 v){ __asm__ volatile("outw %0,%1"::"a"(v),"Nd"((u16)(h->io+r))); }

/* ---- the lists ---- */
static void l_link(struct lep *l){
  struct hc *h=l->d->h; volatile u32 *q=l_qh(l), *s=sk_qh(h,l->sk); u64 f=cli();
  l->hnext=h->sk[l->sk]; h->sk[l->sk]=l; q[0]=s[0]; mb(); s[0]=(u32)phys(l)+128+2; mb(); sti_if(f);       /* (2: a queue head, to both controllers) */
}
static void l_unlink(struct lep *l){                                       /* afterwards the controller does not look at it any more */
  struct hc *h=l->d->h; volatile u32 *prev=sk_qh(h,l->sk); u64 f=cli(); struct lep **at=&h->sk[l->sk];
  while(*at && *at!=l){ prev=l_qh(*at); at=&(*at)->hnext; }
  if(*at){ *at=l->hnext; prev[0]=l_qh(l)[0]; mb(); }
  l->busy=0; sti_if(f);
  if(h->kind==HC_EHCI && l->sk==NSK-1){                                    /* it may hold a copy: ring the doorbell, wait until it has let go */
    wr(h->op,4,0x20); wr(h->op,0,rd(h->op,0)|0x40);
    for(int i=0;i<20 && !(rd(h->op,4)&0x20);i++) mdelay(1);
    wr(h->op,4,0x20);
  } else mdelay(3);                                                        /* the next frames do not have it */
}

/* ---- transfers ---- */
static void l_td_add(struct lep *l, int pid, u8 *b, u32 len, int tog){     /* pid: 0 OUT, 1 IN, 2 SETUP (EHCI's numbers) */
  struct dev *d=l->d; volatile u32 *t=l_td(l,l->n); u32 next=(u32)phys((void*)l_td(l,l->n+1)), a=(u32)phys(b); int data= pid!=2 && len;
  if(d->h->kind==HC_EHCI){
    t[0]=next; t[1]= data && pid==1? (u32)phys((void*)l_td(l,l_max(l))) : 1;
    t[3]=a; for(u32 i=1;i<5;i++) t[3+i]=(a&~0xFFFu)+i*4096; for(int i=8;i<13;i++) t[i]=0;
    t[13]=len; t[14]=(u32)(data? 1+(pid==1) : 0);
    t[2]=0x80|(u32)pid<<8|3u<<10|len<<16|(u32)tog<<31;
  } else {
    static const u8 pids[3]={0xE1,0x69,0x2D};
    t[0]=next|4; t[2]=pids[pid]|(u32)d->addr<<8|(u32)(l->dci>>1)<<15|(u32)tog<<19|((len-1)&0x7FF)<<21; t[3]=a;
    t[4]=len; t[5]=(u32)(data? 1+(pid==1) : 0);
    t[1]=1u<<23|3u<<27|(d->speed==2? 1u<<26 : 0)|(data && pid==1? 1u<<29 : 0);
  }
  l->n++;
}
static void l_go(struct lep *l){                                           /* queue as much of what is left as there are descriptors for */
  struct hc *h=l->d->h; volatile u32 *q=l_qh(l); u32 mps=(u32)l->d->ep[l->dci].mps; l->n=l->cur=0;
  if(l->setup){ l_td_add(l,2,l->req,8,0); l->setup=0; l->tog=1; }
  while(l->left && l->n<l_max(l)-1){
    u32 k= h->kind==HC_EHCI? 0x4000 : mps; if(k>l->left) k=l->left;         /* (EHCI: five pages of 4 KB each, wherever in the first one it starts) */
    l_td_add(l,l->in,l->buf,k,l->tog); l->buf+=k; l->left-=k; if(h->kind==HC_UHCI) l->tog^=1; }
  if(!l->left && l->status){ l_td_add(l,l->total && l->in? 0 : 1,l->req,0,1); l->status=0; }
  l_td(l,l->n-1)[0]=1; mb();
  if(h->kind==HC_EHCI){ q[6]= l->control? 0 : q[6]&0x80000000u; q[5]=1; mb(); q[4]=(u32)phys((void*)l_td(l,0)); }   /* (the data toggle stays in the queue head) */
  else q[1]=(u32)phys((void*)l_td(l,0));
  mb(); l->busy=1;
}
static void l_start(struct dev *d, int dci, void *buf, u32 len){
  struct lep *l=lep_of(d,dci); l->buf=buf; l->total=l->left=len; l->got=0; l->in=dci&1; l->setup=l->status=0; l_go(l);
}
static void l_stop(struct lep *l){ l_unlink(l); volatile u32 *q=l_qh(l); if(l->d->h->kind==HC_EHCI){ q[4]=q[5]=1; q[6]&=0x80000000u; } else q[1]=1; l_link(l); }   /* whatever it was doing */
static void ep_event(struct dev *d, int dci, u32 cc, u32 resid);
static void l_end(struct lep *l, u32 cc){ if(l->d->h->kind==HC_UHCI) l_qh(l)[1]=1; l->busy=0; ep_event(l->d,l->dci,cc,l->total-l->got); }
static void l_poll(struct lep *l){
  int ehci= l->d->h->kind==HC_EHCI;
  while(l->cur<l->n){
    volatile u32 *t=l_td(l,l->cur); u32 s= ehci? t[2] : t[1], len=t[ehci? 13 : 4], data=t[ehci? 14 : 5], act;
    if(s&(ehci? 0x80u : 1u<<23)) return;                                    /* not done yet */
    if(s&(ehci? 0x40u : 1u<<22)){                                           /* it gave up: no answer three times, or the device said no */
      if(!ehci && !l->control) l->tog=(t[2]>>19)&1;
      l_end(l,ehci? (s&0x10? 3 : (s&0x20) || !(s&0xC00)? 4 : 6) : (s&(1u<<20)? 3 : s&0x260000u? 4 : 6)); return; }
    act= ehci? len-((s>>16)&0x7FFF) : (s+1)&0x7FF;
    if(data) l->got+=act;
    if(!ehci && !l->control) l->tog=((t[2]>>19)&1)^1;
    if(data==2 && act<len){ l->left=0; if(l->control){ l->status=1; break; } l_end(l,13); return; }        /* a short answer ends the data (and the list: the handshake of a request is queued again) */
    l->cur++;
  }
  if(l->cur==l->n && !ehci && !(l_qh(l)[1]&1)) return;                      /* UHCI writes the queue head after the descriptor: wait, or it would undo what we write there */
  if(l->left || l->status) l_go(l); else l_end(l,l->got<l->total? 13 : 1);
}

/* ---- endpoints ---- */
static void l_open(struct dev *d, int dci){                                /* (again, when the address or the packet size changed) */
  struct ep *p=&d->ep[dci]; struct lep *l=lep_of(d,dci); struct hc *h=d->h; volatile u32 *q=l_qh(l);
  if(l->d) l_unlink(l); else { l->d=d; l->dci=dci; l->control= dci==1; u64 f=cli(); l->all=h->all; h->all=l; sti_if(f); }
  int intr= p->kind==EK_HID || p->kind==EK_HUB, fr= p->iv>3? p->iv-3 : 0; l->sk= !intr? NSK-1 : fr>7? 7 : fr;
  if(h->kind==HC_EHCI){
    static const u8 uframes[3]={0xFF,0x55,0x11}; u32 hs= d->speed==3, mask=0;
    if(intr) mask= !hs? 0x1C01 : p->iv<3? uframes[p->iv] : 1u<<(d->slot&7);  /* slow device behind a fast hub: ask in the first eighth of the frame, fetch the answer in the third to fifth */
    q[1]=(u32)d->addr|(u32)(dci>>1)<<8|(hs? 2u : d->speed==2? 1u : 0)<<12|(l->control? 1u<<14 : 0)|(u32)p->mps<<16|(!hs && l->control? 1u<<27 : 0)|(hs && !intr? 4u<<28 : 0);
    q[2]=mask|(hs? 0 : (u32)d->tt_slot<<16|(u32)d->tt_port<<23)|1u<<30;
    for(int i=3;i<17;i++) q[i]=0;
    q[4]=q[5]=1;
    volatile u32 *e=l_td(l,l_max(l)); e[0]=e[1]=1; e[2]=0;
  } else { q[1]=1; l->tog=0; }
  l_link(l);
}
static void l_close(struct dev *d){
  for(int i=1;i<32;i++){ struct lep *l=lep_of(d,i); if(!l || !l->d) continue;
    l_unlink(l); u64 f=cli(); for(struct lep **a=&d->h->all;*a;a=&(*a)->all) if(*a==l){ *a=l->all; break; } sti_if(f); l->d=0; }
}
static void l_recover(struct dev *d, int dci){                             /* after an error; a cleared halt starts again with data packet 0 */
  struct ep *p=&d->ep[dci]; struct lep *l=lep_of(d,dci); if(l->busy) l_stop(l);
  if(p->cc==6 || p->kind==EK_BULK){ l->tog=0; if(d->h->kind==HC_EHCI) l_qh(l)[6]=0; }
}
static int l_ctrl(struct dev *d, u8 rt, u8 req, u16 val, u16 idx, u16 len){
  struct ep *p=&d->ep[1]; struct lep *l=lep_of(d,1); u8 *r=l->req; p->done=0;
  r[0]=rt; r[1]=req; r[2]=(u8)val; r[3]=(u8)(val>>8); r[4]=(u8)idx; r[5]=(u8)(idx>>8); r[6]=(u8)len; r[7]=(u8)(len>>8);
  l->buf=d->ctl; l->total=l->left=len; l->got=0; l->in=rt>>7; l->setup=l->status=1; l_go(l);
  if(!wait_answer(d,&p->done,3000)){ kdbg("  [usb!] device %d: request %x timed out\n",d->slot,req); l_stop(l); return -1; }
  return p->cc==1 || p->cc==13? 0 : -1;
}
static int l_attach(struct dev *d){                                        /* a new device, which answers to address 0 until it is given one */
  struct ep *p=&d->ep[1]; p->mps= d->speed==3? 64 : 8; d->addr=0; l_open(d,1);
  if(ctrl(d,0x00,5,(u16)d->slot,0,0)) return -1;                            /* SET_ADDRESS */
  mdelay(5); d->addr=d->slot; l_open(d,1); return 0;
}

/* ---- ports ---- */
#define U_PORT(p) (0x10+2*((p)-1))
#define E_PORT(p) (0x44+4*((u32)(p)-1))
#define E_KEEP (~0x2Au)                                                   /* PORTSC without the bits that writing a 1 clears */
static u32 l_port(struct hc *h, int p){                                    /* as in xHCI: bit 0 connected, bit 1 enabled */
  if(h->kind==HC_UHCI){ u32 v=u_rd(h,U_PORT(p)); return (v&1)|((v>>1)&2); }
  u32 v=rd(h->op,E_PORT(p)); return v&(1u<<13)? 0 : (v&1)|((v>>1)&2);       /* (bit 13: it belongs to the slow controller) */
}
static void l_port_clear(struct hc *h, int p){ if(h->kind==HC_UHCI) u_wr(h,U_PORT(p),u_rd(h,U_PORT(p))); else wr(h->op,E_PORT(p),rd(h->op,E_PORT(p))); }   /* the change bits */
static int l_port_reset(struct hc *h, int p){                              /* its speed: 1 full, 2 low, 3 high; 0 not ours, or it did not come up */
  if(h->kind==HC_UHCI){ int r=U_PORT(p);
    u_wr(h,r,0x200); mdelay(50); u_wr(h,r,0); mdelay(1);
    for(int i=0;i<10;i++){ u16 v=u_rd(h,r); if(!(v&1)) return 0;
      if(v&0xA) u_wr(h,r,v); else if(v&4){ mdelay(10); return v&0x100? 2 : 1; } else u_wr(h,r,4);
      mdelay(10); }
    return 0; }
  u32 r=E_PORT(p), v=rd(h->op,r);
  if(!(v&1) || (v&(1u<<13))) return 0;
  if((v&0xC04)!=0x400){                                                     /* (a slow device shows before the reset already) */
    wr(h->op,r,(v&E_KEEP&~4u)|0x100); mdelay(50); wr(h->op,r,rd(h->op,r)&E_KEEP&~0x100u);
    for(int i=0;i<10 && (rd(h->op,r)&0x100);i++) mdelay(1);
    mdelay(10); v=rd(h->op,r); if(!(v&1)) return 0;
    if(v&4) return 3; }
  if(!h->ncc){ kdbg("  [usb!] port %d: a slow device, and no controller for it\n",p); return 0; }
  wr(h->op,r,(v&E_KEEP)|(1u<<13)); return 0;                                /* over to the slow controller, which notices by itself */
}
static void l_hc_poll(struct hc *h){
  for(struct lep *l=h->all,*nx;l;l=nx){ nx=l->all; if(l->busy) l_poll(l); }
  if((u32)(ticks-h->looked)<50) return;                                    /* plugged in or out? (reading registers is slow) */
  h->looked=ticks;
  if(h->kind==HC_EHCI){ if(rd(h->op,4)&4){ wr(h->op,4,4); h->port_change=1; } }
  else for(u32 p=1;p<=h->nports;p++) if(u_rd(h,U_PORT(p))&0xA) h->port_change=1;
}

/* ---- starting them ---- */
static int l_lists(struct hc *h){
  h->skel=page(); h->frames=page(); if(!h->skel || !h->frames) return -1;
  u32 as=(u32)phys(h->skel)+(NSK-1)*128+2;
  for(int k=0;k<NSK;k++){ volatile u32 *q=sk_qh(h,k); q[0]= k==NSK-1? (h->kind==HC_EHCI? as : 1) : k? (u32)phys(h->skel)+(u32)(k-1)*128+2 : h->kind==HC_EHCI? 1 : as;
    if(h->kind==HC_EHCI){ q[1]= k==NSK-1? 1u<<15 : 0; q[2]=(k==NSK-1? 0 : 1)|1u<<30; q[4]=q[5]=1; q[6]=0x40; } else q[1]=1; }   /* (empty ones: they only hold the lists together) */
  for(u32 i=0;i<1024;i++){ int k=0; while(k<7 && !(i&(1u<<k))) k++; h->frames[i]=(u32)phys(h->skel)+(u32)k*128+2; }
  return 0;
}
static int ehci_start(struct hc *h, u8 b, u8 dv, u8 f){
  u32 hcc=rd(h->cap,8), x=(hcc>>8)&0xFF;
  for(int n=0;x>=0x40 && n<8;n++){ u32 v=pci_rd(b,dv,f,(u8)x);              /* take it from the firmware, and switch its SMIs off */
    if((v&0xFF)==1){ pci_wr(b,dv,f,(u8)x,v|1u<<24); for(int i=0;i<1000 && (pci_rd(b,dv,f,(u8)x)&(1u<<16));i++) mdelay(1);
      if(pci_rd(b,dv,f,(u8)x)&(1u<<16)){ kdbg("  [usb] firmware did not give up the controller: taken anyway\n"); pci_wr(b,dv,f,(u8)x,1u<<24); }
      pci_wr(b,dv,f,(u8)(x+4),0xE0000000u); }
    x=(v>>8)&0xFF; }
  volatile u8 *op=h->op; wr(op,0,rd(op,0)&~0x31u); for(int i=0;i<100 && !(rd(op,4)&0x1000);i++) mdelay(1);
  wr(op,0,2); for(int i=0;i<500 && (rd(op,0)&2);i++) mdelay(1);
  if(rd(op,0)&2){ kdbg("  [usb!] controller reset did not finish\n"); return -1; }
  u32 hcs=rd(h->cap,4); h->nports=hcs&15; h->ncc=(hcs>>12)&15; if(l_lists(h)) return -1;
  wr(op,8,0); if(hcc&1) wr(op,0x10,0);
  wr(op,0x14,(u32)phys(h->frames)); wr(op,0x18,(u32)phys(h->skel)+(NSK-1)*128);
  wr(op,0,(rd(op,0)&0xFF0000u)|0x31); for(int i=0;i<100 && (rd(op,4)&0x1000);i++) mdelay(1);
  wr(op,0x40,1); (void)rd(op,0); mdelay(5);                                  /* all ports to this controller first */
  for(u32 p=1;p<=h->nports;p++) if(hcs&0x10) wr(op,E_PORT(p),(rd(op,E_PORT(p))&E_KEEP)|0x1000);
  if(rd(op,4)&0x1000){ kdbg("  [usb!] controller did not start\n"); return -1; }
  return 0;
}
static int uhci_start(struct hc *h, u8 b, u8 dv, u8 f){
  pci_wr(b,dv,f,0xC0,(pci_rd(b,dv,f,0xC0)&0xFFFF0000u)|0x8F00);             /* the firmware's SMIs (keyboards dressed up as PS/2 ones) off */
  u_wr(h,0,4); mdelay(20); u_wr(h,0,0); mdelay(1);                          /* reset everything on the bus, then the controller */
  u_wr(h,0,2); for(int i=0;i<50 && (u_rd(h,0)&2);i++) mdelay(1);
  if(u_rd(h,0)&2){ kdbg("  [usb!] controller reset did not finish\n"); return -1; }
  h->nports=2; if(l_lists(h)) return -1;
  u_wr(h,4,0); u_wr(h,2,0x3F); u_wr(h,6,0); outl((u16)(h->io+8),(u32)phys(h->frames));
  u_wr(h,0,0xC1); mdelay(2);                                                /* run, packets of up to 64 bytes */
  if(u_rd(h,2)&0x20){ kdbg("  [usb!] controller did not start\n"); return -1; }
  return 0;
}
