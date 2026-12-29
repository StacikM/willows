#ifndef WIFI_HOST                                                        /* (tools/dev/wifitest.c runs this file on the host against a pretend chip) */
#include "kernel.h"
static volatile u8 *R;                                                   /* the chip's registers (2 MB) */
static inline u32 rd(u32 o){ return *(volatile u32*)(R+o); }  static inline void wr(u32 o, u32 v){ *(volatile u32*)(R+o)=v; }
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); outl(0xCFC,v); }
static void udelay(u32 us){ while(us--) inb(0x80); }                      /* (about 1 us each) */
#define barrier() __asm__ volatile("mfence":::"memory")
#endif
/* Qualcomm Atheros QCA9377 Wi-Fi (PCI 168c:0042: the Acer Aspire E 15 and many other laptops). The register sequences and message
   layouts are the ones Linux's ath10k driver uses: Qualcomm publishes none. Everything runs in the thread that asks for it
   (the Terminal's "wifi"), waiting through idle_wait(), so that a chip that does not answer never holds up the boot or the desktop.

   The chip is a small computer of its own. From the bottom up:
     - copy engines ("CE"): eight DMA channels between our memory and the chip's, each with a ring of descriptors;
     - BMI: the boot loader in its ROM, which takes commands on CE0 and answers on CE1: write memory, run code, unpack a download;
     - HTC: once the firmware runs, messages carry this header, naming the service ("endpoint") they are for. The firmware hands out
       credits, and a command may only be sent while there are enough of them;
     - WMI: the command service: start a scan, connect ... and the events that answer. Commands are lists of tagged structures (TLV);
     - HTT: the service that carries network traffic.
   The firmware is Qualcomm's and is not part of Willows: tools/mkdisk.sh copies it from the PC that builds the image, to
   C:\System\firmware\qca9377.

   ath10k is under the ISC license; for what comes from it (register addresses, tables of settings, message layouts):
     Copyright (c) 2005-2011 Atheros Communications Inc.
     Copyright (c) 2011-2017 Qualcomm Atheros, Inc.
     Copyright (c) 2018 The Linux Foundation. All rights reserved.
     Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
     Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted, provided
     that the above copyright notice and this permission notice appear in all copies.
     THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED
     WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR
     CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
     NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE. */
#define FWDIR "/System/firmware/qca9377/"                                 /* (the leading / matters: this runs in the calling program, whose current folder a relative path would start from) */
enum { SOC=0x800, WMAC=0x1000, CORE=0x3A000, FW_IND=0x3A028, CE0=0x34400, PCIELOC=0x80000 };          /* register blocks */
enum { SRBASE=0, SRSIZE=4, DRBASE=8, DRSIZE=0xC, CTRL1=0x10, HOSTIE=0x2C, MISCIE=0x34, SRWR=0x3C, DRWR=0x40, SRRD=0x44, DRRD=0x48, SRWM=0x4C, DRWM=0x50 };
#define NCE 8
#define HI 0x400800u                                                     /* the "host interest" area in the chip's memory: the mailbox between boot loader, firmware and driver */
enum { hi_app_host_interest=0, hi_failure_state=4, hi_option_flag=0x10, hi_serial_enable=0x14, hi_be=0x44, hi_board_data=0x54, hi_board_data_initialized=0x58,
       hi_pwr_params_ext=0xBC, hi_option_flag2=0xCC, hi_interconnect_state=0xF8, hi_early_alloc=0x100, hi_fw_swap=0x104 };

static struct wifi_bss bss[WIFI_MAXBSS]; static int nbss;
static enum { W_OFF, W_STARTING, W_READY, W_DEAD } state; static int busy_pid=-1;     /* the process in whose thread the chip is being started or scans */
static char msg[160];                                                    /* what went wrong, for the Terminal */
static u8 B, D, F, found, mac[6]; static u32 chip_id, rx_events, n_beacons, n_bad;
static int WINAPI fail(const char *fmt, ...){                                 /* log it and keep it for the Terminal; always 0 */
  margs ap; __builtin_ms_va_start(ap,fmt); kvsnprintf(msg,sizeof msg,fmt,ap); __builtin_ms_va_end(ap);
  kdbg("  [wifi!] %s\n",msg); return 0;
}
static void pump(void);
static void nap(u32 ms){ u32 t=ticks; do { idle_wait(); pump(); } while((u32)(ticks-t)<ms); }            /* the desktop goes on meanwhile */
/* wait until the condition holds: quick answers are caught by polling for a moment, slow ones while the desktop runs */
#define WAIT(cond,ms) ({ int _ok=0; for(int _i=0;_i<200 && !(_ok=!!(cond));_i++) udelay(5); \
                         for(u32 _t=ticks; !_ok && (u32)(ticks-_t)<(u32)(ms); ){ idle_wait(); pump(); _ok=!!(cond); } _ok; })

/* ---- copy engines ---- */
struct dsc { volatile u32 addr; volatile u16 nbytes, flags; };           /* flags: bits 2-15 are ours to use */
static const struct { u16 nsrc, ndst, size; } cecfg[NCE]={ {16,0,256}, {0,512,2048}, {0,128,2048}, {32,0,2048}, {256,0,256}, {0,0,0}, {0,0,0}, {2,2,2048} };
/* CE0: commands to the boot loader, HTC control   CE1: answers, HTC control, HTT   CE2: WMI events   CE3: WMI commands   CE4: HTT   CE7: the window into the chip's memory */
static struct ce { struct dsc *s, *d; u8 *sbuf, *dbuf; u32 swr, ssw, dwr, dsw; } ce[NCE]; static int rings_live;
static u32 cer(int i, u32 o){ return rd(CE0+0x400u*(u32)i+o); }
static void cew(int i, u32 o, u32 v){ wr(CE0+0x400u*(u32)i+o,v); }
static void *dma(u64 n, u64 align){                                       /* the chip reaches the first 4 GB only, where kmalloc's memory is; it is never freed, but reused when the chip is started again */
  void *p=kmalloc(n,align); if(!p || ((u64)p+n)>>32) return 0;
  memset(p,0,n); return p;
}
static u32 pa(const void *p){ return (u32)(u64)p; }
static int ce_alloc(void){
  for(int i=0;i<NCE;i++){ struct ce *c=&ce[i]; u32 ns=cecfg[i].nsrc, nd=cecfg[i].ndst, sz=cecfg[i].size;
    if(ns && !c->s){ c->sbuf=dma((u64)ns*sz,64); c->s=dma(ns*sizeof(struct dsc),64); if(!c->sbuf||!c->s){ c->s=0; return 0; } }
    if(nd && !c->d){ c->dbuf=dma((u64)nd*sz,64); c->d=dma(nd*sizeof(struct dsc),64); if(!c->dbuf||!c->d){ c->d=0; return 0; } } }
  return 1;
}
static void ce_init(void){                                               /* point every engine at its rings; done again after each reset */
  for(int i=0;i<NCE;i++){ struct ce *c=&ce[i]; u32 ns=cecfg[i].nsrc, nd=cecfg[i].ndst;
    cew(i,HOSTIE,cer(i,HOSTIE)&~1u); cew(i,MISCIE,0);                     /* polled: no interrupts */
    if(ns){ memset(c->s,0,ns*sizeof(struct dsc));
      c->ssw=cer(i,SRRD)&(ns-1); c->swr=cer(i,SRWR)&(ns-1);
      cew(i,SRBASE,pa(c->s)); cew(i,SRSIZE,ns); cew(i,CTRL1,(cer(i,CTRL1)&~0x1FFFFu)|cecfg[i].size);
      cew(i,SRWM,cer(i,SRWM)&0xFFFF); cew(i,SRWM,(cer(i,SRWM)&0xFFFF0000u)|ns); }
    if(nd){ memset(c->d,0,nd*sizeof(struct dsc));
      c->dsw=cer(i,DRRD)&(nd-1); c->dwr=cer(i,DRWR)&(nd-1);
      cew(i,DRBASE,pa(c->d)); cew(i,DRSIZE,nd); cew(i,CTRL1,cer(i,CTRL1)&~0x20000u);
      cew(i,DRWM,cer(i,DRWM)&0xFFFF); cew(i,DRWM,(cer(i,DRWM)&0xFFFF0000u)|nd); } }
}
static int ce_idle(int i){ return (cer(i,SRRD)&(cecfg[i].nsrc-1u))==ce[i].swr; }                          /* everything sent has been fetched */
static void ce_put(int i, u32 addr, u32 len, u32 id){                    /* hand the engine one source descriptor */
  struct ce *c=&ce[i]; struct dsc *d=&c->s[c->swr];
  d->addr=addr; d->nbytes=(u16)len; d->flags=(u16)(id<<2); barrier();
  c->swr=(c->swr+1)&(cecfg[i].nsrc-1u); cew(i,SRWR,c->swr);
}
static void ce_post(int i, u32 addr){                                    /* and one destination buffer */
  struct ce *c=&ce[i]; struct dsc *d=&c->d[c->dwr];
  d->addr=addr; d->nbytes=0; d->flags=0; barrier();
  c->dwr=(c->dwr+1)&(cecfg[i].ndst-1u); cew(i,DRWR,c->dwr);
}
static void ce_fill(int i){ ce_post(i,pa(ce[i].dbuf+ce[i].dwr*cecfg[i].size)); }                             /* a destination buffer of our own: each ring entry has its own one */
static int ce_send(int i, const void *p, u32 len, u32 id){
  struct ce *c=&ce[i]; u32 n=cecfg[i].nsrc; if(len>cecfg[i].size) return 0;
  if(!WAIT(((c->swr+1)&(n-1))!=(cer(i,SRRD)&(n-1)),1000)) return 0;       /* the ring is full: the chip stopped taking messages */
  u8 *b=c->sbuf+c->swr*cecfg[i].size; memcpy(b,p,len); ce_put(i,pa(b),len,id); return 1;
}
static u32 ce_done(int i){ struct ce *c=&ce[i]; u32 n=c->d[c->dsw].nbytes; barrier(); return n; }         /* bytes that arrived in the oldest buffer (0: nothing yet) */
static void ce_next(int i){ struct ce *c=&ce[i]; c->d[c->dsw].nbytes=0; c->dsw=(c->dsw+1)&(cecfg[i].ndst-1u); }

/* the chip's own memory, through CE7: works before anything runs on it, and after its firmware crashed */
static int diag(u32 a, void *buf, u32 n, int write){
  static u8 *bb; if(!bb && !(bb=dma(2048,64))) return 0;
  u8 *p=buf;                                                             /* t: the address as the engine sees it. The megabyte comes from the core's control register, and bit 20 is clear for the chip's first megabyte (its sister chips differ in both) */
  while(n){ u32 k=n>2048? 2048 : n, t=(rd(CORE)&0x7FF)<<21|(a>=0x100000? 0x100000u : 0)|(a&0xFFFFF);
    if(write) memcpy(bb,p,k); else memset(bb,0,k);
    ce_post(7,write? t : pa(bb)); ce_put(7,write? pa(bb) : t,k,0);
    if(!WAIT(ce_idle(7) && ce_done(7),50)) return 0;
    u32 got=ce_done(7); ce_next(7); if(got!=k) return 0;
    if(!write) memcpy(p,bb,k);
    a+=k; p+=k; n-=k; }
  return 1;
}
static int diag_r32(u32 a, u32 *v){ return diag(a,v,4,0); }
static int diag_w32(u32 a, u32 v){ return diag(a,&v,4,1); }
static void crash_log(void){                                             /* the firmware stopped: its registers, for whoever reads the log */
  u32 a=0, r[60]; if(!diag_r32(HI+hi_failure_state,&a) || !a || !diag(a,r,sizeof r,0)){ kdbg("  [wifi!] the firmware crashed, and left no report\n"); return; }
  kdbg("  [wifi!] the firmware crashed; its registers:\n");
  for(int i=0;i<60;i+=6) kdbg("  [wifi!]   %02d: %08x %08x %08x %08x %08x %08x\n",i,r[i],r[i+1],r[i+2],r[i+3],r[i+4],r[i+5]);
}
static int crashed(void){ u32 v=rd(FW_IND); return v==0xFFFFFFFFu || (v&1); }

/* ---- reset ---- */
static void irq_off(void){ wr(CORE+8,0); wr(CORE+0x14,0x7FC00); (void)rd(CORE+8); wr(CORE,rd(CORE)&~0x800u); }       /* (0x800: the firmware's own interrupt) */
static int wait_target(void){                                            /* the chip's boot code reports for duty */
  u32 v=0, t=ticks;
  do { v=rd(FW_IND); if(v!=0xFFFFFFFFu && (v&3)) break; wr(CORE+8,0x7FC00); nap(10); } while((u32)(ticks-t)<3000);       /* (rewriting the interrupt mask wakes a boot code that missed it; the interrupt itself is off in PCI) */
  irq_off();
  if(v==0xFFFFFFFFu) return fail("the chip fell off the bus");
  if(v&1) return fail("the chip's boot code crashed (state %x)",v);
  if(!(v&2)) return fail("the chip's boot code did not start (state %x)",v);
  return 1;
}
static void cpu_reset(void){ wr(FW_IND,0); wr(SOC,rd(SOC)|0x40); }
static int chip_reset(void){                                             /* a cold reset alone leaves the copy engines confused: a warm one has to follow */
  u32 v=rd(PCIELOC+8)|1; wr(PCIELOC+8,v); nap(20); wr(PCIELOC+8,v&~1u); nap(20);
  wr(PCIELOC+4,1); if(!WAIT((rd(PCIELOC)&7)==3,500)) return fail("the chip does not wake up after a reset");
  if(!wait_target()) return 0;
  irq_off(); nap(20);
  cpu_reset(); ce_init(); wait_target();                                 /* its processor must not touch the copy engines while they are reset */
  wr(SOC+0x50,rd(SOC+0x50)&~4u);
  v=rd(SOC); wr(SOC,v|1); nap(10); wr(SOC,v&~1u);
  cpu_reset(); ce_init();
  return wait_target();
}
/* tell the chip which copy engine carries what: {engine, direction (1 to us, 2 to the chip, 3 both), entries, bytes, flags, 0} */
static const u32 pipes[7][6]={ {0,2,32,256,0,0}, {1,1,32,2048,0,0}, {2,1,64,2048,0,0}, {3,2,32,2048,0,0}, {4,2,256,256,0,0}, {5,2,32,2048,0,0}, {6,3,32,4096,0,0} };
static const u32 services[17][3]={ {0x104,2,3},{0x104,1,2}, {0x102,2,3},{0x102,1,2}, {0x101,2,3},{0x101,1,2}, {0x103,2,3},{0x103,1,2}, {0x100,2,3},{0x100,1,2},
                                   {1,2,0},{1,1,1}, {0xFE00,2,0},{0xFE00,1,1}, {0x300,2,4},{0x300,1,1}, {0,0,0} };
static int chip_config(void){
  u32 st=0, cfg=0, map=0, v=0;
  if(!diag_r32(HI+hi_interconnect_state,&st) || !st || !diag_r32(st,&cfg) || !cfg || !diag_r32(st+4,&map) || !map) return fail("cannot read the chip's memory (%x %x %x)",st,cfg,map);
  kdbg("  [wifi] core control %x, set-up at %x, pipes at %x, services at %x\n",rd(CORE),st,cfg,map);
  if(!diag(cfg,(void*)pipes,sizeof pipes,1) ||!diag(map,(void*)services,sizeof services,1)) return fail("cannot write the chip's memory");
  if(!diag_r32(st+0x20,&v) || !diag_w32(st+0x20,v&~1u)) return fail("cannot set the link's power saving");
  if(!diag_r32(HI+hi_early_alloc,&v) || !diag_w32(HI+hi_early_alloc,v|0x6D8A0000u|9)) return fail("cannot set the memory banks");
  if(!diag_r32(HI+hi_option_flag2,&v) || !diag_w32(HI+hi_option_flag2,v|0x10)) return fail("cannot finish the early configuration");
  wr(CORE,rd(CORE)|0x2000);                                              /* go on */
  return 1;
}

/* ---- BMI: the boot loader ---- */
enum { BMI_DONE=1, BMI_WRITE=3, BMI_EXEC=4, BMI_RSOC=6, BMI_WSOC=7, BMI_INFO=8, BMI_LZSTART=13, BMI_LZDATA=14, BMI_READ=2 };
static int bmi(const void *cmd, u32 n, void *resp, u32 rn){
  struct ce *c=&ce[1]; if(rn) ce_fill(1);
  if(!ce_send(0,cmd,n,0)) return 0;
  if(!WAIT(ce_idle(0),3000)) return 0;
  if(!rn) return 1;
  if(!WAIT(ce_done(1),3000)) return 0;
  u32 got=ce_done(1); memcpy(resp,c->dbuf+c->dsw*2048,got<rn? got : rn); ce_next(1); return got>=rn;
}
static int bmi3(u32 id, u32 a, u32 b, int args, u32 *out){ u32 c[3]={id,a,b}, r=0; int ok=bmi(c,4+4*(u32)args,&r,out? 4 : 0); if(out) *out=r; return ok; }
static int bmi_r32(u32 a, u32 *v){ return bmi3(BMI_READ,a,4,2,v); }
static int bmi_write(u32 a, const void *p, u32 n){
  static u32 c[3+61]; const u8 *s=p;
  while(n){ u32 k=n>244? 244 : n, pad=(k+3)&~3u; c[0]=BMI_WRITE; c[1]=a; c[2]=pad; memset(c+3,0,244); memcpy(c+3,s,k); if(!bmi(c,12+pad,0,0)) return 0; a+=pad; s+=k; n-=k; }
  return 1;
}
static int bmi_w32(u32 a, u32 v){ return bmi_write(a,&v,4); }
static int bmi_rsoc(u32 a, u32 *v){ return bmi3(BMI_RSOC,a,0,1,v); }
static int bmi_msoc(u32 a, u32 clear, u32 set){ u32 v; return bmi_rsoc(a,&v) && bmi3(BMI_WSOC,a,(v&~clear)|set,2,0); }
static int bmi_download(u32 a, const u8 *p, u32 n){                       /* a compressed image: the boot loader unpacks it to where it says */
  static u32 c[2+62]; u32 t=ticks;
  if(!bmi3(BMI_LZSTART,a,0,1,0)) return 0;
  while(n){ u32 k=n>248? 248 : n, pad=(k+3)&~3u; c[0]=BMI_LZDATA; c[1]=pad; c[1+pad/4]=0; memcpy(c+2,p,k); if(!bmi(c,8+pad,0,0)) return 0; p+=k; n-=k;
    if((u32)(ticks-t)>=10){ idle_wait(); t=ticks; } }                     /* (3000 messages: let the desktop draw in between) */
  return bmi3(BMI_LZSTART,0,0,1,0);                                       /* opening another stream flushes this one */
}
static int fast_clock(void){                                             /* run the chip's processor at 176 MHz; the settings depend on the crystal on the card */
  static const struct { u32 div, frac; u16 settle; } clk[8]={ {0xE,0x2AAA8,2400}, {0x24,0x2AAA8,960}, {0x1D,0x15551,1200}, {0x1B,0x4EC4,1300}, {0x12,0x34B49,1870}, {0x12,0x15551,1920}, {0x12,0x26665,2000}, {0x1B,0x4EC4,2600} };
  u32 v=0, x; if(!bmi_rsoc(SOC+0x32C,&v)) return 0;
  x=(v>>8)&7;
#define STABLE() ({ int _k=0; do { v=0x20; if(!bmi_rsoc(WMAC+0x244,&v)) return 0; } while((v&0x20) && _k++<2000); !(v&0x20); })
  if(!bmi_msoc(SOC+0x2F4,0x1FFFFF,clk[x].frac|(1u<<18)) || !bmi_msoc(WMAC+0x18,0x7FF,clk[x].settle&0x7FF) || !bmi_msoc(SOC+0x114,7,1) || !bmi_w32(0x404028,1)) return 0;
  if(!bmi_msoc(WMAC+0x14,0,clk[x].div|(1u<<18)) || !STABLE() || !bmi_msoc(WMAC+0x14,1u<<16,0) || !STABLE()) return 0;
  return bmi_msoc(SOC+0x20,3,1) && bmi_msoc(WMAC+0x14,1u<<18,0) && bmi_w32(0x404020,1) && bmi_w32(0x404024,176000000);
}

/* ---- the firmware files: a magic word, then {id, length, data} with everything on 4-byte borders ---- */
struct blob { const u8 *p; u32 n; };
static int file(const char *name, struct blob *b){ struct ramfile *f=fs_find(name); if(!f || f->isdir || !f->size || f->size>8u<<20 || !fs_data(f)) return 0; b->p=f->data; b->n=(u32)f->size; return 1; }
static int ie_next(struct blob *b, u32 *id, struct blob *data){          /* take the next element off the front; 0 at the end or when it does not fit */
  if(b->n<8) return 0;
  u32 h[2]; memcpy(h,b->p,8); b->p+=8; b->n-=8; if(h[1]>b->n) return 0;
  *id=h[0]; data->p=b->p; data->n=h[1]; u32 k=(h[1]+3)&~3u; if(k>b->n) k=b->n; b->p+=k; b->n-=k; return 1;
}
static int magic(struct blob *b, const char *m){ u32 n=(u32)strlen(m)+1; if(b->n<n || memcmp(b->p,m,n)) return 0; n=(n+3)&~3u; if(n>b->n) return 0; b->p+=n; b->n-=n; return 1; }
static struct blob fw_img, fw_otp; static char fw_ver[48];
static int fw_parse(void){
  struct blob b, d; u32 id, op=0; fw_img.n=fw_otp.n=0; fw_ver[0]=0;
  if(!file(FWDIR "firmware.bin",&b)) return fail("no firmware on this disk (C:\\System\\firmware\\qca9377): build the image on a PC that has it");
  if(!magic(&b,"QCA-ATH10K")) return fail("firmware.bin is not a firmware file");
  while(ie_next(&b,&id,&d)){
    if(id==0){ u32 k=d.n<sizeof fw_ver-1? d.n : (u32)sizeof fw_ver-1; memcpy(fw_ver,d.p,k); fw_ver[k]=0; }
    else if(id==3) fw_img=d; else if(id==4) fw_otp=d; else if(id==5 && d.n>=4) memcpy(&op,d.p,4);
    else if(id==7) return fail("this firmware needs code swapping, which this driver does not do"); }
  if(!fw_img.n || !fw_otp.n || op!=4) return fail("firmware.bin is incomplete, or for another chip (type %d)",op);
  return 1;
}
static char *hexs(char *o, const char *pre, u32 v){ while(*pre) *o++=*pre++; for(int i=12;i>=0;i-=4) *o++="0123456789abcdef"[(v>>i)&15]; *o=0; return o; }
static int board_find(struct blob *out, u32 subsys){                     /* the calibration for this laptop's card, else the general one */
  char want[96], *o=want; struct blob b, rec, d; u32 id;
  o=hexs(o,"bus=pci,vendor=",0x168C); o=hexs(o,",device=",0x0042); o=hexs(o,",subsystem-vendor=",subsys&0xFFFF); hexs(o,",subsystem-device=",subsys>>16);
  if(file(FWDIR "board-2.bin",&b) && magic(&b,"QCA-ATH10K-BOARD"))
    while(ie_next(&b,&id,&rec)){ if(id) continue; int hit=0;
      while(ie_next(&rec,&id,&d)){ if(id==0){ if(d.n==strlen(want) && !memcmp(d.p,want,d.n)) hit=1; }
        else if(id==1 && hit){ *out=d; kdbg("  [wifi] calibration for card %04x:%04x\n",subsys&0xFFFF,subsys>>16); return 1; } } }
  if(file(FWDIR "board.bin",out)){ kdbg("  [wifi] no calibration for card %04x:%04x, using the general one\n",subsys&0xFFFF,subsys>>16); return 1; }
  return fail("no calibration file on this disk");
}
static int boot_firmware(u32 subsys){
  u32 info[3]={0,0,0}, v=0, a=0; struct blob brd;
  u32 c=BMI_INFO; if(!bmi(&c,4,info,12)) return fail("the chip's boot loader does not answer");
  kdbg("  [wifi] boot loader version %x, type %x\n",info[1],info[2]);
  if(info[1]!=0x05020000 && info[1]!=0x05020001) return fail("an unknown revision of the chip (%x)",info[1]);
  if(info[1]==0x05020001 && !fast_clock()) kdbg("  [wifi!] cannot set the fast clock: going on with the slow one\n");
  if(!bmi_w32(HI+hi_app_host_interest,2) || !bmi_r32(HI+hi_option_flag,&v) || !bmi_w32(HI+hi_option_flag,v|(1u<<9)|(2u<<12)|(1u<<3)) ||
     !bmi_w32(HI+hi_be,0) || !bmi_w32(HI+hi_fw_swap,0) || !bmi_w32(HI+hi_pwr_params_ext,0x0042)) return fail("cannot configure the chip");
  if(!board_find(&brd,subsys)) return 0;
  if(!bmi_r32(HI+hi_board_data,&a) || !a || !bmi_write(a,brd.p,brd.n>8192? 8192 : brd.n) || !bmi_w32(HI+hi_board_data_initialized,1)) return fail("cannot load the calibration");
  if(!bmi_download(0x1234,fw_otp.p,fw_otp.n) || !bmi3(BMI_EXEC,0x1234,0,2,&v)) return fail("the calibration program does not run");
  kdbg("  [wifi] calibration program: result %x\n",v);                     /* (this firmware's files say to ignore it) */
  u32 t=ticks; if(!bmi_download(0x1234,fw_img.p,fw_img.n)) return fail("cannot load the firmware");
  kdbg("  [wifi] firmware %s loaded (%d KB in %u ms)\n",fw_ver,fw_img.n/1024,ticks-t);
  if(!bmi_w32(HI+hi_serial_enable,0)) return fail("cannot configure the firmware");
  c=BMI_DONE; if(!bmi(&c,4,0,0)) return fail("the firmware does not start");
  return 1;
}

/* ---- HTC ---- */
static u8 ctl[256]; static u32 ctl_n; static int ep_wmi, ep_htt; static u32 credits, credit_size, max_credits; static u8 seq[9];
static void wmi_event(const u8 *p, u32 n); static void htt_event(const u8 *p, u32 n);
static void htc_rx(const u8 *p, u32 n){
  if(n<8) { n_bad++; return; }
  u32 ep=p[0], len=p[2]|(u32)p[3]<<8, tr= p[1]&2? p[4] : 0;
  if(len>n-8 || tr>len){ n_bad++; return; }
  const u8 *t=p+8+len-tr, *e=p+8+len;                                     /* the trailer: records of {id, length, 0, 0}, data; 1 = credits given back {endpoint, count, 0, 0} */
  while(e-t>=4 && (u32)t[1]<=(u32)(e-t)-4){ if(t[0]==1) for(u32 i=0;i+4<=t[1];i+=4) if(t[4+i]==ep_wmi && ep_wmi) credits+=t[5+i]; t+=4+t[1]; }
  len-=tr; p+=8; if(!len) return;
  if(ep==0){ ctl_n=len<sizeof ctl? len : (u32)sizeof ctl; memcpy(ctl,p,ctl_n); }
  else if((int)ep==ep_wmi) wmi_event(p,len);
  else if((int)ep==ep_htt) htt_event(p,len);
}
static void pump(void){                                                  /* take what the firmware sent. Never waits, so it may be called from anywhere */
  if(!rings_live) return;
  for(int i=1;i<=2;i++){ struct ce *c=&ce[i]; u32 n;
    for(int g=0; g<256 && (n=ce_done(i)); g++){ u8 *b=c->dbuf+c->dsw*2048; htc_rx(b,n>2048? 2048 : n); ce_next(i); ce_fill(i); rx_events++; } }
}
static int htc_send(int pipe, int ep, u8 *m, u32 n){                      /* m: 8 bytes of room for the header, then n bytes */
  m[0]=(u8)ep; m[1]= ep && ep==ep_wmi; m[2]=(u8)n; m[3]=(u8)(n>>8); m[4]=0; m[5]=seq[ep]++; m[6]=m[7]=0;               /* m[1]: tell us about credits */
  return ce_send(pipe,m,n+8,(u32)ep);
}
static int ctl_wait(u32 id, u32 min, const char *what){
  if(!WAIT(ctl_n || crashed(),2000) || !ctl_n){ if(crashed()) crash_log(); return fail("the firmware did not answer (%s)",what); }
  if(ctl_n<min || (ctl[0]|(u32)ctl[1]<<8)!=id) return fail("an unexpected answer from the firmware (%s: %x)",what,ctl[0]|(u32)ctl[1]<<8);
  return 1;
}
static int htc_connect(u32 svc, u32 alloc, const char *what){            /* the endpoint the firmware gave the service, 0 = failed */
  u8 m[16]={0}; u32 fl=alloc<<8|(svc==0x100? 0 : 8);                      /* only commands use credits */
  m[8]=2; m[10]=(u8)svc; m[11]=(u8)(svc>>8); m[12]=(u8)fl; m[13]=(u8)(fl>>8);
  ctl_n=0; if(!htc_send(0,0,m,8)) return fail("cannot send to the firmware (%s)",what);
  if(!ctl_wait(3,8,what)) return 0;
  if(ctl[4] || !ctl[5] || ctl[5]>8) return fail("the firmware refused a service (%s: %d)",what,ctl[4]);
  return ctl[5];
}

/* ---- WMI ---- */
static u8 cmd[2048] __attribute__((aligned(4))); static u32 cmd_n;                                    /* the command being put together: HTC header, command number, TLVs */
static void wmi_new(u32 id){ memset(cmd,0,sizeof cmd); memcpy(cmd+8,&id,4); cmd_n=12; }
static u32 *tlv(u32 tag, u32 len){ u32 h=len|tag<<16; if(cmd_n+4+len>sizeof cmd) kernel_panic("wifi: command too long (%u+%u)",cmd_n,len); memcpy(cmd+cmd_n,&h,4); u32 *p=(u32*)(cmd+cmd_n+4); cmd_n+=4+len; return p; }
static int wmi_send(void){
  u32 need=(cmd_n+credit_size-1)/credit_size;
  if(!WAIT(credits>=need || crashed(),3000) || crashed()){ if(crashed()){ crash_log(); state=W_DEAD; return fail("the firmware crashed"); } return fail("the firmware is stuck (command %x, %u of %u credits)",*(u32*)(cmd+8),credits,need); }
  credits-=need; return htc_send(3,ep_wmi,cmd,cmd_n-8)? 1 : fail("the firmware takes no commands");
}
static int wmi_1(u32 id, u32 tag, u32 a){ wmi_new(id); tlv(tag,4)[0]=a; return wmi_send(); }
#define NREQ 16
static struct { u32 id, units, size; } req[NREQ]; static struct { u8 *p; u32 n; } chunk[NREQ]; static u32 nreq;
static u32 n_heard[2], n_damaged[2], n_other[2];                         /* management frames in this scan, on 2.4 and 5 GHz */
/* the network we are on, or joining: what has been set up in the chip, and the answers awaited */
static struct { struct wifi_bss b; int started, peer, up; volatile int start_resp, stopped, mapped, auth, assoc, keyed, lost; u16 aid, caps, peer_id; } J;                   /* start_resp, auth, assoc: 1 + status; lost: why the connection ended (reason+1) */
static int linked;                                                       /* connected, keys in place: traffic may flow */
static void mgmt_rx(const u8 *f, u32 n);
static int svc_ready, fw_ready, echoed, scan_done, scan_started; static u32 svc[128], nsvc, regdom, ev_abi, chan_lo5, chan_hi5, scan_freq;
static int has_svc(u32 k){ return k/4<nsvc && (svc[k/4]>>(k%4)&1); }      /* (four services per word) */
static const u8 *tlv_next(const u8 **p, u32 *n, u32 *tag, u32 *len){     /* the next structure of an event, 0 at the end */
  if(*n<4) return 0;
  *len=(*p)[0]|(u32)(*p)[1]<<8; *tag=(*p)[2]|(u32)(*p)[3]<<8; if(*len>*n-4) return 0;
  const u8 *d=*p+4; *p+=4+*len; *n-=4+*len; return d;
}
static u32 w(const u8 *d, u32 i){ u32 v; memcpy(&v,d+4*i,4); return v; }
static void bss_add(const struct wifi_bss *b){                           /* new, or heard again: keep the best signal, and a name once it is known */
  int i=0, weak=0; for(;i<nbss;i++){ if(!memcmp(bss[i].bssid,b->bssid,6)) break; if(bss[i].signal<bss[weak].signal) weak=i; }
  if(i==nbss){ if(nbss<WIFI_MAXBSS) nbss++; else if(b->signal>bss[weak].signal) i=weak; else return; bss[i]=*b; return; }
  struct wifi_bss o=bss[i]; bss[i]=*b; if(o.signal>b->signal) bss[i].signal=o.signal;
  if(!b->ssid_len && o.ssid_len){ bss[i].ssid_len=o.ssid_len; memcpy(bss[i].ssid,o.ssid,32); }
}
static void wmi_event(const u8 *p, u32 n){
  if(n<4){ n_bad++; return; }
  u32 id=w(p,0)&0xFFFFFF, tag, len, nbits=0; p+=4; n-=4; const u8 *d, *hdr=0; u32 hlen=0;
  while((d=tlv_next(&p,&n,&tag,&len))) switch(id){
    case 1:                                                              /* the firmware is up: what it can do and what memory it wants */
      if(tag==32 && len>=20*4){ ev_abi=w(d,1); kdbg("  [wifi] firmware ready: build %x, interface %x.%x, %d antenna%s, up to %d channels per scan, abilities %x\n",w(d,0),w(d,1),w(d,2),w(d,9),w(d,9)==1? "" : "s",w(d,19),w(d,15)); }
      else if(tag==33 && len>=36){ regdom=w(d,0); chan_lo5=w(d,7); chan_hi5=w(d,8); kdbg("  [wifi] region %x, 2.4 GHz %d-%d, 5 GHz %d-%d MHz\n",regdom,w(d,5),w(d,6),chan_lo5,chan_hi5); }
      else if(tag==16 && !nbits++){ nsvc=len/4<128? len/4 : 128; for(u32 i=0;i<nsvc;i++) svc[i]=w(d,i); }
      else if(tag==18){ const u8 *q=d, *r; u32 m=len, t2, l2; nreq=0;
        while((r=tlv_next(&q,&m,&t2,&l2))) if(t2==34 && l2>=16 && nreq<NREQ){ u32 info=w(r,2); req[nreq].id=w(r,0); req[nreq].size=(w(r,1)+3)&~3u;
          req[nreq].units= info&6? 34 : info&1? 5 : w(r,3); nreq++; } }  /* per peer, per interface (one more than we ask for of each), or a fixed number */
      break;
    case 2: if(tag==35 && len>=36){ memcpy(mac,d+24,6); fw_ready=w(d,8)? -1 : 1; } break;
    case 0x3001: if(tag==36 && len>=24){ u32 t=w(d,0); if(t&1) scan_started=1; if(t&8) scan_freq=w(d,2); if(t&2) scan_done=1+(int)(w(d,1)&7); else if(t&0x40) scan_done=-1; } break;
    case 0x7001:                                                         /* a management frame: beacons and probe answers while scanning */
      if(tag==44 && len>=24){ hdr=d; hlen=len; }
      else if(tag==17 && hdr && hlen){ u32 fl=w(hdr,4), st=w(hdr,5); struct wifi_bss b; if(fl>len) fl=len;
        int five=w(hdr,0)>14; n_heard[five]++;
        if(st&0x29) n_damaged[five]++;
        else if(!wifi_parse_bss(d,fl,&b)){ n_other[five]++; mgmt_rx(d,fl); }              /* (not a beacon or an answer to our calls, or not one we can read) */
        else { n_beacons++; if(!b.channel) b.channel=(u8)w(hdr,0); b.signal=(i32)w(hdr,1)-95; bss_add(&b); } hdr=0; }
      break;
    case 0x5001: if(tag==40 && len>=16) J.start_resp=1+(int)(w(d,3)&0xFFFF); break;
    case 0x5002: if(tag==41) J.stopped=1; break;
    case 0x6001: if(tag==43 && len>=8 && !memcmp(d,J.b.bssid,6)){ kdbg("  [wifi!] the access point stopped answering\n"); J.lost=1; } break;
    case 0xB001: if(tag==48 && len>=8){ kdbg("  [wifi] roaming event %d\n",w(d,1)); if(w(d,1)==2) J.lost=1; } break;                               /* 2: no beacons for a while */
    case 0x1D001: echoed=1; break;
    case 0x1D005: if(tag==17){ char s[101]; u32 k=len<100? len : 100; for(u32 i=0;i<k;i++) s[i]= d[i]>=32 && d[i]<127? (char)d[i] : d[i]? ' ' : 0; s[k]=0; kdbg("  [wifi] firmware says: %s\n",s); } break;
  }
  if(id==1 && nsvc && ev_abi) svc_ready=1;
}
static int host_memory(void){                                            /* the firmware borrows some of our memory */
  u64 total=0;
  for(u32 i=0;i<nreq;i++){ u64 n=(u64)req[i].units*req[i].size; if(!n || n>16u<<20) return fail("the firmware asks for %u x %u bytes",req[i].units,req[i].size);
    if(!chunk[i].p || chunk[i].n<n){ chunk[i].p=dma(n,4096); chunk[i].n=(u32)n; if(!chunk[i].p) return fail("not enough memory for the firmware (%u KB)",(u32)(n>>10)); }
    else memset(chunk[i].p,0,n);
    total+=n; }
  kdbg("  [wifi] %u KB of memory lent to the firmware in %u pieces\n",(u32)(total>>10),nreq); return 1;
}
static void put_abi(u32 *p){ p[0]=1u<<24; p[1]=53; p[2]=0x5F414351; p[3]=0x4C4D; }
static int wmi_init(void){
  wmi_new(1); u32 *p=tlv(74,28); put_abi(p); p[6]=nreq;
  int full=has_svc(65);                                                  /* the firmware puts received packets in order itself */
  const u32 cfg[44]={ 4,33,full? 4 : 0,full? 4 : 0,2,66,0x10,7,7,0x64,0x64,0x64,0x28,1,4,4,4,8,0,0,0,0x400,0x20,0,0,0,0,2,1056,2,1,0x20,2,5,22,6,0,1,1,0,0,0,0,1u<<9 };
  memcpy(tlv(75,sizeof cfg),cfg,sizeof cfg);                              /* 4 interfaces, 33 peers ... ath10k's numbers, which this firmware is known to accept */
  u8 *a=(u8*)tlv(18,nreq*20);
  for(u32 i=0;i<nreq;i++){ u32 c[5]={16|76u<<16,req[i].id,pa(chunk[i].p),req[i].units*req[i].size,0}; memcpy(a+i*20,c,20); }
  return wmi_send();
}
static int vdev_create(void){ wmi_new(0x5001); u32 *p=tlv(86,20); p[0]=0; p[1]=2; p[2]=0; memcpy(p+3,mac,6); return wmi_send(); }       /* interface 0, a station */

static int vdev_param(u32 id, u32 v){ wmi_new(0x5008); u32 *p=tlv(95,12); p[1]=id; p[2]=v; return wmi_send(); }
static int peer_param(u32 id, u32 v){ wmi_new(0x6004); u32 *p=tlv(100,20); memcpy(p+1,J.b.bssid,6); p[3]=id; p[4]=v; return wmi_send(); }

/* ---- HTT: network traffic ----
   Received frames land in buffers we put in a ring; the firmware decrypts them, puts them in order, and says which buffers hold them.
   Each buffer starts with 300 bytes of the chip's notes on the frame. In both directions a frame has a plain 802.11 header (24 bytes)
   and an LLC/SNAP header (8) where Ethernet has its 14 bytes: that is the format Linux uses with this firmware. */
#define RXRING 2048
#define RXFILL 1023                                                      /* always under half full: the firmware cannot say how far it has got */
#define RXNOTES 300u
#define NTX 128
#define NQ 1024                                                          /* (a busy program may keep net.c waiting for a tenth of a second) */
static u32 *rxring, *rxidx; static u8 *rxbufs; static int htt_ver;
static u8 *txbufs; static u32 txage[NTX]; static u32 txlast;               /* txage: when it was handed to the chip, 0 = free */
static struct qf { u32 n; u8 d[1600]; } *rxq; static u32 qh, qt;           /* Ethernet frames for net.c */
static struct { u32 n; u8 d[512]; } eq[4]; static u32 eqh, eqt;           /* messages of the key exchange, dealt with outside of pump(): answering may wait */
static struct { u32 rx, tx, acked, noack, dropped, damaged, raw, plain, full, odd, gone, told, att, enc, start, len, fc; } S;                                        /* for the log */
static int secured(void){ return J.b.caps&0x10; }
static void rx_data(const u8 *b, u32 len){
  u32 d[9]; memcpy(d,b,36); u32 att=d[1], enc=d[3]>>28, fmt=d[8]>>8&3; const u8 *p=b+RXNOTES, *da, *sa, *l;                             /* (words 6-8 are msdu_start: length, a checksum, format) */
  if(!S.told++){ S.att=att; S.enc=enc; S.start=d[8]; S.len=len; S.fc=p[0]|(u32)p[1]<<8; }                                               /* the first one, for the log */
  if(att&(1u<<30|1u<<29|1u<<28) || (enc!=7 && (att&8))){ S.damaged++; return; }                                                        /* checksum, decryption, TKIP signature, or from a stranger */
  if(att&(1u<<8|1u<<9)) return;                                           /* management and control frames: those that matter come through WMI */
  if(fmt==1){ u32 h=24+(p[0]&0x80? 4 : 0); if(len<h+8 || (p[0]&0x4C)!=8 || (p[1]&3)!=2 || memcmp(p+10,J.b.bssid,6)) { S.odd++; return; }                    /* data, with contents, from the access point */
    da=p+4; sa=p+16; l=p+h; len-=h; }
  else if(fmt==2){ if(len<14){ S.odd++; return; } da=p; sa=p+6; l=p+6; len-=6; }
  else if(fmt==3){ if(len<22){ S.odd++; return; } da=p; sa=p+6; l=p+14; len-=14; }
  else { S.raw++; return; }                                               /* the chip could not decrypt it */
  if(fmt!=2 && (memcmp(l,"\xAA\xAA\x03\0\0",5) || (l[5]!=0 && l[5]!=0xF8))){ S.odd++; return; }
  l+=6; len-=6;                                                           /* now at the Ethernet type */
  if(l[0]==0x88 && l[1]==0x8E){ if(!memcmp(da,mac,6) && len-2<=sizeof eq[0].d && eqt-eqh<4){ eq[eqt&3].n=len-2; memcpy(eq[eqt&3].d,l+2,len-2); eqt++; } return; }
  if(!linked || !memcmp(sa,mac,6)) return;                                /* (our own broadcasts, sent on by the access point) */
  if(secured() && enc==7){ S.plain++; return; }                           /* someone nearby slipping in unencrypted packets */
  if(len>1588-12 || qt-qh>=NQ){ S.full++; return; }
  struct qf *q=&rxq[qt%NQ]; memcpy(q->d,da,6); memcpy(q->d+6,sa,6); memcpy(q->d+12,l,len); q->n=12+len; qt++; S.rx++;
}
static void rx_frames(const u8 *p, u32 n){                               /* {type, info, peer, interface, 0, count}, then {address, length, 2 bytes} for each frame */
  u32 cnt=p[6]|(u32)p[7]<<8; if(cnt>(n-8)/8){ n_bad++; cnt=(n-8)/8; }
  for(u32 i=0;i<cnt;i++){ const u8 *m=p+8+8*i; u32 off=w(m,0)-pa(rxbufs), len=m[4]|(u32)m[5]<<8; if(off>=RXFILL*2048u || off%2048){ n_bad++; continue; }
    u8 *b=rxbufs+off; int aside=p[1]&0x20;                                /* (aside: kept while the PC slept, in another layout; we never sleep) */
    barrier(); if(!aside && !(w(b,1)>>31)){ S.gone++; continue; }         /* not filled in: named twice, so it is in the ring already */
    if(!aside && rxq && len<=2048-RXNOTES) rx_data(b,len);
    memset(b,0,8); rxring[*rxidx&(RXRING-1)]=pa(b); barrier(); *rxidx=(*rxidx+1)&(RXRING-1); }
}
static void htt_event(const u8 *p, u32 n){
  if(n<4) return;
  switch(p[0]){
    case 0: htt_ver=p[2]<<8|p[1]|0x10000; break;
    case 3: if(n>=10 && !memcmp(p+4,J.b.bssid,6)){ J.peer_id=(u16)(p[2]|p[3]<<8); J.mapped=1; } break;
    case 4: if((p[2]|p[3]<<8)==J.peer_id) J.mapped=0; break;
    case 7: { u32 st=p[1]&7; for(u32 i=0;i<p[2] && 6+2*i<=n;i++){ u32 id=p[4+2*i]|(u32)p[5+2*i]<<8; if(id<NTX && txage[id]){ txage[id]=0; if(st==0) S.acked++; else if(st==1) S.dropped++; else S.noack++; } } break; }
    case 0xB: J.keyed++; break;
    case 0x12: if(n>=8) rx_frames(p,n); break;
  }
}
static int tx_slot(void){                                                 /* a free buffer, or -1. One whose completion never came is taken back after a while */
  for(u32 k=1;k<=NTX;k++){ u32 i=(txlast+k)%NTX; if(!txage[i] || (u32)(ticks-txage[i])>10000){ txlast=i; return (int)i; } }
  return -1;
}
static u8 *tx_buf(int id){ return txbufs+id*2048+64; }                    /* (before it: where the firmware finds the frame's address and length) */
enum { TX_DATA=1, TX_MGMT=3 };
static int tx_go(int id, u32 len, int mode){                              /* never waits */
  u8 *f=tx_buf(id), m[8+16+52]={0}; u32 pre=((len<50? len : 50)+3)&~3u, list[4]={pa(f),len,0,0}, at= mode==TX_MGMT? pa(f) : pa(f-64);
  if(((ce[4].swr+1)&255)==(cer(4,SRRD)&255)) return 0;
  memcpy(f-64,list,16); memset(f+len,0,4);
  u16 h[3]={(u16)((mode==TX_MGMT? 17 : 16)<<6|1<<11),(u16)len,(u16)id};  /* interface 0; 16: without priorities, 17: management; bit 11: no "inspection" by us */
  m[8]=1; m[9]=(u8)(mode<<5|1); memcpy(m+10,h,6); memcpy(m+16,&at,4); m[20]=m[21]=0xFF; memcpy(m+24,f,pre);                                 /* the start of the frame comes along, for the firmware to look at */
  txage[id]=ticks|1; barrier(); if(!htc_send(4,ep_htt,m,16+pre)){ txage[id]=0; return 0; }
  return 1;
}
static int tx_data(const u8 *da, const u8 *body, u32 n, int prot){        /* body: from the Ethernet type on. The buffer's number, or -1 */
  int id=tx_slot(); if(id<0 || n>1600) return -1;
  u8 *f=tx_buf(id); memset(f,0,24); f[0]=8; f[1]=(u8)(1|(prot? 0x40 : 0)); memcpy(f+4,J.b.bssid,6); memcpy(f+10,mac,6); memcpy(f+16,da,6);
  memcpy(f+24,"\xAA\xAA\x03\0\0\0",6); memcpy(f+30,body,n);
  if(!tx_go(id,30+n,TX_DATA)) return -1;
  S.tx++; return id;
}
int wifi_link(void){ return linked && state==W_READY? 54 : 0; }
void wifi_mac(u8 out[6]){ memcpy(out,mac,6); }
int wifi_send(const void *frame, u32 len){ const u8 *e=frame; return wifi_link() && len>=14 && len<=1514 && tx_data(e,e+12,len-12,secured())>=0? 0 : -1; }
const u8 *wifi_rx(u32 *len){ if(qh==qt) pump(); if(qh==qt) return 0; *len=rxq[qh%NQ].n; return rxq[qh%NQ].d; }
void wifi_rx_done(void){ if(qh!=qt) qh++; }
static int htt_start(void){
  if(!txbufs && !(txbufs=dma(NTX*2048,4096))) return fail("not enough memory for the send buffers");
  if(!rxq && !(rxq=kmalloc(NQ*sizeof *rxq,64))) return fail("not enough memory for received packets");
  memset(txage,0,sizeof txage); qh=qt=eqh=eqt=0;
  if(!rxring){ rxring=dma(RXRING*4,4096); rxidx=dma(64,64); rxbufs=dma((u64)RXFILL*2048,4096); if(!rxring||!rxidx||!rxbufs){ rxring=0; return fail("not enough memory for the receive buffers"); } }
  for(u32 i=0;i<RXFILL;i++){ memset(rxbufs+i*2048,0,8); rxring[i]=pa(rxbufs+i*2048); }
  barrier(); *rxidx=RXFILL; barrier();
  u8 m[64]={0}; htt_ver=0; m[8]=0; if(!htc_send(4,ep_htt,m,4)) return fail("cannot send on the data channel");
  if(!WAIT(htt_ver || crashed(),3000) || !htt_ver){ if(crashed()) crash_log(); return fail("the firmware's data channel does not answer"); }
  kdbg("  [wifi] data channel version %d.%d\n",(htt_ver>>8)&0xFF,htt_ver&0xFF);
  /* where the pieces of a received frame's descriptor go in the buffer, in words: 802.11 header, payload, then the status structures */
  static const u16 off[10]={59,75,21,31,3,20,6,10,1,2};
  memset(m,0,sizeof m); m[8]=2; m[9]=1; u32 a[2]={pa(rxidx),pa(rxring)}; u16 h[4]={RXRING,2048,0xFFFF,RXFILL}; memcpy(m+12,a,8); memcpy(m+20,h,8); memcpy(m+28,off,20);
  return htc_send(4,ep_htt,m,40)? 1 : fail("cannot set the receive buffers");
}

/* ---- region and channels ---- */
static int region(void){                                                 /* the card knows where it was sold; without this the firmware falls back to its own default */
  u32 rdm=regdom&0xFFFF, ctl=0xFF;
  if(rdm&0x8000 && rdm!=0x8000){ u32 cc=rdm&0x3FFF; if(cc>=840 && cc<=843){ rdm=0x3A; ctl=0x10; } else { rdm=0x37; ctl=0x30; } }           /* a country: the US, or else the European rules */
  else if(rdm==0x8000) rdm=0x64;
  else if((rdm&0xF0)!=0x60 && rdm!=0x37){ kdbg("  [wifi] region %x: left to the firmware\n",regdom); return 1; }
  if(rdm==0x37) ctl=0x30;
  wmi_new(0x4001); u32 *p=tlv(81,24); p[1]=p[2]=p[3]=rdm; p[4]=p[5]=ctl; return wmi_send();
}
static u16 freqs[40]; static int nfreq;
static void channels(void){                                              /* calling out is allowed everywhere on 1-11 only; the others are listened to, which is always allowed (and DFS channels must not be called on) */
  nfreq=0; for(int c=1;c<=13;c++) freqs[nfreq++]=(u16)(2407+5*c);
  if(chan_hi5>chan_lo5) for(int c=36;c<=165;c+= c==64? 36 : c==144? 5 : 4){ u32 f=5000+5*(u32)c; if(f>=chan_lo5 && f<=chan_hi5) freqs[nfreq++]=(u16)f; }
}
static int channel_list(void){
  channels(); wmi_new(0x3003); tlv(79,4)[0]=(u32)nfreq; u8 *a=(u8*)tlv(18,(u32)nfreq*28);
  for(int i=0;i<nfreq;i++){ u32 f=freqs[i], five=f>5000, c=five? (f-5000)/5 : (f-2407)/5, fl=(1u<<11)|(1u<<12), pw=five? 34 : 40;               /* powers in half dBm: 17 and 20 dBm */
    if(five || c>11) fl|=1u<<7;
    if(c>=52 && c<=144) fl|=1u<<10;
    if(five){ if(c>=149? c<165 && !(((c-149)/4)&1) : !(((c-36)/4)&1)) fl|=1u<<6; } else if(c<=7) fl|=1u<<6;                                       /* the second half of a 40 MHz channel is above */
    u32 v[7]={24|80u<<16,f,f,0,(five? 0u : 1u)|fl,pw<<8|pw<<16,pw<<8}; memcpy(a+i*28,v,28); }
  return wmi_send();
}

/* ---- bring-up, scanning ---- */
static int find(u32 *subsys){
  found=0;
  for(int b=0;b<256;b++) for(int d=0;d<32;d++){ if((pci_rd((u8)b,(u8)d,0,0)&0xFFFF)==0xFFFF) continue;
    int nf=(pci_rd((u8)b,(u8)d,0,0x0C)>>16)&0x80? 8 : 1;
    for(int f=0;f<nf;f++) if(pci_rd((u8)b,(u8)d,(u8)f,0)==0x0042168Cu){ B=(u8)b; D=(u8)d; F=(u8)f; found=1; *subsys=pci_rd(B,D,F,0x2C); return 1; } }
  return 0;
}
static int start(void){
  u32 subsys=0, t0=ticks;
  if(!find(&subsys)){ struct blob b; kdbg("  [wifi] no supported card; the firmware is %s\n",file(FWDIR "firmware.bin",&b)? "on this disk" : "not on this disk"); }     /* (TESTS.sh checks this: QEMU has no card) */
  if(!found) return fail("no supported Wi-Fi card (so far only Qualcomm's QCA9377)");
  if(!fw_parse()) return 0;
  linked=0; memset(&J,0,sizeof J);
  rings_live=0; ep_wmi=ep_htt=0; credits=max_credits=0; svc_ready=fw_ready=echoed=0; ev_abi=0; nreq=nsvc=0; memset(seq,0,sizeof seq);
  kdbg("  [wifi] QCA9377 at %02x:%02x.%d, card %04x:%04x\n",B,D,F,subsys&0xFFFF,subsys>>16);
  pci_wr(B,D,F,4,(pci_rd(B,D,F,4)&0xFFFF)|0x406);                         /* memory, bus master; interrupts off */
  if((pci_rd(B,D,F,4)>>16)&0x10)                                          /* full power, and no link power saving: it upsets the reset */
    for(u32 c=pci_rd(B,D,F,0x34)&0xFC, n=0; c && n<32; n++){ u32 v=pci_rd(B,D,F,(u8)c);
      if((v&0xFF)==1){ u32 pm=pci_rd(B,D,F,(u8)(c+4)); if(pm&3){ pci_wr(B,D,F,(u8)(c+4),pm&0x7FFC); nap(20); } }
      if((v&0xFF)==0x10){ u32 lc=pci_rd(B,D,F,(u8)(c+0x10)); if(lc&3) pci_wr(B,D,F,(u8)(c+0x10),lc&0xFFFC); }
      c=(v>>8)&0xFC; }
#ifndef WIFI_HOST
  if(!R){ u32 lo=pci_rd(B,D,F,0x10); u64 base=(lo&~0xFull)|((lo&6)==4? (u64)pci_rd(B,D,F,0x14)<<32 : 0);
    if((lo&1) || !base || !(R=mm_map_dev(base,0x200000,0))) return fail("the card has no registers (%x)",lo); }
#endif
  if(!ce_alloc()) return fail("not enough memory below 4 GB");
  wr(PCIELOC+4,1); if(!WAIT((rd(PCIELOC)&7)==3,50)) return fail("the chip does not wake up (%x)",rd(PCIELOC));
  irq_off();
  if(!chip_reset()) return 0;
  chip_id=rd(SOC+0xF0); kdbg("  [wifi] chip %x (revision 1.%d), awake after %u ms\n",chip_id,(chip_id>>8)&15,ticks-t0);
  ce_init();
  if(!chip_config() || !boot_firmware(subsys)) return 0;
  ctl_n=0; rings_live=1;
  for(int i=1;i<=2;i++) for(u32 k=0;k<cecfg[i].ndst-1u;k++) ce_fill(i);                                      /* buffers for the firmware's messages */
  if(!ctl_wait(1,8,"start")) return 0;
  max_credits=ctl[2]|(u32)ctl[3]<<8; credit_size=ctl[4]|(u32)ctl[5]<<8; if(!max_credits || !credit_size) return fail("the firmware gives no credits");
  if(!(ep_htt=htc_connect(0x300,0,"data")) || !(ep_wmi=htc_connect(0x100,max_credits>255? 255 : max_credits,"commands"))) return 0;
  credits=max_credits>255? 255 : max_credits;
  u8 m[24]={0}; m[8]=5; if(!htc_send(0,0,m,12)) return fail("cannot send to the firmware (set-up done)");
  if(!WAIT(svc_ready || crashed(),5000) || !svc_ready){ if(crashed()) crash_log(); return fail("the firmware did not report what it can do"); }
  if(ev_abi!=1u<<24) return fail("this firmware speaks another language (%x)",ev_abi);
  if(!host_memory() || !wmi_init()) return 0;
  if(!WAIT(fw_ready || crashed(),5000) || fw_ready!=1){ if(crashed()) crash_log(); return fail("the firmware did not start (%d)",fw_ready); }
  /* the firmware leaves the receive filter unset until an interface has come and gone; the echo tells when that is done */
  if(!vdev_create() || !wmi_1(0x5002,87,0) || !wmi_1(0x1D001,149,0xBA991E9)) return 0;
  if(!WAIT(echoed || crashed(),3000) || !echoed){ if(crashed()) crash_log(); return fail("the firmware stopped answering"); }
  if(!htt_start() || !region() || !channel_list() || !vdev_create() || !vdev_param(48,1)) return 0;                                           /* 48=1: the format of the frames we send, see HTT */
  for(u32 i=0;i<nsvc;i+=8) kdbg("  [wifi] services %d: %x %x %x %x %x %x %x %x\n",i*4,svc[i],svc[i+1],svc[i+2],svc[i+3],svc[i+4],svc[i+5],svc[i+6],svc[i+7]);
  kdbg("  [wifi] ready after %u ms: address %02x:%02x:%02x:%02x:%02x:%02x\n",ticks-t0,mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
  return 1;
}
static int scan(int only){                                               /* only: one channel's frequency, 0 = all of them */
  static const u8 rates[]={1,8,0x82,0x84,0x8B,0x96,12,18,24,36, 50,4,48,72,96,108};                                                        /* what our calls say we can do: 1-54 Mbit/s */
  nbss=0; scan_done=scan_started=0; n_beacons=0; memset(n_heard,0,sizeof n_heard); memset(n_damaged,0,sizeof n_damaged); memset(n_other,0,sizeof n_other); u32 t0=ticks;
  wmi_new(0x3001); u32 *p=tlv(77,100); memset(p,0,100);
  p[0]=0xA001; p[1]=0xA001; p[2]=0; p[3]=1; p[4]=1|2|4|8|0x100|0x10; p[5]=120; p[6]=150; p[7]=50; p[8]=500; p[12]=20000; p[13]=5; p[14]=0x10|0x20;               /* dwell 120 ms calling, 150 ms listening; at most 20 s. Access points send a beacon every 102 ms: with Linux's 50 ms, one that misses our call is not found (seen on an Acer Aspire E 15) */
  int nc=only? 1 : nfreq; p[16]=(u32)nc; p[17]=1; p[18]=1; p[19]=sizeof rates; p[20]=3;
  u32 *c=tlv(16,(u32)nc*4); for(int i=0;i<nc;i++) c[i]=only? (u32)only : freqs[i];
  tlv(19,36);                                                             /* one empty name: "everyone, answer" */
  memset(tlv(19,8),0xFF,6);
  memcpy(tlv(17,sizeof rates),rates,sizeof rates);
  if(!wmi_send()) return 0;
  if(!WAIT(scan_done || crashed(),21000) || !scan_done){
    if(crashed()){ crash_log(); state=W_DEAD; return fail("the firmware crashed while scanning"); }
    wmi_new(0x3002); p=tlv(78,16); p[0]=0xA001; p[1]=0xA001; wmi_send(); return fail(scan_started? "the scan did not finish" : "the scan did not start"); }
  if(scan_done<0) return fail("the firmware refused to scan");
  kdbg("  [wifi] scan: %u beacons, %d networks in %u ms (reason %d)\n",n_beacons,nbss,ticks-t0,scan_done-1);
  for(int i=0;i<2;i++) kdbg("  [wifi]   %s GHz: %u frames heard, %u damaged, %u of other kinds\n",i? "5" : "2.4",n_heard[i],n_damaged[i],n_other[i]);
  for(int i=1;i<nbss;i++){ struct wifi_bss b=bss[i]; int k=i; while(k>0 && bss[k-1].signal<b.signal){ bss[k]=bss[k-1]; k--; } bss[k]=b; }                  /* strongest first */
  static int said; if(!said++) for(int i=0;i<nbss;i++) kdbg("  [wifi]   channel %d, %d dBm, name of %d bytes, caps %x akm %x pair %x group %x mfp %d\n",bss[i].channel,bss[i].signal,bss[i].ssid_len,bss[i].caps,bss[i].akm,bss[i].pairwise,bss[i].group,bss[i].mfp);   /* (no names: people share this log) */
  return 1;
}
/* ---- joining a network ---- */
static u32 chan_freq(int c){ return c>14? 5000u+5u*(u32)c : 2407u+5u*(u32)c; }
static int no_answer(const char *what){ if(crashed()){ crash_log(); state=W_DEAD; return fail("the firmware crashed (%s)",what); } return fail("the firmware did not answer (%s)",what); }
static int mgmt_send(const u8 *f, u32 n){                                /* a management frame: with a command, or as traffic, whichever this firmware does */
  if(has_svc(76)){ static u8 *b; static u32 k; if(!b && !(b=dma(8*512,64))) return fail("not enough memory");
    u32 id=k++&7, c=((n<64? n : 64)+3)&~3u; u8 *t=b+id*512; memset(t,0,512); memcpy(t,f,n);
    wmi_new(0x7008); u32 *p=tlv(422,28); p[1]=id; p[3]=pa(t); p[5]=n; p[6]=c; memcpy(tlv(17,c),t,c); return wmi_send(); }
  int id=tx_slot(); if(id<0) return fail("the send queue is full");
  memcpy(tx_buf(id),f,n); return tx_go(id,n,TX_MGMT)? 1 : fail("the send queue is full");
}
static u32 mgmt_head(u8 *f, u8 kind){ memset(f,0,24); f[0]=kind; memcpy(f+4,J.b.bssid,6); memcpy(f+10,mac,6); memcpy(f+16,J.b.bssid,6); return 24; }     /* (the firmware numbers it) */
static void mgmt_rx(const u8 *f, u32 n){                                 /* not a beacon: from our access point? */
  if(n<26 || !J.peer || memcmp(f+10,J.b.bssid,6) || (memcmp(f+4,mac,6) && !(f[4]&1))) return;
  u32 a=f[24]|(u32)f[25]<<8;
  switch(f[0]){
    case 0xB0: if(n>=30 && a==0 && f[26]==2) J.auth=1+(f[28]|f[29]<<8); break;
    case 0x10: if(n>=30){ J.caps=(u16)a; J.aid=(u16)((f[28]|f[29]<<8)&0x3FFF); J.assoc=1+(f[26]|f[27]<<8); } break;
    case 0xA0: case 0xC0: kdbg("  [wifi] the access point ended the connection (reason %d)\n",a); J.lost=1+(int)a; break;
  }
}
static u32 our_rsn(u8 *o){                                               /* what we choose of the security on offer: AES for our traffic, a password; broadcasts are as the access point does them */
  static const u8 e[22]={48,20,1,0,0,15,172,4,1,0,0,15,172,4,1,0,0,15,172,2,0,0}; memcpy(o,e,22); if(J.b.group==1) o[7]=2; return 22;
}
static void leave(void){                                                 /* undo what was set up, whatever it was */
  linked=0; if(state!=W_READY){ memset(&J,0,sizeof J); return; }
  if(J.peer && J.auth==1 && !J.lost){ u8 f[26]; mgmt_head(f,0xC0); f[24]=3; f[25]=0; if(mgmt_send(f,26)) nap(20); }              /* goodbye */
  if(J.peer){ wmi_new(0x6002); u32 *p=tlv(98,12); memcpy(p+1,J.b.bssid,6); if(wmi_send()) WAIT(!J.mapped || crashed(),1000); }
  if(J.up) wmi_1(0x5007,94,0);
  if(J.started){ J.stopped=0; if(wmi_1(0x5006,93,0) && !WAIT(J.stopped || crashed(),3000)) kdbg("  [wifi!] the interface did not stop\n"); }
  memset(&J,0,sizeof J);
}

/* the key exchange ("4-way handshake"): the access point sends 1 and 3, we answer 2 and 4; later it may send new broadcast keys */
static struct { u8 pmk[32], ptk[48], next[48], an[32], sn[32], replay[8], gtk[32]; u8 have_next, have_ptk, gtk_idx, gtk_len, done; int tries, badsig; const char *err; } H;
static int install_key(u32 group, u32 idx, u32 cipher, const u8 *key, u32 n){                                                             /* cipher: 2 TKIP, 4 AES */
  wmi_new(0x5009); u32 *p=tlv(96,92); memcpy(p+1,J.b.bssid,6); p[3]=idx; p[4]=group; p[5]=cipher; p[20]=n; p[21]=p[22]= cipher==2? 8 : 0;
  memcpy(tlv(17,n),key,n); int was=J.keyed; if(!wmi_send()) return 0;
  return WAIT(J.keyed!=was || crashed(),3000) && !crashed()? 1 : no_answer(group? "broadcast key" : "key");
}
static int key_send(u32 info, const u8 *replay, const u8 *nonce, const u8 *data, u32 dn, const u8 *kck){                                  /* the buffer's number, or -1 */
  u8 m[2+99+32]={0x88,0x8E}, *e=m+2; u32 n=99+dn;
  e[0]=1; e[1]=3; e[2]=(u8)((n-4)>>8); e[3]=(u8)(n-4); e[4]=2; e[5]=(u8)(info>>8); e[6]=(u8)info; memcpy(e+9,replay,8); if(nonce) memcpy(e+17,nonce,32);
  e[97]=(u8)(dn>>8); e[98]=(u8)dn; if(dn) memcpy(e+99,data,dn);
  wpa_mic(kck,e,n,81,e+81); return tx_data(J.b.bssid,m,2+n,H.have_ptk);
}
static int new_gtk(const struct wpa_data *d){
  u32 want= J.b.group==1? 32 : 16; if(d->gtk_len!=want) return fail("the access point sent no usable broadcast key (%d bytes)",d->gtk_len);
  if(H.gtk_len==want && H.gtk_idx==d->gtk_idx && !memcmp(H.gtk,d->gtk,want)) return 1;                                                    /* the same again: installing it twice would start its counters over, which is an attack (KRACK) */
  u8 k[32]; memcpy(k,d->gtk,32); if(want==32){ memcpy(k+16,d->gtk+24,8); memcpy(k+24,d->gtk+16,8); }                                      /* TKIP's two signature keys: its "sending" one is what we receive with */
  if(!install_key(1,d->gtk_idx,want==32? 2 : 4,k,want)) return 0;
  memcpy(H.gtk,d->gtk,32); H.gtk_len=(u8)want; H.gtk_idx=d->gtk_idx; return 1;
}
static int key_message(const u8 *m, u32 len){                            /* 0: the connection cannot go on (H.err) */
  static u8 data[512]; struct wpa_key k; struct wpa_data d; u8 mic[16];
  if(!wpa_parse_key(m,len,&k) || !(k.info&0x80) || (k.info&0xC00)) return 1;                                                               /* not a question to us */
  if((k.info&7)!=2){ H.err="this kind of WPA2 is not supported"; return 0; }
  if(memcmp(k.replay,H.replay,8)<=0 && H.done) return 1;                  /* an old message, played again */
  int pair=k.info&8;
  if(!(k.info&0x100)){ if(!pair) return 1;                               /* message 1: the access point's random number. Unsigned: nothing it says is kept until message 3 confirms it */
    u8 rsn[32]; u32 rn=our_rsn(rsn); if(!H.have_next || memcmp(H.an,k.nonce,32)){ memcpy(H.an,k.nonce,32); random_bytes(H.sn,32); }
    wpa_ptk(H.pmk,J.b.bssid,mac,H.an,H.sn,H.next); H.have_next=1; H.tries++;
    key_send(0x10A,k.replay,H.sn,rsn,rn,H.next); return 1; }
  if(pair? !H.have_next : !H.have_ptk) return 1;
  const u8 *ptk= pair? H.next : H.ptk; wpa_mic(ptk,m,k.total,81,mic);
  if(memcmp(mic,k.mic,16)){ H.badsig++; return 1; }                       /* not from someone who knows the password */
  if(!(k.info&0x1000) || k.data_len>sizeof data || !wpa_unwrap(ptk+16,m+k.data_off,k.data_len,data)) return 1;
  wpa_parse_data(data,k.data_len-8,&d); memcpy(H.replay,k.replay,8);
  if(!pair){ if(!new_gtk(&d)){ H.err=msg; return 0; } key_send(0x302,k.replay,0,0,0,ptk); kdbg("  [wifi] new broadcast key\n"); return 1; }
  if(memcmp(k.nonce,H.an,32)) return 1;
  if(!d.have_rsn || d.akm!=J.b.akm || d.pairwise!=J.b.pairwise || d.group!=J.b.group || d.mfp!=J.b.mfp){ H.err="the access point's security is not what its beacons said"; return 0; }        /* someone altered the beacons to make us use less */
  int id=key_send(0x30A,k.replay,0,0,0,ptk);
  if(!H.have_ptk || memcmp(H.ptk,H.next,48)){
    if(id>=0) WAIT(!txage[id],200);                                       /* our answer must be out before the key is in: it is still sent unencrypted */
    if(!install_key(0,0,4,ptk+32,16) || !peer_param(3,1)){ H.err=msg; return 0; }                                                         /* 3: let traffic through */
    memcpy(H.ptk,H.next,48); H.have_ptk=1; }
  if(!new_gtk(&d)){ H.err=msg; return 0; }
  H.done=1; return 1;
}
static int key_messages(void){ while(eqh!=eqt){ static u8 m[512]; u32 n=eq[eqh&3].n; memcpy(m,eq[eqh&3].d,n); eqh++; if(!key_message(m,n)) return 0; } return 1; }

static int join(const struct wifi_bss *b){
  static const u8 r5[]={12,18,24,36,48,72,96,108}, r2[]={0x82,0x84,0x8B,0x96,12,18,24,36,48,72,96,108};                                    /* what we send and take, in half Mbit/s: up to 54. The newer, faster ways can come later */
  leave(); if(!has_svc(65)) return fail("this firmware delivers packets in a way this driver cannot read");
  J.b=*b; int five=b->channel>14; const u8 *r= five? r5 : r2; u32 nr= five? sizeof r5 : sizeof r2, f=chan_freq(b->channel), pw=five? 34 : 40, t0=ticks; u32 *p;
  memset(&S,0,sizeof S); eqh=eqt; qh=qt;
  wmi_new(0x5003); p=tlv(88,72); p[2]=b->interval; p[3]=1; p=tlv(80,24); p[0]=p[1]=f; p[3]=five? 0 : 1; p[4]=pw<<8|pw<<16; p[5]=pw<<8; tlv(18,0);
  if(!wmi_send()) return 0;
  J.started=1; if(!WAIT(J.start_resp || crashed(),5000) || !J.start_resp) return no_answer("channel");
  if(J.start_resp!=1) return fail("the firmware refused channel %d (%d)",b->channel,J.start_resp-1);
  wmi_new(0x6001); p=tlv(97,16); memcpy(p+1,b->bssid,6); if(!wmi_send()) return 0;
  J.peer=1; if(!WAIT(J.mapped || crashed(),3000) || !J.mapped) return no_answer("access point");
  if(!vdev_param(3,b->interval) || !vdev_param(7,five || (b->caps&0x400)? 2 : 1)) return 0;                                               /* beacon interval; long or short slots */
  u8 q[256]; u32 n;                                                       /* (at most 24+4+34+10+6+4+2+2*40+22) */
  for(int i=0;i<4 && !J.auth && !J.lost;i++){ n=mgmt_head(q,0xB0); memset(q+n,0,6); q[n+2]=1; if(!mgmt_send(q,n+6)) return 0; if(!WAIT(J.auth || J.lost || crashed(),500) && crashed()) return no_answer("asking to join"); }
  if(!J.auth) return fail("the access point does not answer (is the signal too weak?)");
  if(J.auth!=1) return fail("the access point refused us (status %d)",J.auth-1);
  for(int i=0;i<4 && !J.assoc && !J.lost;i++){ n=mgmt_head(q,0); u32 c=1|(b->caps&0x510)|(five? 0x400 : 0); q[n++]=(u8)c; q[n++]=(u8)(c>>8); q[n++]=1; q[n++]=0;               /* what we can do, and how often we listen */
    q[n++]=0; q[n++]=b->ssid_len; memcpy(q+n,b->ssid,b->ssid_len); n+=b->ssid_len;
    q[n++]=1; q[n++]=8; memcpy(q+n,r,8); if(five) for(int k=0;k<8;k+=2) if(k<6) q[n+(u32)k]|=0x80; n+=8;                                   /* (5 GHz: 6, 12 and 24 Mbit/s are the rates everyone has to have) */
    if(nr>8){ q[n++]=50; q[n++]=(u8)(nr-8); memcpy(q+n,r+8,nr-8); n+=nr-8; }
    if(c&0x100){ q[n++]=33; q[n++]=2; q[n++]=0; q[n++]=(u8)(pw/2); u32 at=n; q[n++]=36; n++;                                              /* this one manages the radio's use: it wants our power and channels */
      for(int j=0;j<nfreq;j++) if((freqs[j]>5000)==five) { q[n++]=(u8)(five? (freqs[j]-5000)/5 : (freqs[j]-2407)/5); q[n++]=1; }
      q[at+1]=(u8)(n-at-2); }
    if(secured()) n+=our_rsn(q+n);
    if(!mgmt_send(q,n)) return 0;
    if(!WAIT(J.assoc || J.lost || crashed(),500) && crashed()) return no_answer("joining"); }
  if(!J.assoc) return fail("the access point let us in and then stopped answering");
  if(J.assoc!=1) return fail("the access point refused the connection (status %d)",J.assoc-1);
  wmi_new(0x6005); p=tlv(101,76); memcpy(p,b->bssid,6); p[3]=1; p[4]=J.aid; p[5]=1|(secured()? 4 : 0)|(b->wpa1? 0x10 : 0); p[6]=J.caps; p[7]=1; p[12]=1; p[14]=five? 0 : 1; p[17]=nr;
  memcpy(tlv(17,(nr+3)&~3u),r,nr); tlv(17,0); tlv(102,16); if(!wmi_send()) return 0;
  wmi_new(0x5005); p=tlv(92,16); p[1]=J.aid; memcpy(p+2,b->bssid,6); if(!wmi_send()) return 0;
  J.up=1; if(!peer_param(0xFF,1)) return 0;                               /* (does nothing, but wakes some firmware versions' power saving code) */
  wmi_new(0x9001); p=tlv(108,8); p[1]=0; if(!wmi_send()) return 0;         /* no power saving */
  kdbg("  [wifi] joined on channel %d after %u ms (number %d)\n",b->channel,ticks-t0,J.aid);
  if(secured()){ for(u32 t=ticks; !H.done && !J.lost; ){ if(!key_messages()) return H.err==msg? 0 : fail("%s",H.err); if(crashed()) return no_answer("keys"); if((u32)(ticks-t)>9000) break; if(!H.done) nap(5); }
    if(!H.done) return fail(!H.tries? "the access point did not start the key exchange" : "the access point does not accept the password"); }
  if(J.lost) return fail("the access point ended the connection (reason %d)",J.lost-1);
  linked=1; kdbg("  [wifi] connected after %u ms\n",ticks-t0); return 1;
}

/* ---- the network to connect to, kept in C:\System\wifi.cfg: name, key made from the password, last channel ---- */
#define CFG "/System/wifi.cfg"
static struct { u8 ssid[32], ssid_len, pmk[32], open; int chan; } N;
static int unhex(const u8 *p, u32 n, u8 *out, u32 max){ u32 k=0; for(;k<max && 2*k+1<n;k++){ int v=0; for(int j=0;j<2;j++){ u8 c=p[2*k+(u32)j]; int x= c>='0'&&c<='9'? c-'0' : c>='a'&&c<='f'? c-'a'+10 : -1; if(x<0) return (int)k; v=v<<4|x; } out[k]=(u8)v; } return (int)k; }
static int cfg_load(void){
  memset(&N,0,sizeof N); N.open=1; struct ramfile *f=fs_find(CFG); if(!f || f->isdir || !fs_load(f) || !f->data) return 0;
  const u8 *p=f->data; u32 left=(u32)f->size; int got=0;
  while(left){ u32 n=0; while(n<left && p[n]!='\n') n++;
    if(n>5 && !memcmp(p,"name=",5)){ N.ssid_len=(u8)unhex(p+5,n-5,N.ssid,32); got=N.ssid_len>0; }
    if(n>4 && !memcmp(p,"key=",4)) N.open=unhex(p+4,n-4,N.pmk,32)!=32;
    if(n>8 && !memcmp(p,"channel=",8)){ N.chan=0; for(u32 i=8;i<n && i<11 && p[i]>='0' && p[i]<='9';i++) N.chan=N.chan*10+p[i]-'0'; }
    if(n<left) n++; p+=n; left-=n; }
  return got;
}
static void cfg_save(void){
  char b[200]; u32 n=0; static const char hx[]="0123456789abcdef";
  memcpy(b,"name=",5); n=5; for(int i=0;i<N.ssid_len;i++){ b[n++]=hx[N.ssid[i]>>4]; b[n++]=hx[N.ssid[i]&15]; } b[n++]='\n';
  if(!N.open){ memcpy(b+n,"key=",4); n+=4; for(int i=0;i<32;i++){ b[n++]=hx[N.pmk[i]>>4]; b[n++]=hx[N.pmk[i]&15]; } b[n++]='\n'; }
  memcpy(b+n,"channel=",8); n+=8; if(N.chan>=100) b[n++]=(char)('0'+N.chan/100); if(N.chan>=10) b[n++]=(char)('0'+N.chan/10%10); b[n++]=(char)('0'+N.chan%10); b[n++]='\n';
  fs_mkdir("/System"); struct ramfile *f=fs_create(CFG); if(!f) return;
  fs_append(f,b,n); f->persist=1; f->dirty=1; fs_flush();
}
static const struct wifi_bss *pick(void){                                /* the strongest access point of that name we can use; 0: none (fail says why) */
  const struct wifi_bss *seen=0;
  for(int i=0;i<nbss;i++){ const struct wifi_bss *b=&bss[i]; if(b->ssid_len!=N.ssid_len || memcmp(b->ssid,N.ssid,N.ssid_len) || !b->channel) continue;
    seen=b; int enc=b->caps&0x10; if(enc? !N.open && (b->akm&1) && (b->pairwise&2) && (b->group==1 || b->group==2) && b->mfp<2 : N.open) return b; }
  if(!seen) fail("no network of that name nearby");
  else if(!(seen->caps&0x10)) fail("that network has no password");
  else if(N.open) fail("that network needs a password");
  else if(!(seen->akm&1) || seen->mfp==2) fail(seen->akm&4? "that network only takes WPA3, which Willows does not do yet (WPA2 works)" : seen->akm? "that network needs a company or school account" : "that network uses WEP or the first WPA, which are not safe any more");
  else fail("that network's encryption is not supported (AES is)");
  return 0;
}
static void stats_log(void);
static int connect(int quick){                                         /* to N. quick: try its last channel first, which takes a moment instead of seconds */
  leave(); const struct wifi_bss *b=0;
  if(quick && N.chan && scan((int)chan_freq(N.chan))) b=pick();
  if(!b){ if(state!=W_READY || !scan(0) || !(b=pick())) return 0; }
  struct wifi_bss t=*b; memset(&H,0,sizeof H); memcpy(H.pmk,N.pmk,32);
  if(!join(&t)){ char why[sizeof msg]; memcpy(why,msg,sizeof why); if(H.badsig) kdbg("  [wifi!] %d messages with a wrong signature\n",H.badsig);
    if(J.up){ stats_log(); kdbg("  [wifi] keys: asked %d times; %u packets came, the first: notes %x, encryption %u, start %x, %u bytes, kind %x\n",H.tries,S.told,S.att,S.enc,S.start,S.len,S.fc); }
    leave(); memcpy(msg,why,sizeof msg); klog_save=1; return 0; }
  if(N.chan!=t.channel || !quick){ N.chan=t.channel; cfg_save(); }
  klog_save=1; return 1;
}

/* ---- for the rest of the system ---- */
static int alive(int pid){ for(int i=0;i<MAXPROC;i++) if(procs[i].used && procs[i].pid==pid) return 1; return 0; }
static int take(void){                                                   /* one program at a time; the others wait their turn */
  for(u32 t=ticks; busy_pid>=0; nap(20)){
    if(!alive(busy_pid)){ busy_pid=-1; if(state==W_STARTING) state=W_OFF; break; }                                                          /* closed halfway: the next start resets the chip anyway */
    if((u32)(ticks-t)>25000) return fail("Wi-Fi is already busy with another program"); }
  busy_pid=cur? cur->pid : 0; msg[0]=0;
  if(state!=W_READY){ state=W_STARTING; if(start()) state=W_READY; else if(found) wifi_off(); else state=W_OFF; }
  if(state!=W_READY){ busy_pid=-1; return 0; }
  return 1;
}
static int wanted, auto_pid=-1;                                          /* stay connected; the background program that sees to it (apps/wificon.c -auto) */
int wifi_connect(const u8 *name, u32 n, const char *pass){               /* pass: "" for a network without one. 1: connected, and remembered */
  u8 pmk[32]={0}; int open=!pass[0]; if(!n || n>32) return fail("a network's name has 1 to 32 characters");
  if(!open && !wpa_pmk(pass,name,n,pmk)) return fail("a Wi-Fi password has 8 to 63 characters");
  wanted=0; if(!take()) return 0;
  memset(&N,0,sizeof N); memcpy(N.ssid,name,n); N.ssid_len=(u8)n; memcpy(N.pmk,pmk,32); N.open=(u8)open;
  int ok=connect(0); wanted= ok || cfg_load();                            /* (did not work: back to the network we had) */
  busy_pid=-1; return ok;
}
int wifi_forget(int file){                                               /* disconnect; file: and forget the network */
  wanted=0; if(file){ fs_remove(CFG); fs_flush(); memset(&N,0,sizeof N); }
  if(state!=W_READY) return 1;
  if(!take()) return 0;
  leave(); busy_pid=-1; return 1;
}
int wifi_auto(void){                                                     /* connect to the remembered network and stay connected. Returns when there is nothing to do any more */
  if(auto_pid>=0 && auto_pid!=(cur? cur->pid : 0) && alive(auto_pid)) return 0;
  auto_pid=cur? cur->pid : 0; int fails=0; if(!wanted && cfg_load()) wanted=1;
  while(wanted){
    if(linked && state==W_READY){ fails=0; nap(500); continue; }
    if(take()){ if(wanted && !linked && !connect(1)) fails++; busy_pid=-1; } else fails++;
    if(!found) break;
    if(fails) for(u32 t=ticks, d= fails<4? 3000 : 30000; wanted && !linked && (u32)(ticks-t)<d; ) nap(200); }
  auto_pid=-1; return 1;
}
#ifndef WIFI_HOST
void wifi_boot(void){ if(fs_find(CFG)) proc_spawn_cmd("wificon","wificon -auto"); }
#endif
void wifi_off(void){                                                     /* before a restart: a running chip would go on writing into memory that is no longer ours */
  if(state==W_OFF) return;
  rings_live=0; linked=0; state=W_OFF;
  pci_wr(B,D,F,4,pci_rd(B,D,F,4)&0xFFFF&~4u);
}
static void stats_log(void){ kdbg("  [wifi] traffic: %u received, %u sent (%u confirmed, %u not, %u given up); set aside: %u damaged, %u undecrypted, %u unencrypted, %u strange, %u too many, %u empty\n",S.rx,S.tx,S.acked,S.noack,S.dropped,S.damaged,S.raw,S.plain,S.odd,S.full,S.gone); }
void wifi_poll(void){                                                  /* from the main loop: keep the firmware's event buffers from running out */
  static u32 t; if(state!=W_READY || ticks==t) return;
  t=ticks; pump(); static u32 t2, t3, said;
  if(busy_pid<0 && linked && !J.lost && credits>=2 && !key_messages()){ kdbg("  [wifi!] new keys: %s\n",H.err); J.lost=1; }                       /* new keys, usually once an hour */
  if(linked && J.lost){ linked=0; klog_save=1; kdbg("  [wifi] disconnected\n"); }                                                          /* wifi_auto connects again */
  if((u32)(ticks-t2)>=1000){ t2=ticks; if(crashed()){ crash_log(); rings_live=0; linked=0; state=W_DEAD; fail("the firmware crashed"); return; }
    if(!linked) t3=ticks, said=0;
    else if(said<3 && (u32)(ticks-t3)>=(said? said==1? 20000u : 120000u : 5000u)){ said++; stats_log(); klog_save=1; } }                      /* how it goes, for the log: after 5 s, 20 s and 2 minutes */
}
int wifi_scan(struct wifi_bss *out, int max){                             /* networks found, strongest first; -1: failed (wifi_error) */
  int n=-1; if(!take()) return -1;
  if(scan(0)){ n=nbss<max? nbss : max; memcpy(out,bss,(u64)n*sizeof *out); }
  busy_pid=-1; return n;
}
int wifi_status(u8 name[32], int *chan, int *signal){                    /* the name's length while connected, 0 = not */
  if(!wifi_link()) return 0;
  memcpy(name,J.b.ssid,32); *chan=J.b.channel; *signal=J.b.signal; return J.b.ssid_len;
}
const char *wifi_error(void){ return msg; }
#ifndef WIFI_HOST
/* WillowsWifiScan(list, max): for the Terminal's "wifi". WillowsWifiError(buf, n): why it failed */
static int WINAPI p_WillowsWifiScan(struct wifi_bss *out, int max){ return out && max>0? wifi_scan(out,max) : -1; }
static int WINAPI p_WillowsWifiError(char *buf, int n){ int i=0; for(;i<n-1 && msg[i];i++) buf[i]=msg[i]; if(n>0) buf[i]=0; return i; }
/* WillowsWifiConnect(name, password): also starts the background program that keeps the connection. WillowsWifiForget(1): forget the
   network, 0: only disconnect. WillowsWifiAuto(): what that program does; returns when it is not needed (any more) */
static int WINAPI p_WillowsWifiConnect(const char *name, const char *pass){ if(!name || !pass) return 0; int ok=wifi_connect((const u8*)name,(u32)strlen(name),pass); if(wanted) proc_spawn_cmd("wificon","wificon -auto"); return ok; }
static int WINAPI p_WillowsWifiForget(int file){ return wifi_forget(file); }
static int WINAPI p_WillowsWifiAuto(void){ return wifi_auto(); }
static int WINAPI p_WillowsWifiStatus(u8 *name, int *chan, int *signal){ return name && chan && signal? wifi_status(name,chan,signal) : 0; }

/* ---- the desktop's Wi-Fi list (tray.inc). Looking around and connecting take seconds, and the desktop must not wait: it leaves a
   request here, and "wificon -job" carries it out as a program of its own. The password stays in the kernel, off any command line ---- */
struct wifi_ui wifi_ui;
static struct { int kind; char name[33], pass[64]; int stored; } ask; static char err_name[33]; static int err_len;      /* err_...: the network that wifi_ui.err is about ("": none) */
static int pretend(void){ static int p=-1; if(p<0){ struct ramfile *f=fs_find("/System/wifi-pretend.cfg"); p= f && !f->isdir; } return p; }   /* tests: three networks that do not exist (password: "password") */
int wifi_present(void){ static int p=-1; u32 s; if(p<0) p= pretend() || found || find(&s); return p; }
static int net_usable(const struct wifi_bss *b){ return !(b->caps&0x10) || ((b->akm&1) && (b->pairwise&2) && (b->group==1 || b->group==2) && b->mfp<2); }    /* as pick() */
static void ui_state(void){                                              /* the connected and the remembered network */
  if(pretend() || !found) return;
  struct wifi_ui *u=&wifi_ui; int c, s; u8 nm[32]; int n=wifi_status(nm,&c,&s);
  if(!N.ssid_len && busy_pid<0) cfg_load();
  u->linked_len=(u8)n; if(n) memcpy(u->linked,nm,32);
  u->known_len= N.ssid_len && fs_find(CFG)? N.ssid_len : 0; if(u->known_len) memcpy(u->known,N.ssid,32);
}
static void ui_list(void){                                               /* one line per name: its strongest access point */
  struct wifi_ui *u=&wifi_ui; int n=0;
  for(int i=0;i<nbss && n<WIFI_UI_MAX;i++){ const struct wifi_bss *b=&bss[i]; if(!b->ssid_len || !b->ssid[0]) continue;
    int k=0; while(k<n && (u->net[k].len!=b->ssid_len || memcmp(u->net[k].name,b->ssid,b->ssid_len))) k++;
    if(k<n){ if(net_usable(b)) u->net[k].usable=1; continue; }
    memcpy(u->net[n].name,b->ssid,32); u->net[n].len=b->ssid_len; u->net[n].signal=b->signal; u->net[n].locked=(b->caps&0x10)!=0; u->net[n].usable=(u8)net_usable(b); n++; }
  u->n=n;
}
static void pretend_job(int kind){
  static const struct { const char *n; int s; u8 l, u; } t[3]={{"Pretend Home",-48,1,1},{"Pretend Cafe",-63,0,1},{"Pretend WPA3",-79,1,0}}; struct wifi_ui *u=&wifi_ui;
  for(u32 t0=ticks;(u32)(ticks-t0)<700;) idle_wait();
  if(kind==WIFI_SCAN) for(u->n=0;u->n<3;u->n++){ int i=u->n, l=(int)strlen(t[i].n); memcpy(u->net[i].name,t[i].n,(u64)l); u->net[i].len=(u8)l; u->net[i].signal=t[i].s; u->net[i].locked=t[i].l; u->net[i].usable=t[i].u; }
  else if(kind==WIFI_JOIN){ int l=(int)strlen(ask.name), home=!strcmp(ask.name,t[0].n);
    if(home && !ask.stored && strcmp(ask.pass,"password")) ksnprintf(u->err,sizeof u->err,"the access point does not accept the password");
    else { u->linked_len=u->known_len=(u8)l; memcpy(u->linked,ask.name,(u64)l); memcpy(u->known,ask.name,(u64)l); } }
  else { u->linked_len=0; if(kind==WIFI_FORGET) u->known_len=0; }
  kdbg("  [wifi] pretend job %d: %s\n",kind,u->err[0]? u->err : "done");
}
void wifi_ui_ask(int kind, const u8 *name, int n, const char *pass){     /* pass: 0 = the remembered network, with its stored key */
  if(wifi_ui.busy || n>32) return;
  memset(&ask,0,sizeof ask); ask.kind=kind; if(name) memcpy(ask.name,name,(u64)n); ask.stored=!pass;
  if(pass) for(int i=0;i<63 && pass[i];i++) ask.pass[i]=pass[i];
  wifi_ui.busy=kind; wifi_ui.err[0]=0; wifi_ui.since=ticks; wifi_ui.seq++;
  int pid=proc_spawn_cmd("wificon","wificon -job"); wifi_ui.pid=pid;
  if(pid<=0){ wifi_ui.busy=0; ksnprintf(wifi_ui.err,sizeof wifi_ui.err,"too many programs are open to do this now"); memset(&ask,0,sizeof ask); }
}
void wifi_ui_poll(void){                                                 /* from the desktop: what changed by itself (connected at boot, lost, the program was closed) */
  static u32 t; if((u32)(ticks-t)<500) return;
  t=ticks; if(wifi_ui.busy && !alive(wifi_ui.pid)){ wifi_ui.busy=0; wifi_ui.seq++; memset(&ask,0,sizeof ask); }
  int l=wifi_ui.linked_len, k=wifi_ui.known_len; if(!wifi_ui.busy) ui_state();
  /* "wificon -auto" goes on trying after a job failed (a weak signal), and the message must not outlive its success. A message about another network (a wrong password) stays */
  if(!l && wifi_ui.linked_len && (!err_len || (err_len==wifi_ui.linked_len && !memcmp(err_name,wifi_ui.linked,(u64)err_len)))) wifi_ui.err[0]=0;
  if(l!=wifi_ui.linked_len || k!=wifi_ui.known_len) wifi_ui.seq++;
}
static int WINAPI p_WillowsWifiJob(void){
  int kind=ask.kind, ok=1; if(!kind || !wifi_ui.busy) return 0;
  if(pretend()) pretend_job(kind);
  else {
    if(kind==WIFI_SCAN){ static struct wifi_bss none[1]; ok=wifi_scan(none,0)>=0; if(ok) ui_list(); }
    else if(kind==WIFI_JOIN && !ask.stored) ok=wifi_connect((const u8 *)ask.name,(u32)strlen(ask.name),ask.pass);
    else if(kind==WIFI_JOIN){ wanted=0; ok=take(); if(ok){ ok=cfg_load() && connect(1); busy_pid=-1; } wanted=1; }
    else ok=wifi_forget(kind==WIFI_FORGET);
    if(!ok){ ksnprintf(wifi_ui.err,sizeof wifi_ui.err,"%s",msg); err_len=(int)strlen(ask.name); memcpy(err_name,ask.name,sizeof err_name); }
    ui_state();
  }
  memset(&ask,0,sizeof ask); wifi_ui.busy=0; wifi_ui.seq++;
  if(wanted) proc_spawn_cmd("wificon","wificon -auto");                   /* (ends at once when one is running already) */
  return ok;
}
const struct export wifi_exports[]={ {"kernel32","WillowsWifiScan",(void *)p_WillowsWifiScan}, {"kernel32","WillowsWifiError",(void *)p_WillowsWifiError}, {"kernel32","WillowsWifiConnect",(void *)p_WillowsWifiConnect},
  {"kernel32","WillowsWifiForget",(void *)p_WillowsWifiForget}, {"kernel32","WillowsWifiAuto",(void *)p_WillowsWifiAuto}, {"kernel32","WillowsWifiStatus",(void *)p_WillowsWifiStatus},
  {"kernel32","WillowsWifiJob",(void *)p_WillowsWifiJob} };
const unsigned wifi_nexports=sizeof wifi_exports/sizeof *wifi_exports;
#endif
