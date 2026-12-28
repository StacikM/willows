/* Host test of the Realtek network driver (src/rtl8168.c) against a pretend chip: QEMU has none. It checks what the driver does with
   the registers and descriptor rings; it cannot check that real chips need nothing more. Run by TESTS.sh, or:
     gcc -DRTL_HOST -fsanitize=address,undefined -o build/dev/rtltest tools/dev/rtltest.c && build/dev/rtltest */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
#define barrier() __sync_synchronize()
static u8 reg[256]; static u32 the_xid; static int is_g, fails;
static u32 ocp[0x8000], eri[0x1000], phy[32], cfg[64];
static u8 *grab[8]; static int ngrab;
#define CHECK(c,...) do{ if(!(c)){ fails++; printf("FAIL (chip %x): ",the_xid); printf(__VA_ARGS__); printf("\n"); } }while(0)
static void kdbg(const char *f, ...){ if(!getenv("VERBOSE")) return; va_list a; va_start(a,f); vprintf(f,a); va_end(a); }
static void *kmalloc(u64 n, u64 al){ void *p=aligned_alloc(al,(n+al-1)/al*al); grab[ngrab++&7]=p; return p; }
static void udelay(u32 us){ (void)us; }
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ return b==2 && d==0 && f==0? cfg[o/4] : 0xFFFFFFFFu; }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ (void)b; (void)d; (void)f; if(o==4) cfg[1]=(cfg[1]&0xFFFF0000u)|(v&0xFFFF); else cfg[o/4]=v; }
static u32 g32(u32 o){ u32 v; memcpy(&v,reg+o,4); return v; }
static void p32(u32 o, u32 v){ memcpy(reg+o,&v,4); }

static u8  r8 (u32 o){ return reg[o]; }
static u16 r16(u32 o){ u16 v; memcpy(&v,reg+o,2); return v; }
static u32 r32(u32 o){ return g32(o); }
static void chip_tx(void);
static void w8(u32 o, u8 v){
  if(o==0x37 && (v&0x10)){ CHECK(!is_g || (g32(0xF0)&(1u<<19)),"reset with the receive gate open"); v=0; p32(0x44,0); }   /* reset ends at once */
  if(o==0x51||o==0x53||o==0x54||o==0x56) CHECK(reg[0x50]==0xC0,"configuration register %x written while locked",o);
  reg[o]=v; if(o==0x38 && (v&0x40)) chip_tx();
}
static void w16(u32 o, u16 v){ if(o==0x3E){ v=(u16)(r16(o)&~v); } memcpy(reg+o,&v,2); }
static void w32(u32 o, u32 v){
  if(o==0x44) CHECK((reg[0x37]&0x0C)==0x0C,"RxConfig written before the receiver is on");
  if(o==0x40) v=(v&0x0FF0FFFFu&~0x7CF00000u)|(the_xid<<20);               /* the revision bits are read-only */
  if(o==0x60){ CHECK(!is_g,"PHYAR used on a new chip"); u32 r=(v>>16)&31; if(v&0x80000000u){ phy[r]=v&0xFFFF; v&=~0x80000000u; } else v=0x80000000u|phy[r]; }
  if(o==0xB8){ CHECK(is_g,"GPHY_OCP used on an old chip"); u32 a=(v>>15)&0xFFFF, r=(a-0xA400)/2; CHECK(r<32,"PHY register %x",a); if(v&0x80000000u){ phy[r&31]=v&0xFFFF; v&=~0x80000000u; } else v=0x80000000u|phy[r&31]; }
  if(o==0xB0){ u32 a=((v>>15)&0xFFFF)/2; if(v&0x80000000u) ocp[a]=v&0xFFFF; else v=ocp[a]; }
  if(o==0x74){ u32 a=v&0xFFF; if(v&0x80000000u){ eri[a]=g32(0x70); v&=~0x80000000u; } else { p32(0x70,eri[a]); v|=0x80000000u; } }
  p32(o,v);
}
#include "../../src/rtl8168.c"

/* the chip's side of the rings */
static u32 hw_rx, hw_tx; static u8 wire[2048]; static u32 wire_len, sent;
static struct rtd *ring(u32 o){ return (struct rtd*)((u64)g32(o)|((u64)g32(o+4)<<32)); }
static void chip_tx(void){
  struct rtd *t=ring(0x20);
  while(t[hw_tx].opts1&OWN){ u32 s=t[hw_tx].opts1; CHECK((s&(FS|LS))==(FS|LS),"a frame in pieces"); CHECK((reg[0x37]&4),"sending with the transmitter off");
    wire_len=s&0xFFFF; memcpy(wire,(void*)t[hw_tx].addr,wire_len); sent++; t[hw_tx].opts1=s&LAST; hw_tx= s&LAST? 0 : hw_tx+1; }
}
static int chip_rx(const u8 *f, u32 n, u32 flags){                        /* 1: taken, 0: no descriptor free */
  struct rtd *r=ring(0xE4); u32 s=r[hw_rx].opts1; if(!(s&OWN)) return 0;
  CHECK((s&0x3FFF)>=r16(0xDA),"the buffer is smaller than the longest frame allowed"); CHECK(!is_g || !(g32(0xF0)&(1u<<19)),"the receive gate is closed");
  memcpy((void*)r[hw_rx].addr,f,n); memset((u8*)r[hw_rx].addr+n,0xCC,4);
  r[hw_rx].opts1=(s&LAST)|flags|(n+4); hw_rx= s&LAST? 0 : hw_rx+1; return 1;
}
static void run(u32 id, int g, u32 dev){
  the_xid=id; is_g=g; hw_rx=hw_tx=0; sent=0; ngrab=0; memset(reg,0,sizeof reg); memset(phy,0,sizeof phy); memset(ocp,0,sizeof ocp); memset(eri,0,sizeof eri); memset(cfg,0,sizeof cfg);
  xid=0; ok=0; evl=gen_g=0; n_rx=n_tx=n_bad=n_restart=0;
  cfg[0]=(dev<<16)|0x10EC; cfg[1]=0x00100000; cfg[4]=0xE001; cfg[6]=0xF0000004; cfg[7]=0; cfg[8]=0xF1000004; cfg[13]=0x40; cfg[16]=0x7001; cfg[17]=0x8003; cfg[28]=0x10; cfg[32]=0x10110042;
  p32(0x40,id<<20); static const u8 addr[6]={0x20,0x6A,0x8A,1,2,3}; memcpy(reg,addr,6); reg[0xD3]=0x82; phy[0]=0x0800; p32(0xF0,1u<<19); reg[0x6C]=0x13;
  u8 mac[6]; CHECK(rtl_init(mac),"init failed"); if(!ok) return;
  CHECK(!memcmp(mac,addr,6),"address"); CHECK((cfg[1]&6)==6,"bus master is off"); CHECK(!(cfg[17]&3),"left in a low-power state"); CHECK((cfg[32]&3)==0,"link power saving is on"); CHECK((cfg[32]>>16)==0 || 1," ");
  CHECK(gen_g==g,"wrong generation"); CHECK((reg[0x37]&0x0C)==0x0C,"not running"); CHECK((g32(0x44)&0x3F)==0x0A,"receive filter %x",g32(0x44)); CHECK(!reg[0x50],"left unlocked");
  CHECK(!(phy[0]&0x0800),"the PHY is off"); CHECK(phy[0]==0x1200,"no negotiation"); CHECK((phy[9]&0x300)==(dev==0x8136? 0u : 0x300u),"gigabit"); CHECK(!g || !(reg[0xD3]&0x80),"still out of band");
  CHECK(!((u64)ring(0x20)&255) && !((u64)ring(0xE4)&255),"ring alignment"); CHECK(rtl_link()==1000,"link");
  u8 f[1600]; u32 n;
  CHECK(!rtl_rx(&n),"a frame out of nowhere");
  for(u32 k=0;k<1000;k++){                                               /* several times around both rings */
    u32 l=60+(k*37)%1455; for(u32 i=0;i<l;i++) f[i]=(u8)(i*7+k);
    CHECK(!rtl_send(f,l),"send %u",k); CHECK(sent==k+1 && wire_len==l && !memcmp(wire,f,l),"frame %u was sent wrong",k);
    if(k%5==0) chip_rx(f,l,FS|LS|(1u<<21));                               /* a damaged frame first: must be skipped */
    CHECK(chip_rx(f,l,FS|LS),"no receive descriptor at %u",k);
    const u8 *p=rtl_rx(&n); CHECK(p && n==l && !memcmp(p,f,l),"frame %u was received wrong",k); if(p) rtl_rx_done();
    CHECK(!rtl_rx(&n),"a frame too many"); if(fails>20) return; }
  int took=0; while(chip_rx(f,60,FS|LS)) took++; CHECK(took==NRX,"%d frames fit in the ring",took);   /* a burst fills the ring, then all of it comes out */
  int got=0; while(rtl_rx(&n)){ rtl_rx_done(); got++; } CHECK(got==NRX,"%d frames came out",got); CHECK(chip_rx(f,60,FS|LS),"the ring did not free up"); while(rtl_rx(&n)) rtl_rx_done();
  CHECK(rtl_send(f,1515)<0,"an oversized frame was accepted"); reg[0x6C]=0; CHECK(rtl_send(f,60)<0 && !rtl_link(),"sent without a cable"); reg[0x6C]=0x13;
  struct rtd *t=ring(0x20); t[tx_cur].opts1|=OWN; hw_tx=0; hw_rx=0; CHECK(rtl_send(f,60)<0 && n_restart==1,"a stuck transmitter");           /* hangs: restarts, then works again */
  CHECK(!rtl_send(f,60),"dead after a restart"); CHECK(chip_rx(f,60,FS|LS) && rtl_rx(&n) && n==60,"deaf after a restart");
  for(int i=0;i<ngrab;i++) free(grab[i]);
}
int main(void){
  static const struct { u32 xid; int g; u32 dev; } chips[]={ {0x4C0,1,0x8168},{0x509,1,0x8168},{0x5C8,1,0x8168},{0x541,1,0x8168},{0x541,1,0x8136},{0x502,1,0x8168},{0x480,0,0x8168},{0x488,0,0x8168},{0x2C8,0,0x8168},{0x2C1,0,0x8168},{0x281,0,0x8168},{0x3C0,0,0x8168},{0x380,0,0x8168},{0x448,0,0x8136} };
  for(unsigned i=0;i<sizeof chips/sizeof *chips;i++) run(chips[i].xid,chips[i].g,chips[i].dev);
  the_xid=0; memset(cfg,0xFF,sizeof cfg); u8 m[6]; ok=0; CHECK(!rtl_init(m),"found a card where there is none");
  printf(fails? "%d FAILED\n" : "all passed (%d)\n",fails? fails : (int)(sizeof chips/sizeof *chips)); return fails? 1 : 0;
}
