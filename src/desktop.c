#include "kernel.h"
#include "font.h"
static int WINAPI fmt_(char *b, u32 n, const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); int r=kvsnprintf(b,n,f,ap); __builtin_ms_va_end(ap); return r; }
#define snprintf_ fmt_
/* The desktop: the contents of the "Desktop" folder shown as icons. Select, double-click to open, right-click menus,
   rename in place, delete (with confirmation), new folder / new text document. */
#define ICON_W 96
#define ICON_H 104
#define MAXI 120
#define NAMEMAX 240                                               /* bytes of a file's name that are kept here: 120 Cyrillic letters */
struct dicon { char name[NAMEMAX]; char path[FS_PATH+1]; u8 isdir, folder; char icon[FS_PATH+4]; int icon_index; };      /* icon: the file its picture comes from (programs and shortcuts) */
static struct dicon ic[MAXI]; static int nic, dsel=-1, dhov=-1, scan_gen=-1;
static int desk_focus, ren, ren_idx, renlen, ren_fresh; static char renbuf[NAMEMAX+8];
static int ctx, ctx_x, ctx_y, ctx_hover=-1, ctx_icon=-1, ctx_n; static const char *ctx_lab[8]; static int ctx_act[8]; static void (*ctx_cb)(int);      /* ctx_cb: the menu is not the desktop's own (desktop_menu) */
static u32 click_t; static int click_i=-1;
enum { A_NEWDIR=1, A_NEWTXT, A_TERM, A_REFRESH, A_OPEN, A_RENAME, A_DELETE, A_PIN, A_ADD };
extern void wm_dirty(void); extern void wm_file_icon(int x,int y,int sz,const char *path,int index); extern void wm_shadow(int x,int y,int w,int h);
extern void wm_panel(int x,int y,int w,int h,int r);
/* "Delete ...?": a panel of the desktop's own. It cannot be a MessageBox: input is handled by whichever thread runs the window
   manager at that moment, and that must not wait for an answer. */
#define ASK_W 380
#define ASK_H 150
static int ask, ask_hover=-1; static char ask_path[FS_PATH+1], ask_name[NAMEMAX];
static struct { const char *title, *text, *yes, *no; void (*cb)(int); } askq;       /* another part of the kernel's question (desktop_ask); cb 0: "Delete?" */
extern void fs_flush(void);
static const struct font *ui(int style,int px){ return font_find(style,px); }
static int ends(const char *s,const char *e){ int n=(int)strlen(s), m=(int)strlen(e); return n>m && !stricmp(s+n-m,e); }
void wm_work(int *x,int *y,int *w,int *h);                          /* the screen without the taskbar */
static int per_col(void){ int x,y,w,h; wm_work(&x,&y,&w,&h); int r=(h-16)/ICON_H; return r<1? 1 : r; }
static void cell_pos(int i,int *x,int *y){ int r=per_col(), w,h; wm_work(x,y,&w,&h); *x+=14+(i/r)*ICON_W; *y+=14+(i%r)*ICON_H; }
static void ctx_place(int x,int y,int h,int wide){                  /* the menu at a point, or above it when there is no room below; never over the taskbar */
  int ax,ay,aw,ah; wm_work(&ax,&ay,&aw,&ah); if(x+wide>ax+aw-4) x=ax+aw-4-wide; if(x<ax+4) x=ax+4; if(y+h>ay+ah) y-=h; if(y<ay+4) y=ay+4; if(y+h>ay+ah-4) y=ay+ah-4-h; if(y<4) y=4; ctx_x=x; ctx_y=y;
}
static int icon_at(int mx,int my){
  for(int i=0;i<nic;i++){ int x,y; cell_pos(i,&x,&y); if(mx>=x+4&&mx<x+ICON_W-4&&my>=y+2&&my<y+ICON_H-4) return i; }
  return -1;
}
static int name_less(const char *a,const char *b){ return stricmp(a,b)<0; }
static void scan(void){
  struct ramfile *l[MAXI]; int n=fs_list("/Desktop",l,MAXI); char keep[NAMEMAX]; keep[0]=0;
  if(dsel>=0&&dsel<nic) memcpy(keep,ic[dsel].name,NAMEMAX);
  int ord[MAXI]; for(int i=0;i<n;i++) ord[i]=i;
  for(int i=1;i<n;i++){ int v=ord[i], j=i-1;                       /* folders first, then by name */
    while(j>=0 && ((l[ord[j]]->isdir<l[v]->isdir) || (l[ord[j]]->isdir==l[v]->isdir && name_less(fs_leaf(l[v]),fs_leaf(l[ord[j]]))))){ ord[j+1]=ord[j]; j--; }
    ord[j+1]=v; }
  nic=0; dsel=-1;
  for(int i=0;i<n && nic<MAXI;i++){
    struct ramfile *f=l[ord[i]]; struct dicon *d=&ic[nic]; const char *lf=fs_leaf(f); unsigned k=0;
    for(;lf[k]&&k<NAMEMAX-1;k++) d->name[k]=lf[k]; d->name[u8cut(lf,(int)k)]=0; d->isdir=f->isdir;
    k=0; const char *pre="/Desktop/"; for(;pre[k];k++) d->path[k]=pre[k]; for(unsigned j=0;lf[j]&&k<FS_PATH;j++) d->path[k++]=lf[j]; d->path[k]=0;
    d->icon[0]=0; d->icon_index=0; static struct link sl;
    if(!d->isdir && ends(d->name,".exe")) memcpy(d->icon,d->path,strlen(d->path)+1);
    d->folder=d->isdir;
    if(!d->isdir && shell_is_link(d->name) && shell_link(d->path,&sl)){
      if(fs_isdir(sl.target)) d->folder=1;                               /* a shortcut to a folder or a document looks like what it leads to */
      else if(ends(sl.icon,".exe") || stricmp(sl.icon,sl.target) || !fs_find(sl.target)){ memcpy(d->icon,sl.icon,sizeof d->icon); d->icon_index=sl.icon_index; } }
    if(keep[0] && !stricmp(keep,d->name)) dsel=nic;
    nic++;
  }
  scan_gen=fs_gen;
}
static u32 ext_color(const char *n){ const char *e=n; for(const char *p=n;*p;p++) if(*p=='.') e=p+1; u32 h=5381; for(;*e;e++) h=h*33+(u8)*e; static const u32 pal[6]={0x3B82F6,0x10B981,0xF59E0B,0xEF4444,0x8B5CF6,0x06B6D4}; return pal[h%6]; }
static void stem_of(const struct dicon *d,char *out){ int n=(int)strlen(d->name); memcpy(out,d->name,(u64)n+1); if(!d->isdir && shell_is_link(d->name)) out[n-4]=0; }      /* the name as it is shown: a shortcut's has no .lnk, as on Windows */
static void icon_graphic(int x,int y,const struct dicon *d){
  if(d->folder){
    gfx_round_rect(x+2,y+12,52,38,7,0xD9922A); gfx_round_rect(x+2,y+5,24,16,5,0xD9922A);
    gfx_round_rect(x+2,y+18,52,32,7,0xFFC857); gfx_rect_alpha(x+8,y+21,40,1,0xFFFFFF,90);
  } else if(d->icon[0]){ wm_file_icon(x+4,y+4,48,d->icon,d->icon_index); }
  else {
    gfx_round_rect(x+9,y+3,38,50,5,0xC9CED6); gfx_round_rect(x+10,y+4,36,48,4,0xF8F9FB);
    for(int k=0;k<4;k++) gfx_rect(x+16,y+11+k*6,24-(k==3?10:0),2,0xC3C9D2);
    char nm[NAMEMAX]; stem_of(d,nm); const char *e=nm; for(const char *p=nm;*p;p++) if(*p=='.') e=p+1; char tag[20]; int n=0; for(int i=0;i<4&&*e&&e!=nm;i++) n+=u8put(tag+n,ch_upper(u8next(&e))); tag[n]=0;
    if(n){ const struct font *tf=ui(FS_BOLD,10); int w=ui_width(tf,tag,n)+10; gfx_round_rect(x+28-w/2,y+38,w,15,4,ext_color(nm)); ui_text(tf,x+28-w/2+5,y+38+(15-ui_lineh(tf))/2,tag,n,0xFFFFFF); }
  }
}
void desktop_draw(void){
  if(scan_gen!=fs_gen) scan();
  const struct font *f=ui(FS_REGULAR,12);
  for(int i=0;i<nic;i++){
    int x,y; cell_pos(i,&x,&y); struct dicon *d=&ic[i];
    if(i==dsel){ gfx_round_rect_alpha(x+4,y+2,ICON_W-8,ICON_H-6,12,0xFFFFFF,70); gfx_round_rect_alpha(x+5,y+3,ICON_W-10,ICON_H-8,11,wm_accent(),110); }   /* translucent, over the wallpaper */
    else if(i==dhov) gfx_round_rect_alpha(x+4,y+2,ICON_W-8,ICON_H-6,12,0xFFFFFF,34);
    icon_graphic(x+(ICON_W-56)/2,y+8,d);
    if(ren && ren_idx==i){                                         /* in-place rename box */
      int bw=ICON_W-6; gfx_round_rect(x+3,y+68,bw,22,5,0x4C7BC4); gfx_round_rect(x+4,y+69,bw-2,20,4,0xFFFFFF);
      int shown=renlen; while(shown>0 && ui_width(f,renbuf+(renlen-shown),shown)>bw-14) shown=renlen-u8fwd(renbuf,renlen-shown);
      if(ren_fresh && shown>0) gfx_rect(x+9,y+72,ui_width(f,renbuf+(renlen-shown),shown),15,0xBFD6FA);
      ui_text(f,x+9,y+69+(20-ui_lineh(f))/2,renbuf+(renlen-shown),shown,0x111827); int cw=ui_width(f,renbuf+(renlen-shown),shown); gfx_rect(x+9+cw,y+72,1,14,0x2563EB);
      continue;
    }
    char lab[NAMEMAX+4]; stem_of(d,lab); int n=(int)strlen(lab);
    int maxw=ICON_W-10; if(ui_width(f,lab,n)>maxw){ while(n>0 && ui_width(f,lab,n)+ui_width(f,"..",2)>maxw) n=u8back(lab,n); lab[n++]='.'; lab[n++]='.'; lab[n]=0; }
    int tw=ui_width(f,lab,n), tx=x+(ICON_W-tw)/2, ty=y+70;
    ui_text(f,tx+1,ty+1,lab,n,0x0A1226); ui_text(f,tx,ty,lab,n,0xFFFFFF);
  }
}
static void open_icon(int i){ if(i>=0&&i<nic) wm_open(ic[i].path); }
static void unique_name(const char *base,const char *ext,char *out){
  for(int k=1;k<100;k++){ char t[120]; if(k==1) snprintf_(t,sizeof t,"/Desktop/%s%s",base,ext); else snprintf_(t,sizeof t,"/Desktop/%s (%d)%s",base,k,ext); if(!fs_find(t)){ unsigned j=0; for(;t[j]&&j<127;j++) out[j]=t[j]; out[j]=0; return; } }
  out[0]=0;
}
static void start_rename(int i){ if(i<0||i>=nic) return; ren=1; ren_idx=i; stem_of(&ic[i],renbuf); renlen=(int)strlen(renbuf); ren_fresh=1; dsel=i; desk_focus=1; wm_dirty(); }          /* all selected: typing replaces the name */
static void commit_rename(void){
  if(!ren) return; ren=0; if(ren_idx<0||ren_idx>=nic||!renlen){ wm_dirty(); return; }
  if(!ic[ren_idx].isdir && shell_is_link(ic[ren_idx].name)){ memcpy(renbuf+renlen,ic[ren_idx].name+strlen(ic[ren_idx].name)-4,5); renlen+=4; }     /* (it stays a shortcut) */
  if(!stricmp(renbuf,ic[ren_idx].name)){ wm_dirty(); return; }
  char np[FS_PATH+8]; snprintf_(np,sizeof np,"/Desktop/%s",renbuf);
  if(fs_rename(ic[ren_idx].path,np)==0){ scan(); for(int i=0;i<nic;i++) if(!stricmp(ic[i].name,renbuf)) dsel=i; }
  wm_dirty();
}
static void do_action(int act){
  char p[128];
  switch(act){
    case A_NEWDIR: unique_name(tr("New folder"),"",p); if(p[0] && fs_mkdir(p)==0){ scan(); for(int i=0;i<nic;i++) if(!stricmp(ic[i].name,p+9)){ start_rename(i); break; } } break;      /* (behind "/Desktop/") */
    case A_NEWTXT: unique_name(tr("New Text Document"),".txt",p); if(p[0]){ struct ramfile *f=fs_create(p); if(f){ fs_flush(); scan(); for(int i=0;i<nic;i++) if(!stricmp(ic[i].name,p+9)){ start_rename(i); break; } } } break;
    case A_TERM: proc_spawn_cwd("terminal","terminal /Desktop","/Desktop"); break;
    case A_REFRESH: scan(); break;
    case A_ADD: wm_start_menu(); break;                            /* (it says what to do there) */
    case A_PIN: if(ctx_icon>=0 && ctx_icon<nic && !wm_pin(ic[ctx_icon].path,1)) tray_note("The taskbar has no room for more"); break;
    case A_OPEN: open_icon(ctx_icon>=0? ctx_icon : dsel); break;
    case A_RENAME: start_rename(ctx_icon>=0? ctx_icon : dsel); break;
    case A_DELETE: { int i=ctx_icon>=0? ctx_icon : dsel; if(i<0||i>=nic) break;
      memcpy(ask_path,ic[i].path,sizeof ask_path); stem_of(&ic[i],ask_name); ask=1; ask_hover=-1; break; }
  }
  wm_dirty();
}
static void ctx_setup(int icon){
  ctx_icon=icon; ctx_n=0; ctx_cb=0;                                              /* lang: the menu (tools/dev/langcheck.py) */
  if(icon>=0){ ctx_lab[ctx_n]="Open"; ctx_act[ctx_n++]=A_OPEN; if(ends(ic[icon].name,".exe") || shell_is_link(ic[icon].name)){ ctx_lab[ctx_n]="Pin to the taskbar"; ctx_act[ctx_n++]=A_PIN; } ctx_lab[ctx_n]="Rename"; ctx_act[ctx_n++]=A_RENAME; ctx_lab[ctx_n]=0; ctx_act[ctx_n++]=0; ctx_lab[ctx_n]="Delete"; ctx_act[ctx_n++]=A_DELETE; }
  else { ctx_lab[ctx_n]="Add a program..."; ctx_act[ctx_n++]=A_ADD; ctx_lab[ctx_n]="New folder"; ctx_act[ctx_n++]=A_NEWDIR; ctx_lab[ctx_n]="New text document"; ctx_act[ctx_n++]=A_NEWTXT; ctx_lab[ctx_n]=0; ctx_act[ctx_n++]=0;
         ctx_lab[ctx_n]="Open terminal here"; ctx_act[ctx_n++]=A_TERM; ctx_lab[ctx_n]="Refresh"; ctx_act[ctx_n++]=A_REFRESH; }      /* lang: end */
}
#define CW_ (ui_lang? 270 : 220)
static int ctx_h(void){ int h=12; for(int i=0;i<ctx_n;i++) h+= ctx_lab[i]? 32 : 9; return h; }
static int ctx_item_at(int mx,int my){
  if(!ctx||mx<ctx_x||mx>=ctx_x+CW_||my<ctx_y||my>=ctx_y+ctx_h()) return -1;
  int y=ctx_y+6; for(int i=0;i<ctx_n;i++){ int h=ctx_lab[i]? 32 : 9; if(my>=y&&my<y+h) return ctx_lab[i]? i : -1; y+=h; } return -1;
}
static void ask_pos(int *x,int *y){ int w,h; wm_work(x,y,&w,&h); *x+=(w-ASK_W)/2; *y+=(h-ASK_H)/2; }
static int ask_btn(int mx,int my){                                  /* 0 Delete, 1 Cancel, -1 neither */
  int x,y; ask_pos(&x,&y); y+=ASK_H-50; x+=ASK_W-220; if(my<y||my>=y+34) return -1;
  return mx>=x&&mx<x+96? 0 : mx>=x+106&&mx<x+202? 1 : -1;
}
void desktop_ask(const char *title,const char *text,const char *yes,const char *no,void (*cb)(int)){ askq.title=title; askq.text=text; askq.yes=yes; askq.no=no; askq.cb=cb; ask=1; ask_hover=-1; ctx=0; wm_dirty(); }
static void ask_answer(int yes){ ask=0; wm_dirty(); if(askq.cb){ void (*cb)(int)=askq.cb; askq.cb=0; cb(yes); return; } if(yes){ fs_remove_tree(ask_path); scan(); dsel=-1; } }
static void ask_draw(void){
  int x,y; ask_pos(&x,&y); wm_shadow(x,y,ASK_W,ASK_H); wm_panel(x,y,ASK_W,ASK_H,12);
  const struct font *f=ui(FS_REGULAR,14), *b=ui(FS_BOLD,14); char t[NAMEMAX+60]; int n=(int)strlen(ask_name);
  snprintf_(t,sizeof t,tr("Delete \"%s\"?"),ask_name);
  while(n>1 && ui_width(b,t,(int)strlen(t))>ASK_W-40){ n=u8back(ask_name,n); char s[NAMEMAX+4]; memcpy(s,ask_name,(u64)n); memcpy(s+n,"...",4); snprintf_(t,sizeof t,tr("Delete \"%s\"?"),s); }
  const char *say=tr(askq.cb? askq.text : shell_is_link(ask_path)? "Only the shortcut goes, not what it opens." : "This cannot be undone."); if(askq.cb) snprintf_(t,sizeof t,"%s",tr(askq.title));
  ui_text(b,x+20,y+20,t,(int)strlen(t),0xF3F4F6); ui_text(f,x+20,y+48,say,(int)strlen(say),0xC9CED6);
  const char *const lab[2]={tr(askq.cb? askq.yes : "Delete"),tr(askq.cb? askq.no : "Cancel")};
  for(int i=0;i<2;i++){ int bx=x+ASK_W-220+i*106, by=y+ASK_H-50, l=(int)strlen(lab[i]);
    if(i==0) gfx_round_rect(bx,by,96,34,8,askq.cb? wm_accent() : ask_hover==0? 0xEF4444 : 0xDC2626); else gfx_round_rect_alpha(bx,by,96,34,8,0xFFFFFF,ask_hover==1? 60 : 36);
    ui_text(f,bx+48-ui_width(f,lab[i],l)/2,by+(34-ui_lineh(f))/2,lab[i],l,0xFFFFFF); }
}
void desktop_ctx_draw(int over_dock){
  if(ask && !over_dock) ask_draw();
  if(!ctx || over_dock!=(ctx_cb!=0)) return; int h=ctx_h(); wm_shadow(ctx_x,ctx_y,CW_,h);
  wm_panel(ctx_x,ctx_y,CW_,h,12);                                     /* frosted glass, like the Start menu */
  const struct font *f=ui(FS_REGULAR,14); int y=ctx_y+6;
  for(int i=0;i<ctx_n;i++){
    if(!ctx_lab[i]){ gfx_rect_alpha(ctx_x+12,y+4,CW_-24,1,0xFFFFFF,36); y+=9; continue; }
    if(i==ctx_hover) gfx_round_rect_alpha(ctx_x+6,y,CW_-12,30,8,0xFFFFFF,30);
    const char *l=tr(ctx_lab[i]); ui_text(f,ctx_x+18,y+(30-ui_lineh(f))/2,l,(int)strlen(l),!ctx_cb && ctx_act[i]==A_DELETE? 0xF87171 : 0xF3F4F6); y+=32;
  }
}
int desktop_ctx_click(int mx,int my){                               /* returns 1 if the click was consumed */
  if(ask){ int b=ask_btn(mx,my); if(b>=0) ask_answer(b==0); return 1; }
  if(!ctx) return 0; int it=ctx_item_at(mx,my); ctx=0; wm_dirty();
  if(it>=0){ if(ctx_cb) ctx_cb(ctx_act[it]); else do_action(ctx_act[it]); }
  return 1;
}
void desktop_menu(int x,int y,const char *const *lab,const int *act,int n,void (*cb)(int)){
  if(ask) return; if(n>8) n=8; for(int i=0;i<n;i++){ ctx_lab[i]=lab[i]; ctx_act[i]=act[i]; } ctx_n=n; ctx_cb=cb; ctx_icon=-1;
  ctx_place(x,y,ctx_h(),CW_); ctx=1; ctx_hover=-1; wm_dirty();
}
int desktop_ctx_open(void){ return ctx || ask; }
void desktop_hover(int mx,int my){
  if(ask){ int b=ask_btn(mx,my); if(b!=ask_hover){ ask_hover=b; wm_dirty(); } return; }
  int nh=-1, nc=-1; if(ctx) nc=ctx_item_at(mx,my); else nh=icon_at(mx,my);
  if(nh!=dhov||nc!=ctx_hover){ dhov=nh; ctx_hover=nc; wm_dirty(); }
}
void desktop_click(int mx,int my){
  if(ren) commit_rename(); ctx=0; desk_focus=1; int i=icon_at(mx,my);
  if(i>=0){ dsel=i; if(i==click_i && (u32)(ticks-click_t)<700){ click_i=-1; open_icon(i); } else { click_i=i; click_t=ticks; } }
  else { dsel=-1; click_i=-1; }
  wm_dirty();
}
void desktop_rclick(int mx,int my){
  if(ask) return; if(ren) commit_rename(); desk_focus=1; int i=icon_at(mx,my); dsel=i; ctx_setup(i);
  ctx_place(mx,my,ctx_h(),CW_);
  ctx=1; ctx_hover=-1; wm_dirty();
}
void desktop_defocus(void){ desk_focus=0; if(ren){ ren=0; } ctx=0; wm_dirty(); }
int desktop_has_focus(void){ return desk_focus; }
int desktop_key(int vk,int ch){                                      /* returns 1 if consumed */
  if(ask){ if(ch==13||vk=='Y') ask_answer(1); else if(vk==0x1B||vk=='N') ask_answer(0); return 1; }
  if(ren){
    if(ch==13) commit_rename();
    else if(ch==27||vk==0x1B){ ren=0; wm_dirty(); }
    else if(ch==8){ if(ren_fresh){ renlen=0; renbuf[0]=0; ren_fresh=0; } else { renlen=u8back(renbuf,renlen); renbuf[renlen]=0; } wm_dirty(); }
    else if(ch>=32 && ch!=127 && !(ch=='/'||ch=='\\'||ch==':'||ch=='*'||ch=='?'||ch=='"'||ch=='<'||ch=='>'||ch=='|') && (ren_fresh? (renlen=0,renbuf[0]=0,ren_fresh=0,1) : 1) && renlen<NAMEMAX-12){ renlen+=u8put(renbuf+renlen,(u32)ch); renbuf[renlen]=0; wm_dirty(); }
    return 1;
  }
  if(ctx){ if(vk==0x1B||ch==27){ ctx=0; wm_dirty(); return 1; } }
  if(!desk_focus) return 0;
  if(vk==0x2E){ ctx_icon=dsel; do_action(A_DELETE); return 1; }
  if(ch==13){ open_icon(dsel); return 1; }
  if(vk==0x25||vk==0x26||vk==0x27||vk==0x28){
    int r=per_col(); int i=dsel<0? 0 : dsel; if(dsel>=0){ if(vk==0x26&&i%r) i--; else if(vk==0x28&&i%r<r-1&&i+1<nic) i++; else if(vk==0x25&&i>=r) i-=r; else if(vk==0x27&&i+r<nic) i+=r; }
    if(nic) dsel=i; wm_dirty(); return 1;
  }
  return 0;
}
