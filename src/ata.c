#include "kernel.h"
/* IDE drives: real old ones, and SATA drives on a controller that the BIOS runs in IDE mode (some boards from before 2010 offer nothing
   else). Written after the "ATA/ATAPI-7" and "Programming Interface for Bus Master IDE Controller" specifications.

   A controller has two channels with up to two drives each (master, slave), and a PC can have several controllers: Intel's ICH10 shows
   its six SATA ports as one with four places and one with two. A channel's registers are at the addresses every PC has used since 1984
   ("legacy") or where the PCI registers say ("native"). Both drives of a channel share them, so only one of them can work at a time.

   This file only finds the drives and runs one command at a time. ahci.c, which treats them like its own drives, has the rest:
   writing in the background, trying again, emptying the drive's cache. Buffers must be from kmalloc (memory above 4 GB is not mapped
   one to one, and the controller takes 32-bit addresses). */
#define MAXCH 8
struct drive;
struct chan { u16 io, ctl, bm; u32 *prd; struct drive *cur; u16 first[37]; };  /* cur: whose command is running; first: serial number to name of the master */
struct drive { struct chan *c; int slave, lba48, dma, by_dma, running, res, bad; u8 flush; u32 t0; struct ide_info i; };   /* by_dma: this command; res: how the last one ended, 0 while it runs; bad: DMA failures in a row */
static struct chan C[MAXCH]; static int nc;
static struct drive D[IDE_MAX]; static int nd;
enum { BSY=0x80, DF=0x20, DRQ=0x08, ERR=0x01 };

static u32 pci_rd(u8 b,u8 d,u8 f,u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static void pci_wr(u8 b,u8 d,u8 f,u8 o,u32 v){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); outl(0xCFC,v); }
static void ms_wait(u32 ms){ u32 t=ticks; while((u32)(ticks-t)<=ms) __asm__ volatile("pause"); }
static void delay400(struct chan *c){ for(int i=0;i<4;i++) inb(c->ctl); }      /* (ns: a drive may take that long to show that it is busy) */
static int wait_st(struct chan *c, u8 mask, u8 want, u32 ms){ u32 t=ticks; while((inb(c->ctl)&mask)!=want){ if((u32)(ticks-t)>ms) return -1; __asm__ volatile("pause"); } return 0; }
#ifndef IDE_HOST                                                               /* (tools/dev/idetest.c has pretend controllers) */
static void words_in(u16 port, void *b){ u64 n=256; __asm__ volatile("rep insw":"+D"(b),"+c"(n):"d"(port):"memory"); }
static void words_out(u16 port, const void *b){ u64 n=256; __asm__ volatile("rep outsw":"+S"(b),"+c"(n):"d"(port):"memory"); }
#endif
static void bm_stop(struct chan *c){ if(c->bm){ outb(c->bm,0); outb(c->bm+2,(u8)((inb(c->bm+2)&0x60)|6)); } }     /* (6: clears "failed" and "interrupt" by writing ones) */

static void ended(struct drive *d, int r){ d->res=r; d->running=0; if(d->c->cur==d) d->c->cur=0; }
/* The channel starts from nothing, both drives on it. The other drive's command, if one is under way, is finished first. */
static void finish_other(struct drive *d);
int ide_reset(int n){
  struct drive *d=&D[n]; struct chan *c=d->c; finish_other(d); ended(d,-1); bm_stop(c);
  outb(c->ctl,6); for(int i=0;i<5;i++) delay400(c);
  outb(c->ctl,2); ms_wait(5);                                                  /* 2: no interrupts, ever */
  outb(c->io+6,(u8)(0xE0|d->slave<<4)); delay400(c);
  return wait_st(c,BSY|DRQ,0,10000);
}
static void finish_other(struct drive *d){
  struct drive *o=d->c->cur; if(!o || o==d) return;
  while(!ide_poll((int)(o-D),30000)) __asm__ volatile("pause");
  if(o->res<0) ide_reset((int)(o-D));                                          /* (o is told that it failed when it asks) */
}
static void data_by_hand(struct drive *d, u32 n, u8 *b, int write){            /* PIO: the CPU carries every word; only when DMA does not work */
  struct chan *c=d->c;
  for(u32 i=0;i<n;i++,b+=512){
    if(wait_st(c,BSY,0,10000) || (inb(c->ctl)&(ERR|DF)) || wait_st(c,DRQ,DRQ,1000)){ ended(d,-1); return; }
    if(write) words_out(c->io,b); else words_in(c->io,b);
    delay400(c); }
}
/* op: one of ahci.c's: 0x25 read, 0x35 write, 0xEA empty the cache, 0xE0 stop turning. Asking ide_poll tells when it is done. */
void ide_start(int n, u8 op, u64 lba, u32 cnt, void *buf){
  struct drive *d=&D[n]; struct chan *c=d->c; int data= op==0x25 || op==0x35, write= op==0x35, dma= data && d->dma, ext= d->lba48 && (lba+cnt>0x0FFFFFFF || cnt>256);
  finish_other(d); d->res=0; d->running=1; d->by_dma=dma; c->cur=d; d->t0=ticks;
  if(op==0xEA){ if(!d->flush){ ended(d,1); return; } op=d->flush; }
  outb(c->io+6,(u8)(0xE0|d->slave<<4|(data && !ext? (lba>>24)&15 : 0))); delay400(c);
  if(wait_st(c,BSY|DRQ,0,10000)){ ended(d,-1); return; }
  if(dma){ u64 a=(u64)buf; u32 left=cnt*512, k=0;                              /* pieces that do not cross a 64 KB line */
    while(left){ u32 m=0x10000-(u32)(a&0xFFFF); if(m>left) m=left; left-=m; c->prd[k*2]=(u32)a; c->prd[k*2+1]=(m&0xFFFF)|(left? 0 : 0x80000000u); a+=m; k++; }
    bm_stop(c); outl(c->bm+4,(u32)(u64)c->prd); outb(c->bm,write? 0 : 8); }
  if(data){
    if(ext){ outb(c->io+2,(u8)(cnt>>8)); outb(c->io+3,(u8)(lba>>24)); outb(c->io+4,(u8)(lba>>32)); outb(c->io+5,(u8)(lba>>40)); }   /* (the upper halves go first) */
    outb(c->io+2,(u8)cnt); outb(c->io+3,(u8)lba); outb(c->io+4,(u8)(lba>>8)); outb(c->io+5,(u8)(lba>>16));
    op= dma? (ext? (write? 0x35 : 0x25) : write? 0xCA : 0xC8) : ext? (write? 0x34 : 0x24) : write? 0x30 : 0x20; }
  __asm__ volatile("mfence":::"memory");
  outb(c->io+7,op); delay400(c);
  if(dma) outb(c->bm,write? 1 : 9); else if(data) data_by_hand(d,cnt,buf,write);
}
int ide_poll(int n, u32 ms){                                                   /* 1 done, 0 not yet, -1 failed */
  struct drive *d=&D[n]; struct chan *c=d->c; if(!d->running) return d->res;
  int dma=d->by_dma; u8 b= dma? inb(c->bm+2) : 0, s=inb(c->ctl);
  if(!(b&2) && !(s&BSY) && (s&(ERR|DF))){                                      /* the drive says no; "bad sector" (UNC) and "no such sector" are not DMA's fault */
    u8 e=inb(c->io+1); if(dma && !(e&0x50)) d->bad++; }
  else if((b&2) || (u32)(ticks-d->t0)>ms){ if(dma) d->bad++; s=ERR; }
  else if((s&(BSY|DRQ)) || (b&1)) return 0;                                    /* (b&1: the controller is still writing to memory) */
  if(dma) bm_stop(c);
  inb(c->io+7); kernel_alive(); __asm__ volatile("":::"memory");
  if(s&(ERR|DF)){ if(d->bad>=2 && d->dma){ d->dma=0; kdbg("  [ide!] %s: DMA does not work, going on without it (slow)\n",d->i.name); } ended(d,-1); }
  else { if(dma) d->bad=0; ended(d,1); }
  return d->res;
}
u32 ide_state(int n){ struct drive *d=&D[n]; return (u32)inb(d->c->ctl)|(u32)inb(d->c->io+1)<<8|(d->c->bm? (u32)inb(d->c->bm+2)<<16 : 0); }     /* for the log */
const struct ide_info *ide_get(int n){ return n>=0 && n<nd? &D[n].i : 0; }

/* ---- finding the drives ---- */
static int identify(struct chan *c, int slave, u16 *id, const char **what){     /* 1: a drive; 0: what is there instead */
  outb(c->io+6,(u8)(0xA0|slave<<4)); delay400(c); u8 s=inb(c->io+7); *what="nothing";
  if(s==0xFF || s==0x7F) return 0;                                             /* nobody drives the wires */
  if(wait_st(c,BSY,0,5000)){ *what="always busy"; return 0; }
  outb(c->io+3,0x55); outb(c->io+4,0xAA); if(inb(c->io+3)!=0x55 || inb(c->io+4)!=0xAA) return 0;      /* no registers either */
  outb(c->io+2,0); outb(c->io+3,0); outb(c->io+4,0); outb(c->io+5,0); outb(c->io+7,0xEC); delay400(c);
  if(!inb(c->io+7)) return 0;
  if(wait_st(c,BSY,0,10000)){ *what="no answer"; return 0; }
  s=inb(c->io+7); u8 lo=inb(c->io+4), hi=inb(c->io+5);
  if(s&(ERR|DF)){ *what= (lo==0x14 && hi==0xEB) || (lo==0x69 && hi==0x96)? "a CD/DVD drive, not used" : "not a hard disk"; return 0; }
  if(wait_st(c,DRQ,DRQ,1000)){ *what="no answer"; return 0; }
  words_in(c->io,id); delay400(c); inb(c->io+7); return 1;
}
static void try_drive(struct chan *c, int slave){
  static u16 id[256]; const char *what, *at=slave? "slave" : "master"; int there=identify(c,slave,id,&what);
  if(!there){ kdbg("  [ide] %x %s: %s\n",c->io,at,what); return; }
  if(!slave) memcpy(c->first,id+10,74);
  else if(id[10] && id[10]!=0x2020 && !memcmp(c->first,id+10,74)){
    kdbg("  [ide] %x slave: the master once more, not a second drive\n",c->io); return; }      /* (some SATA controllers answer for a place they do not have) */
  if(nd>=IDE_MAX) return;
  struct drive *d=&D[nd]; memset(d,0,sizeof *d); d->c=c; d->slave=slave;
  ata_text(d->i.name,id+27,20); ata_text(d->i.serial,id+10,10); if(!d->i.name[0]) ksnprintf(d->i.name,sizeof d->i.name,"IDE drive");
  int w83=(id[83]&0xC000)==0x4000; d->lba48= w83 && (id[83]&0x400);
  d->i.sectors= d->lba48? *(u64*)(id+100) : id[60]|(u32)id[61]<<16; d->i.max= d->lba48? 2048 : 256; d->i.ssd= id[217]==1;
  d->flush= w83 && (id[83]&0x2000) && d->lba48? 0xEA : w83 && (id[83]&0x1000)? 0xE7 : 0;
  if(!(id[49]&0x200) || !d->i.sectors){ kprintf("IDE: %s is too old (no numbered sectors): not used\n",d->i.name); return; }
  if((id[106]&0xD000)==0x5000){ kprintf("IDE: %s does not have 512-byte sectors: not used\n",d->i.name); return; }
  if(id[128]!=0xFFFF && (id[128]&4)){ kprintf("IDE: %s is locked with a password: not used\n",d->i.name); return; }
  int mode=(id[88]&0x7F00) || (id[63]&0x0700), sata= id[76] && id[76]!=0xFFFF;
  if(!mode && sata){ outb(c->io+1,3); outb(c->io+2,0x45); outb(c->io+7,0xEF); delay400(c); mode= !wait_st(c,BSY,0,3000) && !(inb(c->io+7)&ERR); }   /* the BIOS chose no speed: for SATA any will do */
  nd++; d->dma= c->bm && c->prd && (id[49]&0x100) && mode;
  if(d->dma){ static u8 t[512] __attribute__((aligned(512))); int r;            /* does it work? Better found out here than in the middle of a save */
    ide_start(nd-1,0x25,0,1,t); while(!(r=ide_poll(nd-1,7000))) __asm__ volatile("pause");
    if(r<0){ kdbg("  [ide!] %s: no DMA (state %x)\n",d->i.name,ide_state(nd-1)); d->dma=0; if(ide_reset(nd-1)){ nd--; return; } } }
  kdbg("  [ide] %x %s: %s, %s, %s\n",c->io,at,d->i.name,d->lba48? "48-bit" : "28-bit",d->dma? "DMA" : "no DMA");
}
static void channel(u16 io, u16 ctl, u16 bm){
  if(nc>=MAXCH || !io || !ctl) return;
  for(int i=0;i<nc;i++) if(C[i].io==io) return;
  struct chan *c=&C[nc++]; c->io=io; c->ctl=ctl; c->bm=bm; c->prd=kmalloc(256,256);
  outb(ctl,2); try_drive(c,0); try_drive(c,1);
}
int ide_init(void){                                                            /* how many drives */
  for(int b=0;b<256;b++) for(int d=0;d<32;d++){
    if((pci_rd((u8)b,(u8)d,0,0)&0xFFFF)==0xFFFF) continue;
    int nf=(pci_rd((u8)b,(u8)d,0,0x0C)>>16)&0x80? 8 : 1;
    for(int f=0;f<nf;f++){
      #define R(o) pci_rd((u8)b,(u8)d,(u8)f,o)
      u32 id=R(0), cl=R(8)>>8; if((id&0xFFFF)==0xFFFF || cl>>8!=0x0101) continue;          /* mass storage, IDE */
      pci_wr((u8)b,(u8)d,(u8)f,4,(R(4)&0xFFFF)|5);                              /* I/O ports, bus master */
      u32 bar=R(0x20); u16 bm= bar&1? (u16)(bar&0xFFF0) : 0;
      kdbg("  [ide] %02x:%02x.%d %04x:%04x class %06x, DMA at %x\n",b,d,f,id&0xFFFF,id>>16,cl,bm);
      for(int k=0;k<2;k++){ u16 m= bm? (u16)(bm+8*k) : 0;
        if(cl>>(2*k)&1){ u32 io=R((u8)(0x10+8*k)), ct=R((u8)(0x14+8*k)); if((io&1) && (ct&1) && (io&0xFFF8) && (ct&0xFFFC)) channel((u16)(io&0xFFF8),(u16)((ct&0xFFFC)+2),m); }     /* native */
        else channel(k? 0x170 : 0x1F0,k? 0x376 : 0x3F6,m); }                    /* legacy */
      #undef R
    } }
  return nd;
}
