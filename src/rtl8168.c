#ifndef RTL_HOST                                                         /* (tools/dev/rtltest.c runs this file on the host against a pretend chip) */
#include "kernel.h"
static volatile u8 *R;                                                   /* the chip's registers */
static inline u8  r8 (u32 o){ return *(volatile u8 *)(R+o); }  static inline void w8 (u32 o, u8 v){ *(volatile u8 *)(R+o)=v; }
static inline u16 r16(u32 o){ return *(volatile u16*)(R+o); }  static inline void w16(u32 o, u16 v){ *(volatile u16*)(R+o)=v; }
static inline u32 r32(u32 o){ return *(volatile u32*)(R+o); }  static inline void w32(u32 o, u32 v){ *(volatile u32*)(R+o)=v; }
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); outl(0xCFC,v); }
static void udelay(u32 us){ while(us--) inb(0x80); }                      /* (about 1 us each; works with interrupts off) */
#define barrier() __asm__ volatile("mfence":::"memory")
#endif
/* Realtek RTL8168/8111 (gigabit) and 8101/8136 (100 Mbit) network cards, polled: the cable port of most laptops and desktops that do
   not have an Intel one. The register sequences follow Linux's r8169 driver, which is where the undocumented ones are known from.
   There are dozens of revisions, told apart by the "XID" in the TxConfig register. What matters here:
     - evl: from the 8168E-VL on: transmit settings, and the management firmware's "out of band" mode has to be ended;
     - gen_g: from the 8168G on: the PHY is reached another way, and receiving stays gated off until the driver opens the gate.
   The PHY patches ("firmware") Linux loads are not needed for a link: they tune signal quality and power use. */
enum { MAC0=0, MAR0=8, TxDesc=0x20, ChipCmd=0x37, TxPoll=0x38, IntrMask=0x3C, IntrStatus=0x3E, TxConfig=0x40, RxConfig=0x44, Cfg9346=0x50, Config2=0x53,
       Config3=0x54, Config5=0x56, PHYAR=0x60, PMCH=0x6F, PHYstatus=0x6C, ERIDR=0x70, ERIAR=0x74, OCPDR=0xB0, GPHY_OCP=0xB8, DLLPR=0xD0, MCU=0xD3, RxMaxSize=0xDA,
       CPlusCmd=0xE0, IntrMitigate=0xE2, RxDesc=0xE4, MaxTxPacketSize=0xEC, MISC=0xF0, MISC_1=0xF2 };
#define OWN  (1u<<31)
#define LAST (1u<<30)                                                    /* the ring's last descriptor */
#define FS   (1u<<29)
#define LS   (1u<<28)
#define NRX 128
#define NTX 32
#define BUFSZ 2048
struct rtd { volatile u32 opts1, opts2; u64 addr; };
static struct rtd *rx, *tx; static u8 *rxbuf, *txbuf; static u32 rx_cur, tx_cur; static int ok, evl, gen_g; static u32 xid, n_rx, n_tx, n_bad, n_restart;

/* ---- the chip's side doors: ERI registers, MAC OCP registers and the PHY ---- */
static int wait32(u32 reg, u32 bit, int set){ for(int i=0;i<2000;i++){ if(!!(r32(reg)&bit)==set) return 1; udelay(5); } return 0; }
static void eri_w(u32 a, u32 mask, u32 v){ w32(ERIDR,v); w32(ERIAR,0x80000000u|(mask<<12)|a); wait32(ERIAR,0x80000000u,0); }
static u32 eri_r(u32 a){ w32(ERIAR,(0xFu<<12)|a); return wait32(ERIAR,0x80000000u,1)? r32(ERIDR) : 0xFFFFFFFFu; }
static void eri_mod(u32 a, u32 clear, u32 set){ eri_w(a,0xF,(eri_r(a)&~clear)|set); }
static void mac_ocp_w(u32 reg, u32 v){ w32(OCPDR,0x80000000u|(reg<<15)|v); }
static u32 mac_ocp_r(u32 reg){ w32(OCPDR,reg<<15); return r32(OCPDR)&0xFFFF; }
static void mac_ocp_mod(u32 reg, u32 clear, u32 set){ mac_ocp_w(reg,(mac_ocp_r(reg)&~clear)|set); }
static void phy_w(u32 reg, u32 v){
  if(gen_g){ w32(GPHY_OCP,0x80000000u|((0xA400+reg*2)<<15)|v); wait32(GPHY_OCP,0x80000000u,0); }
  else { w32(PHYAR,0x80000000u|(reg<<16)|v); wait32(PHYAR,0x80000000u,0); udelay(20); }
}
static u32 phy_r(u32 reg){
  u32 v=0xFFFF;
  if(gen_g){ w32(GPHY_OCP,(0xA400+reg*2)<<15); if(wait32(GPHY_OCP,0x80000000u,1)) v=r32(GPHY_OCP)&0xFFFF; }
  else { w32(PHYAR,reg<<16); if(wait32(PHYAR,0x80000000u,1)) v=r32(PHYAR)&0xFFFF; udelay(20); }
  return v;
}

/* ---- start (and restart, when it hangs) ---- */
static void rings_reset(void){
  for(u32 i=0;i<NTX;i++){ tx[i].opts2=0; tx[i].addr=(u64)(txbuf+i*BUFSZ); tx[i].opts1= i==NTX-1? LAST : 0; }
  for(u32 i=0;i<NRX;i++){ rx[i].opts2=0; rx[i].addr=(u64)(rxbuf+i*BUFSZ); barrier(); rx[i].opts1=OWN|(i==NRX-1? LAST : 0)|BUFSZ; }
  rx_cur=tx_cur=0; barrier();
}
static int chip_start(void){
  w16(IntrMask,0); w16(IntrStatus,0xFFFF);                                /* polled: no interrupts */
  if(gen_g){ w32(MISC,r32(MISC)|(1u<<19)); udelay(2000); }                 /* close the receive gate while things change */
  w8(ChipCmd,0x10); int i=0; for(;i<2000 && (r8(ChipCmd)&0x10);i++) udelay(10);
  if(i==2000){ kdbg("  [rtl!] the chip does not come out of reset\n"); return 0; }
  if(evl) w8(MCU,r8(MCU)&~0x80);                                          /* the packet buffer is ours now, not the management firmware's */
  if(gen_g){
    mac_ocp_mod(0xE8DE,1u<<14,0); for(i=0;i<50 && !(r8(MCU)&2);i++) udelay(100);
    mac_ocp_mod(0xE8DE,0,1u<<15); for(i=0;i<50 && !(r8(MCU)&2);i++) udelay(100);
  }
  w8(Cfg9346,0xC0);                                                       /* unlock the configuration registers */
  if(evl){ w8(Config2,r8(Config2)&~0x80); w8(Config5,r8(Config5)&~1); }    /* no clock request, no link power saving: polled cards stall in it */
  w16(CPlusCmd,r16(CPlusCmd)&0x2003);                                     /* no VLAN or checksum handling */
  w8(MaxTxPacketSize,evl? 0x27 : 0x3F);
  if(evl){                                                                /* FIFO sizes, pause thresholds, packet filter */
    int rs= gen_g? 0x08 : 0x10;
    eri_w(0xC8,0xF,((u32)rs<<16)|2); eri_w(0xE8,0xF,(0x10u<<16)|6);
    if(gen_g){ eri_w(0xCC,1,0x38); eri_w(0xD0,1,0x48); } else { eri_w(0xCC,0xF,0x50); eri_w(0xD0,0xF,0x60); }
    eri_mod(0xDC,1,0); eri_mod(0xDC,0,1);
    if(gen_g){ if(xid==0x541 || xid==0x6C0){ eri_mod(0xDC,0,0x1C); eri_w(0x5F0,3,0x4F87); } else eri_w(0x2F8,3,0x1D8F); }
    eri_w(0xC0,3,0); eri_w(0xB8,gen_g? 3 : 0xF,0);
    if(gen_g){ eri_mod(0x1B0,1u<<12,0); w8(Config3,r8(Config3)&~2); }
    if(xid==0x541 || xid==0x6C0){                                         /* 8168H */
      w8(DLLPR,r8(DLLPR)&~0xC0); w8(MISC_1,r8(MISC_1)&~0x40);
      mac_ocp_mod(0xE056,0xF0,0x70); mac_ocp_mod(0xE052,0x6000,0x8008); mac_ocp_mod(0xE0D6,0x1FF,0x17F); mac_ocp_mod(0xD420,0xFFF,0x47F);
      mac_ocp_w(0xE63E,1); mac_ocp_w(0xE63E,0); mac_ocp_w(0xC094,0); mac_ocp_w(0xC09E,0); }
  }
  w16(IntrMitigate,0);
  rings_reset();
  w16(RxMaxSize,BUFSZ-8);                                                 /* longer frames are flagged as errors, never split over two buffers */
  w32(TxDesc+4,(u32)((u64)tx>>32)); w32(TxDesc,(u32)(u64)tx);
  w32(RxDesc+4,(u32)((u64)rx>>32)); w32(RxDesc,(u32)(u64)rx);
  w8(Cfg9346,0);
  if(gen_g) w32(MISC,r32(MISC)&~(1u<<19));                                 /* open the receive gate */
  (void)r8(ChipCmd); w8(ChipCmd,0x0C);                                    /* transmitter and receiver on: only then do the next two registers stick */
  { u32 rc=7u<<8;                                                         /* DMA bursts of any length */
    u32 fam=xid&0x7C8;
    if(gen_g) rc|=(1u<<15)|(1u<<14)|(1u<<11);
    else if(fam==0x3C0 || fam==0x3C8 || fam==0x2C8 || fam==0x480 || fam==0x488) rc|=(1u<<15)|(1u<<14);
    else if(fam==0x380 || fam==0x340) rc|=7u<<13;
    else rc|=1u<<15;
    w32(RxConfig,rc); }
  w32(TxConfig,(3u<<24)|(7u<<8)|(evl? 1u<<7 : 0));
  w32(MAR0,0); w32(MAR0+4,0);                                             /* no multicast */
  w32(RxConfig,(r32(RxConfig)&~0x3Fu)|0x0A);                              /* our address and broadcasts */
  return 1;
}
static void phy_start(int gigabit){                                       /* power it up and negotiate every speed (Windows leaves it at 10 Mbit for wake-on-LAN) */
  w8(PMCH,r8(PMCH)|0xC0);
  if(xid==0x4C0) eri_mod(0x1A8,0,0xFC000000u);
  if(!gen_g) phy_w(0x1F,0);                                               /* register page 0 */
  u32 c=phy_r(0); if(c==0xFFFF) kdbg("  [rtl!] the PHY does not answer\n");
  if(c&0x0800){ phy_w(0,c&~0x0800u&0xFFFF); udelay(20000); }
  phy_w(4,(phy_r(4)&~0x0C00u&0xFFFF)|0x01E1); if(gigabit) phy_w(9,phy_r(9)|0x0300);   /* 10/100 and 1000; no pause frames */
  phy_w(0,0x1200);                                                        /* negotiate, from the start */
}

int rtl_init(u8 mac[6]){
  int B=-1, D=0, F=0; u32 id=0;
  for(int b=0;b<256 && B<0;b++) for(int d=0;d<32 && B<0;d++){
    if((pci_rd((u8)b,(u8)d,0,0)&0xFFFF)==0xFFFF) continue;
    int nf=(pci_rd((u8)b,(u8)d,0,0x0C)>>16)&0x80? 8 : 1;
    for(int f=0;f<nf;f++){ id=pci_rd((u8)b,(u8)d,(u8)f,0); if((id&0xFFFF)!=0x10EC) continue;
      u32 dev=id>>16; if(dev==0x8168 || dev==0x8161 || dev==0x8136){ B=b; D=d; F=f; break; } } }
  if(B<0) return 0;
  u8 b=(u8)B, d=(u8)D, f=(u8)F;
  pci_wr(b,d,f,4,(pci_rd(b,d,f,4)&0xFFFF)|0x406);                         /* memory, bus master; legacy interrupt off */
  if((pci_rd(b,d,f,4)>>16)&0x10)                                          /* capabilities: full power (D0), PCI Express link power saving off */
    for(u32 c=pci_rd(b,d,f,0x34)&0xFC, n=0; c && n<32; n++){ u32 v=pci_rd(b,d,f,(u8)c);
      if((v&0xFF)==1){ u32 pm=pci_rd(b,d,f,(u8)(c+4)); if(pm&3){ pci_wr(b,d,f,(u8)(c+4),pm&0x7FFC); udelay(20000); } }
      if((v&0xFF)==0x10){ u32 lc=pci_rd(b,d,f,(u8)(c+0x10)); if(lc&3) pci_wr(b,d,f,(u8)(c+0x10),lc&0xFFFC); }
      c=(v>>8)&0xFC; }
  u64 base=0; for(u8 o=0x10;o<0x28 && !base;o=(u8)(o+4)){ u32 v=pci_rd(b,d,f,o); if(v&1) continue;   /* the first memory BAR (the I/O one comes before it) */
    int wide=(v&6)==4; base=(v&~0xFull)|(wide? (u64)pci_rd(b,d,f,(u8)(o+4))<<32 : 0); if(wide) o=(u8)(o+4); }
  if(!base){ kdbg("  [rtl!] no memory registers\n"); return 0; }
#ifndef RTL_HOST
  R=mm_map_dev(base,4096,0); if(!R) return 0;
#endif
  xid=(r32(TxConfig)>>20)&0x7CF;
  gen_g= xid==0x4C0||xid==0x4C1||xid==0x509||xid==0x5C8||xid==0x540||xid==0x541||xid==0x6C0||(xid>=0x500&&xid<=0x502)||xid==0x54A||xid==0x54B;
  evl= gen_g||(xid&0x7C8)==0x2C8||(xid&0x7C8)==0x480||(xid&0x7C8)==0x488;
  for(int i=0;i<6;i++) mac[i]=r8(MAC0+(u32)i);
  kdbg("  [rtl] 10ec:%04x at %02x:%02x.%d, chip %x%s, address %02x:%02x:%02x:%02x:%02x:%02x\n",id>>16,b,d,f,xid,gen_g? " (8168G or later)" : evl? " (8168E-VL/F)" : "",mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
  if(r32(TxConfig)==0xFFFFFFFFu || (mac[0]&1) || !(mac[0]|mac[1]|mac[2]|mac[3]|mac[4]|mac[5])){ kdbg("  [rtl!] the chip does not answer properly: not used\n"); return 0; }
  rx=kmalloc(sizeof(struct rtd)*NRX,256); tx=kmalloc(sizeof(struct rtd)*NTX,256); rxbuf=kmalloc(BUFSZ*NRX,4096); txbuf=kmalloc(BUFSZ*NTX,4096);
  if(!rx || !tx || !rxbuf || !txbuf) return 0;
  if(!chip_start()) return 0;
  phy_start(id>>16!=0x8136);
  ok=1; return 1;
}
int rtl_send(const void *frame, u32 len){
  if(!ok || len>1514 || !(r8(PHYstatus)&2)) return -1;                    /* no cable: nothing would ever leave */
  struct rtd *d=&tx[tx_cur];
  for(int i=0;i<20000 && (d->opts1&OWN);i++) udelay(1);
  if(d->opts1&OWN){ n_restart++; kdbg("  [rtl!] sending is stuck: restarting the chip\n"); chip_start(); return -1; }
  memcpy(txbuf+tx_cur*BUFSZ,frame,len); d->opts2=0; barrier();
  d->opts1=OWN|FS|LS|(tx_cur==NTX-1? LAST : 0)|len; barrier();
  tx_cur=(tx_cur+1)%NTX; n_tx++; w8(TxPoll,0x40); return 0;
}
void rtl_rx_done(void){
  struct rtd *d=&rx[rx_cur]; d->opts2=0; barrier(); d->opts1=OWN|(rx_cur==NRX-1? LAST : 0)|BUFSZ; rx_cur=(rx_cur+1)%NRX;
}
const u8 *rtl_rx(u32 *len){
  if(!ok) return 0;
  for(int n=0;n<NRX;n++){
    u32 s=rx[rx_cur].opts1; if(s&OWN) return 0;
    barrier(); u32 l=s&0x3FFF;
    if((s&(1u<<21)) || (s&(FS|LS))!=(FS|LS) || l<18 || l>BUFSZ){ n_bad++; rtl_rx_done(); continue; }   /* damaged */
    n_rx++; *len=l-4; return rxbuf+rx_cur*BUFSZ;                           /* without the checksum at the end */
  }
  return 0;
}
int rtl_link(void){ if(!ok) return 0; u8 s=r8(PHYstatus); return !(s&2)? 0 : s&0x10? 1000 : s&8? 100 : 10; }
void rtl_log_state(void){
  if(ok) kdbg("  [rtl] link %d Mbit (status %02x), %u frames received, %u sent, %u damaged, %u restarts; PHY %04x %04x, command %02x, events %04x\n",
              rtl_link(),r8(PHYstatus),n_rx,n_tx,n_bad,n_restart,phy_r(0),phy_r(1),r8(ChipCmd),r16(IntrStatus));
}
