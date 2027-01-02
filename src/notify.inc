/* Programs' own icons in the tray, left of the network icon (part of wm.c): Shell_NotifyIcon, with their tooltips, their mouse messages and
   the messages they show above the clock ("balloons", which Windows shows as notifications today). */
#define MAXTI 32
#define TI_W 28
#define TI_PX 20
struct ti { u8 used, hidden, hasguid; int owner; u32 uid, msg, ver; u64 hwnd; u8 guid[16]; char tip[256]; u32 px[TI_PX*TI_PX]; };
static struct ti tis[MAXTI];
static int ti_hover=-1;                                              /* place in the row */
static struct { int on, icon, hover; u32 t; u64 hwnd; u32 uid; char title[130], text[520]; u32 px[32*32]; } bal;     /* icon: 0 none, 1 px */
#define BAL_W 340
#define BAL_TIME 8000
static int ti_room(void){ return BAR_VERT? 3 : gfx_w<1200? 4 : 8; }
static int ti_row(int *at){                                          /* the icons shown, oldest first */
  int n=0; for(int i=0;i<MAXTI;i++) if(tis[i].used && !tis[i].hidden && n<ti_room()) at[n++]=i; return n;
}
static int ti_width(void){ int at[MAXTI], n=ti_row(at); return n? n*TI_W+6 : 0; }
static struct area ti_place(int i){ struct area c=bar_part(tray_at(TR_PROGS)+i*TI_W,TI_W,0); return (struct area){c.x+(c.w-TI_W)/2,c.y+(c.h-TI_W)/2,TI_W,TI_W}; }
static int ti_at(int mx,int my){ int at[MAXTI], n=ti_row(at), a=bar_along(mx,my)-tray_at(TR_PROGS); return over_bar(mx,my) && a>=0 && a<n*TI_W? a/TI_W : -1; }
static void ti_tell(const struct ti *t,u32 ev,int x,int y){           /* since version 4 the place is in wParam, and both numbers are in lParam */
  if(!t->msg) return;
  if(t->ver>=4) post(t->hwnd,t->msg,((u64)(y&0xFFFF)<<16)|(u32)(x&0xFFFF),(i64)((ev&0xFFFF)|(t->uid&0xFFFF)<<16)); else post(t->hwnd,t->msg,t->uid,ev);
}
static struct ti *ti_find(u64 hwnd,u32 uid,const u8 *guid){
  for(int i=0;i<MAXTI;i++) if(tis[i].used && (guid? tis[i].hasguid && !memcmp(tis[i].guid,guid,16) : tis[i].hwnd==hwnd && tis[i].uid==uid)) return &tis[i]; return 0;
}
static void bal_close(u32 ev){ struct ti *t=ti_find(bal.hwnd,bal.uid,0); if(!bal.on) return; bal.on=0; dirty=1; if(t && ev) ti_tell(t,ev,0,0); }
static int bal_h(void){ return bal.title[0]? 92 : 72; }
static int bal_at(int mx,int my){                                     /* 0 outside, 1 on it, 2 on its cross */
  struct area p=pop_area(BAL_W,bal_h(),10); int x=p.x, y=p.y; if(!bal.on || tray_open || mx<x || mx>=x+BAL_W || my<y || my>=y+bal_h()) return 0;
  return mx>=x+BAL_W-32 && my<y+32? 2 : 1;
}
static int ti_over(int mx,int my){ return ti_at(mx,my)>=0 || bal_at(mx,my); }
static void ti_mouse(int mx,int my){                                  /* every time the input is looked at */
  static int lb, lrb, lx=-1, ly=-1, down=-1, rdown=-1, last=-1; static u32 last_t; int at[MAXTI];
  for(int i=0;i<MAXTI;i++) if(tis[i].used){ struct wnd *w=get(tis[i].hwnd); if(!w || (int)w->owner!=tis[i].owner){ tis[i].used=0; dirty=1; } }       /* its program is gone */
  if(bal.on && bal.hover) bal.t=ticks;                                 /* being read */
  if(bal.on && (u32)(ticks-bal.t)>BAL_TIME) bal_close(0x404);          /* NIN_BALLOONTIMEOUT */
  int b=mouse_buttons&1, rb=(mouse_buttons>>1)&1, n=ti_row(at), i=ti_at(mx,my), h=bal_at(mx,my); if(i>=n) i=-1;
  if(i!=ti_hover || h!=bal.hover){ ti_hover=i; bal.hover=h; dirty=1; }
  if(b && !lb && h){ bal_close(h==2? 0x404 : 0x405); down=-1; lb=b; return; }                    /* NIN_BALLOONUSERCLICK */
  struct ti *t= i>=0? &tis[at[i]] : 0;
  if(t && (mx!=lx || my!=ly)) ti_tell(t,WM_MOUSEMOVE,mx,my);
  if(b && !lb){ down=i; if(t){ int twice= last==at[i] && (u32)(ticks-last_t)<500; ti_tell(t,twice? 0x203 : 0x201,mx,my); last= twice? -1 : at[i]; last_t=ticks; } }
  if(!b && lb && t && down==i){ ti_tell(t,0x202,mx,my); if(t->ver>=3) ti_tell(t,0x400,mx,my); }  /* NIN_SELECT */
  if(rb && !lrb){ rdown=i; if(t) ti_tell(t,0x204,mx,my); }
  if(!rb && lrb && t && rdown==i){ ti_tell(t,0x205,mx,my); if(t->ver>=3) ti_tell(t,0x7B,mx,my); }  /* WM_CONTEXTMENU */
  lb=b; lrb=rb; lx=mx; ly=my;
}
static void ti_draw(void){
  int at[MAXTI], n=ti_row(at); if(!n) return;
  for(int i=0;i<n;i++){ struct area p=ti_place(i); if(i==ti_hover) bar_tile(p,8,40); gfx_blit_alpha(p.x+(TI_W-TI_PX)/2,p.y+(TI_W-TI_PX)/2,TI_PX,TI_PX,tis[at[i]].px,TI_PX); }
  bar_sep(tray_at(TR_PROGS)+n*TI_W+3);
}
static void ti_popups(void){
  int at[MAXTI], n=ti_row(at);
  if(bal.on && !tray_open){ int h=bal_h(); struct area p=pop_area(BAL_W,h,10); int x=p.x, y=p.y, tx= bal.icon? x+60 : x+18, w=x+BAL_W-34-tx; const struct font *b=ui(FS_BOLD,14), *f=ui(FS_REGULAR,13);
    gfx_shadow(x,y,BAL_W,h,14,22,100,6); panel(x,y,BAL_W,h,14,190); if(bal.hover==1) gfx_round_rect_alpha(x+1,y+1,BAL_W-2,h-2,13,0xFFFFFF,14);
    if(bal.icon) gfx_blit_alpha(x+16,y+16,32,32,bal.px,32);
    if(bal.title[0]){ ui_text(b,tx,y+14,bal.title,fit(b,bal.title,(int)strlen(bal.title),w),0xF9FAFB); text_wrap(f,tx,y+38,w+16,bal.text,0xD1D5DB); } else text_wrap(f,tx,y+18,w,bal.text,0xE5E7EB);
    u32 c= bal.hover==2? 0xFFFFFF : 0x94A3B8; gfx_line_aa(x+BAL_W-22,y+14,x+BAL_W-14,y+22,24,c); gfx_line_aa(x+BAL_W-14,y+14,x+BAL_W-22,y+22,24,c); }
  if(ti_hover>=0 && ti_hover<n && !tray_open && !get(g_menu_win) && tis[at[ti_hover]].tip[0]) bar_tip(tray_at(TR_PROGS)+ti_hover*TI_W+TI_W/2,tis[at[ti_hover]].tip,8);
}
static void ti_text(char *out,int max,const u8 *p,int chars,int wide){
  int n=0, k=0; if(wide) n=u16nto8((const u16*)p,chars,out,max); else { for(;n<chars && n<max-1 && p[n];n++) out[n]=(char)p[n]; out[n]=0; }
  for(int i=0;i<n;i++) if(out[i]!='\r') out[k++]= out[i]=='\n' || out[i]=='\t'? ' ' : out[i]; out[k]=0; }
/* NOTIFYICONDATA: cbSize 0, hWnd 8, uID 16, uFlags 20, uCallbackMessage 24, hIcon 32, szTip 40; behind it the A and W versions differ */
static i32 notify_icon(u32 op,const u8 *d,int wide){
  static const u16 off[2][8]={ {168,172,176,432,436,500,504,520}, {296,300,304,816,820,948,952,968} };     /* dwState, dwStateMask, szInfo, uVersion, szInfoTitle, dwInfoFlags, guidItem, hBalloonIcon */
  if(!d) return 0; const u16 *o=off[wide]; u32 cb=*(const u32*)d, uid=*(const u32*)(d+16), fl=*(const u32*)(d+20); u64 hwnd=*(const u64*)(d+8);
  const u8 *guid= (fl&0x20) && cb>=o[6]+16u? d+o[6] : 0; struct ti *t=ti_find(hwnd,uid,guid); struct wnd *w=get(hwnd);
  if(op==0){                                                          /* NIM_ADD */
    if(t || !w){ win32_set_last_error(w? 1004 : 1400); return 0; } for(int i=0;i<MAXTI && !t;i++) if(!tis[i].used) t=&tis[i]; if(!t) return 0;
    memset(t,0,sizeof *t); t->used=1; t->owner=w->owner; t->hwnd=hwnd; t->uid=uid; if(guid){ t->hasguid=1; memcpy(t->guid,guid,16); } }
  if(!t){ win32_set_last_error(1168); return 0; }                      /* ERROR_NOT_FOUND */
  dirty=1;
  if(op==2){ if(bal.on && bal.hwnd==t->hwnd && bal.uid==t->uid) bal.on=0; t->used=0; return 1; }                                    /* NIM_DELETE */
  if(op==4){ t->ver= cb>=o[3]+4u? *(const u32*)(d+o[3]) : 0; return t->ver<=4; }                                                /* NIM_SETVERSION */
  if(op==3) return 1; if(op>4) return 0;
  if(fl&1) t->msg=*(const u32*)(d+24);
  if(fl&2){ const u32 *p=icon_ready(*(const u64*)(d+32),TI_PX); if(p) memcpy(t->px,p,sizeof t->px); else memset(t->px,0,sizeof t->px); }
  if(fl&4) ti_text(t->tip,sizeof t->tip,d+40,cb<=(wide? 168u : 104u)? 64 : 128,wide);
  if((fl&8) && cb>=o[1]+4u && (*(const u32*)(d+o[1])&1)) t->hidden=*(const u32*)(d+o[0])&1;                                      /* NIS_HIDDEN */
  if((fl&0x10) && cb>=o[5]+4u){                                        /* NIF_INFO: an empty text takes the message away */
    char text[256]; ti_text(text,sizeof text,d+o[2],256,wide); if(!text[0]){ if(bal.on && bal.hwnd==t->hwnd && bal.uid==t->uid) bal_close(0x403); return 1; }
    u32 k=*(const u32*)(d+o[5])&15; u64 own= cb>=o[7]+8u? *(const u64*)(d+o[7]) : 0; const u32 *p= k==4 && icon_get(own)? icon_ready(own,32) : k==4 && (fl&2)? icon_ready(*(const u64*)(d+32),32) : k>=1 && k<=3? icon_ready(sys_icon(k==1? 32516 : k==2? 32515 : 32513,32),32) : 0;
    if(bal.on) bal_close(0x404); bal.hwnd=t->hwnd; bal.uid=t->uid; memcpy(bal.text,text,sizeof bal.text); ti_text(bal.title,sizeof bal.title,d+o[4],64,wide);
    bal.icon= p!=0; if(p) memcpy(bal.px,p,sizeof bal.px); bal.on=1; bal.t=ticks; ti_tell(t,0x402,0,0); }                       /* NIN_BALLOONSHOW */
  return 1;
}
static i32 WINAPI w_Shell_NotifyIconA(u32 op,const u8 *d){ return notify_icon(op,d,0); }
static i32 WINAPI w_Shell_NotifyIconW(u32 op,const u8 *d){ return notify_icon(op,d,1); }
static long WINAPI w_Shell_NotifyIconGetRect(const u8 *id,i32 *r){    /* cbSize 0, hWnd 8, uID 16, guid 20 */
  static const u8 none[16]; int at[MAXTI], n=ti_row(at); struct ti *t=ti_find(*(const u64*)(id+8),*(const u32*)(id+16),memcmp(id+20,none,16)? id+20 : 0);
  for(int i=0;i<n;i++) if(&tis[at[i]]==t){ struct area p=ti_place(i); r[0]=p.x; r[1]=p.y; r[2]=r[0]+TI_W; r[3]=r[1]+TI_W; return 0; } return (long)0x80004005;
}
static u64 WINAPI w_SHAppBarMessage(u32 m,u8 *d){                      /* where the taskbar is: programs put their windows next to it */
  static const u8 edge[4]={3,1,0,2}; if(m!=5 || !d) return 0; *(u32*)(d+20)=edge[bar_pos]; i32 *r=(i32*)(d+24); int t=bar_room(); r[0]=0; r[1]=0; r[2]=(i32)gfx_w; r[3]=(i32)gfx_h;      /* ABM_GETTASKBARPOS: ABE_BOTTOM, TOP, LEFT, RIGHT, and the strip it has */
  if(bar_pos==BAR_BOTTOM) r[1]=r[3]-t; else if(bar_pos==BAR_TOP) r[3]=t; else if(bar_pos==BAR_LEFT) r[2]=t; else r[0]=r[2]-t; return 1;
}

/* ---- a window's button in the dock (ITaskbarList, FlashWindow) ---- */
int wm_tab(u64 h,int show){ struct wnd *w=get(h); if(!w) return 0; w->notab=!show; dirty=1; return 1; }
int wm_progress(u64 h,int state,u64 done,u64 total){                   /* state: TBPF_ 0 none, 1 busy, 2 normal, 4 error, 8 paused; -1: as it is, with done of total */
  struct wnd *w=get(h); if(!w) return 0;
  if(state>=0) w->prog_state=(u8)state; else { while(total>>32){ total>>=1; done>>=1; } w->prog=(u16)(total? (done>total? total : done)*1000/total : 0); if(!w->prog_state || w->prog_state==1) w->prog_state=2; }
  dirty=1; return 1;
}
int wm_overlay(u64 h,u64 icon){ struct wnd *w=get(h); if(!w) return 0; const u32 *p=icon_ready(icon,16); heap_free(w->badge); w->badge= p? heap_alloc(16*16*4) : 0; if(w->badge) memcpy(w->badge,p,16*16*4); dirty=1; return 1; }
int wm_activate(u64 h){ if(!get(h)) return 0; restore_and_focus(h); return 1; }
static i32 WINAPI w_FlashWindow(u64 h,i32 on){ struct wnd *w=get(h); if(!w) return 0; int was=w->flash; w->flash= on && h!=top_visible(); dirty=1; return was; }
static i32 WINAPI w_FlashWindowEx(const u8 *f){ struct wnd *w=get(*(const u64*)(f+8)); if(!w) return 0; int was=w->flash; w->flash= (*(const u32*)(f+16)&3)!=0 && *(const u64*)(f+8)!=top_visible(); dirty=1; return was; }

#define NOTIFY_EXPORTS SH(Shell_NotifyIconA), SH(Shell_NotifyIconW), SH(Shell_NotifyIconGetRect), SH(SHAppBarMessage), U(FlashWindow), U(FlashWindowEx),
