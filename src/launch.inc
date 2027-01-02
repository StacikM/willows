/* What can be started from the Start menu and the dock (part of wm.c), apart from the built-in programs: the shortcuts installers put into
   Windows' Start menu folders, and the programs pinned to the dock, which are shortcuts too, in the folder where Windows keeps its own. So
   a program gets into either the way it does on Windows: by saving a shortcut (IShellLink, src/shellapi.cpp). */
#define MAXSC 40
#define MAXPIN 16
static struct link sc[MAXSC], pins[MAXPIN]; static int nsc, npins;
static struct ramfile *dir_ls[128];
static void add_links(const char *dir, struct link *to, int *n, int max, int depth){
  int k=fs_list(dir,dir_ls,128); if(k<=0) return; char sub[8][128]; int ns=0;            /* (dir_ls is used again further down: the folders' names are kept) */
  for(int i=0;i<k;i++){ const char *l=fs_leaf(dir_ls[i]);
    if(dir_ls[i]->isdir){ if(depth<3 && ns<8 && strlen(l)<128 && stricmp(l,"Startup")) cpy(sub[ns++],l,128); continue; }
    if(!shell_is_link(l) || *n>=max) continue;
    char p[FS_PATH+4]; ksnprintf(p,sizeof p,"%s\\%s",dir,l); if(!shell_link(p,&to[*n])) continue;
    int dup=0; for(int q=0;q<*n;q++) if(!stricmp(to[q].target,to[*n].target) && !strcmp(to[q].args,to[*n].args)) dup=1; if(!dup) ++*n; }
  for(int i=0;i<ns;i++){ char p[FS_PATH+4]; ksnprintf(p,sizeof p,"%s\\%s",dir,sub[i]); add_links(p,to,n,max,depth+1); }
}
/* C:\System\shortcuts.cfg: one "Name|C:\path\program.exe" per line (written by the terminal's getlibrewolf) */
static void shortcuts_load(void){
  struct ramfile *f=fs_find("/System/shortcuts.cfg"); if(!f || f->isdir || !fs_load(f) || !f->data) return;
  const char *p=(const char *)f->data, *end=p+f->size;
  while(p<end && nsc<MAXSC){
    const char *e=p; while(e<end && *e!='\n') e++;
    const char *bar=p; while(bar<e && *bar!='|') bar++;
    if(bar<e && bar>p){ struct link *l=&sc[nsc]; memset(l,0,sizeof *l); int n=0; for(const char *q=p;q<bar && n<31;q++) l->name[n++]=*q;
      n=0; for(const char *q=bar+1;q<e && *q!='\r' && n<FS_PATH;q++) l->target[n++]=*q; cpy(l->icon,l->target,sizeof l->icon); if(n) nsc++; }
    p=e+1;
  }
}
static void links_refresh(void){                                      /* read again after files changed, but not all the time while something is being saved */
  static int gen=-1; static u32 t; if(gen==fs_gen || (gen!=-1 && (u32)(ticks-t)<500)) return;
  gen=fs_gen; t=ticks; nsc=npins=0; shortcuts_load(); add_links(DIR_PROGRAMS,sc,&nsc,MAXSC,0); add_links(DIR_PROGRAMS_ALL,sc,&nsc,MAXSC,0); add_links(DIR_PINS,pins,&npins,MAXPIN,3);
}
static int has_librewolf(void){ for(int i=0;i<nsc;i++){ int l=strlen(sc[i].target); if(l>=13 && !stricmp(sc[i].target+l-13,"librewolf.exe")) return 1; } return 0; }
static int start_add(const struct link *l); static int link_of(const char *path, struct link *l);
static void link_open(const struct link *l){
  if(!start_add(l) && shell_run(l->target,l->args,l->dir)<0){ char t[200]; ksnprintf(t,sizeof t,tr("%s cannot be started"),l->name); tray_note(t); kdbg("  [shell!] cannot start %s\n",l->target); }
}
static void link_icon(int x,int y,int sz,const struct link *l){
  const u32 *px=file_icon(l->icon,l->icon_index,sz); if(px) gfx_blit_alpha(x,y,sz,sz,px,sz); else app_icon(x,y,sz,l->icon[0]? l->icon : l->target,0);
}

/* ---- the dock: the pinned programs, each with its window when it runs, then the other windows ---- */
#define MAXDK 28
struct dk { u64 win; int pin, st; };                                  /* win 0: no window. pin: its number in pins, or -1. st: 1 + its number in starts, while it is starting */
static int same_program(const char *a, const char *b){                /* two programs, by path or (built in) by name */
  char ka[48], kb[48]; app_key(a,ka,48); app_key(b,kb,48); if(strcmp(ka,kb)) return 0;
  int pa=0, pb=0; for(const char *q=a;*q;q++) pa|= *q=='/'||*q=='\\'; for(const char *q=b;*q;q++) pb|= *q=='/'||*q=='\\'; if(!pa || !pb) return 1;
  struct ramfile *fa=fs_find(a), *fb=fs_find(b); return !fa || !fb || fa==fb;
}
/* Programs on their way. A big one can take long (PhotoCraft is 450 MB, a whole Firefox on a stick a minute), and when nothing shows that, people
   click again and again, and every click started it once more. So its icon is in the dock from the click on and bounces until the first window
   is there; clicking again meanwhile starts nothing. The desktop's own thread does the work (wm_starts_service), reading the file in small
   pieces: nothing stands still. Only programs in files; Willows' own ones open at once. */
#define MAXST 8
static struct start { int id, pid; u32 t0; struct link l; } starts[MAXST]; static int nstarts;
static int start_done; static u32 start_done_t;                      /* the start whose window came last, and when */
static int just_started(const struct wnd *w){                        /* one more impatient click, which would minimize the window the moment it is there */
  return start_done && (u32)(ticks-start_done_t)<2500 && w->owner>0 && w->owner<MAXPROC && procs[w->owner].launch==start_done; }
static int start_add(const struct link *l){                           /* 0: nothing for us, the caller opens it */
  static int ids; struct ramfile *f=fs_find(l->target); int n=(int)strlen(l->target); if(!f || f->isdir || n<5 || stricmp(l->target+n-4,".exe")) return 0;
  for(int i=0;i<nstarts;i++) if(same_program(starts[i].l.target,l->target) && !strcmp(starts[i].l.args,l->args)){
    char t[200]; ksnprintf(t,sizeof t,tr("%s is starting, one moment..."),l->name); tray_note(t); return 1; }
  if(nstarts>=MAXST){ tray_note("Many programs are starting already, one moment..."); return 1; }
  struct start *s=&starts[nstarts++]; s->id=++ids; s->pid=0; s->t0=ticks; s->l=*l; dirty=1; return 1;
}
void wm_starts_service(void){
  static u32 frame; int reading=0;
  for(int i=0;i<nstarts;i++){ struct start *s=&starts[i]; char t[200]; int over=0; t[0]=0;
    if(!s->pid){
      if(reading) continue;                                             /* one after the other: a disk is slower with two at once */
      struct ramfile *f=fs_find(s->l.target); int r= f? fs_load_some(f,8) : -1; if(!r){ reading=1; continue; }
      int pid= r<0? -1 : shell_run(s->l.target,s->l.args,s->l.dir);
      if(pid<=0){ over=1; ksnprintf(t,sizeof t,tr("%s cannot be started"),s->l.name); kdbg("  [shell!] cannot start %s\n",s->l.target); }
      else { s->pid=pid; procs[pid].launch=s->id; over=!procs[pid].img.gui; } }      /* (a console program shows itself in the Console window) */
    else {
      int alive=0; for(int p=1;p<MAXPROC;p++) if(procs[p].used && procs[p].launch==s->id) alive=1;
      for(int k=0;k<MAXW;k++) if(W[k].used && W[k].visible && !(W[k].style&WS_CHILD) && W[k].w>8 && W[k].h>8 && W[k].owner>0 && W[k].owner<MAXPROC && procs[W[k].owner].used && procs[W[k].owner].launch==s->id){ over=1; start_done=s->id; start_done_t=ticks; }
      if(!over && !alive){ over=1; if(proc_last_exit[s->pid]) ksnprintf(t,sizeof t,tr("%s closed before its window opened"),s->l.name); }
      if((u32)(ticks-s->t0)>180000) over=1; }                            /* perhaps one that never shows a window */
    if(over){ if(t[0]) tray_note(t); kdbg("  [shell] %s: %u ms from the click\n",s->l.name,(u32)(ticks-s->t0)); for(int k=i+1;k<nstarts;k++) starts[k-1]=starts[k]; nstarts--; i--; dirty=1; }
  }
  if(nstarts && (u32)(ticks-frame)>=33){ frame=ticks; dirty=1; }
}
static int start_hop(const struct start *s, int high){                /* how far up the icon is: two hops, then a short rest */
  if(!look_anim) return 0; int p=(int)((u32)(ticks-s->t0)%1500); if(p>=1200) return 0; p%=600; return high*4*p*(600-p)/360000;
}
int wm_open(const char *path){                                        /* < 0: it cannot be opened */
  static struct link l; int n=(int)strlen(path); links_refresh();
  if((shell_is_link(path) || (n>4 && !stricmp(path+n-4,".exe"))) && fs_find(path) && link_of(path,&l) && start_add(&l)) return 0;
  return shell_open(path);
}
static int dock_items(struct dk *d){
  links_refresh(); u64 ws[16]; int nw=tb_windows(ws), n=0; for(int i=0;i<npins;i++) d[n++]=(struct dk){0,i,0};
  for(int i=0;i<nw && n<MAXDK;i++){ struct wnd *w=get(ws[i]); int at=-1; if(w->kind!=K_CONSOLE) for(int k=0;k<npins && at<0;k++) if(!d[k].win && same_program(pins[k].target,owner_name(w))) at=k;
    if(at>=0) d[at].win=ws[i]; else d[n++]=(struct dk){ws[i],-1,0}; }
  for(int i=0;i<nstarts && n<MAXDK;i++){ int at=-1; for(int k=0;k<npins && at<0;k++) if(!d[k].win && !d[k].st && same_program(pins[k].target,starts[i].l.target)) at=k;
    if(at>=0) d[at].st=i+1; else d[n++]=(struct dk){0,-1,i+1}; }
  return n;
}
static void make_dirs(const char *path){ char t[FS_PATH+4]; for(int i=0;path[i] && i<FS_PATH;i++){ t[i]=path[i]; if((path[i+1]=='\\' || !path[i+1]) && i>2){ t[i+1]=0; if(!fs_isdir(t)) fs_mkdir(t); } } }
static int link_of(const char *path, struct link *l){                 /* a shortcut for a program (a built-in one is said to be in System32, where Windows has its own) */
  if(shell_is_link(path)) return shell_link(path,l);
  memset(l,0,sizeof *l); app_display(path,l->name,sizeof l->name); int sep=0; for(const char *q=path;*q;q++) sep|= *q=='/'||*q=='\\';
  if(sep){ char c[FS_PATH]; fs_canon(path,c,sizeof c); fs_winpath(c,l->target,sizeof l->target); }
  else { int n=(int)strlen(path); ksnprintf(l->target,sizeof l->target,"C:\\Windows\\System32\\%s%s",path,n>4 && !stricmp(path+n-4,".exe")? "" : ".exe"); }
  cpy(l->icon,l->target,sizeof l->icon); return l->target[0]!=0;
}
static int pin_of(const struct link *l){ for(int i=0;i<npins;i++) if(same_program(pins[i].target,l->target) && !strcmp(pins[i].args,l->args)) return i; return -1; }
static int pin_set(const struct link *l, int on){
  int at=pin_of(l); if(!on) return at<0 || fs_remove(pins[at].file)==0; if(at>=0) return 1; if(npins>=MAXPIN) return 0;
  char p[FS_PATH+4]; make_dirs(DIR_PINS); ksnprintf(p,sizeof p,"%s\\%s.lnk",DIR_PINS,l->name); return shell_link_write(p,l);
}
int wm_pin(const char *path, int on){ static struct link l; links_refresh(); int r= link_of(path,&l) && pin_set(&l,on); dirty=1; return r; }

/* "Add to the desktop": a shortcut in the Desktop folder. One that is there already is left alone; another thing with the same name gets a number */
static void desk_add(const struct link *l){
  char p[FS_PATH+4], t[200]; static struct link old; make_dirs("C:\\Desktop");
  for(int k=1;k<100;k++){
    if(k==1) ksnprintf(p,sizeof p,"C:\\Desktop\\%s.lnk",l->name); else ksnprintf(p,sizeof p,"C:\\Desktop\\%s (%d).lnk",l->name,k);
    if(fs_find(p)){ if(shell_link(p,&old) && !stricmp(old.target,l->target) && !strcmp(old.args,l->args)){ ksnprintf(t,sizeof t,tr("%s is already on the desktop"),l->name); tray_note(t); return; } continue; }
    ksnprintf(t,sizeof t,tr(shell_link_write(p,l)? "%s is on the desktop now" : "%s could not be added to the desktop"),l->name); tray_note(t); return; }
}
int wm_to_desktop(const char *path){                                  /* a program, a shortcut, or any other file or folder */
  static struct link l; int n=(int)strlen(path);
  if(!shell_is_link(path) && !(n>4 && !stricmp(path+n-4,".exe"))){
    char c[FS_PATH]; fs_canon(path,c,sizeof c); struct ramfile *f=fs_find(path); if(!c[0] || (!f && !fs_isdir(path))) return 0;
    memset(&l,0,sizeof l); fs_winpath(c,l.target,sizeof l.target); cpy(l.icon,l.target,sizeof l.icon); const char *lf=c; for(const char *q=c;*q;q++) if(*q=='/' || *q=='\\') lf=q+1; cpy(l.name,lf,sizeof l.name); }
  else if(!link_of(path,&l)) return 0;
  desk_add(&l); dirty=1; return 1;
}

/* the menu of a right click on the dock or in the Start menu */
enum { DM_OPEN=1, DM_PIN, DM_UNPIN, DM_CLOSE, DM_REMOVE, DM_DESK, DM_BAR };
static struct link dm; static u64 dm_win; static int dm_idx;
static void start_action(int code);
static void close_window(u64 h){ struct wnd *w=get(h); if(!w) return; if(w->kind==K_CONSOLE) destroy(h); else if(w->kind==K_SURFACE) proc_kill(w->owner); else post(h,WM_CLOSE,0,0); }
static void dm_do(int act){
  dirty=1; if(act==DM_BAR){ proc_spawn_cmd("settings","settings taskbar"); return; }
  if(act==DM_OPEN){ if(dm_idx>=0){ start_open=demo_open=0; start_action(dm_idx); } else link_open(&dm); }
  else if(act==DM_PIN || act==DM_UNPIN){ if(!pin_set(&dm,act==DM_PIN)) tray_note("The taskbar has no room for more"); }
  else if(act==DM_DESK){ desk_add(&dm); start_open=demo_open=0; }              /* (the Start menu goes away, to show it) */
  else if(act==DM_CLOSE) close_window(dm_win); else if(act==DM_REMOVE && dm.file[0]) fs_remove(dm.file);
}
static void dm_show(int mx, int my, const char *open, int can_pin){
  const char *lab[7]; int act[7], n=0;      /* lang: the menu */
  if(open){ lab[n]=open; act[n++]=DM_OPEN; }
  if(can_pin){ lab[n]="Add to the desktop"; act[n++]=DM_DESK; int p=pin_of(&dm)>=0; lab[n]= p? "Unpin from the taskbar" : "Pin to the taskbar"; act[n++]= p? DM_UNPIN : DM_PIN; }
  if(dm_idx>=0 && dm.file[0]){ lab[n]="Remove from this menu"; act[n++]=DM_REMOVE; }
  if(dm_win){ if(n){ lab[n]=0; act[n++]=0; } lab[n]="Close window"; act[n++]=DM_CLOSE; }      /* lang: end */
  if(n) desktop_menu(mx,my,lab,act,n,dm_do);
}
static void dock_rclick(int mx, int my){
  struct dk d[MAXDK]; int n=dock_items(d), i=tb_button_at(mx,my); struct area a=work_area();
  if(bar_pos==BAR_BOTTOM) my=a.y+a.h-4; else if(bar_pos==BAR_TOP) my=a.y+4; else mx= bar_pos==BAR_LEFT? a.x+4 : a.x+a.w-4;      /* (the menu opens beside the bar) */
  if(i<0){ static const char *const lab[1]= /* lang: on the bar itself */ {"Taskbar settings"}; /* lang: end */ static const int act[1]={DM_BAR}; desktop_menu(mx,my,lab,act,1,dm_do); return; }
  if(i>=n || d[i].st) return; dm_win=d[i].win; dm_idx=-1; struct wnd *w=get(dm_win); int ok=1;
  if(d[i].pin>=0) dm=pins[d[i].pin]; else ok= w && w->kind!=K_CONSOLE && w->owner && link_of(owner_name(w),&dm);
  dm_show(mx,my,ok? (dm_win? /* lang: first line */ "New window" /* lang: end */ : "Open") : 0,ok);
}
static void start_rclick(int mx, int my, int code){
  if(code<0 || code==100 || code==101 || code==102) return; dm_win=0; dm_idx=code; int idx= code>=200? demo_idx[code-200] : main_idx[code], ok=1;
  if(idx==SC_GET_LW || idx==SC_LOG){ memset(&dm,0,sizeof dm); ok=0; } else if(idx>=SC_BASE) dm=sc[idx-SC_BASE]; else ok=link_of(app_name(idx),&dm);
  dm_show(mx,my,"Open",ok);
}
