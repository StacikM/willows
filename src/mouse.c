#include "kernel.h"
/* PS/2 mouse on the aux port (IRQ12), standard 3-byte packets. */
volatile int mouse_x, mouse_y, mouse_buttons, mouse_wheel;
static u8 pk[4]; static u32 pk_at; static int idx, present, pktlen=3; int mouse_has_wheel(void){ return pktlen==4; }

static void wait_in(void){ for(int i=0;i<100000 && (inb(0x64)&2);i++); }
static int  wait_out(void){ for(int i=0;i<100000;i++) if(inb(0x64)&1) return 1; return 0; }
static void mwrite(u8 v){ wait_in(); outb(0x64,0xD4); wait_in(); outb(0x60,v); }
/* the pointing device's next byte; one from the keyboard (status bit 5 clear: a key pressed during boot) only counts when nothing else comes */
static int mread(void){
  int other=-1;
  for(int i=0;i<100000;i++){ u8 s=inb(0x64); if(!(s&1)) continue; u8 b=inb(0x60); if(s&0x20) return b; other=b; }
  return other;
}
void ps2_aux_write(u8 b){ mwrite(b); } int ps2_aux_read(void){ return mread(); }      /* for touchpad.c */
static int touchpad;

static int mouse_setup(void);
int mouse_init(void){      /* interrupts off: controller replies would otherwise be eaten by the keyboard IRQ */
  extern int ps2_present(void); if(!ps2_present()) return 0;       /* no PS/2 controller (keyboard.c): USB mice only (usb.c) */
  u64 fl; __asm__ volatile("pushf; pop %0; cli":"=r"(fl));
  int r=mouse_setup();
  for(int i=0;i<64 && (inb(0x64)&1);i++) inb(0x60);
  if(fl&0x200) __asm__ volatile("sti");
  return r;
}
static int mouse_setup(void){
  wait_in(); outb(0x64,0xA8);                         /* enable aux port */
  wait_in(); outb(0x64,0x20); if(!wait_out()) return 0;
  u8 cfg=inb(0x60); cfg|=2; cfg&=~0x20;               /* IRQ12 on, aux clock on */
  wait_in(); outb(0x64,0x60); wait_in(); outb(0x60,cfg);
  touchpad=tp_init();                                 /* a touchpad that reports finger positions: no mouse packets (touchpad.c) */
  if(!touchpad){
  mwrite(0xF6); mread();                              /* defaults */
  mwrite(0xF3); mread(); mwrite(200); mread();        /* magic sample-rate sequence 200,100,80 turns on the scroll wheel */
  mwrite(0xF3); mread(); mwrite(100); mread();
  mwrite(0xF3); mread(); mwrite(80);  mread();
  mwrite(0xF2); mread(); if(mread()==3) pktlen=4;     /* device id 3 = wheel mouse: 4-byte packets */
  mwrite(0xF3); mread(); mwrite(100); mread();        /* the sequence left it at 80 movements a second */
  }
  mwrite(0xF4); if(mread()!=0xFA) return 0;          /* enable streaming */
  mouse_x=(gfx_ok?gfx_w:1024)/2; mouse_y=(gfx_ok?gfx_h:768)/2;
  outb(0x21, inb(0x21)&~4);                           /* cascade */
  outb(0xA1, inb(0xA1)&~0x10);                        /* IRQ12 */
  present=1; return 1;
}
void mouse_byte(u8 b){                                /* from the controller's interrupt (keyboard.c) */
  if(touchpad){ tp_byte(b); return; }
  if(ticks-pk_at>100) idx=0;                          /* a byte got lost: a pause always ends a packet */
  pk_at=ticks;
  if(idx==0 && (!(b&8) || (b&0xC0)==0xC0)) return;     /* out of sync: wait for a flags byte (bit 3 set; a stray 0xFA ack looks like "right button held") */
  pk[idx++]=b; if(idx<pktlen) return; idx=0;
  int z=0; if(pktlen==4){ z=pk[3]&0x0F; if(z&8) z-=16; }
  int dx=pk[1]-((pk[0]<<4)&0x100), dy=pk[2]-((pk[0]<<3)&0x100);
  if(pk[0]&0x40) dx=(pk[0]&0x10)? -255 : 255;          /* overflow: moved further than a packet can say */
  if(pk[0]&0x80) dy=(pk[0]&0x20)? -255 : 255;
  mouse_rel(dx,-dy,pk[0]&7,z);
}
static int speed=100, swapped, wheel_back;                          /* Settings > Mouse & touchpad; speed in percent */
int mouse_setting(const char *k, int v){
  if(!stricmp(k,"mouse_speed")) speed= v<20? 20 : v>400? 400 : v; else if(!stricmp(k,"mouse_swap")) swapped=v!=0; else if(!stricmp(k,"mouse_reverse")) wheel_back=v!=0;
  else if(!stricmp(k,"pointer_size")) gfx_cursor_size(v);
  else if(!stricmp(k,"touchpad_speed")) tp_speed= v<20? 20 : v>400? 400 : v; else if(!stricmp(k,"touchpad_reverse")) tp_reverse=v!=0; else if(!stricmp(k,"touchpad_tap")) tp_tap=v!=0;
  else return 0;
  return 1;
}
void mouse_rel(int dx, int dy, int buttons, int wheel){
  static int rx, ry;                                                 /* what is left of a pixel, so that slow movements are not lost */
  rx+=dx*speed; ry+=dy*speed; dx=rx/100; dy=ry/100; rx-=dx*100; ry-=dy*100;
  if(swapped) buttons=(buttons&~3)|((buttons&1)<<1)|((buttons>>1)&1);
  mouse_motion(dx,dy,buttons,wheel_back? -wheel : wheel);
}
/* a movement (screen direction: +y is down), the buttons held (bit 0 left, 1 right, 2 middle) and wheel steps: from the PS/2 mouse
   or a USB one (usb.c) */
void mouse_attach_usb(void){                                        /* a USB mouse was set up (not from an interrupt: this draws) */
  if(present) return; present=1;
  if(gfx_ok){ mouse_x=gfx_w/2; mouse_y=gfx_h/2; gfx_cursor_enable(mouse_x,mouse_y); }
}
void mouse_absolute(int ax, int ay, int buttons, int wheel){       /* a tablet or touch device: a position, 0 to 65535 across the screen */
  int w=gfx_ok?(int)gfx_w:1024, h=gfx_ok?(int)gfx_h:768;
  mouse_motion((int)((i64)ax*(w-1)/65535)-mouse_x,(int)((i64)ay*(h-1)/65535)-mouse_y,buttons,wheel);
}
volatile int mouse_fine; void mouse_scroll(int d){ mouse_fine+=d; }    /* a touchpad's scrolling, in 1/120 of a wheel step (from an interrupt; wm.c takes it) */
volatile int mouse_clip_on; int mouse_clip[4];                       /* ClipCursor: the pointer stays inside (left, top, right, bottom) */
void mouse_motion(int dx, int dy, int buttons, int wheel){
  if(!present) return;
  mouse_wheel+=wheel;
  int w=gfx_ok?(int)gfx_w:1024, h=gfx_ok?(int)gfx_h:768;
  int x=mouse_x+dx, y=mouse_y+dy;
  if(mouse_clip_on){ if(x>=mouse_clip[2]) x=mouse_clip[2]-1; if(y>=mouse_clip[3]) y=mouse_clip[3]-1; if(x<mouse_clip[0]) x=mouse_clip[0]; if(y<mouse_clip[1]) y=mouse_clip[1]; }
  if(x<0)x=0; if(x>=w)x=w-1; if(y<0)y=0; if(y>=h)y=h-1;
  mouse_x=x; mouse_y=y; mouse_buttons=buttons&7;
  if(gfx_ok) gfx_cursor_move(x,y);
}
