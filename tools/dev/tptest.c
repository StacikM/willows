/* Host test of the touchpad driver (src/touchpad.c) against pretend Synaptics and Elan pads and a plain mouse: QEMU has only the mouse.
   It checks the commands, the packet decoding and what finger movements turn into; not that real pads behave the same. Run by
   TESTS.sh, or:
     gcc -DTP_HOST -fsanitize=address,undefined -o build/dev/tptest tools/dev/tptest.c && build/dev/tptest   (VERBOSE=1: the log) */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
static volatile u32 ticks=1000; static int gfx_ok=1; static u32 gfx_w=1366;
static int fails; static const char *what="";
#define CHECK(c,...) do{ if(!(c)){ fails++; printf("FAIL (%s, line %d): ",what,__LINE__); printf(__VA_ARGS__); printf("\n"); } }while(0)
static void kdbg(const char *f, ...){ if(!getenv("VERBOSE")) return; va_list a; va_start(a,f); vprintf(f,a); va_end(a); }
static void udelay(u32 us){ (void)us; }
static int px, py, wheel, buttons, downs[3], ups[3];
static void mouse_motion(int dx, int dy, int b, int z){
  for(int i=0;i<3;i++){ int m=1<<i; if((b&m) && !(buttons&m)) downs[i]++; if(!(b&m) && (buttons&m)) ups[i]++; }
  px+=dx; py+=dy; wheel+=z; buttons=b;
}
static int fine; static void mouse_scroll(int d){ fine+=d; wheel=fine/120; }
static void ps2_aux_write(u8 b); static int ps2_aux_read(void);
#include "../../src/touchpad.c"

/* ---------- the pretend device: a PS/2 mouse with the hidden commands of each make ---------- */
enum { MOUSE, SYN, SYN_CLICK, ELAN2, ELAN3, ELAN4, ELAN4_BTN, ELAN4_CRC, NKIND };
static const char *names[]={"plain mouse","Synaptics with buttons","Synaptics clickpad","Elan v2","Elan v3","Elan v4 clickpad","Elan v4 with buttons","Elan v4, other check bits"};
static int kind; static u8 q[64]; static int qh, qt; static int want; static u8 res[4]; static int nres, e6, absolute, agm_on;
static u8 f8[8]; static int nf8, f8wait;
static void put(u8 v){ q[qh++&63]=v; }
static int ps2_aux_read(void){ return qh==qt? -1 : q[qt++&63]; }
static u32 elan_fw(void){ return kind==ELAN2? 0x040216 : kind==ELAN3? 0x450f01 : kind==ELAN4? 0x461f02 : kind==ELAN4_BTN? 0x580f00 : 0x361f04|0x4000; }
static void three(u8 a, u8 b, u8 c){ put(a); put(b); put(c); }
static void status(void){
  int v= nres==4? (res[0]<<6)|(res[1]<<4)|(res[2]<<2)|res[3] : -1;
  if(kind==MOUSE){ three(e6>=3? 0x00 : 0x00,3,100); return; }
  if(kind==SYN || kind==SYN_CLICK){
    if(v==0x00) three(0x02,0x47,0x18);                                    /* firmware 8.2 */
    else if(v==0x03) three(0x01,0xA0,0xB1);
    else if(v==0x02) three(0xD0,0x51,0x23);                               /* extended; five more queries */
    else if(v==0x0C) three(kind==SYN_CLICK? 0x1A : 0x0A,kind==SYN_CLICK? 0x08 : 0x00,0);
    else if(v==0x08) three(41,0x80,69);
    else if(v==0x0D) three(5700>>5,((5700&31)>>1)|(((4700&31)>>1)<<4),4700>>5);
    else three(0,0,0);
    return;
  }
  if(e6>=3 && nres!=4){ three(0x3C,0x03,0xC8); return; }
  int c= nf8? f8[nf8-1] : v; u32 fw=elan_fw();
  if(nf8>=2){ three(0x54,0x54,0); return; }                               /* a register */
  if(c==1) three(fw>>16,(u8)(fw>>8),(u8)fw);
  else if(c==2) three(0x15,16,10);
  else if(c==3) three(0x01,0x12,0x34);
  else if(c==0) three(0x7B,0xB8,0x0A);                                    /* 2..: x to 0xBB8 = 3000, y to 0x70A = 1802 */
  else if(c==4) three(0,0x00,0);
  else three(0,0,0);
}
static void ps2_aux_write(u8 b){
  put(0xFA);
  if(f8wait){ f8wait=0; if(nf8<8) f8[nf8++]=b; return; }
  if(want==0xE8){ want=0; if(nres<4) res[nres++]=b; else { memmove(res,res+1,3); res[3]=b; } return; }
  if(want==0xF3){ want=0;
    int v= nres==4? (res[0]<<6)|(res[1]<<4)|(res[2]<<2)|res[3] : -1;
    if((kind==SYN||kind==SYN_CLICK) && b==0x14 && v>=0) absolute=v;
    if((kind==SYN||kind==SYN_CLICK) && b==0xC8 && v==3) agm_on=1;
    nres=0; e6=0; return; }
  if(b==0xE6){
    if(nf8){                                                              /* ends a register write */
      if(kind==ELAN4||kind==ELAN4_BTN||kind==ELAN4_CRC){ if(nf8==4 && !f8[0] && f8[1]==7 && !f8[2] && f8[3]==1) absolute=1; }
      else if(kind==ELAN3){ if(nf8==3 && !f8[0] && f8[1]==0x10 && f8[2]==0x0B) absolute=1; }
      else if(kind==ELAN2){ if(nf8==3 && f8[0]==0x11 && f8[1]==0x10 && f8[2]==0x54) absolute=1; }
      nf8=0; }
    e6++; nres=0; return; }
  if(b==0xE8||b==0xF3){ want=b; return; }
  if(b==0xF8){ if(kind==MOUSE){ qt=qh-1; q[qt&63]=0xFE; return; } f8wait=1; return; }
  if(b==0xE9){ status(); nres=0; e6=0; nf8=0; return; }
  if(b==0xFF){ put(0xAA); put(0x00); absolute=0; agm_on=0; }
  if(b==0xFF||b==0xF6||b==0xF5||b==0xF4){ nres=0; e6=0; nf8=0; if(b==0xF6) absolute=0; }
}

/* ---------- fingers (mm from the top left) to packets of each make ---------- */
struct f { double x, y; };
static void send(const u8 *b){ for(int i=0;i<6;i++) tp_byte(b[i]); }
static int rawx(double mm){ return kind==SYN||kind==SYN_CLICK? 1472+(int)(mm*41) : (int)(mm*x_res); }
static int rawy(double mm){ return kind==SYN||kind==SYN_CLICK? 4700-(int)(mm*69) : y_max-(int)(mm*y_res); }
static int was_n;
static void packet(int n, const struct f *f, int press){                  /* press: bit 0 the pad or its left button, bit 1 the right button */
  u8 b[6]={0};
  if(kind==SYN||kind==SYN_CLICK){
    int w= n>=3? 1 : n==2? 0 : 5, two=n>=2 && agm_on;
    int lo= kind==SYN? press&3 : 0, mid= kind==SYN_CLICK && press? 1 : 0;
    for(int k=two? 1 : 0;k>=0;k--){
      int x=n? rawx(f[k].x) : 0, y=n? rawy(f[k].y) : 0;
      if(k==1){ x/=2; y/=2; w=2; }
      b[0]=0x80|((w&12)<<2)|((w&2)<<1)|lo; b[3]=0xC0|((w&1)<<2)|(u8)(lo^mid);
      if(k==1){ b[1]=(u8)x; b[2]=(u8)y; b[4]=((x>>8)&15)|(((y>>8)&15)<<4); b[5]=0x10|10; b[3]|=0x10; w= n>=3? 1 : 0; }
      else { b[1]=((x>>8)&15)|(((y>>8)&15)<<4); b[2]=n? 60 : 0; b[3]|=((x>>8)&0x10)|((y>>7)&0x20); b[4]=(u8)x; b[5]=(u8)y; }
      send(b);
    }
  } else if(kind==ELAN2){
    b[0]=(u8)(n<<6)|0x04|press; b[3]=0x02;
    if(n==2){ int x=rawx(f[0].x)>>2, y=rawy(f[0].y)>>2, X=rawx(f[1].x)>>2, Y=rawy(f[1].y)>>2;
      b[0]|=((x>>4)&0x10)|((y>>3)&0x20); b[1]=x; b[2]=y; b[3]|=((X>>4)&0x10)|((Y>>3)&0x20); b[4]=X; b[5]=Y; }
    else if(n){ int x=rawx(f[0].x), y=rawy(f[0].y); b[1]=(x>>8)|0x30; b[2]=x; b[4]=(y>>8)|0x30; b[5]=y; }
    send(b);
  } else if(kind==ELAN3){
    for(int k=0;k<(n==2? 2 : 1);k++){ int x=n? rawx(f[k].x) : 0, y=n? rawy(f[k].y) : 0;
      b[0]=(u8)(n<<6)|(k? 0x0C : 0x04)|press; b[3]=k? 0x0C : 0x02; b[1]=(x>>8)|0x30; b[2]=x; b[4]=(y>>8)|0x30; b[5]=y; send(b); }
  } else {
    static struct f old[5]; u8 c3= kind==ELAN4_CRC? 0x00 : 0x10;
    if(n!=was_n){ b[0]=press; b[1]=(1<<n)-1; b[3]=c3; send(b); }           /* status, then where each finger is */
    if(n!=was_n) for(int i=0;i<n;i++){ int x=rawx(f[i].x), y=rawy(f[i].y);
      b[0]=0x50&0xF0; b[0]=0x50|press; b[1]=(x>>8)|0x30; b[2]=x; b[3]=c3|1|((i+1)<<5); b[4]=(y>>8)|0x30; b[5]=y; send(b); old[i]=f[i]; }
    else if(n){                                                           /* then only movements, two fingers a packet */
      int dx[2]={0}, dy[2]={0}; for(int i=0;i<n&&i<2;i++){ dx[i]=rawx(f[i].x)-rawx(old[i].x); dy[i]=rawy(f[i].y)-rawy(old[i].y); old[i]=f[i]; }
      int big=0; for(int i=0;i<2;i++) if(abs(dx[i])>127||abs(dy[i])>127) big=1;
      if(big) for(int i=0;i<2;i++){ dx[i]/=5; dy[i]/=5; }
      b[0]=(1<<5)|(big? 0x10 : 0)|press; b[1]=(u8)dx[0]; b[2]=(u8)dy[0]; b[3]=c3|2|(n>1? 2<<5 : 0); b[4]=(u8)dx[1]; b[5]=(u8)dy[1]; send(b); }
  }
  was_n=n;
}
static void run(int ms){ while(ms--){ ticks++; tp_tick(); } }
static void frame(int n, struct f a, struct f b, int press){ struct f f[3]={a,b,{50,30}}; packet(n,f,press); run(12); }
static void lift(void){ frame(0,(struct f){0,0},(struct f){0,0},0); }
static void slide(int n, struct f a, struct f b, double dx1, double dy1, double dx2, double dy2, int steps, int press){
  for(int i=0;i<=steps;i++){ double t=(double)i/steps; frame(n,(struct f){a.x+dx1*t,a.y+dy1*t},(struct f){b.x+dx2*t,b.y+dy2*t},press); }
}
static void clear(void){ run(3000); px=py=wheel=fine=0; memset(downs,0,sizeof downs); memset(ups,0,sizeof ups); CHECK(!buttons,"a button is still held (%d)",buttons); }
static const struct f O={0,0}, M={40,25}, N={55,25};
static void tapn(int n){ frame(n,M,N,0); frame(n,M,N,0); frame(n,M,N,0); lift(); }

static void test(int k){
  kind=k; what=names[k]; qh=qt=0; want=nres=e6=absolute=agm_on=nf8=f8wait=was_n=0; memset(&g,0,sizeof g); tap=0; sent=0; buttons=0; typed_at=0; packets=bad=0;
  int r=tp_init();
  if(k==MOUSE){ CHECK(!r,"taken for a touchpad"); return; }
  CHECK(r,"not recognised"); if(!r) return;
  CHECK(absolute,"finger positions were not turned on");
  if(k==SYN||k==SYN_CLICK) CHECK((absolute&0xC1)==0xC1 && agm_on,"mode %x",absolute);
  CHECK(pad_w>3000 && pad_w<20000 && pad_h>2000 && pad_h<15000,"size %d x %d",pad_w,pad_h);
  int isclick= k==SYN_CLICK||k==ELAN4||k==ELAN4_CRC; CHECK(!!clickpad==isclick,"clickpad %d",clickpad);
  double H=pad_h/100.0, W=pad_w/100.0;

  clear(); slide(1,(struct f){20,20},O,30,0,0,0,40,0); lift(); int slow=px;   /* 30 mm in half a second */
  CHECK(slow>100 && slow<450 && abs(py)<4,"30 mm to the right moved the pointer %d,%d",px,py);
  CHECK(!downs[0]&&!downs[1]&&!wheel,"moving clicked or scrolled");
  clear(); slide(1,(struct f){20,20},O,30,0,0,0,8,0); lift(); CHECK(px>slow*3/2,"no acceleration: %d fast, %d slowly",px,slow);
  clear(); slide(1,(struct f){20,20},O,50,0,0,0,10,0); lift(); CHECK(px>550&&px<950,"a fast 50 mm swipe moved %d",px);      /* (Elan v4 counts in fives here) */
  clear(); slide(1,(struct f){30,15},O,0,15,0,0,30,0); lift(); CHECK(py>40 && abs(px)<4,"down moved %d,%d",px,py);
  int gone=px; frame(1,(struct f){60,10},O,0); frame(1,(struct f){60,10},O,0); CHECK(px==gone,"putting the finger down elsewhere moved the pointer"); lift();

  clear(); tapn(1); CHECK(buttons==1,"a tap did not click"); run(400); CHECK(downs[0]==1&&ups[0]==1&&!px&&!py,"a tap: %d clicks, moved %d,%d",downs[0],px,py);
  clear(); tapn(1); run(60); tapn(1); run(500); CHECK(downs[0]==2&&ups[0]==2,"a double tap: %d clicks",downs[0]);
  clear(); tapn(2); run(400); CHECK(downs[1]==1&&!downs[0]&&!wheel,"a two-finger tap: %d right, %d left",downs[1],downs[0]);
  clear(); tapn(1); run(60); slide(1,M,O,20,0,0,0,30,0); CHECK(buttons==1&&px>80&&downs[0]==1,"tap and drag: held %d, moved %d",buttons,px); lift(); run(50); CHECK(!buttons,"the drag did not end");
  clear(); for(int i=0;i<60;i++) frame(1,M,O,0); lift(); run(300); CHECK(!downs[0],"resting a finger clicked");
  clear(); tp_typed(); run(100); tapn(1); run(300); CHECK(!downs[0],"a palm while typing clicked");

  /* a finger that loses contact for a moment, and one that rests before it lifts (no rolling on) */
  clear(); slide(2,(struct f){40,8},(struct f){55,8},0,10,0,10,16,0); frame(1,(struct f){40,18},O,0); slide(2,(struct f){40,18},(struct f){55,18},0,10,0,10,16,0); lift(); frame(2,(struct f){40,29},(struct f){55,29},0); slide(2,(struct f){40,29},(struct f){55,29},0,6,0,6,10,0);
  for(int i=0;i<10;i++) frame(2,(struct f){40,35},(struct f){55,35},0);
  int still=fine; lift(); run(500); CHECK(still<=-500&&fine==still&&!px&&!py&&!downs[0]&&!downs[1],"scrolling with gaps: %d/120, then %d, moved %d,%d, clicks %d %d",still,fine,px,py,downs[0],downs[1]);
  /* a quick swipe rolls on, and touching the pad stops it */
  clear(); slide(2,(struct f){40,10},(struct f){55,10},0,25,0,25,12,0); int by=fine; lift(); run(1500); CHECK(fine<by-300,"no rolling on: %d, then %d",by,fine);
  int end=fine; run(2000); CHECK(fine==end,"it never stops rolling");
  clear(); slide(2,(struct f){40,10},(struct f){55,10},0,25,0,25,12,0); lift(); run(50); frame(1,M,O,0); by=fine; lift(); run(500); CHECK(fine==by&&!downs[0],"a touch did not stop the rolling, or clicked");
  clear(); slide(2,(struct f){40,H-10},(struct f){55,H-10},0,-25,0,-25,40,0);
  CHECK(wheel>=3&&wheel<=6,"two fingers up: wheel %d",wheel); lift(); run(300);
  CHECK(wheel>=3&&wheel<=11&&!px&&!py&&!downs[0]&&!downs[1],"two fingers up: wheel %d, moved %d,%d, clicks %d %d",wheel,px,py,downs[0],downs[1]);
  clear(); slide(2,(struct f){40,5},(struct f){55,5},0,25,0,25,40,0); lift(); CHECK(wheel<=-3&&wheel>=-6&&!px&&!py,"two fingers down: wheel %d",wheel);
  clear(); slide(2,(struct f){40,5},(struct f){55,5},0,20,0,20,30,0); frame(1,(struct f){55,25},O,0); frame(1,(struct f){55,25},O,0); lift(); run(300);
  CHECK(!px&&!py&&!downs[0]&&!downs[1],"lifting one finger after scrolling moved %d,%d or clicked",px,py);
  if(k!=ELAN2){ clear(); tapn(3); run(400); CHECK(!downs[0]&&!downs[1]&&downs[2]==1,"a three-finger tap: %d %d %d",downs[0],downs[1],downs[2]); }

  /* dragging a window: press, then move with the button held */
  clear(); frame(1,M,O,0); frame(1,M,O,1); slide(1,M,O,25,0,0,0,40,1); CHECK(buttons==1&&downs[0]==1&&px>80,"press and slide: held %d, moved %d",buttons,px); lift(); CHECK(!buttons,"still held");
  if(isclick){
    struct f thumb={W*0.3,H-3}, idx={W*0.4,H*0.3};
    clear(); frame(1,thumb,O,0); frame(1,thumb,O,1); slide(2,thumb,idx,0,0,25,0,40,1);
    CHECK(buttons==1&&downs[0]==1&&!downs[1]&&px>80&&!wheel,"thumb holds, finger drags: held %d, moved %d, wheel %d",buttons,px,wheel); lift(); CHECK(!buttons,"still held");
    clear(); slide(2,thumb,idx,0,0,25,0,40,0); CHECK(px>80&&!wheel,"with a resting thumb: moved %d, wheel %d",px,wheel); lift();
    clear(); struct f right={W*0.8,H-3}; frame(1,right,O,0); frame(1,right,O,1); frame(1,right,O,1); CHECK(buttons==2,"bottom right: button %d",buttons); frame(1,right,O,0); lift(); run(300); CHECK(downs[1]==1&&!downs[0],"bottom right: %d right, %d left",downs[1],downs[0]);
    clear(); frame(2,M,N,0); frame(2,M,N,1); frame(2,M,N,1); frame(2,M,N,0); CHECK(buttons==2,"two-finger press: button %d",buttons); lift(); run(300); CHECK(downs[1]==1&&!downs[0]&&!wheel,"two-finger press: %d right, %d left",downs[1],downs[0]);
    /* a pad that presses itself at the lightest touch: scrolling goes on and nothing is clicked */
    struct f a={40,8}, b={55,8};
    clear(); slide(2,a,b,0,10,0,10,16,0); slide(2,(struct f){40,18},(struct f){55,18},0,15,0,15,24,1); frame(2,(struct f){40,33},(struct f){55,33},0); lift(); run(300);
    CHECK(fine<=-500&&!px&&!py&&!downs[0]&&!downs[1],"pressed while scrolling: %d/120, moved %d,%d, clicks %d %d",fine,px,py,downs[0],downs[1]);
    clear(); frame(2,a,b,0); slide(2,a,b,0,25,0,25,40,1); frame(2,(struct f){40,33},(struct f){55,33},0); lift(); run(300);
    CHECK(fine<=-500&&!px&&!py&&!downs[0]&&!downs[1],"pressed before scrolling: %d/120, clicks %d %d",fine,downs[0],downs[1]);
    clear(); frame(1,a,O,0); frame(1,a,O,1); slide(2,a,b,0,25,0,25,40,1); CHECK(fine<=-500&&!buttons&&!px&&!py,"the first finger pressed, then two scroll: %d/120, held %d",fine,buttons); lift();
  } else { clear(); frame(1,M,O,2); CHECK(buttons==2,"right button: %d",buttons); frame(1,M,O,0); lift(); }

  /* a lost byte must not send the pointer flying */
  clear(); slide(1,M,O,10,0,0,0,20,0); tp_byte(0x55); run(150); slide(1,(struct f){50,25},O,10,0,0,0,20,0); CHECK(abs(py)<4&&px<400,"after a lost byte: moved %d,%d",px,py); lift();
  if(k!=ELAN4_CRC) CHECK(!bad,"%u of %u packets refused",bad,packets);
  srand(k); clear(); for(int i=0;i<200000;i++){ tp_byte((u8)rand()); if(!(i%7)) run(1); }      /* garbage: only the sanitizers watch */
  run(300); tp_log_state();
}
int main(void){
  for(int k=0;k<NKIND;k++) test(k);
  printf(fails? "%d FAILED\n" : "ALL TESTS PASSED (%d kinds of pad)\n",fails? fails : NKIND-1);
  return fails!=0;
}
