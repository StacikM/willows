/* Where the taskbar is and what it looks like (part of wm.c; Settings > Taskbar). It can be at any side of the screen, floating or from edge to
   edge, and everything else asks here: bar_area for the bar itself, work_area for what is left to the windows, over_bar for the mouse.

   Places on the bar are distances along it, from its start (left or top), so that one layout serves a lying and a standing bar; bar_part turns
   a stretch of it into a rectangle on the screen. In order: Start, the programs, and at the other end the tray (tray_at) with the clock. */
enum { BAR_BOTTOM, BAR_TOP, BAR_LEFT, BAR_RIGHT };
static int bar_pos, bar_color, bar_glass=45, bar_frost=1, bar_full, bar_size=1, bar_align, bar_round=18, bar_light;      /* glass: how much shines through, in %; light: dark text is needed */
static const u32 bar_colors[]={0x0C101C,0xF3F5FB,0x000000,0x1E40AF,0x6D28D9,0xBE185D,0xB91C1C,0x9A3412,0x166534,0x0F766E};      /* (apps/settings.c has the same list) */
#define NBARC ((int)(sizeof bar_colors/sizeof *bar_colors))
#define BAR_VERT (bar_pos>=BAR_LEFT)
#define BAR_PAD 4
static u32 *wp_blur, *wallpaper; static int tray_at(int k);

static int bar_th(void){ static const u8 th[3]={48,56,66}; return th[bar_size]; }               /* how thick it is */
static int bar_room(void){ return bar_th()+(bar_full? 0 : 12); }                                /* what it takes from the screen, with the gaps beside it */
static struct area bar_area(void){
  int W_=(int)gfx_w, H_=(int)gfx_h, t=bar_th(), g= bar_full? 0 : 8, e= bar_full? 0 : BAR_VERT? 8 : 12;
  if(BAR_VERT) return (struct area){bar_pos==BAR_LEFT? g : W_-g-t,e,t,H_-2*e};
  return (struct area){e,bar_pos==BAR_TOP? g : H_-g-t,W_-2*e,t};
}
static struct area work_area(void){
  int r=bar_room(); struct area a={0,0,(int)gfx_w,(int)gfx_h}; if(!wm_on) return a;
  if(BAR_VERT) a.w-=r; else a.h-=r; if(bar_pos==BAR_TOP) a.y=r; if(bar_pos==BAR_LEFT) a.x=r; return a;
}
void wm_work(int *x,int *y,int *w,int *h){ struct area a=work_area(); *x=a.x; *y=a.y; *w=a.w; *h=a.h; }        /* (desktop.c) */
static int over_bar(int mx,int my){ struct area a=work_area(); return mx<a.x || my<a.y || mx>=a.x+a.w || my>=a.y+a.h; }      /* the whole strip: a click at the very edge of the screen counts */
static int bar_len(void){ struct area b=bar_area(); return BAR_VERT? b.h : b.w; }
static int bar_along(int mx,int my){ struct area b=bar_area(); return BAR_VERT? my-b.y : mx-b.x; }
static struct area bar_part(int at,int len,int inset){ struct area b=bar_area(); int t=bar_th()-2*inset;
  return BAR_VERT? (struct area){b.x+inset,b.y+at,t,len} : (struct area){b.x+at,b.y+inset,len,t}; }

/* the programs: in the middle of the bar or next to Start; narrower when there are many */
struct barlay { int t0, first, t; };                                 /* Start's tile (from BAR_PAD on), where the first program is, how wide each is */
static struct barlay bar_lay(int n){
  struct barlay l; l.t0=bar_th()-6; int from=BAR_PAD+l.t0+10, to=tray_at(0)-8; l.t=l.t0; if(n && n*l.t>to-from) l.t=(to-from)/n; if(l.t<16) l.t=16;
  int w=n*l.t; l.first= bar_align? from : (bar_len()-w)/2; if(l.first+w>to) l.first=to-w; if(l.first<from) l.first=from; return l;
}
static int bar_r(int side){ int r=bar_round*2/3; if(r>side/2) r=side/2; return r; }              /* the tiles are as round as the bar */
/* the place for a panel that belongs to the clock's end of the bar, beside it */
static struct area pop_area(int w,int h,int gap){
  struct area a=work_area(), b=bar_area(); int x=(int)gfx_w-12-w, y=(int)gfx_h-8-h;
  if(bar_pos==BAR_BOTTOM) y=b.y-gap-h; else if(bar_pos==BAR_TOP) y=b.y+b.h+gap; else if(bar_pos==BAR_LEFT) x=b.x+b.w+gap; else x=b.x-gap-w;
  if(y<a.y+4) y=a.y+4; return (struct area){x,y,w,h};
}

/* colours */
static u32 bar_ink(void){ return bar_light? 0x111827 : 0xF9FAFB; }
static u32 bar_soft(void){ return bar_light? 0x475569 : 0xA5B4CB; }
static void bar_tile(struct area c,int r,int a){ gfx_round_rect_alpha(c.x,c.y,c.w,c.h,r,bar_light? 0x000000 : 0xFFFFFF,bar_light? a*2/3 : a); }        /* a part of the bar lit up */
static void bar_sep(int at){ struct area c=bar_part(at,1,14); gfx_rect_alpha(c.x,c.y,c.w,c.h,bar_light? 0x000000 : 0xFFFFFF,40); }
static void bar_back(void){
  struct area b=bar_area(); u32 tint=bar_colors[bar_color]; int r= bar_full? 0 : bar_round, g= (tint&255)>200? bar_glass*bar_glass/100 : bar_glass, ta=255-g*255/100;      /* (light glass turns a muddy grey over a dark wallpaper: less of it) */
 const u32 *bg= bar_frost? wp_blur : wallpaper;
  if(r>b.h/2) r=b.h/2; if(r>b.w/2) r=b.w/2; if(!bg) ta=255;
  long sum=0; for(int i=0;i<32;i++){ u32 c=tint; if(ta<255) c=gfx_blend(bg[(u64)(b.y+b.h*(i&3)/4)*gfx_w+(u64)(b.x+b.w*i/32)],tint,ta); sum+=((c>>16)&255)*299+((c>>8)&255)*587+(c&255)*114; }
  bar_light=sum/32000>140;                                             /* dark text when what one sees is light, whatever the colour chosen */
  if(!bar_full && look_shadow) gfx_shadow(b.x,b.y,b.w,b.h,r,22,90,6);
  gfx_round_rect_alpha(b.x,b.y,b.w,b.h,r,0xFFFFFF,bar_light? 120 : 40); struct area in=b;       /* a thin light edge; from edge to edge, only towards the windows */
  if(!bar_full){ in.x++; in.y++; in.w-=2; in.h-=2; if(r) r--; } else if(bar_pos==BAR_BOTTOM){ in.y++; in.h--; } else if(bar_pos==BAR_TOP) in.h--; else if(bar_pos==BAR_LEFT) in.w--; else { in.x++; in.w--; }
  if(ta<255) gfx_glass(in.x,in.y,in.w,in.h,r,bg,gfx_w,tint,ta); else gfx_round_rect(in.x,in.y,in.w,in.h,r,tint);
}

/* After the bar moved or grew: maximized windows fill the new space, and no other window has its title bar under it */
static void keep_reachable(i32 *x,i32 *y){ struct area a=work_area(); if(*x<a.x && a.x) *x=a.x; if(*y<a.y) *y=a.y; if(*x>a.x+a.w-80) *x=a.x+a.w-80; if(*y>a.y+a.h-TITLE_H) *y=a.y+a.h-TITLE_H; }
static void bar_changed(void){
  if(!wm_on) return; struct area a=work_area();
  for(int i=0;i<MAXW;i++){ struct wnd *w=&W[i]; if(!w->used || (w->style&WS_CHILD) || !has_frame(w)) continue;
    if(w->maximized){ w->x=a.x; w->y=a.y; w->w=a.w; w->h=a.h; keep_reachable(&w->rx,&w->ry); int cw,ch; client_size(w,&cw,&ch); post(hof(w),WM_SIZE,2,((i64)ch<<16)|(cw&0xFFFF)); invalidate(w); }
    else keep_reachable(&w->x,&w->y);
    if(w->kind==K_APP) post(hof(w),0x1A,0x2F,0); }                       /* WM_SETTINGCHANGE, SPI_SETWORKAREA */
}
static int bar_setting(const char *k,int v){                          /* 0: not one of these */
  static const struct { const char *k; int *v, max, moves; } s[]={ {"taskbar_pos",&bar_pos,3,1}, {"taskbar_size",&bar_size,2,1}, {"taskbar_full",&bar_full,1,1}, {"taskbar_color",&bar_color,NBARC-1,0},
    {"taskbar_glass",&bar_glass,100,0}, {"taskbar_blur",&bar_frost,1,0}, {"taskbar_align",&bar_align,1,0}, {"taskbar_round",&bar_round,28,0} };
  for(unsigned i=0;i<sizeof s/sizeof *s;i++) if(!stricmp(k,s[i].k)){ v= v<0? 0 : v>s[i].max? s[i].max : v; if(*s[i].v!=v){ *s[i].v=v; if(s[i].moves) bar_changed(); } return 1; }
  return 0;
}
