#ifndef TP_HOST                                                          /* (tools/dev/tptest.c runs this file on the host against pretend touchpads) */
#include "kernel.h"
static void udelay(u32 us){ while(us--) inb(0x80); }                      /* (about 1 us each; works with interrupts off) */
#endif
/* Laptop touchpads on the PS/2 port. Left alone they pretend to be a plain mouse: no scrolling, and dragging with the pad pressed is
   hard. Synaptics and Elan pads can report where the fingers are instead; this file switches them to that and makes the movements of
   it: pointer with acceleration, tap to click, tap and drag, two-finger scrolling, two-finger or bottom-right click = right button,
   and pressing with one finger while another one moves. The commands and packet formats follow Linux's synaptics.c and elantech.c,
   where the undocumented ones are known from. Pads of other makes stay in mouse mode (mouse.c). */

enum { PAD_NONE, PAD_SYN, PAD_ELAN };
static int pad; static int elan_hw, elan_crc, elan_press, elan_loose, elan_stick, syn_agm, syn_pad1, clickpad;      /* syn_pad1: the pad's one button is reported as the middle one */
static int x_min, y_min, x_max, y_max, x_res, y_res;                      /* the pad's coordinates; units per mm */
static int pad_w, pad_h;                                                  /* its size in 1/100 mm */
static u8 ident[3]; static u32 packets, bad; static u8 lastpk[8][6], badpk[4][6];

/* ---------- commands (at boot, with interrupts off: the replies are read here) ---------- */
static int cmd(u8 b){ for(int i=0;i<3;i++){ ps2_aux_write(b); int r=ps2_aux_read(); if(r==0xFA) return 0; if(r!=0xFE) break; } return -1; }
static int cmd1(u8 b, u8 v){ return cmd(b) || cmd(v)? -1 : 0; }
static int info(u8 *p){ if(cmd(0xE9)) return -1; for(int i=0;i<3;i++){ int r=ps2_aux_read(); if(r<0) return -1; p[i]=(u8)r; } return 0; }
/* a byte for the pad hidden in four "set resolution" commands, two bits each: a plain mouse just sets its resolution */
static int sliced(u8 v){ if(cmd(0xE6)) return -1; for(int i=6;i>=0;i-=2) if(cmd1(0xE8,(v>>i)&3)) return -1; return 0; }
static int query(u8 q, u8 *p){ return sliced(q) || info(p)? -1 : 0; }
static int reset_pad(void){                                              /* its self-test takes about half a second */
  if(cmd(0xFF)) return -1;
  int r=-1; for(int i=0;i<20 && r<0;i++) r=ps2_aux_read();
  return r==0xAA && ps2_aux_read()>=0? 0 : -1;
}

static int syn_start(void){
  u8 p[3]; u32 model, cap, c0=0;
  if(query(0x00,p) || p[1]!=0x47) return -1;
  ident[0]=p[0]; ident[1]=p[1]; ident[2]=p[2]; int major=p[2]&15;
  if(query(0x03,p)) return -1;
  model=((u32)p[0]<<16)|((u32)p[1]<<8)|p[2];
  if(!(model&0x80)){ kdbg("  [touchpad] too old for finger positions\n"); return -1; }
  if(query(0x02,p)) return -1;
  cap=((u32)p[0]<<16)|((u32)p[1]<<8)|p[2]; if(!(cap&0x800000)) cap=0;
  int more=(cap>>20)&7;
  if(more>=4 && !query(0x0C,p)) c0=((u32)p[0]<<16)|((u32)p[1]<<8)|p[2];
  x_min=1472; x_max=5472; y_min=1408; y_max=4448; x_res=y_res=0;           /* (the usual values; newer pads tell theirs) */
  if(major>=4 && !query(0x08,p) && p[0] && (p[1]&0x80) && p[2]){ x_res=p[0]; y_res=p[2]; }
  if(more>=5 && (c0&0x20000) && !query(0x0D,p)){ x_max=(p[0]<<5)|((p[1]&0x0F)<<1); y_max=(p[2]<<5)|((p[1]&0xF0)>>3); }
  if(more>=7 && (c0&0x2000) && !query(0x0F,p)){ x_min=(p[0]<<5)|((p[1]&0x0F)<<1); y_min=(p[2]<<5)|((p[1]&0xF0)>>3); }
  if(!x_res){ x_res=(x_max-x_min)/90; y_res=(y_max-y_min)/50; }
  syn_agm=(c0&0x80800)!=0; syn_pad1=(c0&0x100000)!=0; clickpad= syn_pad1 || (c0&0x100);      /* agm: the second finger's position comes in packets of its own */
  if(sliced((u8)(0xC0|(cap? 1 : 0))) || cmd1(0xF3,0x14)) return -1;       /* finger positions, 80 per second, finger counts */
  if(syn_agm && (sliced(0x03) || cmd1(0xF3,0xC8))) return -1;
  kdbg("  [touchpad] Synaptics, firmware %d.%d, model %x, abilities %x %x\n",major,ident[0],model,cap,c0);
  return 0;
}

static int elan_cmd(u8 v){ return cmd1(0xF8,v); }
static int elan_query(u8 q, u8 *p){ return elan_hw>=3? (elan_cmd(q) || info(p)? -1 : 0) : query(q,p); }
static int elan_write(u8 reg, u8 v){
  if(elan_cmd(elan_hw==2? 0x11 : 0x00) || elan_cmd(reg) || (elan_hw==4 && elan_cmd(0x00)) || elan_cmd(v)) return -1;
  return cmd(0xE6);
}
static int elan_read(u8 reg, u8 *p){ return elan_cmd(elan_hw==2? 0x10 : 0x00) || elan_cmd(reg) || info(p)? -1 : 0; }
static int elan_known(const u8 *p){                                      /* some Logitech mice answer the knock as well; their "version" looks like a mouse's status */
  if(!p[0]) return 0; if(!p[1]) return 1;
  if((p[0]&15)>=6 && (p[1]&0xAF)==0x0F && p[2]<40) return 1;
  return !(p[2]==200||p[2]==100||p[2]==80||p[2]==60||p[2]==40||p[2]==20||p[2]==10);
}
static int elan_start(void){
  u8 p[3], cap[3], sam[3], r[3];
  if(query(0x01,p) || !elan_known(p)) return -1;
  u32 fw=((u32)p[0]<<16)|((u32)p[1]<<8)|p[2]; int ic=(fw>>16)&15;
  ident[0]=p[0]; ident[1]=p[1]; ident[2]=p[2];
  elan_hw= fw<0x020030 || fw==0x020600? 1 : ic==2||ic==4? 2 : ic==5? 3 : ic>=6? 4 : 0;
  if(elan_hw<2){ kdbg("  [touchpad] Elan firmware %x: too old for finger positions\n",fw); return -1; }
  if(elan_query(0x02,cap) || elan_query(0x03,sam)) return -1;
  if(elan_hw==3 && sam[1]==0x74){ kdbg("  [touchpad] this Elan pad's finger positions are broken\n"); return -1; }
  elan_crc=(fw&0x4000)!=0; elan_press= fw>=0x020800; elan_loose= ic==7 && sam[1]==0x2A; clickpad= elan_hw>=3 && (fw&0x1000); elan_stick=cap[0]>>7;
  x_min=y_min=0; x_res=y_res=31;
  if(elan_hw==2){
    x_max=1152; y_max=768;
    if(fw!=0x020800 && fw!=0x020b00 && fw!=0x020030){
      if(elan_query(0x00,p)) return -1;
      int i= fw>0x020800 && fw<0x020900? 1 : 2;
      if((fw>>16)==0x14 && (p[1]&0x10)){ if(elan_query(0x03,p)) return -1; x_max=(cap[1]-i)*p[1]/2; y_max=(cap[2]-i)*p[2]/2; }
      else if(fw==0x040216){ x_max=819; y_max=405; }
      else if(fw==0x040219 || fw==0x040215){ x_max=900; y_max=500; }
      else { x_max=(cap[1]-i)*64; y_max=(cap[2]-i)*64; }
    }
    x_res=x_max/90; y_res=y_max/50;                                       /* (not told: a pad of about 90 x 50 mm) */
  } else {
    if(elan_query(0x00,p)) return -1;
    x_max=((p[0]&0x0F)<<8)|p[1]; y_max=((p[0]&0xF0)<<4)|p[2];
    if(elan_hw==4 && !elan_query(0x04,p)){ x_res=((p[1]&15)*10+790)*10/254; y_res=((p[1]>>4)*10+790)*10/254; }
  }
  if(x_max<100 || y_max<100 || x_res<1 || y_res<1) return -1;
  int e= elan_hw==2? elan_write(0x10,0x54) || elan_write(0x11,0x88) || elan_write(0x21,0x60) :
         elan_hw==3? elan_write(0x10,0x0B) : elan_write(0x07,0x01);
  if(e) return -1;
  if(elan_hw<4){ int i=0; while(i<5 && elan_read(0x10,r)){ udelay(100000); i++; } if(i==5) return -1; }      /* (version 2 is ready once this can be read) */
  kdbg("  [touchpad] Elan, version %d, firmware %x, abilities %x %x %x, samples %x %x %x\n",elan_hw,fw,cap[0],cap[1],cap[2],sam[0],sam[1],sam[2]);
  return 0;
}

/* Is the PS/2 pointing device a touchpad we know? Returns 1 when it reports finger positions now; otherwise the caller sets it up as
   a mouse from the start (0xF6 undoes anything tried here). Reporting is still off either way. */
int tp_init(void){
  u8 p[3]={0}, k[3]={0}; pad=PAD_NONE; elan_hw=0;
  if(cmd(0xF6)) return 0;                                                /* nothing there */
  cmd(0xF5);
  int e=sliced(0) || info(p);                                            /* Synaptics knock */
  if(!e && p[1]==0x47) pad=PAD_SYN;
  else {
    cmd(0xF6); cmd(0xF5);
    if(!cmd(0xE6) && !cmd(0xE6) && !cmd(0xE6) && !info(k) && k[0]==0x3C && k[1]==0x03 && (k[2]==0xC8 || k[2]==0)) pad=PAD_ELAN;
  }
  if(!pad){ kdbg("  [touchpad] none known: answers %x %x %x, %x %x %x\n",p[0],p[1],p[2],k[0],k[1],k[2]); return 0; }
  int made=pad; if(reset_pad()) kdbg("  [touchpad] no answer to the reset\n");
  cmd(0xF5);
  if(made==PAD_SYN? syn_start() : elan_start()){ kdbg("  [touchpad] %s pad stays in mouse mode\n",made==PAD_SYN? "Synaptics" : "Elan"); pad=PAD_NONE; reset_pad(); return 0; }
  pad_w=(x_max-x_min)*100/x_res; pad_h=(y_max-y_min)*100/y_res;
  kdbg("  [touchpad] %d x %d mm, %s\n",pad_w/100,pad_h/100,clickpad? "pressed as a whole" : "with buttons");
  return 1;
}
const char *tp_name(void){ return pad==PAD_SYN? "Synaptics touchpad" : pad==PAD_ELAN? "Elan touchpad" : 0; }

/* ---------- fingers to pointer movements ----------
   Positions are in 1/100 mm from the pad's top left corner. What moves is the SUM of (up to) two fingers' positions: some pads do not
   say which finger is which, and with the thumb resting on the pressed pad the sum is simply the other finger. */
enum { TAP_NONE, TAP_HOLD, TAP_DRAG, TAP_AGAIN, TAP_PULSE };
static struct { int n, nmax, hw, phys, far, clicked, typed, moving, scroll; u32 ids, t0, tm, tp; int ax, ay, lx, ly, thr, rx, ry, v; } g;
/* Scrolling. A worn or dirty pad presses itself at the lightest touch and loses a finger now and then, so once the page moves (on), a press
   does not count, a finger may be gone for a moment, and two fingers that press only click (right) when they let go without moving. */
static struct { int on, eaten, pend, rest, v, glide, grest; u32 at, hold, gt; } s;      /* rest: movement not sent yet; v: speed, wheel units a second; glide: the page rolls on at this speed */
static int tap, tapbtn, sent; static u32 tapt; static volatile u32 typed_at;
int tp_speed=100, tp_reverse, tp_tap=1;                                   /* Settings > Mouse & touchpad (mouse_setting) */

static int abs_(int v){ return v<0? -v : v; }
static int dist(int dx, int dy){ dx=abs_(dx); dy=abs_(dy); return dx>dy? dx+dy/2 : dy+dx/2; }
static void out(int dx, int dy, int wheel){                               /* only on a change: a resting finger must not release an external mouse's button */
  int b=g.phys | (tap==TAP_HOLD||tap==TAP_DRAG||tap==TAP_PULSE? tapbtn : 0);
  if(!dx && !dy && !wheel && b==sent) return;
  sent=b; mouse_motion(dx,dy,b,wheel);
}
static void scroll_by(int z){ if(z) mouse_scroll(tp_reverse? -z : z); }     /* in 1/120 of a wheel step */
void tp_typed(void){ typed_at=ticks|1; s.glide=0; }                       /* a key went down: a palm brushing the pad while typing must not click */
/* every millisecond, from the timer interrupt: ends the button presses that taps make (the pad is silent once no finger is on it) */
void tp_tick(void){
  if(s.glide && (int)(ticks-s.gt)>=8){                                    /* after a swipe the page rolls on and slows down */
    s.gt=ticks; s.grest+=s.glide*8; int z=s.grest/1000; s.grest-=z*1000; scroll_by(z);
    s.glide-=s.glide/38; if(abs_(s.glide)<90) s.glide=0;
  }
  if(!pad || tap==TAP_NONE || tap==TAP_DRAG || (int)(ticks-tapt)<0) return;
  if(tap==TAP_AGAIN){ tap=TAP_HOLD; tapt=ticks+180; } else tap=TAP_NONE;
  out(0,0,0);
}
static int phys_button(int n, const int *fx, const int *fy, int hw){
  if(!clickpad) return hw;
  int k=n>2? 2 : n;
  for(int i=0;i<k;i++) if(fy[i]>pad_h*82/100) return fx[i]>pad_w*60/100? 2 : 1;      /* a finger on the marked button area decides */
  return n==2? 2 : 1;
}
static void fingers(int n, u32 ids, const int *fx, const int *fy, int hw){
  u32 now=ticks; int k=n>2? 2 : n, sx=0, sy=0;
  for(int i=0;i<k;i++){ sx+=fx[i]; sy+=fy[i]; }
  if(n && !g.n){ g.t0=now; g.nmax=0; g.far=0; g.clicked=0; g.typed= typed_at && now-typed_at<500; g.v=0; g.rx=g.ry=0; if(tap==TAP_HOLD) tap=TAP_DRAG; }
  if(n && !g.n){ s.on= s.on && now-s.at<120; if(!s.on) s.v=0; }              /* (down again at once: it only lost contact) */
  if(n && s.glide){ s.glide=0; g.clicked=1; }                              /* touching the pad stops the rolling page, and is no tap */
  if(n>g.nmax) g.nmax=n;
  if(tap==TAP_DRAG && n>1 && !g.far) tap=TAP_NONE;                        /* a tap, then scrolling */
  int low= n==2 && (fy[0]>pad_h*82/100) != (fy[1]>pad_h*82/100) && abs_(fy[0]-fy[1])>1500;        /* a thumb resting on the button area */
  int edge= !hw != !g.hw;
  if(edge && clickpad){
    if(!hw && s.eaten){ s.eaten=0; edge=0; }
    else if(!hw && s.pend){ if(s.pend==1){ tap=TAP_PULSE; tapbtn=2; tapt=now+80; } s.pend=0; }       /* two fingers pressed the pad and did not move */
    else if(hw && s.on && now-s.at<400){ s.eaten=1; edge=0; g.clicked=1; }
    else if(hw && n==2 && !low){ s.pend=1; g.clicked=1; tap=TAP_NONE; }
    else if(hw){ g.phys=phys_button(n,fx,fy,hw); g.clicked=1; tap=TAP_NONE; g.tp=now; } else g.phys=0;
  } else if(edge){ g.phys=hw; if(hw){ g.clicked=1; tap=TAP_NONE; } }
  else if(!clickpad) g.phys=hw;
  else if(hw && g.phys && n==2 && g.n==1 && !low && !g.far && now-g.tp<200){ g.phys=0; s.eaten=1; }  /* the first of two fingers set the button off: they come to scroll */
  g.hw=hw;
  if(!n){
    if(g.n){
      if(s.on && now-s.at<60 && abs_(s.v)>700){ s.glide= s.v>9000? 9000 : s.v<-9000? -9000 : s.v; s.gt=now; s.grest=0; }
      int quick= tp_tap && now-g.t0<220 &&!g.far && !g.clicked && !g.typed;
      if(!quick){ if(tap!=TAP_PULSE) tap=TAP_NONE; }
      else if(g.nmax>1){ tap=TAP_PULSE; tapbtn= g.nmax==2? 2 : 4; tapt=now+80; }
      else if(tap==TAP_DRAG){ tap=TAP_AGAIN; tapt=now+50; }                /* the second tap of a double click: let go first */
      else { tap=TAP_HOLD; tapbtn=1; tapt=now+180; }                      /* held a moment: a finger that comes back now drags */
    }
    g.n=0; g.ids=0; out(0,0,0); return;
  }
  if(n!=g.n || ids!=g.ids || edge){                                       /* other fingers, or a press that rocks the finger: measure from here */
    int was=g.n; g.n=n; g.ids=ids; g.ax=sx; g.ay=sy; g.moving=0;
    g.scroll= !g.phys && tap!=TAP_DRAG && ((n==2 && !low) || (n>1 && s.on));
    g.thr= g.scroll? (s.pend? 300 : 160) : edge||was>n? 100 : 40;
    if(g.scroll && s.on && now-s.at<300){ g.moving=1; g.lx=sx; g.ly=sy; g.tm=now; }                    /* the page is moving: go on without a new start */
    else s.rest=0;
    if(n==1 && s.on) s.hold=now+200;                                    /* one finger left after scrolling: it is on its way up, or back in a moment */
    out(0,0,0); return;
  }
  if(n==1 && s.on){ g.ax=sx; g.ay=sy; if((int)(now-s.hold)>=0) s.on=0; out(0,0,0); return; }
  if(n>2 && !g.scroll){ if(dist(sx-g.ax,sy-g.ay)>400) g.far=1; out(0,0,0); return; }
  if(!g.moving){
    int d=dist(sx-g.ax,sy-g.ay); if(d>200*k) g.far=1;
    if(d<g.thr){ out(0,0,0); return; }
    g.moving=1; g.lx=sx; g.ly=sy; g.tm=now; out(0,0,0); return;
  }
  if(dist(sx-g.ax,sy-g.ay)>200*k) g.far=1;
  int dx=sx-g.lx, dy=sy-g.ly, dt=(int)(now-g.tm); g.lx=sx; g.ly=sy; g.tm=now;
  if(dist(dx,dy)>2000*k){ out(0,0,0); return; }                            /* no finger is that fast: the pad mixed up two of them */
  if(g.scroll){                                                           /* the page follows the fingers, as on Windows; a wheel step is 5 mm */
    if(s.pend) s.pend=2; s.on=g.far=1; if(dy) s.at=now;
    s.rest-=dy*3; int z=s.rest/25; s.rest-=z*25; scroll_by(z);
    int ms= dt<8? 8 : dt>60? 60 : dt; if(dy || dt>30) s.v=(s.v*3-dy*3*1000/25/ms)/4;
    out(0,0,0); return;
  }
  if(dt<8) dt=8; if(dt>40) dt=40;
  g.v=(g.v+dist(dx,dy)*10/dt)/2;                                          /* mm/s */
  int gain= g.v<=20? 500 : g.v>=250? 1800 : 500+(g.v-20)*1300/230;         /* 1/100 pixel per mm on a screen 1366 wide: 5 slowly, 18 fast */
  gain=gain*(gfx_ok? (int)gfx_w : 1366)/1366*tp_speed/100;
  g.rx+=dx*gain; g.ry+=dy*gain; int px=g.rx/10000, py=g.ry/10000; g.rx-=px*10000; g.ry-=py*10000;
  out(px,py,0);
}

/* ---------- packets ---------- */
static int mmx(int x){ return (x-x_min)*100/x_res; }
static int mmy(int y){ return (y_max-y)*100/y_res; }                      /* (both makes count y from the bottom) */

static int syn_packet(const u8 *b){
  static int ax, ay, have, count, touch;
  if((b[0]&0xC0)!=0x80 || (b[3]&0xC0)!=0xC0) return 0;
  int w=((b[0]&0x30)>>2)|((b[0]&4)>>1)|((b[3]&4)>>2);
  if(w==3) return 1;                                                      /* a pointing stick's movement, passed through */
  if(syn_agm && w==2){
    int t=(b[5]&0x30)>>4;
    if(t==1){ ax=(((b[4]&0x0F)<<8)|b[1])<<1; ay=(((b[4]&0xF0)<<4)|b[2])<<1; have=1; }
    else if(t==2) count=b[1];
    return 1;
  }
  int x=((b[3]&0x10)<<8)|((b[1]&0x0F)<<8)|b[4], y=((b[3]&0x20)<<7)|((b[1]&0xF0)<<4)|b[5], z=b[2];
  if(x>8176) x-=8192; if(y>8176) y-=8192;
  touch= z>30 || (touch && z>=25);
  int n= !touch? 0 : w==0? 2 : w==1? (count>3? count : 3) : 1;
  int hw=b[0]&3; if(syn_pad1) hw=(b[0]^b[3])&1;
  if(n<2){ have=0; count=0; }
  int fx[2]={mmx(x),mmx(ax)}, fy[2]={mmy(y),mmy(ay)};
  if(n>=2 && !have){ fx[1]=fx[0]; fy[1]=fy[0]; }                           /* second position not known (yet, or ever on old pads) */
  fingers(n,(u32)n|(have? 0x100u : 0),fx,fy,hw); return 1;
}

static int elan2_packet(const u8 *b){
  static const u8 noise[6]={0x84,0xFF,0xFF,0x02,0xFF,0xFF};
  int same=1; for(int i=0;i<6;i++) if(b[i]!=noise[i]) same=0;
  if(same) return 1;
  int n=(b[0]&0xC0)>>6, ok;
  if(elan_press) ok=(b[0]&0x0C)==0x04 && (b[3]&0x0F)==0x02;
  else if(n==2) ok=(b[0]&0x0C)==0x0C && (b[3]&0x0E)==0x08;
  else ok=(b[0]&0x3C)==0x3C && (b[1]&0xF0)==0 && (b[3]&0x3E)==0x38 && (b[4]&0xF0)==0;
  if(!ok) return 0;
  int fx[2]={0,0}, fy[2]={0,0};
  if(n==2){ fx[0]=mmx((((b[0]&0x10)<<4)|b[1])<<2); fy[0]=mmy((((b[0]&0x20)<<3)|b[2])<<2);
            fx[1]=mmx((((b[3]&0x10)<<4)|b[4])<<2); fy[1]=mmy((((b[3]&0x20)<<3)|b[5])<<2); }
  else { fx[0]=fx[1]=mmx(((b[1]&15)<<8)|b[2]); fy[0]=fy[1]=mmy(((b[4]&15)<<8)|b[5]); }
  fingers(n,(u32)n,fx,fy,b[0]&3); return 1;
}
static int elan3_packet(const u8 *b){
  static int hx, hy; static const u8 noise[6]={0xC4,0xFF,0xFF,0x02,0xFF,0xFF};
  int same=1, tail; for(int i=0;i<6;i++) if(b[i]!=noise[i]) same=0;
  if(same) return 1;
  if(elan_crc){ if(!(b[3]&8)) return 0; tail=b[3]&1; }
  else if((b[0]&0x0C)==0x04 && (b[3]&0xCF)==0x02) tail=0;
  else if((b[0]&0x0C)==0x0C && (b[3]&0xCE)==0x0C) tail=1;
  else return (b[3]&0x0F)==0x06;                                          /* (a pointing stick) */
  int n=(b[0]&0xC0)>>6, x=mmx(((b[1]&15)<<8)|b[2]), y=mmy(((b[4]&15)<<8)|b[5]);
  if(n==2 && !tail){ hx=x; hy=y; return 1; }                               /* two fingers: two packets */
  int fx[2]={n==2? hx : x,x}, fy[2]={n==2? hy : y,y};
  fingers(n,(u32)n,fx,fy,b[0]&3); return 1;
}
static int elan4_packet(const u8 *b){
  static int x[5], y[5]; static u32 on;
  int ok= elan_crc? !(b[3]&8) : (elan_loose || !(b[0]&8)) && (b[3]&0x1C)==0x10;
  if(elan_stick && (b[3]&0x0F)==0x06) return 1;                           /* (a pointing stick) */
  if(!ok || (b[3]&3)==3) return 0;
  if((b[3]&3)==0) on&=b[1]&0x1F;                                          /* which fingers are still there */
  else if((b[3]&3)==1){
    int id=((b[3]&0xE0)>>5)-1; if(id<0||id>4) return 1;
    x[id]=((b[1]&15)<<8)|b[2]; y[id]=((b[4]&15)<<8)|b[5]; on|=1u<<id;
  } else {
    int id=((b[0]&0xE0)>>5)-1, id2=((b[3]&0xE0)>>5)-1, m=(b[0]&0x10)? 5 : 1; if(id<0||id>4) return 1;
    x[id]+=(signed char)b[1]*m; y[id]+=(signed char)b[2]*m;
    if(id2>=0 && id2<5){ x[id2]+=(signed char)b[4]*m; y[id2]+=(signed char)b[5]*m; }
  }
  int fx[2]={0,0}, fy[2]={0,0}, n=0;
  for(int i=0;i<5;i++) if(on&(1u<<i)){ if(n<2){ fx[n]=mmx(x[i]); fy[n]=mmy(y[i]); } n++; }
  fingers(n,on,fx,fy,b[0]&3); return 1;
}
/* one byte from the pad (mouse interrupt) */
void tp_byte(u8 v){
  static u8 pk[6]; static int len; static u32 at;
  if(ticks-at>100) len=0;                                                 /* a byte got lost: a pause always ends a packet */
  at=ticks; pk[len++]=v; if(len<6) return;
  int ok= pad==PAD_SYN? syn_packet(pk) : elan_hw==4? elan4_packet(pk) : elan_hw==3? elan3_packet(pk) : elan2_packet(pk);
  if(ok){ for(int i=0;i<6;i++) lastpk[packets&7][i]=pk[i]; packets++; len=0; return; }
  for(int i=0;i<6;i++) badpk[bad&3][i]=pk[i];
  bad++; for(int i=0;i<5;i++) pk[i]=pk[i+1]; len=5;                         /* out of step: try again one byte later */
}
void tp_log_state(void){
  if(!pad) return;
  kdbg("  [touchpad] %s: %u packets, %u bad\n",tp_name(),packets,bad);
  for(u32 i=0;i<8 && i<packets;i++){ u8 *b=lastpk[(packets-1-i)&7]; kdbg("    %x %x %x %x %x %x\n",b[0],b[1],b[2],b[3],b[4],b[5]); }
  for(u32 i=0;i<4 && i<bad;i++){ u8 *b=badpk[i]; kdbg("    bad: %x %x %x %x %x %x\n",b[0],b[1],b[2],b[3],b[4],b[5]); }
}
