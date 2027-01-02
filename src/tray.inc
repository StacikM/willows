/* The tray (part of wm.c): network, volume, battery and clock at the right of the dock, and the panel a click on it opens, with the
   volume, the screen's brightness and the Wi-Fi networks. Also the small display that volume and brightness keys bring up.

   The panel is described once, by tray_ui: called with draw=1 it paints itself, with draw=0 it answers what is at a point, so what
   is seen and what can be clicked cannot drift apart. */
#define TRAY_BAT 78                                               /* the battery's part of the tray, on PCs that have one */
#define TRAY_ICONS 84                                            /* network and volume */
#define TRAY_LANG (kb_russian? 34 : 0)                            /* which keyboard layout is in use, when there are two; a click changes it */
#define TP_W 340                                                  /* the panel */
#define TP_ROWS 6                                                 /* networks shown at once */
#define TP_ROW 38
enum { T_NONE=-1, T_PANEL=0, T_MUTE, T_VOL, T_BRIGHT, T_RESCAN, T_JOIN, T_FORGET, T_LEAVE, T_NET=100 };
static int tray_open, tray_drag, tray_hover, tray_scroll, tray_sel=-1, tray_save; static u32 tray_save_t, osd_t; static int osd_kind;
static char tray_pw[64]; static int tray_pwn; static u32 tray_seq;
static void pic_icon(int cx,int cy,int s,int i,u32 c); static int isin(int t); static void arc(int cx,int cy,int r,int a0,int a1,int thick16,u32 c);
static int tray_w(void){ return 104+TRAY_LANG+TRAY_ICONS+(battery.present? TRAY_BAT : 0)+ti_width(); }
static int in_lang(int mx,int my){ int x=(int)gfx_w-12-tray_w()+ti_width()+6; return TRAY_LANG && my>=tb_y() && mx>=x && mx<x+TRAY_LANG; }
static int in_tray(int mx,int my){ return my>=tb_y() && mx>=(int)gfx_w-12-tray_w()+ti_width(); }     /* (programs' own icons, at the left, are notify.inc's) */

/* the icons are drawn four times as large as they are shown (smooth, in wm.c): all sizes here in quarter pixels, 96 x 96 */
static void wifi_draw(int w,int h,const char *k,u32 c,u32 off,int bars){  /* a fan of arcs; bars 0..3 are lit */
  (void)w;(void)h;(void)k; gfx_round_rect(41,65,14,14,7,bars>0? c : off);
  arc(48,72,26,-512,512,112,bars>1? c : off); arc(48,72,46,-512,512,112,bars>2? c : off);
}
static void wifi_icon(int cx,int cy,int bars,u32 c,u32 off){ smooth(cx-12,cy-12,24,24,"",c,off,bars,wifi_draw); }
static int wifi_bars(int dbm){ return dbm>-62? 3 : dbm>-74? 2 : 1; }
static void volume_draw(int w,int h,const char *k,u32 c,u32 c2,int level){   /* a speaker; level 0: with a cross, 1, 2: sound waves */
  (void)w;(void)h;(void)k;(void)c2;
  gfx_round_rect(10,36,22,26,5,c); for(int i=0;i<24;i++) gfx_rect(24+i,36-i*3/4,1,26+i*3/4*2,c);
  if(!level){ gfx_line_aa(62,38,84,60,100,c); gfx_line_aa(84,38,62,60,100,c); return; }
  arc(46,49,17,620,1428,100,c); if(level>1) arc(46,49,32,620,1428,100,c);
}
static void volume_icon(int cx,int cy,int v,u32 c){ smooth(cx-12,cy-12,24,24,"",c,0,v<=0? 0 : v>50? 2 : 1,volume_draw); }
static void sun_draw(int w,int h,const char *k,u32 c,u32 c2,int v){
  (void)w;(void)h;(void)k;(void)c2;(void)v; gfx_round_rect(32,32,32,32,16,c);
  for(int i=0;i<8;i++){ int a=i*512; gfx_line_aa(48+isin(a)*28/1024,48-isin(a+1024)*28/1024,48+isin(a)*36/1024,48-isin(a+1024)*36/1024,104,c); }
}
static void sun_icon(int cx,int cy,u32 c){ smooth(cx-12,cy-12,24,24,"",c,0,0,sun_draw); }
static void lock_draw(int w,int h,const char *k,u32 c,u32 c2,int v){ (void)w;(void)h;(void)k;(void)c2;(void)v; gfx_round_rect(2,22,36,28,7,c); arc(20,22,12,-1024,1024,88,c); }
static void lock_icon(int x,int y,u32 c){ smooth(x,y,10,13,"",c,0,0,lock_draw); }
static void cable_draw(int w,int h,const char *k,u32 c,u32 c2,int up){       /* a little screen, with a green dot when connected */
  (void)w;(void)h;(void)k;(void)c2;
  gfx_round_rect(12,16,72,50,9,c); gfx_round_rect(20,24,56,34,4,0x161B28); gfx_rect(43,66,10,8,c); gfx_round_rect(30,74,36,7,3,c); if(up) gfx_round_rect(60,48,32,32,16,0x4ADE80);
}
static int volume_now(void){ return audio_muted? 0 : audio_master; }
static void volume_set(int v){ audio_master= v<0? 0 : v>100? 100 : v; audio_muted=0; tray_save=1; tray_save_t=ticks; dirty=1; }
static void osd(int kind){ osd_kind=kind; osd_t=ticks|1; dirty=1; }
static void volume_key(int vk){ if(vk==0xAD){ audio_muted=!audio_muted; dirty=1; } else volume_set(volume_now()+(vk==0xAF? 5 : -5)); osd(0); }
void tray_brightness_key(int dir){ int b=backlight_get(); if(b<0) return; backlight_set(b+dir*10); osd(1); }

/* The PC's power button: 0 a second press within 5 s turns the PC off (the button is easily pressed by accident), 1 at once, 2 nothing */
static int power_mode; void power_off(void);
int power_setting(const char *k, int v){ if(stricmp(k,"power_button")) return 0; power_mode= v==1 || v==2? v : 0; return 1; }
#define OSD_TIME (osd_kind>=2? 5000 : 1500)
static char osd_text[200]; void tray_note(const char *t){ cpy(osd_text,tr(t),sizeof osd_text); osd(4); }
void tray_note_usb(const char *t){ cpy(osd_text,t,sizeof osd_text); osd(3); }      /* a USB drive was plugged in: with a picture of one */
void power_button(void){
  static u32 first;                                                  /* the first press (not osd_t: a volume or brightness key in between shows its own message) */
  if(power_mode==2) return;
  if(power_mode==1 || !wm_on || (first && (u32)(ticks-first)<5000)) power_off();
  first=ticks|1; osd(2);
}
static void slider(int x,int y,int w,int v,int hot){                /* centred on y */
  gfx_round_rect_alpha(x,y-2,w,4,2,0xFFFFFF,46); int k=(w-14)*v/100; if(k+7>4) gfx_round_rect(x,y-2,k+7,4,2,0x4ADE80);
  gfx_round_rect(x+k,y-7,14,14,7,0xF9FAFB); if(hot) gfx_round_rect(x+k+4,y-3,6,6,3,0x22C55E);
}
static int same_name(const u8 *a,int an,const u8 *b,int bn){ return an && an==bn && !memcmp(a,b,(u64)an); }
static int net_linked(int i){ return same_name(wifi_ui.net[i].name,wifi_ui.net[i].len,wifi_ui.linked,wifi_ui.linked_len); }
static int net_known(int i){ return same_name(wifi_ui.net[i].name,wifi_ui.net[i].len,wifi_ui.known,wifi_ui.known_len); }
static int net_asks(int i){ return wifi_ui.net[i].usable && wifi_ui.net[i].locked && !net_known(i) && !net_linked(i); }     /* needs a password typed */
static int tray_typing(void){ return tray_open && tray_sel>=0 && tray_sel<wifi_ui.n && net_asks(tray_sel) && !wifi_ui.busy; }
static int net_extra(int i){ return i!=tray_sel? 0 : net_asks(i)? 82 : 44; }                                                  /* the opened row's own part */
static int tray_rows(void){ int n=wifi_ui.n-tray_scroll; return n>TP_ROWS? TP_ROWS : n<0? 0 : n; }
static int tray_h(void){
  int h=16+46+(backlight_get()>=0? 46 : 0)+34;
  if(wifi_present()){ h+=38; int r=tray_rows(); h+= r? r*TP_ROW : 34; for(int i=0;i<r;i++) h+=net_extra(tray_scroll+i); if(wifi_ui.err[0]) h+=42; }
  return h;
}
static int button(int draw,int x,int y,int w,const char *s,int main,int code,int mx,int my){
  if(draw){ const struct font *f=ui(FS_BOLD,12); int n=(int)strlen(s), hov=tray_hover==code;
    if(main) gfx_round_rect(x,y,w,30,8,hov? 0x4ADE80 : 0x22C55E); else gfx_round_rect_alpha(x,y,w,30,8,0xFFFFFF,hov? 60 : 34);
    ui_text(f,x+(w-ui_width(f,s,n))/2,y+(30-ui_lineh(f))/2,s,n,main? 0x052E16 : 0xF3F4F6); }
  return mx>=x && mx<x+w && my>=y && my<y+30? code : T_NONE;
}
static void text_tr(const struct font *f,int x,int y,const char *s,u32 c){ s=tr(s); ui_text(f,x,y,s,(int)strlen(s),c); }
static int text_wrap(const struct font *f,int x,int y,int w,const char *s,u32 c){       /* at most two lines */
  int n=(int)strlen(s), k=fit(f,s,n,w); if(k<n){ int j=k; while(j>0 && s[j]!=' ') j--; if(j) k=j; }
  ui_text(f,x,y,s,k,c); if(k<n){ if(s[k]==' ') k++; int m=fit(f,s+k,n-k,w); ui_text(f,x,y+ui_lineh(f),s+k,m,c); } return 0;
}
/* what is at (mx,my): T_NONE outside the panel, T_PANEL on nothing in particular */
static int tray_ui(int draw,int mx,int my){
  int h=tray_h(), x0=(int)gfx_w-12-TP_W, y0=dock_y()-8-h, y=y0+16, at=T_PANEL, r, x=x0+18, w=TP_W-36; char t[96]; int n;
  const struct font *f=ui(FS_REGULAR,13), *b=ui(FS_BOLD,13), *sm=ui(FS_REGULAR,12);
  if(!draw && (mx<x0 || mx>=x0+TP_W || my<y0 || my>=y0+h)) return T_NONE;
  if(draw){ gfx_shadow(x0,y0,TP_W,h,18,28,110,8); panel(x0,y0,TP_W,h,18,175); }
  for(int k=0;k<2;k++){                                              /* volume, brightness */
    int v= k? backlight_get() : volume_now(); if(v<0) continue;
    if(draw){ if(!k && tray_hover==T_MUTE) gfx_round_rect_alpha(x-4,y+4,32,32,9,0xFFFFFF,34);
      if(k) sun_icon(x+12,y+20,0xE5E7EB); else volume_icon(x+11,y+20,v,0xE5E7EB);
      slider(x+38,y+20,w-38-48,v,tray_drag==T_VOL+k || tray_hover==T_VOL+k); n=ksnprintf(t,sizeof t,"%d%%",v); ui_text(sm,x+w-ui_width(sm,t,n),y+20-ui_lineh(sm)/2,t,n,0xD1D5DB); }
    if(my>=y+4 && my<y+38){ if(!k && mx<x+30) at=T_MUTE; else if(mx>=x+32 && mx<x+w-42) at=T_VOL+k; }
    y+=46; }
  if(wifi_present()){
    if(draw){ gfx_rect_alpha(x,y,w,1,0xFFFFFF,28); ui_text(b,x,y+12,"Wi-Fi",5,0xF9FAFB);
      const char *s=tr(wifi_ui.busy==WIFI_SCAN? "Looking for networks..." : wifi_ui.busy==WIFI_JOIN? "Connecting..." : wifi_ui.busy? "Disconnecting..." : "Refresh"); n=(int)strlen(s);
      ui_text(sm,x+w-ui_width(sm,s,n),y+13,s,n,wifi_ui.busy? 0x94A3B8 : tray_hover==T_RESCAN? 0xFFFFFF : 0x4ADE80); }
    if(!wifi_ui.busy && my>=y+6 && my<y+34 && mx>=x+w-70) at=T_RESCAN;
    y+=38; int rows=tray_rows();
    if(!rows){ if(draw) text_tr(sm,x,y+4,wifi_ui.busy? "This takes a few seconds" : "No networks found",0x94A3B8); y+=34; }
    for(int q=0;q<rows;q++){ int i=tray_scroll+q, ex=net_extra(i), on=net_linked(i), hov=tray_hover==T_NET+i; const u8 *nm=wifi_ui.net[i].name; int l=wifi_ui.net[i].len;
      if(draw){ if(ex) gfx_round_rect_alpha(x-8,y,w+16,TP_ROW+ex-2,10,0xFFFFFF,24); else if(hov) gfx_round_rect_alpha(x-8,y,w+16,TP_ROW-2,10,0xFFFFFF,20);
        int ok=wifi_ui.net[i].usable; wifi_icon(x+11,y+TP_ROW/2-4,wifi_bars(wifi_ui.net[i].signal),on? 0x4ADE80 : ok? 0xE5E7EB : 0x94A3B8,0x475569);
        const char *s=tr(on? "Connected" : !ok? "Not supported" : net_known(i)? "Saved" : ""); n=(int)strlen(s); int sw=ui_width(sm,s,n), room=w-34-sw-24, k=fit(f,(const char *)nm,l,room);
        ui_text(f,x+34,y+(TP_ROW-ui_lineh(f))/2-1,(const char *)nm,k,ok? 0xF3F4F6 : 0x94A3B8); ui_text(sm,x+w-sw-(wifi_ui.net[i].locked? 16 : 0),y+(TP_ROW-ui_lineh(sm))/2-1,s,n,on? 0x4ADE80 : 0x94A3B8);
        if(wifi_ui.net[i].locked) lock_icon(x+w-10,y+TP_ROW/2-8,0x94A3B8); }
      if(my>=y && my<y+TP_ROW-2 && mx>=x-8 && mx<x+w+8) at=T_NET+i;
      y+=TP_ROW;
      if(ex){ int yy=y;
        if(net_asks(i)){                                             /* the password: shown as dots, the caret always at the end */
          if(draw){ gfx_round_rect(x,yy,w,32,8,0x4ADE80); gfx_round_rect(x+1,yy+1,w-2,30,7,0x111827); int dots=tray_pwn>30? 30 : tray_pwn;
            if(!tray_pwn) text_tr(sm,x+12,yy+(32-ui_lineh(sm))/2,"Password",0x6B7280);
            for(int k=0;k<dots;k++) gfx_round_rect(x+12+k*9,yy+13,6,6,3,0xE5E7EB); if((ticks/500)&1) gfx_rect(x+12+dots*9,yy+8,1,16,0xF9FAFB); }
          yy+=38; }
        if(wifi_ui.busy){ if(draw) text_tr(sm,x,yy+7,"One moment...",0x94A3B8); }
        else if(!wifi_ui.net[i].usable){ if(draw) text_tr(sm,x,yy+7,"Willows cannot use this kind of security yet",0x94A3B8); }
        else { if((r=button(draw,x+w-120,yy,120,tr(on? "Disconnect" : "Connect"),!on,on? T_LEAVE : T_JOIN,mx,my))>0) at=r;
          if((on || net_known(i)) && (r=button(draw,x+w-212,yy,84,tr("Forget"),0,T_FORGET,mx,my))>0) at=r; }
        y+=ex; } }
    if(wifi_ui.err[0]){ if(draw) text_wrap(sm,x,y+4,w,tr(wifi_ui.err),0xFCA5A5); y+=42; }
  }
  if(draw){ gfx_rect_alpha(x,y+2,w,1,0xFFFFFF,28); char ip[20]; if(net_up()){ net_ip_str(net_ip(),ip); n=ksnprintf(t,sizeof t,tr("%s, address %s"),tr(wifi_link()? "Wi-Fi" : "Cable"),ip); } else n=ksnprintf(t,sizeof t,"%s",tr("No network")); ui_text(sm,x,y+9,t,n,0x94A3B8); }
  return at;
}
static void tray_close(void){ tray_open=0; tray_drag=0; tray_sel=-1; tray_scroll=0; memset(tray_pw,0,sizeof tray_pw); tray_pwn=0; dirty=1; }
static void tray_select(int i){ tray_sel= tray_sel==i? -1 : i; memset(tray_pw,0,sizeof tray_pw); tray_pwn=0; wifi_ui.err[0]=0;
  while(tray_sel>=0 && tray_h()>dock_y()-16 && tray_scroll<tray_sel) tray_scroll++; }                                        /* (a very low screen) */
static void tray_join(void){
  int i=tray_sel; if(i<0 || i>=wifi_ui.n || wifi_ui.busy) return;
  if(net_asks(i) && tray_pwn<8){ ksnprintf(wifi_ui.err,sizeof wifi_ui.err,"A Wi-Fi password has at least 8 characters"); return; }
  wifi_ui_ask(WIFI_JOIN,wifi_ui.net[i].name,wifi_ui.net[i].len,net_known(i)? 0 : tray_pw); memset(tray_pw,0,sizeof tray_pw); tray_pwn=0;
}
static void tray_slide(int mx){ int x=(int)gfx_w-12-TP_W+18+38, w=TP_W-36-38-48, v=(mx-x-7)*100/(w-14); v= v<0? 0 : v>100? 100 : v; if(tray_drag==T_VOL) volume_set(v); else backlight_set(v); dirty=1; }
static int tray_click(int mx,int my){                                /* 1: the click is used up */
  int c=tray_ui(0,mx,my); dirty=1;
  if(c==T_NONE){ tray_close(); return my>=tb_y(); }
  if(c==T_MUTE){ audio_muted=!audio_muted; } else if(c==T_VOL || c==T_BRIGHT){ tray_drag=c; tray_slide(mx); }
  else if(c==T_RESCAN){ tray_sel=-1; tray_scroll=0; wifi_ui_ask(WIFI_SCAN,0,0,0); }
  else if(c==T_JOIN) tray_join();
  else if(c==T_LEAVE || c==T_FORGET) wifi_ui_ask(c==T_LEAVE? WIFI_LEAVE : WIFI_FORGET,0,0,0);
  else if(c>=T_NET && !wifi_ui.busy) tray_select(c-T_NET);
  return 1;
}
static void tray_toggle(void){
  if(tray_open){ tray_close(); return; }
  tray_open=1; tray_hover=0; dirty=1; if(wifi_present() && !wifi_ui.busy) wifi_ui_ask(WIFI_SCAN,0,0,0);
}
static int tray_key(int vk,int ch){                                  /* 1: the key was for the panel */
  if(!tray_open) return 0;
  if(vk==0x1B){ tray_close(); return 1; }
  if(!tray_typing()) return 0;
  if(ch==13) tray_join(); else if(ch==8){ if(tray_pwn) tray_pw[--tray_pwn]=0; } else if(ch>=32 && ch<127 && tray_pwn<63){ tray_pw[tray_pwn++]=(char)ch; tray_pw[tray_pwn]=0; }
  dirty=1; return 1;
}
static void tray_wheel(int at,int d){                                /* at: from tray_ui, T_NONE over the pill; d>0: towards the user */
  if(at==T_BRIGHT){ backlight_set(backlight_get()-5*d); dirty=1; return; }
  if(at==T_NONE || at==T_MUTE || at==T_VOL){ volume_set(volume_now()-5*d); if(!tray_open) osd(0); return; }
  int m=wifi_ui.n-TP_ROWS; tray_scroll+=d; if(tray_scroll>m) tray_scroll=m; if(tray_scroll<0) tray_scroll=0; dirty=1;
}
static void tray_service(void){
  if(tray_save && !tray_drag && (u32)(ticks-tray_save_t)>1500){ tray_save=0; char v[8]; ksnprintf(v,sizeof v,"%d",audio_master); settings_set("volume",v); }     /* once things calm down: every save writes to the disk */
  settings_service();
  if(osd_t && (i32)(ticks-osd_t)>OSD_TIME){                            /* (signed: osd_t, which is never 0, can be 1 ms ahead) */ osd_t=0; dirty=1; }
  wifi_ui_poll(); if(tray_seq!=wifi_ui.seq){ tray_seq=wifi_ui.seq; dirty=1; if(tray_sel>=wifi_ui.n) tray_sel=-1; }
  static int link=-1; int l=(net_up()? 1 : 0)|(wifi_link()? 2 : 0); if(l!=link){ link=l; dirty=1; }
  if(tray_typing()){ static u32 bl; if((ticks/500)!=bl){ bl=ticks/500; dirty=1; } }
}
static void draw_tray(int by,int H){                                 /* the pill, then whatever is open above it */
  int tw=tray_w(), tx=(int)gfx_w-12-tw, cy=by+H/2;
  gfx_shadow(tx,by,tw,H,18,22,90,6); panel(tx,by,tw,H,18,140); if(tray_open) gfx_round_rect_alpha(tx+5,by+5,tw-10,H-10,13,0xFFFFFF,26); ti_draw(by,H); tx+=ti_width();
  if(TRAY_LANG){ static const char *const nm[3]={"EN","FR","РУ"}; const struct font *f=ui(FS_BOLD,13); const char *s=nm[kb_current()]; int n=(int)strlen(s), lx=tx+6+(TRAY_LANG-ui_width(f,s,n))/2; ui_text(f,lx,cy-ui_lineh(f)/2,s,n,0xE5E7EB); tx+=TRAY_LANG; }
  int up=net_up();
  if(wifi_present() && (wifi_link() || wifi_ui.linked_len || !up)){ int s=-90, c; u8 nm[32]; if(wifi_status(nm,&c,&s)<=0) s= wifi_ui.linked_len? -50 : -90; wifi_icon(tx+24,cy-4,wifi_link() || wifi_ui.linked_len? wifi_bars(s) : 0,0xE5E7EB,0x64748B); }
  else smooth(tx+13,cy-12,24,24,"",up? 0xE5E7EB : 0x64748B,0,up,cable_draw);
  volume_icon(tx+56,cy,volume_now(),volume_now()? 0xE5E7EB : 0x94A3B8);
  gfx_rect_alpha(tx+TRAY_ICONS-4,by+14,1,H-28,0xFFFFFF,40);
}
static void draw_tray_popups(void){
  if(tray_open) tray_ui(1,-1,-1);
  if(osd_t && osd_kind>=2){ const char *s= osd_kind==2? tr("Press the power button again to turn off") : osd_text; const struct font *f=ui(FS_BOLD,15); int pic= osd_kind<4, n=(int)strlen(s), w=ui_width(f,s,n)+(pic? 80 : 48), h=56, x=((int)gfx_w-w)/2, y=dock_y()-h-14;
    gfx_shadow(x,y,w,h,16,22,90,6); panel(x,y,w,h,16,190); if(pic) pic_icon(x+32,y+h/2,28,osd_kind==2? 1 : 2,osd_kind==2? 0xF87171 : 0xF9FAFB); ui_text(f,x+(pic? 58 : 24),y+(h-ui_lineh(f))/2,s,n,0xF9FAFB); return; }
  if(!osd_t || tray_open) return;
  int w=260, h=48, x=((int)gfx_w-w)/2, y=dock_y()-h-14, v= osd_kind? backlight_get() : volume_now(); char t[8]; const struct font *f=ui(FS_BOLD,13);
  gfx_shadow(x,y,w,h,16,22,90,6); panel(x,y,w,h,16,175); if(osd_kind) sun_icon(x+28,y+h/2,0xF3F4F6); else volume_icon(x+27,y+h/2,v,0xF3F4F6);
  slider(x+52,y+h/2,142,v,0); int n=ksnprintf(t,sizeof t,"%d%%",v); ui_text(f,x+w-16-ui_width(f,t,n),y+(h-ui_lineh(f))/2,t,n,0xF3F4F6);
}
