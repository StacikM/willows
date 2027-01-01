/* Host test of the Intel network driver (src/e1000.c) for the ports in Intel's chipsets (ICH9, ICH10) against a pretend one: QEMU only has the
   separate cards. It checks what the driver does with the registers, the firmware's lock, the PHY and the descriptor rings; it cannot
   check that real chips need nothing more. Run by TESTS.sh, or:
     gcc -DE1000_HOST -fsanitize=address,undefined -o build/dev/e1000test tools/dev/e1000test.c && build/dev/e1000test */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t i32;
#define barrier() __sync_synchronize()
static u32 reg[0x20000/4], cfg[64], ticks; static u16 phy[32]; static u8 *grab[8]; static int ngrab, fails, phy_addr, fw_holds, flash_ok, resets, autoneg, was_reset; static const char *what="";
#define CHECK(c,...) do{ if(!(c)){ fails++; printf("FAIL (%s): ",what); printf(__VA_ARGS__); printf("\n"); } }while(0)
static void kdbg(const char *f, ...){ if(!getenv("VERBOSE")) return; va_list a; va_start(a,f); vprintf(f,a); va_end(a); }
static void *kmalloc(u64 n, u64 al){ void *p=aligned_alloc(al,(n+al-1)/al*al); grab[ngrab++&7]=p; return p; }
static void wait_ms(u32 ms){ ticks+=ms; }
static void udelay(u32 us){ static u32 part; part+=us; ticks+=part/1000; part%=1000; }
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ return b==0 && d==0x19 && f==0? cfg[o/4] : 0xFFFFFFFFu; }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ (void)b; (void)d; (void)f; cfg[o/4]=v; }
#define R(o) reg[(o)/4]
static const u8 addr[6]={0x00,0x1C,0xC0,0x12,0x34,0x56};
static u64 ring(u32 o){ return R(o)|(u64)R(o+4)<<32; }
static u8 wire[2048]; static u32 wire_len, sent;
static void chip_tx(void);
static u32 rd(u32 o){
  CHECK(o<0x20000 && !(o&3),"register %x",o);
  if(o==0x14) CHECK(0,"asked for an EEPROM, which this chip does not have");
  if(o==0xF00 && fw_holds>0){ fw_holds--; return R(o)&~0x20u; }            /* the firmware has the lock: ours shows once it has let go */
  return R(o);
}
static void wr(u32 o, u32 v){
  CHECK(o<0x20000 && !(o&3),"register %x",o); int locked=(R(0xF00)>>5)&1;
  locked=locked && !fw_holds;
  if(o==0 && (v&(1u<<26))){ CHECK(locked,"reset without the lock"); CHECK(!(R(0x100)&2) && !(R(0x400)&2),"reset with the rings running"); resets++; was_reset=1;
    u32 st=R(8); memset(reg,0,sizeof reg); R(8)=(st&0xC2)|(1u<<9); R(0xF10)=2; if(flash_ok){ memcpy(&R(0x5400),addr,4); R(0x5404)=0x80000000u|addr[4]|addr[5]<<8; } return; }
  if(o==0x20){ CHECK(locked,"the PHY was used without the lock"); int a=(v>>21)&31, r=(v>>16)&31; if(a!=phy_addr){ R(o)=v|(1u<<28)|(1u<<30); return; }
    if(v&0x04000000u){ phy[r]=v; if(!r && (v&0x0200)){ autoneg++; phy[0]&=~0x0200; if(!(v&0x0C00)) R(8)=(R(8)&~0xC0u)|0x82; } R(o)=v|(1u<<28); } else R(o)=(v&0xFFFF0000u)|(1u<<28)|phy[r]; return; }
  if(o>=0x5200 && o<0x5400) CHECK(o<0x5280,"multicast table: this chip has 32 words");
  if(o==0x2818 && was_reset) CHECK(v<R(0x2808)/16,"receive tail %u",v);
  R(o)=v; if(o==0x3818) chip_tx();
}
#include "../../src/e1000.c"
static u32 hw_rx;
static void chip_tx(void){
  struct txd *t=(struct txd*)ring(0x3800); u32 n=R(0x3808)/16; if(!(R(0x400)&2)){ CHECK(R(0x3818)==0,"sending with the transmitter off"); return; }
  while(R(0x3810)!=R(0x3818)){ struct txd *d=&t[R(0x3810)]; CHECK((d->cmd&0x0B)==0x0B,"descriptor command %x",d->cmd); CHECK(!d->status,"descriptor sent twice");
    wire_len=d->len; memcpy(wire,(void*)d->addr,wire_len); sent++; d->status=1; R(0x3810)=(R(0x3810)+1)%n; }
}
static int chip_rx(const u8 *f, u32 n){                                  /* 1: taken, 0: no descriptor free */
  struct rxd *r=(struct rxd*)ring(0x2800); if(!(R(0x100)&2) || hw_rx==R(0x2818)) return 0;
  CHECK(!r[hw_rx].status,"a descriptor that was not given back is used"); memcpy((void*)r[hw_rx].addr,f,n); r[hw_rx].len=n; r[hw_rx].status=3; hw_rx=(hw_rx+1)%(R(0x2808)/16); return 1;
}
static void start(const char *name, u32 dev, int at){
  what=name; memset(reg,0,sizeof reg); memset(phy,0,sizeof phy); memset(cfg,0,sizeof cfg); cfg[0]=dev<<16|0x8086; cfg[4]=0xF0000000; phy_addr=at; phy[0]=0x1140; phy[1]=0x796D; phy[2]=0x0141; phy[3]=0x0CB0;
  fw_holds=0; flash_ok=1; resets=autoneg=was_reset=0; sent=0; hw_rx=0; R(8)=0x82; memcpy(&R(0x5400),addr,4); R(0x5404)=0x80000000u|addr[4]|addr[5]<<8;
}
static void done(void){ for(int i=0;i<ngrab;i++) free(grab[i]); ngrab=0; }
static void run(const char *name, u32 dev, int at){
  start(name,dev,at); u8 mac[6]; CHECK(e1000_init(mac),"init failed"); if(!ok) return;
  CHECK(!memcmp(mac,addr,6),"address"); CHECK((cfg[1]&6)==6,"bus master is off"); CHECK(resets==1,"%d resets",resets); CHECK(!(R(0xF00)&0x20),"the lock was kept");
  CHECK((R(0)&0x60)==0x60 && !(R(0)&0x1808),"CTRL %x",R(0)); CHECK(R(0x3828)==0x0141001F,"TXDCTL %x",R(0x3828)); CHECK((R(0x3840)&0x0D800000)==0x0D800000,"TARC0"); CHECK((R(0x3940)&0x55000000)==0x55000000,"TARC1");
  CHECK((R(0x5008)&0xC0)==0xC0,"RFCTL"); CHECK(!(R(0xF10)&2),"left in low-power speed"); CHECK(!(ring(0x2800)&127) && !(ring(0x3800)&127),"ring alignment"); CHECK(!autoneg,"a link that was up was dropped"); CHECK(e1000_link()==1000,"link");
  u8 f[1600]; u32 n; CHECK(!e1000_rx(&n),"a frame out of nowhere");
  for(u32 k=0;k<1000;k++){                                               /* many times around both rings */
    u32 l=60+(k*37)%1455; for(u32 i=0;i<l;i++) f[i]=(u8)(i*7+k);
    CHECK(!e1000_send(f,l),"send %u",k); CHECK(sent==k+1 && wire_len==l && !memcmp(wire,f,l),"frame %u was sent wrong",k); CHECK(chip_rx(f,l),"no receive descriptor at %u",k);
    const u8 *p=e1000_rx(&n); CHECK(p && n==l && !memcmp(p,f,l),"frame %u was received wrong",k); if(p) e1000_rx_done(); CHECK(!e1000_rx(&n),"a frame too many"); if(fails>20) return; }
  int took=0; while(chip_rx(f,60)) took++; CHECK(took>=NRX-2,"%d frames fit in the ring",took); int got=0; while(e1000_rx(&n)){ e1000_rx_done(); got++; } CHECK(got==took,"%d of %d frames came out",got,took);
  CHECK(chip_rx(f,60) && e1000_rx(&n),"the ring did not free up"); CHECK(e1000_send(f,1515)<0,"an oversized frame was accepted"); e1000_log_state(); CHECK(!(R(0xF00)&0x20),"the log kept the lock"); done();
}
int main(void){
  u8 m[6];
  run("ICH10 82567LM",0x10CC,1); run("ICH10 82567LF",0x10CD,2); run("ICH9 82566",0x10BD,1);
  start("firmware busy",0x10CC,1); fw_holds=500; CHECK(e1000_init(m) && !(R(0xF00)&0x20) && resets==1 && phy_at==1,"init"); done();
  start("sleeping PHY",0x10CC,1); phy[0]=0x1940; R(8)=0; CHECK(e1000_init(m) && autoneg==1 && phy[0]==0x1000 && e1000_link()==1000,"not woken: %04x",phy[0]); done();
  start("address only from the firmware",0x10CC,1); flash_ok=0; CHECK(e1000_init(m) && !memcmp(m,addr,6) && R(0x5404)>>31,"address"); done();
  start("no address",0x10CC,1); flash_ok=0; R(0x5404)=0; CHECK(!e1000_init(m),"a card without an address was taken"); done();
  start("no cable",0x10CC,1); R(8)=0; CHECK(e1000_init(m) && !e1000_link(),"link"); phy_addr=9; int a=autoneg; for(int i=0;i<300;i++){ ticks+=500; e1000_link(); } CHECK(autoneg==a && !(R(0xF00)&0x20),"lock"); done();
  start("no PHY",0x10CC,9); CHECK(e1000_init(m),"init"); done();
  start("none",0x1234,1); CHECK(!e1000_init(m),"found a card where there is none");
  printf(fails? "%d FAILED\n" : "all passed\n",fails); return fails? 1 : 0;
}
