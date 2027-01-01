#include "kernel.h"
/* SATA drives (AHCI controllers): the hard disk or SSD inside nearly every PC made between about 2008 and the NVMe years.
   Written after Intel's "Serial ATA AHCI 1.3.1" specification and the ATA command set.

   Each port of the controller has a list of commands in memory; this driver uses one entry of it and looks at the port's registers to
   see when the drive is done (no interrupts). Reading waits. Writing does not: data is copied into a small ring of buffers and the
   drive fetches it by itself, while ahci_pump(), called wherever the kernel waits for something, starts the next one. A hard disk
   that has gone to sleep takes seconds to spin up, and everything would stand still meanwhile. Writes reach the drive in the order
   they were made. The drive's own cache is emptied a few seconds after the last write, and before the PC is turned off.

   Drives on a controller in IDE mode (ata.c) get a port here too, with "ide" set: everything but the commands themselves is the same.

   Only buffers from kmalloc (the low heap) are given to the controller: memory above 4 GB is not mapped one to one. */
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); outl(0xCFC,v); }

/* port registers (as u32 indexes) */
enum { CLB=0, CLBU=1, FB=2, FBU=3, IS=4, IE=5, CMD=6, TFD=8, SIG=9, SSTS=10, SCTL=11, SERR=12, CI=14 };
#define ST (1u<<0)
#define SUD (1u<<1)
#define POD (1u<<2)
#define FRE (1u<<4)
#define FR (1u<<14)
#define CR (1u<<15)
#define IS_ERR 0x7D000000u                                                 /* task file, host bus, interface and overflow errors */
#define RBUF 2048                                                          /* sectors per read */
#define WBUF 512                                                           /* sectors per write, at most */
#define WRING 16384                                                        /* sectors in the ring (8 MB: a time slice of a save, up to 4 MB, always fits) */
#define NWB 512                                                            /* writes in it: a save makes many small ones */
#define MAXPORT 15                                                         /* (disk.c has numbers for 15) */
struct port {
  int ide; u32 max;                                                        /* ide: 1 + ata.c's number of the drive, 0: a port of an AHCI controller; max: sectors per command */
  volatile u32 *r; u8 *list, *fis, *tab;                                   /* registers; command list, received answers, command table */
  int ok, ssd; u64 sectors; char name[44], serial[24];
  int busy, tries, failed, dirty; u32 t0, wrote;                           /* busy: 1 a queued write, 2 emptying the cache */
  u8 *wb; struct { u32 lba, n, at; } q[NWB]; u32 head, tail, wp;           /* the ring: write number head is under way, tail is free; at, wp: sector in wb, of a write and of the next one */
  int rd_now; u32 rd_until, since;                                         /* reads go before queued writes, as in usb.c: reading now; somebody wants to until then; since when the first write waits */
};
static struct port P[MAXPORT]; static int np; static u8 *rbuf;

static int until(volatile u32 *reg, u32 mask, u32 want, u32 ms){ u32 t=ticks; while((*reg&mask)!=want){ if((u32)(ticks-t)>ms) return -1; __asm__ volatile("pause"); } return 0; }
static void ms_wait(u32 ms){ u32 t=ticks; while((u32)(ticks-t)<=ms) __asm__ volatile("pause"); }
static int port_stop(struct port *p){
  p->r[CMD]&=~ST; if(until(&p->r[CMD],CR,0,500)) return -1;
  p->r[CMD]&=~FRE; return until(&p->r[CMD],FR,0,500);
}
static int port_start(struct port *p){
  p->r[SERR]=~0u; p->r[IS]=~0u; p->r[CMD]|=FRE;
  if(until(&p->r[TFD],0x88,0,10000)) return -1;                            /* the drive must be idle first (a hard disk may still be spinning up) */
  p->r[CMD]|=ST; return until(&p->r[CMD],CR,CR,500);
}
static int port_reset(struct port *p){                                     /* the link starts from nothing (COMRESET), and so does the drive's end of it */
  port_stop(p);
  p->r[SCTL]=0x301; ms_wait(2); p->r[SCTL]=0x300;                          /* (3xx: no link power saving) */
  if(until(&p->r[SSTS],0xF,3,1000)) return -1;
  return port_start(p);
}
static void cmd_start(struct port *p, u8 op, u64 lba, u32 n, void *buf, u32 bytes, int write){
  if(p->ide){ p->t0=ticks; ide_start(p->ide-1,op,lba,n,buf); return; }
  u8 *f=p->tab; memset(f,0,0x90);
  f[0]=0x27; f[1]=0x80; f[2]=op; f[7]=0x40;                                /* a command for the drive; 0x40: numbered sectors */
  f[4]=(u8)lba; f[5]=(u8)(lba>>8); f[6]=(u8)(lba>>16); f[8]=(u8)(lba>>24); f[9]=(u8)(lba>>32); f[10]=(u8)(lba>>40);
  f[12]=(u8)n; f[13]=(u8)(n>>8);
  if(bytes){ *(u64*)(f+0x80)=(u64)buf; *(u32*)(f+0x8C)=bytes-1; }          /* one piece of memory, up to 4 MB */
  u32 *h=(u32*)p->list; h[0]=5|(write? 1u<<6 : 0)|(bytes? 1u<<16 : 0); h[1]=0; h[2]=(u32)(u64)p->tab; h[3]=0;
  p->r[IS]=~0u; p->t0=ticks; __asm__ volatile("mfence":::"memory"); p->r[CI]=1;
}
static int cmd_poll(struct port *p, u32 ms){                               /* 1 done, 0 not yet, -1 failed */
  if(p->ide) return ide_poll(p->ide-1,ms);
  if(p->r[IS]&IS_ERR) return -1;
  if(!(p->r[CI]&1)){ kernel_alive(); __asm__ volatile("":::"memory"); return p->r[TFD]&1? -1 : 1; }
  return (u32)(ticks-p->t0)>ms? -1 : 0;
}
static void cmd_failed(struct port *p, const char *what, u32 lba){
  static int said;
  if(p->ide){ if(said<40){ said++; kdbg("  [ide!] %s: %s at sector %u failed after %u ms (state %x)\n",p->name,what,lba,ticks-p->t0,ide_state(p->ide-1)); }
    if(ide_reset(p->ide-1)){ kdbg("  [ide!] %s does not answer any more\n",p->name); p->ok=0; }
    return; }
  if(said<40){ said++; kdbg("  [ahci!] %s: %s at sector %u failed after %u ms (status %x, interrupt %x, link %x, error %x)\n",p->name,what,lba,ticks-p->t0,p->r[TFD],p->r[IS],p->r[SSTS],p->r[SERR]); }
  if(port_stop(p) || (p->r[TFD]&0x88) || (p->r[SSTS]&0xF)!=3 || port_start(p)) if(port_reset(p)){ kdbg("  [ahci!] %s does not answer any more\n",p->name); p->ok=0; }
}
static int cmd_wait(struct port *p, const char *what, u8 op, u64 lba, u32 n, void *buf, u32 bytes, int write, u32 ms){
  cmd_start(p,op,lba,n,buf,bytes,write); int r; while(!(r=cmd_poll(p,ms))) __asm__ volatile("pause");
  if(r<0){ cmd_failed(p,what,(u32)lba); return -1; }
  return 0;
}

/* ---- the write ring ---- */
static void drop_all(struct port *p){ p->failed=1; p->busy=0; p->head=p->tail; p->dirty=0; }
static void pump(struct port *p){
  if(p->busy){ int r=cmd_poll(p,30000); if(!r) return;
    int was=p->busy; p->busy=0; p->since=ticks; u32 ms=ticks-p->t0; static int said; if(ms>700 && said<20){ said++; kdbg("  [ahci] %s took %u ms to %s\n",p->name,ms,was==1? "write" : "empty its cache"); }
    if(r<0){ cmd_failed(p,was==1? "writing" : "emptying the cache",was==1? p->q[p->head%NWB].lba : 0);
      if(!p->ok){ drop_all(p); return; }
      if(was==2) p->failed=1;                                              /* (what was in the cache may be lost: everything is saved again) */
      else if(++p->tries>=3){ p->failed=1; p->tries=0; p->head++; } }
    else if(was==1){ p->tries=0; p->head++; p->dirty=1; p->wrote=ticks; } }
  if(p->rd_now || ((i32)(p->rd_until-ticks)>0 && (u32)(ticks-p->since)<1000)) return;
  if(p->head!=p->tail){ u32 i=p->head%NWB; p->busy=1; cmd_start(p,0x35,p->q[i].lba,p->q[i].n,p->wb+(u64)p->q[i].at*512,p->q[i].n*512,1); }   /* WRITE DMA EXT */
  else if(p->dirty && (u32)(ticks-p->wrote)>3000){ p->dirty=0; p->busy=2; cmd_start(p,0xEA,0,0,0,0,0); }                             /* FLUSH CACHE EXT */
}
static void settle(struct port *p){ while(p->ok && (p->busy || p->head!=p->tail)){ pump(p); __asm__ volatile("pause"); } }
void ahci_pump(void){ for(int i=0;i<np;i++) if(P[i].ok && (P[i].busy || P[i].dirty || P[i].head!=P[i].tail)) pump(&P[i]); }
void ahci_drain(void){ for(int i=0;i<np;i++){ struct port *p=&P[i]; p->rd_until=ticks; settle(p); if(p->ok && p->dirty){ p->wrote=ticks-10000; pump(p); settle(p); } } }
/* before the power goes: hard disks park their heads properly instead of having them snatched away from the platters */
void ahci_off(void){ ahci_drain(); for(int i=0;i<np;i++) if(P[i].ok && !P[i].ssd) cmd_wait(&P[i],"standby",0xE0,0,0,0,0,0,5000); }

int ahci_disks(void){ return np; }
int ahci_ok(int i){ return i>=0 && i<np && P[i].ok; }
u64 ahci_sectors(int i){ return ahci_ok(i)? P[i].sectors : 0; }
const char *ahci_name(int i){ return i>=0 && i<np? P[i].name : "SATA drive"; }
const char *ahci_serial(int i){ return i>=0 && i<np? P[i].serial : ""; }
u32 ahci_queued(int i){ u32 s=0; if(ahci_ok(i)) for(u32 k=P[i].head;k!=P[i].tail;k++) s+=P[i].q[k%NWB].n*512; return s; }
int ahci_busy(int i){ return ahci_ok(i) && (P[i].busy || P[i].head!=P[i].tail); }
int ahci_failed(int i){ if(i<0 || i>=np) return 0; int r=P[i].failed; P[i].failed=0; return r; }       /* since the last time this was asked */
int ahci_ready(int i){ if(!ahci_ok(i)) return 1; P[i].rd_until=ticks+200; return !P[i].busy; }
int ahci_read(int i, u32 lba, u32 n, void *buf){
  if(!ahci_ok(i)) return -1;
  struct port *p=&P[i]; u8 *b=buf; if((u64)lba+n>p->sectors) return -1;
  p->rd_now=1; while(p->ok && p->busy){ pump(p); __asm__ volatile("pause"); }
  int r=0; for(u32 at=0;at<n && !r;){ u32 k= n-at>p->max? p->max : n-at; r=-1;
    for(int t=0;t<3 && r && p->ok;t++) r=cmd_wait(p,"reading",0x25,lba+at,k,rbuf,k*512,0,15000);     /* READ DMA EXT */
    if(!r) memcpy(b+(u64)at*512,rbuf,(u64)k*512);
    at+=k; }
  p->rd_now=0; if(r) return -1;
  for(u32 k=p->head;k!=p->tail;k++){ u32 s=k%NWB, wl=p->q[s].lba, we=wl+p->q[s].n; if(wl>=lba+n || lba>=we) continue;          /* what is not on the drive yet */
    u32 a= wl>lba? wl : lba, e= we<lba+n? we : lba+n; memcpy(b+(u64)(a-lba)*512,p->wb+(u64)(p->q[s].at+(a-wl))*512,(u64)(e-a)*512); }
  return 0;
}
/* where the next k sectors go in the ring (each write in one piece), or -1 while it is full */
static int ring_room(struct port *p, u32 k){
  if(p->head==p->tail) return 0;
  if(p->tail-p->head>=NWB) return -1;
  u32 h=p->q[p->head%NWB].at;
  if(p->wp>h) return p->wp+k<=WRING? (int)p->wp : k<h? 0 : -1;             /* (never up to h itself: wp==h would look empty) */
  return p->wp+k<h? (int)p->wp : -1;
}
int ahci_write(int i, u32 lba, u32 n, const void *buf){
  if(!ahci_ok(i)) return -1;
  struct port *p=&P[i]; const u8 *b=buf; if((u64)lba+n>p->sectors) return -1;
  if(!p->wb && !(p->wb=kmalloc(WRING*512,4096))) return -1;
  while(n){ u32 most= p->max<WBUF? p->max : WBUF, k= n>most? most : n; int at;
    while(p->ok && (at=ring_room(p,k))<0){ pump(p); __asm__ volatile("pause"); }
    if(!p->ok) return -1;
    if(p->head==p->tail) p->since=ticks;
    u32 s=p->tail%NWB; memcpy(p->wb+(u64)at*512,b,(u64)k*512); p->q[s].lba=lba; p->q[s].n=k; p->q[s].at=(u32)at; p->wp=(u32)at+k; p->tail++; pump(p);
    b+=k*512; lba+=k; n-=k; }
  return 0;
}

/* ---- finding the drives ---- */
void ata_text(char *out, const u16 *w, int nw){                     /* two characters per word, the wrong way round, padded with spaces */
  int n=0; for(int i=0;i<nw;i++){ out[n++]=(char)(w[i]>>8); out[n++]=(char)w[i]; }
  while(n && (out[n-1]==' ' || !out[n-1])) n--;
  out[n]=0; for(int i=0;i<n;i++) if(out[i]<' ' || out[i]>'~') out[i]='?';
  int s=0; while(out[s]==' ') s++; if(s) memmove(out,out+s,(u64)(n-s+1));
}
static void port_init(volatile u32 *r, int num){
  if(np>=MAXPORT) return;
  struct port *p=&P[np]; memset(p,0,sizeof *p); p->r=r; p->max=RBUF; ksnprintf(p->name,sizeof p->name,"SATA port %d",num);
  r[IE]=0;
  if((r[SSTS]&0xF)!=3){ r[CMD]|=SUD|POD; if(until(&r[SSTS],0xF,3,30)) return; }      /* nothing connected */
  if(r[SIG]==0xEB140101){ kdbg("  [ahci] port %d: a CD/DVD drive, not used\n",num); return; }
  u8 *m=kmalloc(4096,4096); if(!rbuf) rbuf=kmalloc(RBUF*512,4096); if(!m || !rbuf) return;
  memset(m,0,4096); p->list=m; p->fis=m+1024; p->tab=m+2048;
  if(port_stop(p)) kdbg("  [ahci] port %d does not stop\n",num);
  r[CLB]=(u32)(u64)p->list; r[CLBU]=0; r[FB]=(u32)(u64)p->fis; r[FBU]=0;
  p->ok=1;
  if((port_start(p) && port_reset(p)) ||
     (cmd_wait(p,"IDENTIFY",0xEC,0,0,rbuf,512,0,3000) && (port_reset(p) || cmd_wait(p,"IDENTIFY",0xEC,0,0,rbuf,512,0,10000)))){
    kdbg("  [ahci!] port %d: the drive does not answer (signature %x, status %x, link %x)\n",num,r[SIG],r[TFD],r[SSTS]); port_stop(p); p->ok=0; return; }
  u16 *id=(u16*)rbuf; ata_text(p->name,id+27,20); ata_text(p->serial,id+10,10); if(!p->name[0]) ksnprintf(p->name,sizeof p->name,"SATA drive");
  if(!(id[83]&(1u<<10))){ kprintf("SATA: %s is too old (no 48-bit addressing): not used\n",p->name); port_stop(p); p->ok=0; return; }
  if((id[106]&0xD000)==0x5000){ kprintf("SATA: %s does not have 512-byte sectors: not used\n",p->name); port_stop(p); p->ok=0; return; }
  p->sectors=*(u64*)(id+100); p->ssd=id[217]==1;
  kprintf("SATA: %s, %u GB %s\n",p->name,(u32)(p->sectors/1953125),p->ssd? "SSD" : "hard disk");
  np++;
}
int disk_unusable;                                                         /* why a drive may be missing, for the installer: 2 a controller in RAID mode, 4 NVMe */
void ahci_init(void){
  int ni=ide_init(); if(ni && !rbuf && !(rbuf=kmalloc(RBUF*512,4096))) ni=0;
  for(int i=0;i<ni && np<MAXPORT;i++){ const struct ide_info *o=ide_get(i); struct port *p=&P[np++]; memset(p,0,sizeof *p);
    p->ide=i+1; p->max=o->max; p->ok=1; p->ssd=o->ssd; p->sectors=o->sectors; memcpy(p->name,o->name,sizeof p->name); memcpy(p->serial,o->serial,sizeof p->serial);
    kprintf("IDE: %s, %u GB %s\n",p->name,(u32)(p->sectors/1953125),p->ssd? "SSD" : "hard disk"); }
  for(int b=0;b<256;b++) for(int d=0;d<32;d++){
    if((pci_rd((u8)b,(u8)d,0,0)&0xFFFF)==0xFFFF) continue;
    int nf=(pci_rd((u8)b,(u8)d,0,0x0C)>>16)&0x80? 8 : 1;
    for(int f=0;f<nf;f++){
      u32 id=pci_rd((u8)b,(u8)d,(u8)f,0); if((id&0xFFFF)==0xFFFF) continue;
      u32 cl=pci_rd((u8)b,(u8)d,(u8)f,8)>>8;
      if(cl>>8==0x0108){ disk_unusable|=4; kprintf("Disk: this PC has an NVMe drive, which Willows cannot use yet\n"); }
      if(cl>>8==0x0104){ disk_unusable|=2; kprintf("Disk: the drive controller is in RAID mode, which Willows cannot use (AHCI or IDE in the BIOS settings works)\n"); }
      if(cl!=0x010601) continue;                                           /* mass storage, SATA, AHCI */
      u64 bar=pci_rd((u8)b,(u8)d,(u8)f,0x24)&~0xFull; if(!bar) continue;
      pci_wr((u8)b,(u8)d,(u8)f,4,(pci_rd((u8)b,(u8)d,(u8)f,4)&0xFFFF)|6u|(1u<<10));                  /* memory, bus master; no legacy interrupt */
      volatile u32 *h=mm_map_dev(bar,0x1100,0); if(!h) continue;
      h[1]|=0x80000000u;                                                   /* AHCI mode, not the old IDE registers */
      if(h[9]&1){ h[10]|=2; if(!until(&h[10],1,0,30)) until(&h[10],1u<<4,0,2000); else kdbg("  [ahci] the BIOS does not hand the controller over\n"); }
      h[1]&=~2u;                                                           /* no interrupts */
      u32 have=h[3]; kdbg("  [ahci] %02x:%02x.%d %04x:%04x version %x, ports %x\n",b,d,f,id&0xFFFF,id>>16,h[4],have);
      for(int i=0;i<32;i++) if(have>>i&1) port_init(h+(0x100+i*0x80)/4,i);
    } }
}
