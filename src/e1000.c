#ifndef E1000_HOST                                                       /* (tools/dev/e1000test.c runs this file on the host against a pretend chip) */
#include "kernel.h"
static volatile u8 *mmio;
static u32 pci_rd(u8 b,u8 d,u8 f,u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static void pci_wr(u8 b,u8 d,u8 f,u8 o,u32 v){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); outl(0xCFC,v); }
static u32 rd(u32 r){ return *(volatile u32*)(mmio+r); }
static void wr(u32 r,u32 v){ *(volatile u32*)(mmio+r)=v; }
static void wait_ms(u32 ms){ u32 t=ticks+ms; while((i32)(ticks-t)<0) __asm__ volatile("hlt"); }
static void udelay(u32 us){ while(us--) inb(0x80); }                      /* (about 1 us each) */
#define barrier() __asm__ volatile("mfence":::"memory")
#endif
/* Intel gigabit network cards, polled (nic.c picks the driver): the 82540EM family, which is QEMU's default and was common on real boards,
   and the ports that sit in Intel's chipsets of 2008-2010 (ICH9 and ICH10: 82566, 82567). Those have the same rings, but
     - the PC's management firmware uses the port too, so there is a lock (SWFLAG) for the reset and for talking to the PHY, the part that drives the cable;
     - the address is in the PC's flash, and the chip reads it by itself after a reset: there is no EEPROM to ask;
     - some register bits have to be set against errors in the chip. These follow Linux's e1000e driver (ich8lan.c). */
#define NRX 32
#define NTX 16
struct rxd { u64 addr; u16 len, csum; volatile u8 status, errors; u16 special; } __attribute__((packed));
struct txd { u64 addr; u16 len; u8 cso, cmd; volatile u8 status; u8 css; u16 special; } __attribute__((packed));
enum { CTRL=0, STATUS=8, EERD=0x14, CTRL_EXT=0x18, MDIC=0x20, IMC=0xD8, RCTL=0x100, TCTL=0x400, TIPG=0x410, EXTCNF=0xF00, PHY_CTRL=0xF10, RDBAL=0x2800, RDBAH=0x2804, RDLEN=0x2808,
       RDH=0x2810, RDT=0x2818, TDBAL=0x3800, TDBAH=0x3804, TDLEN=0x3808, TDH=0x3810, TDT=0x3818, TXDCTL=0x3828, TARC0=0x3840, TARC1=0x3940, CRCERRS=0x4000, MPC=0x4010,
       GPRC=0x4074, GPTC=0x4080, RFCTL=0x5008, MTA=0x5200, RAL=0x5400, RAH=0x5404 };
#define SWFLAG (1u<<5)
static struct rxd *rx; static struct txd *tx; static u8 *rxbuf, *txbuf; static u32 rx_cur, tx_cur; static int ok, ich, phy_at; static u32 down_at, retries; static u16 devid;

static u16 eeprom(u8 a){ wr(EERD,((u32)a<<8)|1); for(int i=0;i<100000;i++){ u32 v=rd(EERD); if(v&0x10) return v>>16; } return 0; }
static int sw_lock(void){
  for(int i=0;i<1000 && (rd(EXTCNF)&SWFLAG);i++) udelay(100);              /* (left set by whoever had the port before us) */
  wr(EXTCNF,rd(EXTCNF)|SWFLAG);
  for(int i=0;i<10000;i++){ if(rd(EXTCNF)&SWFLAG) return 1; udelay(100); }   /* it reads back once the firmware has let go: up to a second */
  wr(EXTCNF,rd(EXTCNF)&~SWFLAG); return 0;
}
static void sw_unlock(void){ wr(EXTCNF,rd(EXTCNF)&~SWFLAG); }
static int mdic(u32 v){ wr(MDIC,v); for(int i=0;i<2000;i++){ udelay(50); u32 r=rd(MDIC); if(r&(1u<<28)) return (r&(1u<<30))? -1 : (int)(r&0xFFFF); } return -1; }
static int phy_r(int at, int reg){ return mdic((u32)at<<21|(u32)reg<<16|0x08000000u); }      /* -1: no answer */
static void phy_w(int at, int reg, u16 v){ mdic((u32)at<<21|(u32)reg<<16|0x04000000u|v); }
/* wake the PHY and let it negotiate the speed with the other end. Not when a link is there or under way: starting over takes seconds */
static void phy_start(int again){
  if(!sw_lock()){ kdbg("  [e1000!] the firmware does not let go of the PHY\n"); return; }
  if(!phy_at) for(int a=1;a<=2;a++){ int i=phy_r(a,2), j=phy_r(a,3); if(i>0 && i!=0xFFFF){ phy_at=a; kdbg("  [e1000] PHY %04x:%04x at %d\n",i,j,a); break; } }
  if(phy_at){ int c=phy_r(phy_at,0); if(c>=0 && (again || (c&0x0C00) || !(c&0x1000))){ phy_w(phy_at,0,0x1200); kdbg("  [e1000] PHY control was %04x, negotiating\n",c); } }
  else if(!again) kdbg("  [e1000!] no PHY answers\n");
  sw_unlock();
}
static int in_chipset(u16 d){                                            /* ICH9 and ICH10 (without the 100 Mbit ones) */
  static const u16 id[]={0x10BD,0x10BF,0x10CB,0x10CC,0x10CD,0x10CE,0x10DE,0x10DF,0x10E5,0x10F5,0x1525,0x294C};
  for(unsigned i=0;i<sizeof id/sizeof *id;i++) if(id[i]==d) return 1;
  return 0;
}

int e1000_init(u8 mac[6]){
  int found=0; u8 B=0,D=0,F=0; ok=phy_at=0; retries=0;
  for(int b=0;b<8 && !found;b++) for(int d=0;d<32 && !found;d++){
    u32 id=pci_rd(b,d,0,0); if((id&0xFFFF)!=0x8086) continue;
    u16 dev=id>>16; ich=in_chipset(dev);
    if(ich||dev==0x100E||dev==0x100F||dev==0x1004||dev==0x1015||dev==0x1019||dev==0x10D3||dev==0x153A||dev==0x1533||dev==0x10EA){ B=b;D=d;F=0;found=1; devid=dev; }
  }
  if(!found) return 0;
  u32 cmd=pci_rd(B,D,F,4); pci_wr(B,D,F,4,cmd|0x6);                  /* memory space + bus master */
  u32 bar=pci_rd(B,D,F,0x10)&~0xFu; if(!bar || bar>=0x100000000ull) return 0;
#ifndef E1000_HOST
  if(!(mmio=mm_map_dev(bar,0x20000,0))) return 0;
#endif
  u32 lo0=rd(RAL), hi0=rd(RAH);                                       /* (the address as the PC's firmware left it) */
  wr(IMC,0xFFFFFFFF); wr(RCTL,0); wr(TCTL,ich? 1u<<3 : 0);            /* interrupts off, rx/tx off */
  if(ich){ wait_ms(10); if(!sw_lock()) kdbg("  [e1000!] the firmware does not let go of the card\n"); }
  wr(CTRL,rd(CTRL)|(1u<<26)); wait_ms(20);                            /* reset (the PHY goes on: its link stays up) */
  if(ich){
    for(int i=0;i<1500 && !(rd(STATUS)&(1u<<9));i++) udelay(100);          /* the chip reads its settings from the flash */
    wr(STATUS,rd(STATUS)&~(1u<<9)); sw_unlock();                        /* (the reset should have given the lock back) */
  }
  wr(IMC,0xFFFFFFFF);
  if(ich){
    wr(CTRL_EXT,rd(CTRL_EXT)|(1u<<22)|(1u<<17));
    for(u32 q=0;q<2;q++) wr(TXDCTL+q*0x100,(rd(TXDCTL+q*0x100)&~0x3F003Fu)|(1u<<22)|0x0101001Fu);     /* write back every descriptor at once, fetch up to 31 ahead */
    wr(TARC0,rd(TARC0)|(1u<<23)|(1u<<24)|(1u<<26)|(1u<<27)); wr(TARC1,rd(TARC1)|(1u<<24)|(1u<<26)|(1u<<28)|(1u<<30));
    wr(RFCTL,rd(RFCTL)|0xC0);
    wr(PHY_CTRL,rd(PHY_CTRL)&~2u);                                    /* not the slowest speed to save power, which is for sleep */
  }
  wr(CTRL,(rd(CTRL)|(1u<<6)|(1u<<5))&~((1u<<3)|(ich? 3u<<11 : 0)));       /* set link up, auto speed */
  u32 lo=rd(RAL), hi=rd(RAH);
  if(!(hi&0x80000000u) && (hi0&0x80000000u)){ lo=lo0; hi=hi0; wr(RAL,lo); wr(RAH,hi); }
  if(!(hi&0x80000000u)){
    if(ich){ kdbg("  [e1000!] the card does not know its address\n"); return 0; }
    u16 w0=eeprom(0),w1=eeprom(1),w2=eeprom(2); lo=w0|((u32)w1<<16); hi=w2; }
  mac[0]=lo; mac[1]=lo>>8; mac[2]=lo>>16; mac[3]=lo>>24; mac[4]=hi; mac[5]=hi>>8;
  for(int i=0;i<(ich? 32 : 128);i++) wr(MTA+i*4,0);                   /* multicast table */
  rx=kmalloc(sizeof(struct rxd)*NRX,128); tx=kmalloc(sizeof(struct txd)*NTX,128);
  rxbuf=kmalloc(2048*NRX,16); txbuf=kmalloc(2048*NTX,16);
  if(!rx||!tx||!rxbuf||!txbuf) return 0;
  for(int i=0;i<NRX;i++){ rx[i].addr=(u64)(rxbuf+i*2048); rx[i].status=0; }
  for(int i=0;i<NTX;i++){ tx[i].addr=(u64)(txbuf+i*2048); tx[i].status=1; tx[i].cmd=0; }
  barrier();
  wr(RDBAL,(u32)(u64)rx); wr(RDBAH,(u32)((u64)rx>>32)); wr(RDLEN,NRX*16); wr(RDH,0); wr(RDT,NRX-1);
  wr(TDBAL,(u32)(u64)tx); wr(TDBAH,(u32)((u64)tx>>32)); wr(TDLEN,NTX*16); wr(TDH,0); wr(TDT,0);
  wr(RCTL,(1<<1)|(1<<15)|(1<<26));                                   /* RX enable, accept broadcast, strip CRC, 2048B buffers */
  wr(TCTL,(1<<1)|(1<<3)|(0x10<<4)|(0x40<<12)); wr(TIPG,0x0060200A);  /* TX enable, pad short packets */
  rx_cur=0; tx_cur=0; ok=1; down_at=ticks;
  if(ich){ kdbg("  [e1000] Intel 8086:%04x in the chipset, status %08x\n",devid,rd(STATUS)); phy_start(0); }
  return 1;
}
int e1000_send(const void *frame, u32 len){
  if(!ok||len>1514) return -1;
  struct txd *d=&tx[tx_cur];
  for(int i=0;i<200000 && !(d->status&1);i++);                       /* wait until the descriptor is free */
  if(!(d->status&1)) return -1;
  memcpy(txbuf+tx_cur*2048,frame,len);
  d->len=len; d->cmd=0x0B; d->status=0;                              /* EOP | IFCS | RS */
  tx_cur=(tx_cur+1)%NTX; barrier(); wr(TDT,tx_cur);
  return 0;
}
const u8 *e1000_rx(u32 *len){
  if(!ok) return NULL;
  struct rxd *d=&rx[rx_cur];
  if(!(d->status&1)) return NULL;
  *len=d->len; return rxbuf+rx_cur*2048;
}
void e1000_rx_done(void){
  struct rxd *d=&rx[rx_cur]; d->status=0; barrier(); wr(RDT,rx_cur); rx_cur=(rx_cur+1)%NRX;
}
int e1000_link(void){                                                 /* (net.c asks twice a second) */
  if(!ok) return 0;
  u32 s=rd(STATUS); if(s&2){ down_at=ticks; retries=0; return (s>>6)&2? 1000 : (s>>6)&1? 100 : 10; }
  if(ich && retries<3 && ticks-down_at>10000){ down_at=ticks; retries++; phy_start(1); }      /* 10 s without one: no cable, or the PHY needs a push */
  return 0;
}
void e1000_log_state(void){
  if(!ok || !ich) return; int c=-1, s=-1, n=-1; if(phy_at && sw_lock()){ c=phy_r(phy_at,0); s=phy_r(phy_at,1); n=phy_r(phy_at,5); sw_unlock(); }
  static u32 got, sent, bad, missed; got+=rd(GPRC); sent+=rd(GPTC); bad+=rd(CRCERRS); missed+=rd(MPC);      /* (reading clears them) */
  kdbg("  [e1000] link %d Mbit (status %08x), %u frames received, %u sent, %u damaged, %u missed; PHY control %04x, status %04x, other end %04x\n",e1000_link(),rd(STATUS),got,sent,bad,missed,c&0xFFFF,s&0xFFFF,n&0xFFFF);
}
