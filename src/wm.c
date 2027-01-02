#include "kernel.h"
#include "font.h"
/* A small window manager + user32 layer: window classes, window procedures, a message queue,
   title bars/drag/focus, and built-in EDIT / BUTTON / STATIC controls. Windows repaint themselves
   (apps are not asked for WM_PAINT yet). */
typedef i64 (WINAPI *wndproc_t)(u64, u32, u64, i64);
typedef u64 HANDLE;
#define WM_CREATE 0x1
#define WM_DESTROY 0x2
#define WM_SIZE 0x5
#define WM_SETFOCUS 0x7
#define WM_KILLFOCUS 0x8
#define WM_SETTEXT 0xC
#define WM_GETTEXT 0xD
#define WM_GETTEXTLENGTH 0xE
#define WM_PAINT 0xF
#define WM_CLOSE 0x10
#define WM_QUIT 0x12
#define WM_ERASEBKGND 0x14
#define WM_SHOWWINDOW 0x18
#define WM_NCCREATE 0x81
#define WM_KEYDOWN 0x100
#define WM_CHAR 0x102
#define WM_COMMAND 0x111
#define WM_MOUSEMOVE 0x200
#define WM_W_CLICK 0x03EF                                           /* internal: a click on a program's window, decided in its thread (system range, never sent by programs) */
#define WM_LBUTTONDOWN 0x201
#define WM_LBUTTONUP 0x202
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_BORDER 0x00800000u
#define WS_CAPTION 0x00C00000u
#define CW_USEDEFAULT 0x80000000u
#define TITLE_H 32
#define FRAME 1
#define MAXW 512
enum { K_APP, K_EDIT, K_BUTTON, K_STATIC, K_CONSOLE, K_SURFACE, K_CTRL, K_DIALOG };
typedef short i16;
enum { CT_PUSH = 1, CT_CHECK, CT_RADIO, CT_GROUP, CT_STATIC, CT_EDIT, CT_LIST, CT_COMBO, CT_TREE, CT_LINE, CT_PROG };

#define WM_MOUSEWHEEL 0x20A
#define DCBASE 0x4000
extern const unsigned char font8x16[128][16];
#define B_EDIT 1
#define B_BUTTON 2
#define B_STATIC 3
#define B_CTRL 4
#define B_DIALOG 5
#define B_MSGBOX 6                                                  /* MessageBox, Open / Save As (boxes.inc) */
#define B_FILEDLG 7
static u16 wgen[MAXW];                                              /* how often a place in W was used, 1 to 1023: part of the handle, as on Windows. A program that keeps the handle of a window that is gone must not reach somebody's new one */
#define HW(i) (0x10000ull+(u64)(i)*4+((u64)wgen[i]<<20))
#define NEWGEN(i) (wgen[i]=(u16)(wgen[i]%1023+1))
#define COL_FACE 0xD4D0C8
static const struct font *mono_f; static int cell_w=8, cell_h=16;
static void mono_init(void){
  if(mono_f) return; mono_f=font_find(FS_MONO,15);
  if(mono_f->nglyph){ cell_w=(ui_width(mono_f,"MMMMMMMMMM",10)+5)/10; cell_h=ui_lineh(mono_f); }
}
static void cell_char(int x,int y,u32 c,u32 fg){                           /* one character cell, top-left at (x,y) */
  mono_init(); char t[4]; if(mono_f->nglyph){ if(c>32) ui_text(mono_f,x,y,t,u8put(t,c),fg); } else gfx_char(x,y,c<127? (char)c : '?',fg,0,0);
}

struct wnd {
  u8 used, visible, kind, owner, minimized, maximized; i32 rx, ry, rw, rh; i32 pw, ph; u64 parent; u32 style, exstyle; i32 x, y, w, h; u64 proc, userdata, id, extra[8];
  char cls[24]; char *text; u32 tlen, tcap;
  u64 dlgproc, popup;                                             /* a dialog's procedure; the open list of a combo box (userdata is the program's) */
  u32 caret, top_line, left_col; u8 pressed, paint_pending; u32 *pix; i32 stride;
  void *ext; u8 ctype, disabled, sized; i32 check; u32 seq;
  u32 tid;                                                        /* the thread that created it: its messages go to that thread's loop */
  u64 ownerw;                                                     /* top-level windows: the owner window (hWndParent of a popup) */
  u8 custom_frame;                                                /* the program draws its own title bar (WM_NCCALCSIZE gave it the whole window) */
  u8 alpha;                                                       /* frameless popup whose pixels carry alpha (Firefox menus): blended over what is behind */
  u8 ownpix;                                                      /* pix was allocated for this window (backing store): freed with it */
  i32 pixfmt;                                                     /* SetPixelFormat (opengl.inc) */
  u64 icon_s, icon_b;                                             /* WM_SETICON (icons.inc) */
  i32 erase[4];                                                   /* what BeginPaint has to fill with the background first (WM_ERASEBKGND) */
  u64 menu; int menu_hot;                                        /* the menu bar (menu.inc), and which of its menus is open (1...) */
  u8 notab, flash, prog_state; u16 prog; u32 *badge;              /* its button in the dock: not wanted, asking to be looked at, a progress bar (0..1000), a small picture on it (16 x 16) */
};
static void icon_cleanup(int pid); static u64 set_icon(struct wnd *w,u64 which,u64 h); static const u32 *window_icon(struct wnd *w,int sz); static const u32 *file_icon(const char *path,int index,int sz);
struct area { int x, y, w, h; }; static struct area work_area(void);              /* bar.inc: the screen without the taskbar */
static int ti_width(void); static void ti_draw(void); static void ti_popups(void); static int ti_over(int mx,int my); static void ti_mouse(int mx,int my);
static u32 g_seq;
static struct wnd W[MAXW];
static u64 Z[MAXW]; static int nz;                 /* top-level windows, back to front */
static u64 g_focus, g_capture, g_drag; static int drag_dx, drag_dy;
static u64 g_track_leave;                                          /* the window that asked for WM_MOUSELEAVE (TrackMouseEvent) */
static int dirty=1, created, wm_on, start_open, start_hover=-1;
static u64 con_win;

static struct wnd *get(u64 h){
  if(h<0x10000 || ((h-0x10000)&3)) return 0;
  u64 i=((h&0xFFFFF)-0x10000)>>2; return (i<MAXW && W[i].used && HW(i)==h)? &W[i] : 0;
}
static u64 hof(struct wnd *w){ return HW(w-W); }
static void clip_check(void);                                          /* gdi.inc */
static u64 top_visible(void){ for(int i=nz-1;i>=0;i--){ struct wnd *w=get(Z[i]); if(w&&w->visible&&!w->minimized) return Z[i]; } return 0; }
static u64 g_menu_win;
/* the window drawn as the active one: the front one, or the one whose menu is open in front of it */
static int is_active(const struct wnd *w){
  u64 t=top_visible(); if(t && t==g_menu_win){ t=get(t)->ownerw; while(get(t) && (get(t)->style&WS_CHILD)) t=get(t)->parent; } return get(t)==w;
}
static struct { u32 vk, ch; } key_char[MAXPROC];      /* the character of the last key message a program got: a 32-bit program's MSG has no room for it */
int wm_active(void){ return created; }

/* ---- window classes ---- */
/* WNDCLASSA and WNDCLASSEXA have the same x64 layout from offset 8 on: proc 8, cbClsExtra 16, cbWndExtra 20, hInstance 24, hIcon 32,
   hCursor 40, hbrBackground 48, menu name 56, class name 64. A class name may also be given as the atom RegisterClass returned. */
#define MAXCLS 1024                                                 /* per-process classes: every Firefox process registers its own */
static u64 load_menu(u64 inst, const char *name); static int menu_syskey(struct wnd *w, u32 ch); static void menubar_open(struct wnd *w, int i); static int menubar_at(struct wnd *w, int mx);
static void menubar_draw(struct wnd *w, int ox, int oy); static void menus_cleanup(int pid); static void menubar_hover(struct wnd *w, int i);
struct cls { u64 menu; char menu_name[32];                                 /* lpszMenuName: a number, or a name (then menu points to menu_name) */ char name[64];u64 proc, inst, icon, cursor, bg64; u32 bg, style; i32 clsextra, wndextra; int used, owner; };
static struct cls classes[MAXCLS];
static void cpy(char *d, const char *s, int n){ int i=0; for(;s[i]&&i<n-1;i++) d[i]=s[i]; d[i]=0; }
/* window classes belong to the process that registered them (as on Windows): another process - or a new run of the same program
   - registering the same name gets its own class, with its own window procedure */
static int class_mine(const struct cls *c){ return c->used && (c->owner==0 || (cur && c->owner==cur->pid)); }
static struct cls *find_class(const char *n){
  if((u64)n>=0xC000 && (u64)n<0xC000+MAXCLS){ struct cls *c=&classes[(u64)n-0xC000]; return class_mine(c)? c : 0; }   /* an atom */
  if((u64)n<0x10000) return 0;
  for(int i=0;i<MAXCLS;i++) if(class_mine(&classes[i]) && stricmp(classes[i].name,n)==0) return &classes[i]; return 0;
}
static u64 WINAPI w_RegisterClassA(const u8 *wc){
  const char *n=*(const char**)(wc+64); if((u64)n<0x10000) return 0;
  if(find_class(n)){ win32_set_last_error(1410); return 0; }                    /* ERROR_CLASS_ALREADY_EXISTS */
  for(int i=0;i<MAXCLS;i++) if(!classes[i].used){
    struct cls *c=&classes[i]; memset(c,0,sizeof *c); c->used=1; c->owner=cur->pid;
    c->style=*(u32*)(wc+4); c->proc=*(u64*)(wc+8); c->clsextra=*(i32*)(wc+16); c->wndextra=*(i32*)(wc+20); c->inst=*(u64*)(wc+24);
    c->icon=*(u64*)(wc+32); c->cursor=*(u64*)(wc+40); c->bg64=*(u64*)(wc+48); c->bg=(u32)c->bg64;
    c->menu=*(u64*)(wc+56); if(c->menu>=0x10000){ cpy(c->menu_name,(const char*)c->menu,32); c->menu=(u64)c->menu_name; }
    cpy(c->name,n,64); return 0xC000+i;
  }
  win32_set_last_error(8); return 0;
}
/* GetClassInfo(Ex): fills WNDCLASS(EX) from offset 4 (style) on; the name pointer is the one the caller passed */
static u64 class_info(const char *n, const void *callers_name, u8 *wc, int ex){
  struct cls *c=find_class(n); if(!c){ win32_set_last_error(1411); return 0; }    /* ERROR_CLASS_DOES_NOT_EXIST */
  *(u32*)(wc+4)=c->style; *(u64*)(wc+8)=c->proc; *(i32*)(wc+16)=c->clsextra; *(i32*)(wc+20)=c->wndextra; *(u64*)(wc+24)=c->inst;
  *(u64*)(wc+32)=c->icon; *(u64*)(wc+40)=c->cursor; *(u64*)(wc+48)=c->bg64; *(u64*)(wc+56)=0; *(const void**)(wc+64)=callers_name; if(ex) *(u64*)(wc+72)=c->icon;
  return 0xC000+(u64)(c-classes);
}
static i32 WINAPI w_GetClassInfoA(u64 inst, const char *n, u8 *wc){ (void)inst; return class_info(n,n,wc,0)!=0; }
static u64 WINAPI w_GetClassInfoExA(u64 inst, const char *n, u8 *wc){ (void)inst; return class_info(n,n,wc,1); }
static i32 WINAPI w_UnregisterClassA(const char *n, u64 inst){ (void)inst; struct cls *c=find_class(n); if(!c){ win32_set_last_error(1411); return 0; } c->used=0; return 1; }

/* ---- text storage ---- */
static void settext(struct wnd *w, const char *s){
  u32 n=s?strlen(s):0;
  if(n+1>w->tcap){ u32 c=(n+1)*2+32; char *nb=kmalloc(c,16); if(!nb) return; w->text=nb; w->tcap=c; }
  if(n) memcpy(w->text,s,n); w->text[n]=0; w->tlen=n;
}

/* ---- geometry ---- */
static int has_frame(struct wnd *w){ return !(w->style&WS_CHILD) && (w->style&WS_CAPTION)==WS_CAPTION && !w->custom_frame; }
#define MENU_H 20                                                  /* = GetSystemMetrics(SM_CYMENU): programs add it up themselves */
static int menu_h(struct wnd *w){ return w->menu && has_frame(w)? MENU_H : 0; }
static void client_size(struct wnd *w, int *cw, int *ch){
  if(has_frame(w)){ *cw=w->w-2*FRAME; *ch=w->h-FRAME-TITLE_H-FRAME-menu_h(w); if(*ch<0) *ch=0; } else { *cw=w->w; *ch=w->h; }
}
static void client_origin(struct wnd *w, int *ox, int *oy){        /* absolute screen position of the client area */
  if(w->style&WS_CHILD){
    struct wnd *p=get(w->parent); int px=0, py=0; if(p) client_origin(p,&px,&py); *ox=px+w->x; *oy=py+w->y;
  } else if(has_frame(w)){ *ox=w->x+FRAME; *oy=w->y+FRAME+TITLE_H+menu_h(w); } else { *ox=w->x; *oy=w->y; }
}
static void outer_origin(struct wnd *w, int *ox, int *oy){
  if(has_frame(w)){ *ox=w->x; *oy=w->y; } else client_origin(w,ox,oy);
}

/* ---- message plumbing ---- */
static i64 builtin_proc(int id, u64 h, u32 m, u64 wp, i64 lp);
static i64 ctrl_proc(u64 h, u32 m, u64 wp, i64 lp);
static i64 dlg_proc(u64 h, u32 m, u64 wp, i64 lp);
static i64 box_proc(int id, u64 h, u32 m, u64 wp, i64 lp); static void box_draw(struct wnd *w, int cx, int cy);
static i64 call_proc(u64 proc, u64 h, u32 m, u64 wp, i64 lp){
  if(proc<16) return builtin_proc((int)proc,h,m,wp,lp);
  return PROG(proc,((wndproc_t)proc)(h,m,wp,lp));
}
static const char *narrowed_text;                                     /* WM_SETTEXT text Willows hands to a window procedure (always narrow; see DefWindowProcW) */
static int nhooks; static void hook_sent(struct wnd *w, u64 h, u32 m, u64 wp, i64 lp); static void hooks_cleanup(int pid);      /* opengl.inc */
static i64 send_now(u64 h, u32 m, u64 wp, i64 lp);
static i64 send(u64 h, u32 m, u64 wp, i64 lp){
  if(nhooks){ struct wnd *w=get(h); if(w) hook_sent(w,h,m,wp,lp); }
  return send_now(h,m,wp,lp);
}
static i64 send_now(u64 h, u32 m, u64 wp, i64 lp){
  struct wnd *w=get(h); if(!w) return 0;
  if(m!=0x000C) return call_proc(w->proc,h,m,wp,lp);                   /* WM_SETTEXT */
  const char *o=narrowed_text; narrowed_text=(const char*)lp; i64 r=call_proc(w->proc,h,m,wp,lp); narrowed_text=o; return r;
}
/* every process has one queue; each message is tagged with the thread that owns the target window, and a thread's GetMessage /
   PeekMessage only see its own messages (as with Windows' per-thread queues) */
static void post_to(struct proc *p, u32 tid, u64 h, u32 m, u64 wp, i64 lp){
  u32 n=(p->qh+1)&(MSGQ-1); if(n!=p->qt){ p->q[p->qh]=(struct msg){h,m,wp,lp,tid,kb_event_mods}; p->qh=n; SCHED_WAKE(); }
}
/* SendMessage to a window that another thread (of the program, or of another program) made: its procedure runs in that thread, the next time it looks for messages, and the
   sender waits (taking messages sent to itself meanwhile). NSIS installers need it: the thread that copies the files says "done" that way,
   and the last page, with a message loop of its own, belongs to the thread of the window. Shown by the other one, it never ended.
   Willows' own controls are not particular about threads and get theirs at once. On Windows the sender waits as long as it takes; here
   a thread that has not looked for SENT_MS gets its message called in the sender's thread, as Willows did it always before; if it is
   another program's, the sender goes on without an answer (that program's code must not run as part of this one). */
#define NSENT 64
#define SENT_MS 5000
static struct sent { volatile u8 st; u8 pid, spid; u32 to, from, m; u64 h, wp; i64 lp, r; } sents[NSENT];  /* from thread `from` of spid to thread `to` of pid. st: 0 free, 1 waits, 2 its procedure is running, 3 done, 4 running and nobody waits any more */
static i64 send(u64 h, u32 m, u64 wp, i64 lp);
static int sent_waiting(void){ u32 me=thread_cur_tid(); for(int i=0;i<NSENT;i++) if(sents[i].st==1 && sents[i].pid==cur->pid && sents[i].to==me) return 1; return 0; }
static void sent_service(void){
  u32 me=thread_cur_tid(); for(int i=0;i<NSENT;i++){ struct sent *s=&sents[i]; if(s->st!=1 || s->pid!=cur->pid || s->to!=me) continue;
    s->st=2; i64 r=send(s->h,s->m,s->wp,s->lp); s->r=r; s->st= s->st==4? 0 : 3; SCHED_WAKE(); i=-1; }
}
static void sent_cleanup(int pid){                                         /* a program ended */
  for(int i=0;i<NSENT;i++){ struct sent *s=&sents[i]; if(!s->st) continue;
    if(s->pid==pid){ s->r=0; s->st= s->spid==pid || s->st==4? 0 : 3; } else if(s->spid==pid) s->st= s->st==2? 4 : 0; }
}
static int tid_alive(int pid, u32 tid){
  struct proc *p=&procs[pid]; if(!p->used) return 0; if(p->teb && *(u32*)((u8*)p->teb+0x48)==tid) return 1;
  for(int i=0;i<MAXTHR;i++) if(threads[i].used && !threads[i].done && threads[i].pid==pid && threads[i].tid==tid) return 1; return 0;
}
static int sent_late;                                                    /* send_to gave up (SendMessageTimeout) */
static i64 send_to(u64 h, u32 m, u64 wp, i64 lp, u32 limit){               /* SendMessage; limit: of SendMessageTimeout, or 0 */
  struct wnd *w=get(h); u32 me=thread_cur_tid(); sent_late=0;
  if(!w || !w->owner || !w->tid || w->tid==me || (w->proc<16 && !(w->kind==K_DIALOG && w->dlgproc)) || IN_KERNEL(w->proc)) return send(h,m,wp,lp);
  int pid=w->owner, mine=pid==cur->pid; u32 to=w->tid; if(!tid_alive(pid,to)) return mine? send(h,m,wp,lp) : 0;
  for(int k=0;k<NSENT;k++) if((sents[k].st==1 || sents[k].st==3) && !tid_alive(sents[k].spid,sents[k].from)) sents[k].st=0;   /* its sender was ended */
  int i=0; while(i<NSENT && sents[i].st) i++; if(i==NSENT) return mine? send(h,m,wp,lp) : 0;
  struct sent *s=&sents[i]; *s=(struct sent){1,(u8)pid,(u8)cur->pid,to,me,m,h,wp,lp,0}; SCHED_WAKE();
  thread_note_wait("SendMessage to another thread",h,(u64)__builtin_return_address(0));
  for(u32 t=ticks; s->st!=3;){ sent_service(); if(s->st==3) break;
    if(s->st==2 && !tid_alive(pid,to)){ s->st=0; thread_end_wait(); return 0; }                                                   /* it ended in the middle */
    if(s->st==1 && (!get(h) || (u32)(ticks-t)>=(limit && limit<SENT_MS? limit : SENT_MS))){ s->st=0; thread_end_wait(); if(!get(h)) return 0; if(limit){ sent_late=1; return 0; }
      kdbg("  [msg] thread %x of %s does not look for messages: %x for its window %s\n",to,procs[pid].name,m,mine? "is handled by the sender" : "is given up"); return mine? send(h,m,wp,lp) : 0; }
    idle_wait(); }
  i64 r=s->r; s->st=0; thread_end_wait(); return r;
}
static int wm_trace(void){ static int t=-1; if(t<0){ struct ramfile *f=fs_find("/System/apitrace.cfg"); t= f && !f->isdir; } return t; }   /* TRACE=1: log window activity */
void wm_dump_queue(int pid){                                       /* Ctrl+F12: what sits in a process's message queue */
  struct proc *p=&procs[pid]; u32 n=(p->qh-p->qt)&(MSGQ-1); if(!n) return;
  kdbg("    message queue: %u of %u used:",n,MSGQ-1); u32 shown=0;
  for(u32 i=p->qt; i!=p->qh && shown<12; i=(i+1)&(MSGQ-1), shown++) kdbg(" [tid %x msg %x hwnd %p]",p->q[i].tid,p->q[i].msg,(void*)p->q[i].hwnd);
  kdbg("\n");
}
static void post(u64 h, u32 m, u64 wp, i64 lp){
  struct wnd *w=get(h); struct proc *p= w? &procs[w->owner] : cur;   /* PostMessage(NULL, ...): the calling thread's own queue */
  { static int t=-1; if(t<0){ struct ramfile *f=fs_find("/System/apitrace.cfg"); t= f && !f->isdir; }
    if(t && (m>=0x8000 || m==WM_MOUSEWHEEL || (w && w->tid!=thread_cur_tid()))) kdbg("  [msg] post %x (wParam %p) to hwnd %p (tid %x, pid %d) from tid %x, queue %u\n",m,(void*)wp,(void*)h,w? w->tid:0,(int)(p-procs),thread_cur_tid(),(p->qh-p->qt)&(MSGQ-1)); }
  /* A move the program has not read yet becomes this one: a busy program goes on from where the pointer is now (dropping the newer ones left
     it at an old place, and programs that take a click's place from the move before it, as winit's do, clicked there). Not past a click. */
  if(w && m==WM_MOUSEMOVE) for(u32 i=p->qh;i!=p->qt;){ i=(i-1)&(MSGQ-1); struct msg *q=&p->q[i]; if(q->hwnd!=h) continue;
    if(q->msg==WM_MOUSEMOVE){ q->wp=wp; q->lp=lp; q->mods=kb_event_mods; return; } if((q->msg>WM_MOUSEMOVE && q->msg<=0x20E) || q->msg==0x2A3 || q->msg==WM_W_CLICK) break; }
  post_to(p, w? w->tid : thread_cur_tid(), h, m, wp, lp);
}
/* WM_MOUSEWHEEL; added to one the program has not read yet, so that a slow page does not go on scrolling long after the fingers stopped */
static void post_wheel(u64 h, int d, i64 lp){
  struct wnd *w=get(h); if(!w) return; struct proc *p=&procs[w->owner];
  for(u32 i=p->qt;i!=p->qh;i=(i+1)&(MSGQ-1)) if(p->q[i].msg==WM_MOUSEWHEEL && p->q[i].hwnd==h){ d+=(short)(p->q[i].wp>>16); d= d>32000? 32000 : d<-32000? -32000 : d;
    p->q[i].wp=((u64)(u16)(short)d<<16)|(mouse_buttons&1); p->q[i].lp=lp; return; }
  post(h,WM_MOUSEWHEEL,((u64)(u16)(short)d<<16)|(mouse_buttons&1),lp);
}

static u64 top_of(u64 h){ struct wnd *w; while((w=get(h)) && (w->style&WS_CHILD) && get(w->parent)) h=w->parent; return get(h)? h : 0; }
static void set_focus(u64 h){
  if(h==g_focus) return;
  { u64 a=top_of(g_focus), b=top_of(h); int pa=a? get(a)->owner : -1, pb=b? get(b)->owner : -1;      /* another top-level window becomes the active one: told before the focus moves, as on
                                                                       Windows. Firefox keeps the buttons of a window it was never told is active disabled ("Save File") */
    if(a!=b){ if(a) post(a,0x06,0,(i64)b); if(pa!=pb){ if(a) post(a,0x1C,0,0); if(b) post(b,0x1C,1,0); } if(b) post(b,0x06,1,(i64)a); } }      /* WM_ACTIVATE, WM_ACTIVATEAPP */
  if(wm_trace()){ struct wnd *w=get(h); kdbg("  [wm] focus -> %p (%s, visible %d, pid %d) from %p\n",(void*)h,w? w->cls : "-",w? w->visible : 0,w? w->owner : -1,CALLER()); }
  u64 old=g_focus; g_focus=h; dirty=1; if(h) desktop_defocus();
  if(get(old)) post(old,WM_KILLFOCUS,h,0);
  if(get(h)) post(h,WM_SETFOCUS,old,0);
}
static void raise_one(u64 h){
  for(int i=0;i<nz;i++) if(Z[i]==h){ for(int j=i;j<nz-1;j++) Z[j]=Z[j+1]; Z[nz-1]=h; dirty=1; return; }
}
static void raise_top(u64 h){                                      /* to the front, with the windows it owns (popups, menus) above it */
  raise_one(h); { struct wnd *w=get(h); if(w) w->flash=0; }
  for(int pass=0;pass<2;pass++) for(int i=0;i<MAXW;i++) if(W[i].used && W[i].ownerw==h && W[i].visible && !(W[i].style&WS_CHILD)) raise_one(HW(i));
}
static u64 first_edit(u64 parent){
  for(int i=0;i<MAXW;i++) if(W[i].used && W[i].parent==parent && W[i].kind==K_EDIT && (W[i].style&WS_CHILD)) return HW(i);
  return 0;
}
static void erase_later(struct wnd *w, const i32 *r){               /* this part (0: everything) gets the class's background at the next BeginPaint */
  static const i32 all[4]={0,0,32767,32767}; if(!r) r=all; i32 *e=w->erase; if(e[2]<=e[0]){ for(int i=0;i<4;i++) e[i]=r[i]; return; }
  for(int i=0;i<2;i++){ if(r[i]<e[i]) e[i]=r[i]; if(r[2+i]>e[2+i]) e[2+i]=r[2+i]; }
}
static void invalidate(struct wnd *w){                              /* ask the program to repaint (WM_PAINT, coalesced) */
  if(w->kind==K_APP) erase_later(w,0);
  if(w->kind==K_APP && !w->paint_pending){ w->paint_pending=1; post(hof(w),WM_PAINT,0,0); }
  dirty=1;
}
/* a window was shown: top-level windows come to the front; they also get the focus unless shown without activation
   (SWP_NOACTIVATE, SW_SHOWNOACTIVATE / SW_SHOWNA, WS_EX_NOACTIVATE) - menus and tooltips must not take the focus from their owner */
static void on_show_ex(struct wnd *w, int activate){
  if(w->exstyle&0x08000000u) activate=0;                            /* WS_EX_NOACTIVATE */
  if(!(w->style&WS_CHILD)){ raise_top(hof(w)); if(activate){ u64 e=first_edit(hof(w)); set_focus(e? e : hof(w)); } }
  invalidate(w);
}
static void on_show(struct wnd *w){ on_show_ex(w,1); }

/* ---- default + built-in window procedures ---- */
static i64 class_erase(struct wnd *w, u64 dc);
static void destroy(u64 h);
static void set_max(struct wnd *w, int on, int in_thread); static void minimize(struct wnd *w);
static i64 def_proc(u64 h, u32 m, u64 wp, i64 lp){
  struct wnd *w=get(h); if(!w) return 0;
  switch(m){
    case 0x112: switch(wp&0xFFF0){                                      /* WM_SYSCOMMAND: what the caption buttons and the window menu do */
      case 0xF030: set_max(w,1,1); return 0;                            /* SC_MAXIMIZE */
      case 0xF120: if(w->minimized){ w->minimized=0; dirty=1; } else set_max(w,0,1); return 0;   /* SC_RESTORE */
      case 0xF020: minimize(w); return 0;                               /* SC_MINIMIZE */
      case 0xF060: post(h,WM_CLOSE,0,0); return 0;                      /* SC_CLOSE */
      case 0xF090: menubar_open(w,menubar_at(w,(int)(short)(lp&0xFFFF))); return 0;   /* SC_MOUSEMENU: a click on the menu bar */
      case 0xF100: menu_syskey(w,(u32)lp); return 0;                    /* SC_KEYMENU */
      } return 0;
    case 0x104: if(wp==0x73){ u64 t=h; while(get(t) && (get(t)->style&WS_CHILD)) t=get(t)->parent; if(get(t)) post(t,0x112,0xF060,0); } return 0;      /* WM_SYSKEYDOWN: Alt+F4 closes the window */
    case 0x106: { u64 t=h; while(get(t) && (get(t)->style&WS_CHILD)) t=get(t)->parent;      /* WM_SYSCHAR: Alt and a letter opens that menu of the bar */
      if(get(t) && menu_h(get(t))) send(t,0x112,0xF100,(i64)(wp&0xFFFF)); return 0; }
    case 0x83: if(wp && lp && !(w->style&WS_CHILD) && (w->style&WS_CAPTION)==WS_CAPTION){ i32 *r=(i32*)lp; r[0]+=FRAME; r[1]+=FRAME+TITLE_H+(w->menu? MENU_H : 0); r[2]-=FRAME; r[3]-=FRAME; }   /* WM_NCCALCSIZE: our frame */
      return 0;
    case 0x47: { const u8 *wpos=(const u8*)lp; u32 fl= wpos? *(const u32*)(wpos+32) : 0;     /* WM_WINDOWPOSCHANGED: as on Windows, WM_SIZE and WM_MOVE follow */
      if(!(fl&1)){ int a,b; client_size(w,&a,&b); send(h,WM_SIZE,w->maximized? 2 : 0,((i64)b<<16)|(a&0xFFFF)); }
      if(!(fl&2)){ int x,y; client_origin(w,&x,&y); send(h,3,0,((i64)(y&0xFFFF)<<16)|(x&0xFFFF)); }
      return 0; }
    case 0x80: return (i64)set_icon(w,wp,(u64)lp);                       /* WM_SETICON */
    case 0x7F: return (i64)(wp==1? w->icon_b : w->icon_s);               /* WM_GETICON */
    case WM_NCCREATE: return 1;
    case WM_ERASEBKGND: return class_erase(w,wp);
    case WM_CLOSE: destroy(h); return 0;
    case WM_SETTEXT: settext(w,(const char*)lp); dirty=1; if(wm_trace() && !(w->style&WS_CHILD)) kdbg("  [wm] %p title: %s\n",(void*)h,lp? (const char*)lp : "(null)"); return 1;
    case WM_GETTEXT: { u64 n=wp? (w->tlen<wp-1? w->tlen : w->text? (u64)u8cut(w->text,(int)(wp-1)) : 0) : 0; if(wp){ memcpy((void*)lp,w->text?w->text:"",n); ((char*)lp)[n]=0; } return n; }
    case WM_GETTEXTLENGTH: return w->tlen;
  }
  return 0;
}

/* EDIT: multiline text with a caret (no selection yet). Newlines are CR LF as in Windows; a lone LF also breaks lines. */
static void ed_ensure(struct wnd *w, u32 extra){
  if(w->tlen+extra+1>w->tcap){ u32 c=(w->tlen+extra+1)*2+64; char *nb=kmalloc(c,16); if(!nb) return; if(w->text) memcpy(nb,w->text,w->tlen+1); w->text=nb; w->tcap=c; }
}
static void ed_insert(struct wnd *w, const char *s, u32 n){
  ed_ensure(w,n); if(!w->text) return;
  memmove(w->text+w->caret+n,w->text+w->caret,w->tlen-w->caret+1); memcpy(w->text+w->caret,s,n); w->tlen+=n; w->caret+=n;
}
static void ed_erase(struct wnd *w, u32 pos, u32 n){ memmove(w->text+pos,w->text+pos+n,w->tlen-pos-n+1); w->tlen-=n; }
static u32 line_start(struct wnd *w, u32 p){ while(p>0 && w->text[p-1]!='\n') p--; return p; }
static u32 line_end(struct wnd *w, u32 p){ while(p<w->tlen && w->text[p]!='\n' && w->text[p]!='\r') p++; return p; }
static u32 ed_next(struct wnd *w, u32 p){ const char *t=w->text; return t[p]=='\r' && t[p+1]=='\n'? p+2 : (u32)u8fwd(t,(int)p); }      /* (a line's end is one step) */
static u32 ed_prev(struct wnd *w, u32 p){ const char *t=w->text; return p>1 && t[p-1]=='\n' && t[p-2]=='\r'? p-2 : (u32)u8back(t,(int)p); }
static u32 ed_cols(struct wnd *w, u32 a, u32 b){ u32 n=0; for(;a<b;a++) n+=(w->text[a]&0xC0)!=0x80; return n; }      /* characters between two places */
static u32 ed_at(struct wnd *w, u32 s, u32 e, u32 col){ while(col-- && s<e) s=(u32)u8fwd(w->text,(int)s); return s; }
static void ed_key(struct wnd *w, int vk){
  char *t=w->text; if(!t) return; u32 c=w->caret;
  switch(vk){
    case 0x25: if(c>0) c=ed_prev(w,c); break;
    case 0x27: if(c<w->tlen) c=ed_next(w,c); break;
    case 0x24: c=line_start(w,c); break;
    case 0x23: c=line_end(w,c); break;
    case 0x26: { u32 s=line_start(w,c), col=ed_cols(w,s,c); if(s==0) break; u32 e=s-1; if(e>0&&t[e-1]=='\r') e--; c=ed_at(w,line_start(w,e),e,col); break; }
    case 0x28: { u32 e=c; while(e<w->tlen && t[e]!='\n') e++; if(e>=w->tlen) break; c=ed_at(w,e+1,line_end(w,e+1),ed_cols(w,line_start(w,c),c)); break; }
    case 0x2E: if(c<w->tlen) ed_erase(w,c,ed_next(w,c)-c); break;
  }
  w->caret=c; dirty=1;
}
static void ed_char(struct wnd *w, int ch){
  if(ch==8){ if(w->caret>0){ u32 p=ed_prev(w,w->caret); ed_erase(w,p,w->caret-p); w->caret=p; } }
  else if(ch==13) ed_insert(w,"\r\n",2);
  else if(ch==9) ed_insert(w,"\t",1);
  else if(ch>=32 && ch!=127){ char u[4]; ed_insert(w,u,(u32)u8put(u,(u32)ch)); }
  else return;
  dirty=1;
}
static int ch_cols(char c){ return c=='\t'? 4 : (c&0xC0)==0x80? 0 : 1; }         /* (the bytes after a character's first take no room) */
static void ed_click(struct wnd *w, int x, int y){
  mono_init(); int line=w->top_line+(y-2)/cell_h, col=w->left_col+(x-2)/cell_w; if(!w->text) return;
  u32 p=0; for(int l=0;l<line;l++){ while(p<w->tlen && w->text[p]!='\n') p++; if(p>=w->tlen) break; p++; }
  int cc=0; while(p<w->tlen && w->text[p]!='\n' && w->text[p]!='\r' && cc+ch_cols(w->text[p])<=col){ cc+=ch_cols(w->text[p]); p++; }
  w->caret=p; dirty=1;
}
static i64 builtin_proc(int id, u64 h, u32 m, u64 wp, i64 lp){
  if(id==B_CTRL) return ctrl_proc(h,m,wp,lp);
  if(id==B_DIALOG) return dlg_proc(h,m,wp,lp);
  if(id==B_MSGBOX || id==B_FILEDLG) return box_proc(id,h,m,wp,lp);
  struct wnd *w=get(h); if(!w) return 0;
  if(id==B_EDIT){
    switch(m){
      case WM_SETTEXT: settext(w,(const char*)lp); w->caret=0; w->top_line=w->left_col=0; dirty=1; return 1;
      case WM_KEYDOWN: ed_key(w,(int)wp); return 0;
      case WM_CHAR: ed_char(w,(int)wp); return 0;
      case WM_LBUTTONDOWN: set_focus(h); ed_click(w,(int)(lp&0xFFFF),(int)((lp>>16)&0xFFFF)); return 0;
    }
  } else if(id==B_BUTTON){
    switch(m){
      case WM_LBUTTONDOWN: w->pressed=1; g_capture=h; dirty=1; return 0;
      case WM_LBUTTONUP: if(w->pressed){ w->pressed=0; dirty=1;
          int x=(int)(lp&0xFFFF), y=(int)((lp>>16)&0xFFFF);
          if(x>=0&&x<w->w&&y>=0&&y<w->h) post(w->parent,WM_COMMAND,(w->id&0xFFFF),(i64)h); } return 0;
    }
  }
  return def_proc(h,m,wp,lp);
}

/* ---- window creation / destruction ---- */
static void kill_window(int i){                         /* silent removal (owner process is gone) */
  u64 h=HW(i); if(g_focus==h) g_focus=0; if(g_capture==h) g_capture=0; if(g_drag==h) g_drag=0;
  for(int k=0;k<nz;k++) if(Z[k]==h){ for(int j=k;j<nz-1;j++) Z[j]=Z[j+1]; nz--; break; }
  if(W[i].ownpix && W[i].pix){ heap_free(W[i].pix); W[i].pix=0; } heap_free(W[i].badge); W[i].badge=0;
  W[i].used=0; dirty=1;
}
static void gdi_cleanup(int pid); static i32 WINAPI w_DestroyMenu(u64 h);
void wm_cleanup(int pid){
  extern void shellapi_cleanup(int pid); hooks_cleanup(pid); gdi_cleanup(pid); icon_cleanup(pid); menus_cleanup(pid); shellapi_cleanup(pid);
  sent_cleanup(pid); for(int i=0;i<MAXW;i++) if(W[i].used && W[i].owner==pid) kill_window(i);
  for(int i=0;i<MAXCLS;i++) if(classes[i].used && classes[i].owner==pid) classes[i].used=0;   /* its window classes go with it */
  if(!get(g_track_leave)) g_track_leave=0;
  if(!g_focus) g_focus=top_visible(); dirty=1;
}
static void destroy(u64 h);
static void destroy(u64 h){
  struct wnd *w=get(h); if(!w) return;
  for(int i=0;i<MAXW;i++) if(W[i].used && W[i].parent==h) destroy(HW(i));
  send(h,WM_DESTROY,0,0);
  if(g_focus==h) g_focus=0; if(g_capture==h) g_capture=0; if(g_drag==h) g_drag=0; if(g_track_leave==h) g_track_leave=0;
  for(int i=0;i<nz;i++) if(Z[i]==h){ for(int j=i;j<nz-1;j++) Z[j]=Z[j+1]; nz--; break; }
  if(w->ownpix && w->pix){ heap_free(w->pix); w->pix=0; } heap_free(w->badge); w->badge=0;
  if(w->menu){ w_DestroyMenu(w->menu); w->menu=0; }                       /* a window's menu bar goes with it */
  w->used=0; dirty=1;
  if(!g_focus && nz) set_focus(top_visible());
}
static int ctrl_type_for(const char *cls, u32 style);
static void ask_frame(struct wnd *w);
static int is_dialog_wnd(u64 h);
static u64 make_ctrl(u64 parent, int ct, const char *text, u32 style, int x, int y, int w, int h, u64 id);
static u64 WINAPI w_CreateWindowExA(u32 ex, const char *cls, const char *name, u32 style, i32 x, i32 y, i32 cw, i32 ch,
                                    u64 parent, u64 menu, u64 inst, void *param){
  struct cls *c=find_class(cls);
  if(!gfx_ok || (!c && (u64)cls<0x10000)){ win32_set_last_error(1411); return 0; }
  if(c) cls=c->name;                                                               /* created by atom */
  int msgonly= parent==(u64)-3;                                                    /* HWND_MESSAGE: never shown, not in the window list */
  if(msgonly){ parent=0; style&=~(WS_VISIBLE|WS_CHILD); }
  int idx=-1; for(int i=0;i<MAXW;i++) if(!W[i].used){ idx=i; break; } if(idx<0){ kdbg("  [wm] window table full\n"); win32_set_last_error(8); return 0; }
  struct wnd *w=&W[idx]; memset(w,0,sizeof *w); NEWGEN(idx); w->used=1; w->owner=cur->pid; w->tid=thread_cur_tid(); cpy(w->cls,cls,24);
  w->seq=++g_seq;
  if(!c){ int ct=ctrl_type_for(cls,style); if(ct && (style&WS_CHILD) && (ct>=CT_LIST || is_dialog_wnd(parent))){ w->used=0; u64 hh=make_ctrl(parent,ct,name,style,x,y,cw,ch,menu); if(hh){ dirty=1; } return hh; } }
  if(c){ w->proc=c->proc; w->kind=K_APP; }
  else if(!stricmp(cls,"EDIT")){ w->proc=B_EDIT; w->kind=K_EDIT; }
  else if(!stricmp(cls,"BUTTON")){ w->proc=B_BUTTON; w->kind=K_BUTTON; }
  else if(!stricmp(cls,"STATIC")){ w->proc=B_STATIC; w->kind=K_STATIC; }
  else { w->used=0; return 0; }
  w->style=style; w->exstyle=ex; w->parent=(style&WS_CHILD)? parent : 0; w->id=(style&WS_CHILD)? menu : 0; w->ownerw=(style&WS_CHILD)? 0 : parent;
  if(!(style&WS_CHILD)){
    int n=nz; struct area wa=work_area();
    w->x=(u32)x==CW_USEDEFAULT? wa.x+60+30*n : x; w->y=(u32)y==CW_USEDEFAULT? wa.y+40+30*n : y;
    w->w=(u32)cw==CW_USEDEFAULT? 640 : cw; w->h=(u32)ch==CW_USEDEFAULT? 480 : ch;
    if(has_frame(w)){ if(wa.x && w->x>=0 && w->x<wa.x) w->x=wa.x; if(wa.y && w->y>=0 && w->y<wa.y) w->y=wa.y; }      /* (0,0 is under a taskbar at the top or the left: programs that don't ask for the work area would open there) */
  } else { w->x=x; w->y=y; w->w=cw; w->h=ch; }
  settext(w,name?name:"");
  if(!(style&WS_CHILD) && c) w->menu= menu? menu : c->menu? load_menu(c->inst? c->inst : inst,(const char*)c->menu) : 0;       /* the menu given, or the class's */
  u64 h=hof(w);
  if(!(style&WS_CHILD) && !msgonly) Z[nz++]=h;
  if(wm_trace() && !(style&WS_CHILD)) kdbg("  [wm] CreateWindow %p class %s style %x ex %x at %d,%d %dx%d%s (pid %d)\n",(void*)h,cls,style,ex,w->x,w->y,w->w,w->h,msgonly? " message-only" : "",cur->pid);
  created=1;
  u64 cs[10]={ (u64)param, inst, menu, parent, 0, 0, 0, 0, 0, 0 };             /* CREATESTRUCTA */
  ((i32*)cs)[8]=w->h; ((i32*)cs)[9]=w->w; ((i32*)cs)[10]=w->y; ((i32*)cs)[11]=w->x; ((u32*)cs)[12]=style;
  cs[7]=(u64)name; cs[8]=(u64)cls; ((u32*)cs)[18]=ex;
  if(w->kind==K_APP){
    if(!send(h,WM_NCCREATE,0,(i64)cs) || (i32)send(h,WM_CREATE,0,(i64)cs)==-1){ destroy(h); return 0; }
    ask_frame(w);
    if(style&WS_VISIBLE){ int cw2,ch2; client_size(w,&cw2,&ch2); w->sized=1; send(h,WM_SIZE,0,(ch2<<16)|(cw2&0xFFFF)); }     /* like Windows: WM_SIZE arrives when the window is shown */
  }
  if(style&WS_VISIBLE){ w->visible=1; on_show(w); }
  dirty=1; return h;
}
static i64 WINAPI w_DefWindowProcA(u64 h, u32 m, u64 wp, i64 lp){ return def_proc(h,m,wp,lp); }
static i32 WINAPI w_DestroyWindow(u64 h){ if(!get(h)) return 0; destroy(h); return 1; }
static void pos_changed(struct wnd *w, u32 fl);
static i32 WINAPI w_ShowWindow(u64 h, i32 cmd){
  struct wnd *w=get(h); if(!w) return 0; int was=w->visible; w->visible=cmd!=0;
  if(wm_trace() && !(w->style&WS_CHILD)) kdbg("  [wm] ShowWindow(%p %s, %d)\n",(void*)h,w->cls,cmd);
  if(w->visible && w->kind==K_APP && !w->sized){ w->sized=1; pos_changed(w,4|0x40); }   /* its size and position (WM_WINDOWPOSCHANGED, then WM_SIZE / WM_MOVE), as it is now shown */
  if(!(w->style&WS_CHILD)){                                            /* SW_MAXIMIZE, SW_RESTORE / SW_SHOWNORMAL, SW_MINIMIZE ... */
    if(cmd==3) set_max(w,1,1);
    else if(cmd==9 || cmd==1){ if(w->minimized){ w->minimized=0; dirty=1; } else if(cmd==9) set_max(w,0,1); }
    else if(cmd==6 || cmd==2 || cmd==7 || cmd==11){ minimize(w); w->visible=1; dirty=1; return was; }
  }
  if(w->visible) on_show_ex(w, cmd!=4 && cmd!=8 && cmd!=7);           /* SW_SHOWNOACTIVATE, SW_SHOWNA, SW_SHOWMINNOACTIVE */
  else if(was && g_focus==h){ u64 o=w->ownerw; set_focus(get(o)? o : top_visible()); }   /* a hidden window gives the focus back to its owner */
  dirty=1; return was;
}
/* Does the program draw its own title bar? Ask with WM_NCCALCSIZE, as Windows does: a program that keeps the area where our title
   bar would be (Firefox, Chrome, Electron apps with tabs in the title bar) gets no Willows frame; its WM_NCHITTEST answers then say
   where its caption and buttons are (click_in_context). */
static void pos_changed(struct wnd *w, u32 fl);
static void ask_frame(struct wnd *w){
  if(w->kind!=K_APP || (w->style&WS_CHILD) || (w->style&WS_CAPTION)!=WS_CAPTION) return;
  struct { i32 r[12]; u64 pos; } p; memset(&p,0,sizeof p);
  int ox=w->x, oy=w->y; p.r[0]=ox; p.r[1]=oy; p.r[2]=ox+w->w; p.r[3]=oy+w->h; for(int k=0;k<4;k++){ p.r[4+k]=p.r[k]; p.r[8+k]=p.r[k]; }
  u8 wpos[40]; memset(wpos,0,40); *(u64*)wpos=hof(w); *(i32*)(wpos+16)=ox; *(i32*)(wpos+20)=oy; *(i32*)(wpos+24)=w->w; *(i32*)(wpos+28)=w->h; *(u32*)(wpos+32)=0x20|4;   /* WINDOWPOS: SWP_FRAMECHANGED */
  p.pos=(u64)wpos;
  send(hof(w),0x83,1,(i64)&p);
  u8 custom= p.r[1]-oy < (FRAME+TITLE_H)/2;
  if(custom!=w->custom_frame){
    w->custom_frame=custom; dirty=1;
    if(wm_trace()) kdbg("  [wm] %p %s draws %s title bar\n",(void*)hof(w),w->cls,custom? "its own" : "no");
    if(w->sized) pos_changed(w,2|4);                                       /* the client area changed size: WM_WINDOWPOSCHANGED, then WM_SIZE */
  }
}
/* a window was moved or resized: WM_WINDOWPOSCHANGED with a WINDOWPOS {hwnd, after, x, y, cx, cy, flags}; DefWindowProc turns it
   into WM_SIZE / WM_MOVE (programs such as Firefox take the new size from WM_WINDOWPOSCHANGED itself) */
/* WM_WINDOWPOSCHANGING comes first, with the requested position: the program may change it (or add SWP_NOSIZE / SWP_NOMOVE) and
   that is what happens - as on Windows. Then the change is made and WM_WINDOWPOSCHANGED reports it. */
static void pos_changing(struct wnd *w, i32 *x, i32 *y, i32 *cx, i32 *cy, u32 *fl){
  if(w->kind!=K_APP) return;
  u8 wpos[40]; memset(wpos,0,40); *(u64*)wpos=hof(w); *(i32*)(wpos+16)=*x; *(i32*)(wpos+20)=*y; *(i32*)(wpos+24)=*cx; *(i32*)(wpos+28)=*cy; *(u32*)(wpos+32)=*fl;
  send(hof(w),0x46,0,(i64)wpos);                                      /* WM_WINDOWPOSCHANGING */
  *x=*(i32*)(wpos+16); *y=*(i32*)(wpos+20); *cx=*(i32*)(wpos+24); *cy=*(i32*)(wpos+28); *fl=*(u32*)(wpos+32);
}
static void pos_changed(struct wnd *w, u32 fl){
  if(w->kind!=K_APP) return;
  u8 wpos[40]; memset(wpos,0,40); *(u64*)wpos=hof(w); *(i32*)(wpos+16)=w->x; *(i32*)(wpos+20)=w->y; *(i32*)(wpos+24)=w->w; *(i32*)(wpos+28)=w->h; *(u32*)(wpos+32)=fl;
  send(hof(w),0x47,0,(i64)wpos);                                      /* WM_WINDOWPOSCHANGED */
  if(!(fl&1)) invalidate(w);
}
static i32 WINAPI w_MoveWindow(u64 h, i32 x, i32 y, i32 cw, i32 ch, i32 repaint){
  struct wnd *w=get(h); (void)repaint; if(!w) return 0;
  u32 fl=4|((w->w==cw && w->h==ch)? 1 : 0)|((w->x==x && w->y==y)? 2 : 0);   /* SWP_NOZORDER, SWP_NOSIZE, SWP_NOMOVE */
  if((fl&3)==3) return 1;
  pos_changing(w,&x,&y,&cw,&ch,&fl);
  if(!(fl&2)){ w->x=x; w->y=y; } if(!(fl&1)){ w->w=cw; w->h=ch; } dirty=1;
  pos_changed(w,fl);
  return 1;
}
#define DESKTOP_H 0x7FFF0000ull
static i32 WINAPI w_GetClientRect(u64 h, i32 *r){ if(h==DESKTOP_H){ r[0]=0; r[1]=0; r[2]=(i32)gfx_w; r[3]=(i32)gfx_h-60; return 1; } struct wnd *w=get(h); if(!w) return 0; int cw,ch; client_size(w,&cw,&ch); r[0]=0; r[1]=0; r[2]=cw; r[3]=ch; return 1; }
static i32 WINAPI w_GetWindowRect(u64 h, i32 *r){ if(h==DESKTOP_H){ r[0]=0; r[1]=0; r[2]=(i32)gfx_w; r[3]=(i32)gfx_h-60; return 1; } struct wnd *w=get(h); if(!w) return 0; int ox,oy; outer_origin(w,&ox,&oy); r[0]=ox; r[1]=oy; r[2]=ox+w->w; r[3]=oy+w->h; return 1; }
static u64 WINAPI w_GetParent(u64 h){ struct wnd *w=get(h); return w? w->parent : 0; }
static i32 WINAPI w_IsWindow(u64 h){ return get(h)!=0; }
static i32 WINAPI w_SetWindowTextA(u64 h, const char *s){ return get(h)? (i32)send(h,WM_SETTEXT,0,(i64)s) : 0; }
static i32 WINAPI w_GetWindowTextA(u64 h, char *b, i32 n){ return get(h)? (i32)send(h,WM_GETTEXT,n,(i64)b) : 0; }
static i32 WINAPI w_GetWindowTextLengthA(u64 h){ return get(h)? (i32)send(h,WM_GETTEXTLENGTH,0,0) : 0; }
int wm_is_dialog(u64 h){ struct wnd *w=get(h); return w && w->kind==K_DIALOG; }      /* (wow.c: the dialog procedure has another number for 32-bit programs) */
int wm_shown(u64 h){                                    /* IsWindowVisible: a control in a hidden window does not count as visible (minimized does) */
  for(int n=0;n<64;n++){ struct wnd *w=get(h); if(!w || !w->visible) return 0; if(!(w->style&WS_CHILD)) return 1; h=w->parent; if(!get(h)) return 1; }
  return 0;
}
static i64 WINAPI w_GetWindowLongPtrA(u64 h, i32 i){
  struct wnd *w=get(h); if(!w) return 0;
  switch(i){ case -4: return w->proc; case -21: return w->userdata; case -16: return (w->style&~WS_VISIBLE)|(w->visible? WS_VISIBLE : 0);case -20: return w->exstyle; case -12: return w->id;
             case -6: return procs[w->owner].imagebase; case -8: return w->parent; }                  /* GWLP_HINSTANCE, GWLP_HWNDPARENT */
  if(i==8 && w->kind==K_DIALOG) return (i64)w->dlgproc;                                             /* DWLP_DLGPROC */
  if(i>=0 && i+8<=64) return *(i64*)((u8*)w->extra+i);                                             /* cbWndExtra bytes (64 at most) */
  if(i>=0 && i+4<=64) return *(i32*)((u8*)w->extra+i);
  win32_set_last_error(1413); return 0;                                                            /* ERROR_INVALID_INDEX */
}
static i64 WINAPI w_SetWindowLongPtrA(u64 h, i32 i, i64 v){
  struct wnd *w=get(h); if(!w) return 0; i64 old=w_GetWindowLongPtrA(h,i);
  switch(i){ case -4: w->proc=v; break; case -21: w->userdata=v; break; case -16: w->style=(u32)v; break; case -20: w->exstyle=(u32)v; break; case -12: w->id=v; break;
             case -8: w->parent=(u64)v; break;
             default: if(i==8 && w->kind==K_DIALOG) w->dlgproc=(u64)v; else if(i>=0 && i+8<=64) *(i64*)((u8*)w->extra+i)=v; else if(i>=0 && i+4<=64) *(i32*)((u8*)w->extra+i)=(i32)v; }
  dirty=1; return old;
}
static i32 WINAPI w_GetWindowLongA(u64 h, i32 i){                                  /* the 32-bit versions read 4 bytes of the extra area */
  struct wnd *w=get(h); if(!w) return 0; if(i<0) return (i32)w_GetWindowLongPtrA(h,i);
  return (i+4<=64)? *(i32*)((u8*)w->extra+i) : 0;
}
static i32 WINAPI w_SetWindowLongA(u64 h, i32 i, i32 v){
  struct wnd *w=get(h); if(!w) return 0; if(i<0) return (i32)w_SetWindowLongPtrA(h,i,v);
  if(i+4>64) return 0; i32 old=*(i32*)((u8*)w->extra+i); *(i32*)((u8*)w->extra+i)=v; return old;
}
static u64 WINAPI w_GetAncestor(u64 h, u32 flags){                                  /* GA_PARENT 1, GA_ROOT 2, GA_ROOTOWNER 3 */
  struct wnd *w=get(h); if(!w) return 0;
  if(flags==1) return w->parent? w->parent : DESKTOP_H;
  while(w->parent && get(w->parent)){ h=w->parent; w=get(h); }
  return h;
}
static i64 WINAPI w_CallWindowProcA(u64 proc, u64 h, u32 m, u64 wp, i64 lp){ return call_proc(proc,h,m,wp,lp); }
static i64 WINAPI w_SendMessageA(u64 h, u32 m, u64 wp, i64 lp){ return send_to(h,m,wp,lp,0); }
static i32 WINAPI w_PostMessageA(u64 h, u32 m, u64 wp, i64 lp){ post(h,m,wp,lp); return 1; }
static void WINAPI w_PostQuitMessage(i32 c){ cur->quit=1; cur->quit_code=c; }
static u64 WINAPI w_LoadCursorA(u64 i, const char *n){ return (!i && (u64)n<0x10000)? (u64)n : 1; }   /* IDC_ARROW 32512, IDC_HAND 32649 ... */
static u64 WINAPI w_SetCursor(u64 c){ gfx_cursor_shape(c==32649? 1 : 0); return 1; }
static u64 WINAPI w_SetFocus(u64 h){ u64 o=g_focus; if(get(h)) set_focus(h); return o; }
static u64 WINAPI w_GetFocus(void){ return g_focus; }
static i32 WINAPI w_InvalidateRect(u64 h, void *r, i32 e){
  struct wnd *w=get(h); if(!w){ dirty=1; return 1; } if(w->kind==K_APP && e) erase_later(w,r);
  i32 k[4]; memcpy(k,w->erase,16); invalidate(w); memcpy(w->erase,k,16); return 1;                 /* (without bErase nothing is wiped) */
}
static i32 WINAPI w_UpdateWindow(u64 h){                          /* paint now if a repaint is pending */
  struct wnd *w=get(h); if(w && w->kind==K_APP && w->paint_pending && w->owner==cur->pid){ w->paint_pending=0; send(h,WM_PAINT,0,0); wm_service(); }
  return 1;
}

/* ---- painting ---- */
/* ---- theme ---- */
static const u32 accents[]={0x3B82F6,0x8B5CF6,0xEC4899,0xEF4444,0xF97316,0x16A34A,0x0D9488,0x64748B};      /* Settings > Appearance (apps/settings.c has the same list) */
static u32 accent=0x3B82F6; static int look_glass=1, look_shadow=1, look_anim=1, clock_12h;
#define ACCENT      accent
#define TXT_DARK    0x111827
#define TXT_MUTED   0x6B7280
#define CHROME_BG   0xF5F6F8
#define TB_BG       0x1F2430
#define TB_HOVER    0x2C3444
#define TB_ACTIVE   0x2A3142
#define PANEL_BG    0x1F2430
#define PANEL_LINE  0x394152
#define PANEL_HOVER 0x323B4F
static const struct font *ui(int style,int px){ return font_find(style,px); }
static int fit(const struct font *f,const char *s,int n,int maxw){ int k=0; while(k<n && s[k]){ int e=u8fwd(s,k); if(e>n || ui_width(f,s,e)>maxw) break; k=e; } return k; }      /* how many bytes: whole characters */
static void strcpy_k(char *d,const char *s){ while((*d++=*s++)); }
static int strncmp_ci_(const char *a,const char *b,int n){ const char *e=b+n; while(b<e){ u32 x=ch_lower(u8next(&a)), y=ch_lower(u8next(&b)); if(x!=y) return x<y? -1 : 1; if(!x) return 0; } return 0; }      /* b's first n bytes: the start of a? */
#define strcpy strcpy_k
#include "dialog.inc"
#undef strcpy
static void frame3d(int x,int y,int w,int h,int sunken){
  u32 hi=sunken?0x808080:0xFFFFFF, lo=sunken?0xFFFFFF:0x808080;
  gfx_rect(x,y,w,1,hi); gfx_rect(x,y,1,h,hi); gfx_rect(x,y+h-1,w,1,lo); gfx_rect(x+w-1,y,1,h,lo);
}
static void outline(int x,int y,int w,int h,u32 c){ gfx_rect(x,y,w,1,c); gfx_rect(x,y+h-1,w,1,c); gfx_rect(x,y,1,h,c); gfx_rect(x+w-1,y,1,h,c); }
static void shadow(int x,int y,int w,int h){ gfx_shadow(x,y,w,h,12,18,80,5); }   /* panels and menus: a soft drop shadow */
static u32 name_color(const char *n){
  static const u32 pal[8]={0x3B82F6,0x10B981,0xF59E0B,0xEF4444,0x8B5CF6,0x06B6D4,0xEC4899,0x84CC16};
  u32 h=5381; for(;*n;n++) h=h*33+(u8)*n; return pal[h&7];
}
/* "C:\P\putty.exe" -> "putty": the bare lower-case program name used to pick an icon and a display name */
static void app_key(const char *n, char *out, int max){
  const char *s=n; for(const char *p=n;*p;p++) if(*p=='/'||*p=='\\') s=p+1;
  int k=0; for(;s[k] && k<max-1;k++) out[k]=(s[k]>='A'&&s[k]<='Z')? s[k]+32 : s[k]; k=u8cut(s,k); out[k]=0;
  if(k>4 && !strcmp(out+k-4,".exe")) out[k-4]=0;
}
/* name shown in the Start menu: "putty" -> "PuTTY", "notes" -> "Notes" */
static void app_display(const char *n, char *out, int max){
  static const char *const known[][2]={{"winstall","Install Willows"},{"putty","PuTTY"},{"fastfetch","Fastfetch"},{"tmlwn","TMLWN"},{"librewolf","LibreWolf"},{"firefox","Firefox"},{"jstest","JS test"},{"apitest","API test"},{"apitest2","API test 2"},{"apitest3","API test 3"},{"dlgtest","Dialog test"},{"dlltest","DLL test"},{"nettest","Network test"},{"httpd","Web server"}};
  char k[32]; app_key(n,k,32);
  for(unsigned i=0;i<sizeof known/sizeof *known;i++) if(!strcmp(k,known[i][0])){ cpy(out,tr(known[i][1]),max); return; }
  const char *p=k; char cap[40]; int j=u8put(cap,ch_upper(u8next(&p))); cpy(cap+j,p,(int)sizeof cap-j); cpy(out,tr(cap),max);
}
/* Small icons are drawn four times as large and averaged down, which gives every edge 16 steps whatever it is made of; drawing them at their
   size put lines and corners on whole pixels. Drawn once over black and once over white, the difference is how much shows through. The
   results are kept. draw: paints the icon at 0,0, w4 x h4 pixels. */
typedef void (*draw4_t)(int w4,int h4,const char *key,u32 c1,u32 c2,int v);
static const u32 *smooth_px(int w,int h,const char *key,u32 c1,u32 c2,int v,draw4_t draw){
  static struct { char key[32]; void *fn; int w,h,v; u32 c1,c2; u32 *px; } keep[128]; static int next;
  for(unsigned i=0;i<sizeof keep/sizeof *keep;i++) if(keep[i].px && keep[i].fn==(void*)draw && keep[i].w==w && keep[i].h==h && keep[i].v==v && keep[i].c1==c1 && keep[i].c2==c2 && !strcmp(keep[i].key,key)) return keep[i].px;
  u64 n=(u64)w*h*16; u32 *px=heap_alloc((u64)w*h*4), *a=heap_alloc(n*4), *b=heap_alloc(n*4);
  if(px && a && b){
    memset(a,0,n*4); for(u64 i=0;i<n;i++) b[i]=0xFFFFFF;
    gfx_canvas(a,w*4,h*4); draw(w*4,h*4,key,c1,c2,v); gfx_canvas_end(); gfx_canvas(b,w*4,h*4); draw(w*4,h*4,key,c1,c2,v); gfx_canvas_end();
    for(int j=0;j<h;j++) for(int i=0;i<w;i++){
      u32 r=0, g=0, l=0, t=0;                                       /* t: how much of the white shows, summed over 16 dots x 3 colours */
      for(int q=0;q<16;q++){ u64 at=(u64)(j*4+q/4)*(u32)w*4+(u32)(i*4+q%4); u32 p=a[at], s=b[at];
        r+=(p>>16)&255; g+=(p>>8)&255; l+=p&255; t+=((s>>16)&255)-((p>>16)&255)+((s>>8)&255)-((p>>8)&255)+(s&255)-(p&255); }
      px[j*w+i]=((255-(t+24)/48)<<24)|(((r+8)/16)<<16)|(((g+8)/16)<<8)|((l+8)/16); }
    if(keep[next].px) heap_free(keep[next].px);
    keep[next].fn=(void*)draw; keep[next].w=w; keep[next].h=h; keep[next].v=v; keep[next].c1=c1; keep[next].c2=c2; keep[next].px=px; cpy(keep[next].key,key,32); next=(next+1)%(int)(sizeof keep/sizeof *keep);
  } else { heap_free(px); px=0; }
  heap_free(a); heap_free(b); return px;
}
static void smooth(int x,int y,int w,int h,const char *key,u32 c1,u32 c2,int v,draw4_t draw){ const u32 *px=smooth_px(w,h,key,c1,c2,v,draw); if(px) gfx_blit_alpha(x,y,w,h,px,w); }
static void pill_draw(int w,int h,const char *k,u32 c,u32 c2,int v){ (void)k;(void)c2;(void)v; gfx_round_rect(0,0,w,h,(w<h? w : h)/2,c); }
static void pill(int x,int y,int w,int h,u32 c){ smooth(x,y,w,h,"",c,0,0,pill_draw); }      /* small dots and bars with round ends */
#define L16(x0,y0,x1,y1,t,c) gfx_line_aa(x+(x0)*sz/64,y+(y0)*sz/64,x+(x1)*sz/64,y+(y1)*sz/64,(t)*sz/24,c)
static void icon_draw(int sz,int h4,const char *k,u32 c1,u32 c2,int v){
  int x=0, y=0; (void)h4; (void)c1; (void)c2; (void)v;
  #define S(v) ((v)*sz/64)
  if(!strcmp(k,"terminal")||!strcmp(k,"console")||!strcmp(k,"cmd")||!strcmp(k,"powershell")){
    gfx_round_rect(x,y,sz,sz,sz/4,0x3A4256); gfx_round_rect(x+4,y+4,sz-8,sz-8,sz/4-4,0x161B26);
    L16(16,22,28,32,40,0x4ADE80); L16(28,32,16,42,40,0x4ADE80); L16(32,43,48,43,40,0xE5E7EB); return; }
  if(!strcmp(k,"files")||!strcmp(k,"explorer")){
    gfx_round_rect(x+S(4),y+S(10),S(26),S(14),S(5),0xDB9628); gfx_round_rect(x+S(4),y+S(14),S(56),S(42),S(6),0xE3A233);
    gfx_round_rect(x+S(4),y+S(22),S(56),S(34),S(6),0xFFC94D); gfx_rect_alpha(x+S(9),y+S(24),S(46),4,0xFFFFFF,120); return; }
  if(!strcmp(k,"browser")){
    gfx_round_rect(x,y,sz,sz,sz/4,0x0EA5E9); int c=sz/2, r=S(21);
    gfx_round_rect(x+c-r,y+c-r,2*r,2*r,r,0xFFFFFF); gfx_round_rect(x+c-r+S(4),y+c-r+S(4),2*r-S(8),2*r-S(8),r-S(4),0x0EA5E9);
    gfx_round_rect(x+c-S(9),y+c-r,S(18),2*r,S(9),0xFFFFFF); gfx_round_rect(x+c-S(5),y+c-r+S(4),S(10),2*r-S(8),S(5),0x0EA5E9);
    gfx_rect(x+c-r+S(2),y+c-S(2),2*r-S(4),S(4)>0? S(4) : 1,0xFFFFFF); gfx_rect(x+c-S(2),y+c-r+S(2),S(4)>0? S(4) : 1,2*r-S(4),0xFFFFFF); return; }
  if(!strcmp(k,"notes")||!strcmp(k,"notepad")){
    gfx_round_rect(x+S(8),y+S(4),S(48),S(56),S(8),0xFBBF24); gfx_round_rect(x+S(8),y+S(14),S(48),S(46),S(8),0xFFF8E1); gfx_rect(x+S(8),y+S(14),S(48),S(8),0xFFF8E1);
    for(int i=0;i<3;i++) gfx_round_rect(x+S(16),y+S(26+i*9),S(i==2? 20 : 32),S(3)>1? S(3) : 2,1,0xD6A419); return; }
  if(!strcmp(k,"settings")||!strcmp(k,"control")){
    gfx_round_rect(x,y,sz,sz,sz/4,0x64748B); int c=sz/2;
    static const int dx[8]={0,14,20,14,0,-14,-20,-14}, dy[8]={-20,-14,0,14,20,14,0,-14};
    for(int i=0;i<8;i++) gfx_line_aa(x+c,y+c,x+c+dx[i]*sz/64,y+c+dy[i]*sz/64,sz*2,0xF1F5F9);          /* the gear's teeth */
    gfx_round_rect(x+c-S(16),y+c-S(16),S(32),S(32),S(16),0xF1F5F9); gfx_round_rect(x+c-S(7),y+c-S(7),S(14),S(14),S(7),0x64748B); return; }
  if(!strcmp(k,"winstall")){                                       /* an arrow into a drive */
    gfx_round_rect(x,y,sz,sz,sz/4,0x2563EB); gfx_round_rect(x+S(12),y+S(38),S(40),S(14),S(4),0xDBEAFE); gfx_round_rect(x+S(42),y+S(43),S(5),S(4)>0? S(4) : 1,S(2),0x2563EB);
    L16(32,12,32,32,40,0xFFFFFF); L16(22,23,32,33,40,0xFFFFFF); L16(42,23,32,33,40,0xFFFFFF); return; }
  if(!strcmp(k,"snake")){
    gfx_round_rect(x,y,sz,sz,sz/4,0x16A34A); L16(16,46,32,46,72,0xBBF7D0); L16(32,46,32,22,72,0xBBF7D0); L16(32,22,48,22,72,0xBBF7D0);
    gfx_round_rect(x+S(45),y+S(18),S(5),S(5),S(3),0x14532D); gfx_round_rect(x+S(44),y+S(42),S(8),S(8),S(4),0xF87171); return; }
  if(!strcmp(k,"paint")){
    gfx_round_rect(x,y,sz,sz,sz/4,0xF97316); int c=sz/2; gfx_round_rect(x+c-S(20),y+c-S(18),S(40),S(36),S(18),0xFFF7ED);
    static const u32 dots[4]={0xEF4444,0x3B82F6,0x22C55E,0xEAB308}; for(int i=0;i<4;i++) gfx_round_rect(x+S(18+i*8),y+S(i&1? 30 : 22),S(7),S(7),S(4),dots[i]); return; }
  if(!strcmp(k,"putty")){
    gfx_round_rect(x,y,sz,sz,sz/4,0x334155); gfx_round_rect(x+S(10),y+S(12),S(30),S(22),S(4),0xCBD5E1); gfx_round_rect(x+S(13),y+S(15),S(24),S(15),S(2),0x0F172A);
    gfx_round_rect(x+S(24),y+S(30),S(30),S(22),S(4),0xE2E8F0); gfx_round_rect(x+S(27),y+S(33),S(24),S(15),S(2),0x0F172A); L16(30,37,36,41,24,0x4ADE80); return; }
  if(!strcmp(k,"fastfetch")){
    gfx_round_rect(x,y,sz,sz,sz/4,0x7C3AED); for(int i=0;i<4;i++){ gfx_round_rect(x+S(14),y+S(16+i*9),S(6),S(5),S(2),0xC4B5FD); gfx_round_rect(x+S(24),y+S(16+i*9),S(i&1? 18 : 26),S(5),S(2),0xFFFFFF); } return; }
  if(!strcmp(k,"syslog")){                                           /* lines of a log */
    gfx_round_rect(x,y,sz,sz,sz/4,0x475569); for(int i=0;i<4;i++){ gfx_round_rect(x+S(14),y+S(16+i*9),S(5),S(5),S(2),i==2? 0xFBBF24 : 0x4ADE80); gfx_round_rect(x+S(23),y+S(16+i*9),S(i&1? 19 : 27),S(5),S(2),0xE2E8F0); } return; }
  if(!strcmp(k,"getlibrewolf")){                                  /* download arrow: "Get LibreWolf" */
    gfx_round_rect(x,y,sz,sz,sz/2,0x16A34A); L16(32,16,32,44,48,0xFFFFFF); L16(20,32,32,44,48,0xFFFFFF); L16(44,32,32,44,48,0xFFFFFF); L16(18,50,46,50,40,0xBBF7D0); return; }
  if(!strcmp(k,"librewolf")){
    gfx_round_rect(x,y,sz,sz,sz/2,0x1D74D8); gfx_round_rect(x+S(6),y+S(6),sz-S(12),sz-S(12),(sz-S(12))/2,0x2E8FF0); return; }
  #undef S
  gfx_round_rect(x,y,sz,sz,sz/4,name_color(k));
}
static void app_icon(int x,int y,int sz,const char *name,int selected){
  char k[32]; app_key(name,k,32); (void)selected;
  const u32 *px=file_icon(name,0,sz); if(px){ gfx_blit_alpha(x,y,sz,sz,px,sz); return; }        /* the one in the program itself */
  smooth(x,y,sz,sz,k,0,0,0,icon_draw);
  static const char *const drawn[]={"terminal","console","cmd","powershell","files","explorer","browser","notes","notepad","settings","control","winstall","snake","paint","putty","fastfetch","syslog","getlibrewolf"};
  for(unsigned i=0;i<sizeof drawn/sizeof *drawn;i++) if(!strcmp(k,drawn[i])) return;
  const char *kp=k; char l[4]; int ln=u8put(l,*k? ch_upper(u8next(&kp)) : '?'); const struct font *f=ui(FS_BOLD,sz*5/9);      /* the others: a letter (text is smooth already) */
  ui_text(f,x+(sz-ui_width(f,l,ln))/2,y+(sz-ui_lineh(f))/2,l,ln,0xFFFFFF);
}
#undef L16
/* the program that owns a window, for its taskbar icon */
static const char *owner_name(struct wnd *w){
  static char p[sizeof procs[0].exe+2];                                    /* (a path without a drive is one from the top of C:) */
  for(int i=1;i<MAXPROC;i++) if(procs[i].used && procs[i].pid==(int)w->owner){ const char *e=procs[i].exe; if(!e[0]) return procs[i].name;
    if(e[1]==':' || e[0]=='/') return e; p[0]='/'; cpy(p+1,e,sizeof p-1); return p; }
  return w->text? w->text : "";
}
static void wnd_icon(struct wnd *w,int x,int y,int sz,const char *name){      /* the one the program gave its window, or its file's */
  const u32 *px=window_icon(w,sz); if(px) gfx_blit_alpha(x,y,sz,sz,px,sz); else app_icon(x,y,sz,name,0);
}

static int hover_part, hover_tb=-1; static u64 hover_win;

static void draw_edit(struct wnd *w, int ax, int ay){
  gfx_rect(ax,ay,w->w,w->h,0xFFFFFF); outline(ax,ay,w->w,w->h,0xA3A9B3);
  mono_init(); int rows=(w->h-4)/cell_h, cols=(w->w-4)/cell_w; if(rows<1||cols<1||!w->text) return;
  int cline=0, ccol=0;                                                       /* caret line/col */
  for(u32 p=0;p<w->caret;p++){ char c=w->text[p]; if(c=='\n'){ cline++; ccol=0; } else if(c!='\r') ccol+=ch_cols(c); }
  if((u32)cline<w->top_line) w->top_line=cline; else if(cline>=(int)w->top_line+rows) w->top_line=cline-rows+1;
  if((u32)ccol<w->left_col) w->left_col=ccol; else if(ccol>=(int)w->left_col+cols) w->left_col=ccol-cols+1;
  u32 p=0; for(u32 l=0;l<w->top_line;l++){ while(p<w->tlen && w->text[p]!='\n') p++; if(p<w->tlen) p++; }
  for(int r=0;r<rows && p<=w->tlen;r++){
    int col=0;
    for(;p<w->tlen && w->text[p]!='\n';p++){
      char c=w->text[p]; if(c=='\r') continue;
      int sc=col-(int)w->left_col;
      if(c!='\t' && ch_cols(c) && sc>=0 && sc<cols){ const char *q=w->text+p; cell_char(ax+2+sc*cell_w,ay+2+r*cell_h,u8next(&q),0x111827); }
      col+=ch_cols(c);
    }
    if(p<w->tlen) p++; else break;
  }
  if(g_focus==hof(w) && ((ticks/500)&1)==0){
    int sx=ccol-(int)w->left_col, sy=cline-(int)w->top_line;
    if(sx>=0&&sx<=cols&&sy>=0&&sy<rows) gfx_rect(ax+2+sx*cell_w,ay+2+sy*cell_h,2,cell_h,ACCENT);
  }
}
static void draw_children(u64 parent, int cx, int cy);
/* The title bar follows the window's content: a dark window (terminal, console) gets a dark bar with light text. */
static u32 title_color(struct wnd *w, int *dark){
  u32 c=0xFFFFFF; *dark=0;
  if(w->kind==K_CONSOLE) c=0x0B0E14;
  else if((w->kind==K_APP||w->kind==K_SURFACE) && w->pix && w->stride>8 && w->ph>8){ c=w->pix[(u64)4*w->stride+4]&0xFFFFFF; }
  else return 0xFFFFFF;
  u32 r=(c>>16)&255, g=(c>>8)&255, b=c&255;
  if((r*299+g*587+b*114)/1000<110){ *dark=1; return c; }
  return 0xFFFFFF;
}
/* Willows window buttons: a cluster of small coloured dots at the right end of the title bar (hover shows the glyph).
   From the right: close (coral), maximize (teal, apps only), minimize (amber). Each dot has a 24px wide hit area. */
#define DOT_PITCH 24
#define DOT_EDGE 18
static int ncap(struct wnd *w){ return w->kind==K_APP? 3 : w->kind==K_DIALOG? 1 : 2; }
static int dots_width(struct wnd *w){ return DOT_PITCH*ncap(w)+DOT_EDGE-DOT_PITCH/2+8; }
static void caption_buttons(struct wnd *w, int ox, int oy){
  int n=ncap(w); int cy=oy+FRAME+TITLE_H/2; int active=is_active(w);
  for(int k=0;k<n;k++){
    int cx=ox+w->w-FRAME-DOT_EDGE-DOT_PITCH*k;
    int part= k==0? 2 : (w->kind==K_APP? (k==1? 3 : 4) : 4);
    int hov=(hover_win==hof(w) && hover_part==part);
    int dk; title_color(w,&dk);
    u32 col= !active && !hov? (dk? 0x4B5563 : 0xC9CED6) : part==2? 0xF2706A : part==3? 0x3CC9A5 : 0xF5B84B;
    gfx_round_rect(cx-7,cy-7,14,14,7,col);
    if(hov){
      u32 fg=0x3A2A1A;
      if(part==2){ gfx_line_aa(cx-3,cy-3,cx+3,cy+3,22,fg); gfx_line_aa(cx+3,cy-3,cx-3,cy+3,22,fg); }
      else if(part==4){ gfx_rect(cx-3,cy,7,2,fg); }
      else if(!w->maximized){ outline(cx-3,cy-3,7,7,fg); }
      else { outline(cx-3,cy-2,6,6,fg); outline(cx-1,cy-4,6,6,fg); }
    }
  }
}
static void draw_wnd_inner(struct wnd *w, int ox, int oy){
  if(!w->visible) return;
  if(w->kind==K_CTRL){ ctrl_draw(w,ox,oy); return; }
  if(w->kind==K_EDIT){ draw_edit(w,ox,oy); return; }
  if(w->kind==K_BUTTON){
    u32 bg=w->pressed? 0xD1D5DB : 0xE5E7EB; gfx_round_rect(ox,oy,w->w,w->h,3,0x9CA3AF); gfx_round_rect(ox+1,oy+1,w->w-2,w->h-2,3,bg);
    const struct font *f=ui(FS_REGULAR,13); int n=w->tlen; if(w->text) ui_text(f,ox+(w->w-ui_width(f,w->text,n))/2,oy+(w->h-ui_lineh(f))/2+(w->pressed?1:0),w->text,n,TXT_DARK);
    return;
  }
  if(w->kind==K_STATIC){
    gfx_rect(ox,oy,w->w,w->h,CHROME_BG); const struct font *f=ui(FS_REGULAR,13);
    if(w->text) ui_text(f,ox+2,oy+(w->h-ui_lineh(f))/2,w->text,fit(f,w->text,w->tlen,w->w-4),TXT_DARK); return;
  }
  int cx, cy, cw, ch;
  if(has_frame(w)){
    int active=is_active(w);
    int dk; u32 tbg=title_color(w,&dk);
    gfx_rect(ox,oy,w->w,w->h,dk? 0x2A303C : (active? 0xC3C9D3 : 0xD5D9E0));         /* a thin neutral outline (the shadow marks the active window) */
    u32 bar= dk? tbg : (active? 0xFFFFFF : 0xF4F5F7);
    gfx_rect(ox+1,oy+1,w->w-2,TITLE_H,bar);
    gfx_rect(ox+1,oy+1+TITLE_H,w->w-2,w->h-2-TITLE_H,CHROME_BG);
    if(!dk) gfx_rect(ox+1,oy+TITLE_H,w->w-2,1,active? 0xE6E8EC : 0xECEEF1);          /* a faint line under a light title bar */
    const struct font *tf=ui(active? FS_BOLD : FS_REGULAR,13);
    const char *on=w->kind==K_CONSOLE? "Console" : owner_name(w); int tx=ox+14;
    if(on && on[0]){ wnd_icon(w,ox+12,oy+1+(TITLE_H-16)/2,16,on); tx=ox+36; }
    if(w->text){ int avail=w->w-(tx-ox)-dots_width(w)-12, k=fit(tf,w->text,w->tlen,avail); ui_text(tf,tx,oy+1+(TITLE_H-ui_lineh(tf))/2,w->text,k,dk? (active? 0xF3F4F6 : 0x9CA3AF) : (active? TXT_DARK : TXT_MUTED)); }
    caption_buttons(w,ox,oy); if(menu_h(w)) menubar_draw(w,ox+FRAME,oy+FRAME+TITLE_H);
  }
  client_origin(w,&cx,&cy); client_size(w,&cw,&ch);
  if(w->kind==K_SURFACE){ gfx_blit_stride(cx,cy,w->pw,w->ph,w->pix,w->stride); return; }
  if(w->kind==K_CONSOLE){
    gfx_rect(cx,cy,cw,ch,0x0C0F14); mono_init();
    for(int r=0;r<CON_ROWS;r++) for(int c=0;c<CON_COLS;c++) if(con_buf[r][c]>' ') cell_char(cx+2+c*cell_w,cy+2+r*cell_h,con_buf[r][c],0xD0D4DC);
    if(g_focus==hof(w) && ((ticks/500)&1)==0) gfx_rect(cx+2+con_cx*cell_w,cy+2+con_cy*cell_h+cell_h-3,cell_w,3,0xD0D4DC);
    return;
  }
  if(w->kind==K_APP && w->pix && w->alpha){ gfx_blit_alpha(cx,cy,w->pw<cw? w->pw : cw,w->ph<ch? w->ph : ch,w->pix,w->stride); draw_children(hof(w),cx,cy); return; }
  gfx_rect(cx,cy,cw,ch,((w->style&WS_CHILD)||w->kind==K_DIALOG)? CHROME_BG : 0xFFFFFF);
  if(w->kind==K_APP && w->pix) gfx_blit_stride(cx,cy,w->pw<cw? w->pw : cw,w->ph<ch? w->ph : ch,w->pix,w->stride);
  if(w->kind==K_DIALOG && (w->proc==B_MSGBOX || w->proc==B_FILEDLG)) box_draw(w,cx,cy);
  draw_children(hof(w),cx,cy);
}
static void draw_wnd(struct wnd *w, int ox, int oy){
  if(!w->visible) return;
  if(!has_frame(w) || w->kind==K_EDIT || w->kind==K_BUTTON || w->kind==K_STATIC || w->kind==K_CTRL){ draw_wnd_inner(w,ox,oy); return; }
  int R= w->maximized? 0 : 10; u32 sv[4][100];
  { int active=is_active(w);                                                     /* the active window floats higher: a deeper shadow */
    if(!w->maximized && look_shadow) gfx_shadow(ox,oy,w->w,w->h,R,active? 30 : 18,active? 120 : 70,active? 10 : 5); }
  int cxs[4]={ox, ox+w->w-R, ox, ox+w->w-R}, cys[4]={oy, oy, oy+w->h-R, oy+w->h-R};
  if(R) for(int k=0;k<4;k++) for(int j=0;j<R;j++) for(int i=0;i<R;i++) sv[k][j*R+i]=gfx_raw_get(cxs[k]+i,cys[k]+j);
  draw_wnd_inner(w,ox,oy);
  if(R) for(int k=0;k<4;k++) for(int j=0;j<R;j++) for(int i=0;i<R;i++){        /* smooth the corners: blend the saved background back in */
    int ci=(k&1)? R-1-i : i, cj=(k&2)? R-1-j : j, cov=gfx_corner_cov(R,ci,cj); if(cov==255) continue;
    int px=cxs[k]+i, py=cys[k]+j; gfx_raw_put(px,py,gfx_blend(sv[k][j*R+i],gfx_raw_get(px,py),cov));
  }
}
static void draw_children(u64 parent, int cx, int cy){
  struct wnd *p=get(parent); int cw=0, ch=0; if(p) client_size(p,&cw,&ch);
  u64 was=gfx_limit(p? cx+cw : 1<<20,p? cy+ch : 1<<20);
  for(int i=0;i<MAXW;i++) if(W[i].used && W[i].parent==parent){ struct wnd *c=&W[i]; draw_wnd(c,cx+c->x,cy+c->y); }
  gfx_unlimit(was);
}

/* ---- taskbar + Start menu ---- */
#include "bar.inc"
/* Start menu: real programs on the main panel; demos/tests live behind "Demos & tests" in a side panel.
   Item codes: 0.. main program, 100 demos toggle, 101 restart, 102 shut down, 200.. demo program. */
#define MAXMAIN 53                                                /* (nine rows with the demos' tile: what fits a screen of 768) */
static int main_idx[MAXMAIN], nmain, demo_idx[40], ndemo, demo_open;
/* Installed programs (launch.inc) are 1000 + their index in main_idx; SC_GET_LW is the "Get LibreWolf" entry shown while none is installed. */
#define SC_BASE 1000
#define SC_GET_LW 1999
#define SC_LOG 1998                                               /* "System log": dmesg without a keyboard, when that is what does not work */
static int tb_windows(u64 *out); static int tb_button_at(int mx,int my);
#include "launch.inc"
static void menu_build(void){
  nmain=ndemo=0; links_refresh();
  for(int i=0;i<app_count();i++){ if(!stricmp(app_name(i),"wificon") || !stricmp(app_name(i),"wificon.exe")) continue;          /* (only of use from the Terminal's "wifi connect") */
    if(app_is_demo(i)){ if(ndemo<40) demo_idx[ndemo++]=i; } else if(nmain<MAXMAIN-2) main_idx[nmain++]=i; }
  int first=nmain;
  for(int i=0;i<nsc && nmain<MAXMAIN-2;i++){ int j=nmain++; for(;j>first && stricmp(sc[i].name,sc[main_idx[j-1]-SC_BASE].name)<0;j--) main_idx[j]=main_idx[j-1]; main_idx[j]=SC_BASE+i; }     /* by name */
  if(!has_librewolf()) main_idx[nmain++]=SC_GET_LW;
  main_idx[nmain++]=SC_LOG;
}
/* a Start menu entry: the key that picks its icon, and the name shown */
static const char *item_key(int idx){ return idx==SC_GET_LW? "getlibrewolf" : idx==SC_LOG? "syslog" : idx>=SC_BASE? sc[idx-SC_BASE].target : app_name(idx); }
static void item_display(int idx, char *out, int max){
  if(idx==SC_GET_LW){ cpy(out,tr("Get LibreWolf"),max); return; }
  if(idx==SC_LOG){ cpy(out,tr("System log"),max); return; }
  if(idx>=SC_BASE){ cpy(out,sc[idx-SC_BASE].name,max); return; }
  app_display(app_name(idx),out,max);
}
/* The Start menu: a glass panel beside the Start button, a grid of program tiles (or the demos, behind a "Demos & tests" tile with a
   way back), and a footer with the user and the power buttons. Codes: 0.. program, 100 demos/back toggle, 101 restart, 102 shut
   down, 200.. demo program. */
#define SM_COLS 6
#define SM_TW (ui_lang? 112 : 96)                                 /* (Russian words are longer) */
#define SM_PAD 20
#define SM_HEAD 52
#define SM_FOOT 64
#define MW (SM_COLS*SM_TW+2*SM_PAD)
static int sm_count(void){ return demo_open? 1+ndemo : nmain+(ndemo? 1 : 0); }
static int sm_rows(void){ int n=sm_count(); return n? (n+SM_COLS-1)/SM_COLS : 1; }
static int sm_th(void){                                            /* tile height: shrink so the menu always fits on screen */
  int avail=work_area().h-16-SM_HEAD-SM_FOOT-2*SM_PAD, h=avail/sm_rows(); return h>92? 92 : h<52? 52 : h;
}
static int sm_code(int g){ if(demo_open) return g==0? 100 : 200+g-1; return g<nmain? g : 100; }   /* grid position -> item code */
static int start_h(void){ return SM_PAD+SM_HEAD+sm_rows()*sm_th()+SM_FOOT; }
static int menu_d; static u32 start_t0;                              /* menu_d: how far it still has to slide out from the taskbar */
static int menu_x(void){ struct area b=bar_area(); return bar_pos==BAR_LEFT? b.x+b.w+8-menu_d : bar_pos==BAR_RIGHT? b.x-8-MW+menu_d : bar_full? 12 : b.x; }
static int menu_y(void){ struct area b=bar_area(); return bar_pos==BAR_BOTTOM? b.y-8-start_h()+menu_d : bar_pos==BAR_TOP? b.y+b.h+8-menu_d : bar_full? 8 : b.y; }
static int sm_power_x(int k){ return menu_x()+MW-SM_PAD-(2-k)*48+4; }        /* the two round power buttons, bottom right */
static int start_item_at(int mx,int my){
  int x0=menu_x(), y0=menu_y();
  if(mx<x0||mx>=x0+MW||my<y0||my>=y0+start_h()) return -1;
  int gy=y0+SM_PAD+SM_HEAD, th=sm_th();
  if(my>=gy && my<gy+sm_rows()*th && mx>=x0+SM_PAD && mx<x0+MW-SM_PAD){
    int g=(my-gy)/th*SM_COLS+(mx-x0-SM_PAD)/SM_TW; return g<sm_count()? sm_code(g) : -1; }
  int fy=y0+start_h()-SM_FOOT+14;
  for(int k=0;k<2;k++){ int bx=sm_power_x(k); if(mx>=bx && mx<bx+40 && my>=fy && my<fy+40) return 101+k; }
  return -1;
}
static int tb_windows(u64 *out){                                  /* top-level visible windows in creation order */
  int n=0; for(int i=0;i<MAXW;i++) if(W[i].used && W[i].visible && !(W[i].style&WS_CHILD) && n<16){
    int appwin=(W[i].exstyle&0x40000)!=0;                                    /* as on Windows: tool windows and owned popups (menus) get no button */
    if(W[i].notab || (!appwin && ((W[i].exstyle&0x80) || get(W[i].ownerw)))) continue;            /* (notab: ITaskbarList::DeleteTab) */
    out[n++]=HW(i); }
  return n;
}
static int in_start_btn(int mx,int my){ return over_bar(mx,my) && bar_along(mx,my)<BAR_PAD+bar_lay(0).t0+3; }      /* up to the screen's corner */
static int tb_button_at(int mx,int my){                          /* which program's tile is there, -1 none */
  if(!over_bar(mx,my)) return -1;
  struct dk d[MAXDK]; int n=dock_items(d); struct barlay l=bar_lay(n); int a=bar_along(mx,my)-l.first;
  return a>=0 && a<n*l.t? a/l.t : -1;
}
static void clock_text(char *out){                                /* at most 9 characters with the 0 */
  int y,mo,d,h,m,s,wd; unix_to_civil(time_now(),&y,&mo,&d,&h,&m,&s,&wd);
  if(clock_12h) ksnprintf(out,9,"%d:%02d %s",h%12? h%12 : 12,m,h<12? "AM" : "PM"); else ksnprintf(out,9,"%02d:%02d",h,m);
}
/* The Willows logo: a weeping willow - a trunk and drooping fronds drawn as smooth curves. */
static void logo_draw(int x,int y,int s,int lw,u32 c1,u32 c2){                 /* lw: the lines' thickness in 1/16 px */
  int cx=x+s/2, crown=y+s*26/100, base=y+s-1;
  gfx_line_aa(cx,base,cx,crown+s/8,lw+2,0xC4B49A);                             /* trunk */
  for(int k=-3;k<=3;k++){
    int ak=k<0? -k : k;
    int ex=cx+k*s*17/100, ey=y+s*(98-ak*7)/100, px=cx+k*s*30/100, py=crown-s*22/100;      /* arch up and out, then droop */
    int r1=(int)((c1>>16)&255), g1=(int)((c1>>8)&255), b1=(int)(c1&255), r2=(int)((c2>>16)&255), g2=(int)((c2>>8)&255), b2=(int)(c2&255);
    u32 col=((u32)(r1+(r2-r1)*ak/3)<<16)|((u32)(g1+(g2-g1)*ak/3)<<8)|(u32)(b1+(b2-b1)*ak/3); int lx=cx, ly=crown;
    for(int t=1;t<=12;t++){ int nx=((12-t)*(12-t)*cx+2*t*(12-t)*px+t*t*ex)/144, ny=((12-t)*(12-t)*crown+2*t*(12-t)*py+t*t*ey)/144; gfx_line_aa(lx,ly,nx,ny,lw,col); lx=nx; ly=ny; }
  }
  gfx_round_rect(cx-s/9,crown-s/9,2*(s/9),2*(s/9),s/9,c1);                       /* crown */
}
void willow_logo(int x,int y,int s,u32 c1,u32 c2){ logo_draw(x,y,s,s>60? s*24/60 : 24,c1,c2); }      /* thicker when drawn large (the boot screen) */
static void logo4_draw(int w,int h,const char *k,u32 c1,u32 c2,int v){ (void)k;(void)v; logo_draw((w-h)/2,0,h,88,c1,c2); }      /* (the fronds reach out wider than it is high) */
/* a frosted-glass panel: a faint light outline, the blurred wallpaper tinted dark, a highlight along the top edge */
static void panel(int x,int y,int w,int h,int r,int tint_a){
  gfx_round_rect_alpha(x,y,w,h,r,0xFFFFFF,34);
  if(wp_blur && look_glass) gfx_glass(x+1,y+1,w-2,h-2,r-1,wp_blur,gfx_w,0x0C101C,tint_a); else gfx_round_rect(x+1,y+1,w-2,h-2,r-1,0x161B28);
  gfx_rect_alpha(x+r,y+1,w-2*r,1,0xFFFFFF,30);
}
void wm_panel(int x,int y,int w,int h,int r){ panel(x,y,w,h,r,165); }        /* (desktop.c: context menus) */
static void tip_draw(int px,int py,int side,const char *s){          /* a small glass label next to a point: above it (BAR_BOTTOM), below, to the right or to the left */
  const struct font *f=ui(FS_REGULAR,13); int n=strlen(s), k=fit(f,s,n,360), w=ui_width(f,s,k)+24, h=ui_lineh(f)+12, x=px-w/2, y=py-h/2;
  if(side==BAR_BOTTOM) y=py-h; else if(side==BAR_TOP) y=py; else if(side==BAR_LEFT) x=px; else x=px-w;
  if(x<6) x=6; if(x+w>(int)gfx_w-6) x=(int)gfx_w-6-w; if(y<6) y=6; if(y+h>(int)gfx_h-6) y=(int)gfx_h-6-h;
  shadow(x,y,w,h); panel(x,y,w,h,9,190); ui_text(f,x+12,y+6,s,k,0xF3F4F6);
}
static void tooltip(int cx,int by,const char *s){ tip_draw(cx,by,BAR_BOTTOM,s); }
static void bar_tip(int at,const char *s,int gap){                   /* ... beside the taskbar, at a place on it */
  struct area c=bar_part(at,0,0); tip_draw(bar_pos==BAR_LEFT? c.x+c.w+gap : bar_pos==BAR_RIGHT? c.x-gap : c.x,bar_pos==BAR_TOP? c.y+c.h+gap : bar_pos==BAR_BOTTOM? c.y-gap : c.y,bar_pos,s);
}
#include "tray.inc"
static void bar_mark(struct area c,int len,u32 col){                 /* under a running program's icon, at the bar's outer edge: a dot, or a line for the one in use */
  int t= len>4? 3 : 4; if(BAR_VERT) pill(bar_pos==BAR_LEFT? c.x+1 : c.x+c.w-1-t,c.y+(c.h-len)/2,t,len,col); else pill(c.x+(c.w-len)/2,bar_pos==BAR_TOP? c.y+1 : c.y+c.h-1-t,len,t,col);
}
static void draw_taskbar(void){
  struct dk d_[MAXDK]; int n=dock_items(d_);
  struct barlay l=bar_lay(n); bar_back();
  /* Start: the willow on a tile of its own */
  { struct area c=bar_part(BAR_PAD,l.t0,4); if(BAR_VERT){ c.y++; c.h-=2; } else { c.x++; c.w-=2; } int ls=c.h-10;
    bar_tile(c,bar_r(c.h),start_open? 62 : hover_tb==-2? 44 : 24); smooth(c.x+(c.w-ls)/2-5,c.y+(c.h-ls)/2-1,ls+10,ls,"",bar_light? 0x0D9488 : 0x5EEAD4,bar_light? 0x16A34A : 0x4ADE80,0,logo4_draw); }
  const char *tip=0; int tipat=0, tipgap=8, is=(l.t<l.t0? l.t : l.t0)-18; if(is<14) is=14; u32 dot=bar_light? 0x64748B : 0x9CA3AF;
  if(hover_tb==-2 && !start_open){ tip=tr("Start"); tipat=BAR_PAD+l.t0/2; }
  for(int i=0;i<n;i++){
    int at=l.first+i*l.t; struct area c=bar_part(at,l.t,0), b=bar_part(at+1,l.t-2,4); int r=bar_r(b.w<b.h? b.w : b.h), ix=c.x+(c.w-is)/2, iy=c.y+(c.h-is)/2;
    struct wnd *w=get(d_[i].win); int act=(w && d_[i].win==top_visible() && !w->minimized), hov=(hover_tb==i); if(act) w->flash=0;
    if(w && w->flash) gfx_round_rect_alpha(b.x,b.y,b.w,b.h,r,0xF59E0B,120);                     /* the program wants to be looked at (FlashWindow) */
    if(act) gfx_round_rect_alpha(b.x,b.y,b.w,b.h,r,ACCENT,bar_light? 64 : 96); else if(hov) bar_tile(b,r,30);
    if(hov) tipat=at+l.t/2;
    if(!w && d_[i].st){ const struct start *s=&starts[d_[i].st-1]; int up=start_hop(s,16);      /* on its way: it hops away from the edge of the screen */
      link_icon(ix+(bar_pos==BAR_LEFT? up : bar_pos==BAR_RIGHT? -up : 0),iy+(bar_pos==BAR_BOTTOM? -up : bar_pos==BAR_TOP? up : 0),is,&s->l); bar_mark(c,4,dot);
      static char st[180]; if(!tip || hov){ ksnprintf(st,sizeof st,tr("Starting %s..."),s->l.name); tip=st; tipat=at+l.t/2; tipgap=16; } continue; }
    if(!w){ const struct link *k=&pins[d_[i].pin]; link_icon(ix,iy,is,k); if(hov){ tip=k->name; tipgap=8; } continue; }      /* pinned, not running */
    const char *on=w->kind==K_CONSOLE? "Console" : owner_name(w); wnd_icon(w,ix,iy,is,on);
    if(w->minimized) gfx_round_rect_alpha(ix,iy,is,is,is/4,bar_light? 0xE5E7EB : 0x0C101C,90);   /* minimized: dimmed */
    if(w->badge) gfx_blit_alpha(ix+is-13,iy+is-13,16,16,w->badge,16);                          /* ITaskbarList3: SetOverlayIcon, SetProgressValue / State */
    if(w->prog_state){ int pw=b.w-10, px=b.x+5, py=b.y+b.h-7, k= w->prog_state==1? pw : pw*w->prog/1000; u32 pc= w->prog_state==4? 0xEF4444 : w->prog_state==8? 0xFBBF24 : 0x4ADE80;
      if(pw>=12){ gfx_round_rect(px,py,pw,4,2,0x1F2937); if(w->prog_state==1){ k=pw/3; gfx_round_rect(px+(int)((ticks/8)%(u32)(pw-k)),py,k,4,2,pc); dirty=1; } else if(k>=4) gfx_round_rect(px,py,k,4,2,pc); } }
    bar_mark(c,act? 16 : 4,act? ACCENT : dot);
    if(hov){ static char dn[96]; app_display(on,dn,sizeof dn); tip= w->text&&w->text[0]? w->text : dn; tipgap=8; }
  }
  draw_tray();
  if(tip && !desktop_ctx_open()) bar_tip(tipat,tip,tipgap);
}
static int isin(int t);
static void arc(int cx,int cy,int r,int a0,int a1,int thick16,u32 c){     /* an arc (angles in 1/4096 turn, 0 = up, clockwise) */
  int lx=cx+isin(a0)*r/1024, ly=cy-isin(a0+1024)*r/1024;
  for(int a=a0+128;a<=a1;a+=128){ int x=cx+isin(a)*r/1024, y=cy-isin(a+1024)*r/1024; gfx_line_aa(lx,ly,x,y,thick16,c); lx=x; ly=y; }
}
/* Icons that are pictures (C:\System\Icons, white on nothing): only their alpha counts, so one picture serves in any colour. They are four
   times as large as they are shown, and smooth() makes them small. */
static struct { const char *file; u32 *px; int w, h; u8 tried; } pics[]={ {"/System/Icons/restart.png",0,0,0,0}, {"/System/Icons/shutdown.png",0,0,0,0}, {"/System/Icons/usb.png",0,0,0,0} };
static void pic_draw(int w,int h,const char *k,u32 c,u32 c2,int i){
  (void)k;(void)c2; u32 *row=heap_alloc((u64)w*4); if(!row) return;
  for(int y=0;y<h;y++){ for(int x=0;x<w;x++){ u32 a=pics[i].px[y*pics[i].h/h*pics[i].w+x*pics[i].w/w]>>24;
      row[x]=a<<24|(((c>>16)&255)*a/255)<<16|(((c>>8)&255)*a/255)<<8|(c&255)*a/255; }
    gfx_blit_alpha(0,y,w,1,row,w); }
  heap_free(row);
}
static void pic_icon(int cx,int cy,int s,int i,u32 c){
  if(!pics[i].px && !pics[i].tried){ pics[i].tried=1; pics[i].px=png_file(pics[i].file,&pics[i].w,&pics[i].h); }
  if(pics[i].px) smooth(cx-s/2,cy-s/2,s,s,"",c,0,i,pic_draw);
}
static void power_icon(int cx,int cy,int kind,u32 c){ pic_icon(cx,cy,28,kind,c); }           /* 0 restart, 1 shut down */
static void grid_draw(int s,int h,const char *n,u32 bg,u32 c2,int v){    /* the "Demos & tests" tile: a rounded square with four dots */
  (void)h;(void)n;(void)c2;(void)v; gfx_round_rect(0,0,s,s,s/4,bg); int d=s/5, g=s/10;
  for(int k=0;k<4;k++) gfx_round_rect(s/2-d-g/2+(k&1)*(d+g),s/2-d-g/2+(k>>1)*(d+g),d,d,d/3,0xFFFFFF);
}
static void grid_glyph(int x,int y,int s,u32 bg){ smooth(x,y,s,s,"",bg,0,0,grid_draw); }
static void draw_start_menu(void){
  if(!start_open) return;
  menu_build();
  int x0=menu_x(), y0=menu_y(), mh=start_h(), th=sm_th(), n=sm_count();
  gfx_shadow(x0,y0,MW,mh,20,30,120,10); panel(x0,y0,MW,mh,20,175);
  const struct font *hf=ui(FS_BOLD,17), *sf=ui(FS_REGULAR,12), *nf=ui(FS_REGULAR,13);
  const char *title=tr(demo_open? "Demos & tests" : "Programs"), *sub=tr(demo_open? "Small programs that show and test what Willows can do" : "Right-click a program to add it to the desktop or the taskbar"), *who=tr("user"), *none=tr("(no programs)");
  ui_text(hf,x0+SM_PAD+8,y0+SM_PAD+2,title,strlen(title),0xF9FAFB); ui_text(sf,x0+SM_PAD+8,y0+SM_PAD+4+ui_lineh(hf),sub,strlen(sub),0x94A3B8);
  int gy=y0+SM_PAD+SM_HEAD, is= th>=84? 40 : th>=72? 34 : 28;
  if(!n) ui_text(nf,x0+SM_PAD+8,gy+8,none,(int)strlen(none),0x94A3B8);
  for(int g=0;g<n;g++){
    int tx=x0+SM_PAD+(g%SM_COLS)*SM_TW, ty=gy+(g/SM_COLS)*th, code=sm_code(g), hov=(start_hover==code);
    if(hov) gfx_round_rect_alpha(tx+3,ty+2,SM_TW-6,th-4,12,0xFFFFFF,30);
    int ix=tx+(SM_TW-is)/2, iy=ty+(th-is-ui_lineh(nf)-6)/2; char nm[128]; const char *key=0;
    if(code==100 && demo_open){ gfx_round_rect(ix,iy,is,is,is/4,0x334155); gfx_line_aa(ix+is*62/100,iy+is*28/100,ix+is*38/100,iy+is/2,36,0xFFFFFF); gfx_line_aa(ix+is*38/100,iy+is/2,ix+is*62/100,iy+is*72/100,36,0xFFFFFF); cpy(nm,tr("Back"),sizeof nm); }
    else if(code==100){ grid_glyph(ix,iy,is,0x6366F1); cpy(nm,tr("Demos"),sizeof nm); }
    else if(code>=200){ key=app_name(demo_idx[code-200]); app_display(key,nm,sizeof nm); }
    else { int idx=main_idx[code]; item_display(idx,nm,sizeof nm); if(idx>=SC_BASE && idx<SC_BASE+MAXSC) link_icon(ix,iy,is,&sc[idx-SC_BASE]); else key=item_key(idx); }
    if(key) app_icon(ix,iy,is,key,0);
    int l=strlen(nm), k=fit(nf,nm,l,SM_TW-10); ui_text(nf,tx+(SM_TW-ui_width(nf,nm,k))/2,iy+is+6,nm,k,0xE5E7EB);
  }
  /* footer: who is signed in, and the power buttons */
  int fy=y0+mh-SM_FOOT; gfx_rect_alpha(x0+1,fy,MW-2,SM_FOOT-1,0x000000,40); gfx_rect_alpha(x0+1,fy,MW-2,1,0xFFFFFF,22);
  { int ax=x0+SM_PAD+8, ay=fy+(SM_FOOT-32)/2; gfx_round_rect(ax,ay,32,32,16,ACCENT); gfx_round_rect(ax+11,ay+6,10,10,5,0xE0ECFF); gfx_round_rect(ax+6,ay+18,20,12,6,0xE0ECFF);
    const struct font *uf=ui(FS_BOLD,13); ui_text(uf,ax+42,fy+(SM_FOOT-ui_lineh(uf))/2,who,(int)strlen(who),0xF3F4F6); }
  static const char *const pw[2]= /* lang: power */ {"Restart","Shut down"};      /* lang: end */
  for(int k=0;k<2;k++){
    int bx=sm_power_x(k), byy=fy+14, hov=(start_hover==101+k);
    gfx_round_rect_alpha(bx,byy,40,40,20,hov? (k? 0xEF4444 : 0xF59E0B) : 0xFFFFFF,hov? 200 : 22);
    power_icon(bx+20,byy+20,k,0xF3F4F6);
    if(hov) tooltip(bx+20,byy-6,tr(pw[k]));
  }
}
static int wp_theme;
/* theme: gradient top/bottom colours + three glow colours */
static const struct { u32 top, bot, g0, g1, g2; } themes[]={
  {0x0B1026,0x1A2A5C,0x7C3AED,0x06B6D4,0x2563EB},   /* Willow (default) */
  {0x07160F,0x123524,0x16A34A,0x65A30D,0x0D9488},   /* Forest */
  {0x1F0B14,0x4A1D2E,0xF97316,0xE11D48,0xA21CAF},   /* Sunset */
  {0x05060A,0x10131C,0x475569,0x334155,0x1E3A8A},   /* Midnight */
  {0x06192B,0x0B3A5C,0x0EA5E9,0x14B8A6,0x3B82F6},   /* Ocean */
  {0x1A1A1D,0x2B2B31,0x9CA3AF,0x6B7280,0x4B5563},   /* Graphite */
  {0x2A1230,0x7A3560,0xF472B6,0xFDA4AF,0xC084FC},   /* Blossom */
  {0x0B2447,0x9A4B2E,0xFBBF24,0xFB7185,0x38BDF8},   /* Dawn */
  {0x04150F,0x06283A,0x34D399,0xA3E635,0x22D3EE},   /* Aurora */
};
#define NTHEMES 9
#define THEME_PICTURE 100                            /* the user's own picture: C:\System\wallpaper.bin, written by the Settings app */
static int wp_stale;
void wm_set_theme(int t){ if(t<0||(t>=NTHEMES && t!=THEME_PICTURE)) t=0; if(t==wp_theme && wallpaper && t!=THEME_PICTURE) return; wp_theme=t; wp_stale=1; dirty=1; }   /* (rebuilt in place) */
int wm_get_theme(void){ return wp_theme; }
/* Settings > Appearance and Date & time. Returns 0 for a setting that is not the window manager's */
int wm_setting(const char *k, int v){
  if(!stricmp(k,"accent")) accent=accents[v>=0 && v<(int)(sizeof accents/sizeof *accents)? v : 0];
  else if(!stricmp(k,"glass")) look_glass=v!=0; else if(!stricmp(k,"shadows")) look_shadow=v!=0; else if(!stricmp(k,"animations")) look_anim=v!=0;
  else if(!stricmp(k,"clock")) clock_12h= v==12;
  else if(!bar_setting(k,v)) return 0;
  dirty=1; return 1;
}
u32 wm_accent(void){ return accent; }
/* wallpaper.bin: "WWP1", width, height, then the pixels (0xRRGGBB, top row first). It was made for one screen size; on another it is
   scaled (bilinear) and cut to fill */
static int picture_load(void){
  struct ramfile *f=fs_find("/System/wallpaper.bin"); if(!f || f->isdir || !fs_load(f) || f->size<12) return 0;
  const u32 *p=(const u32*)f->data; u32 w=p[1], h=p[2]; if(p[0]!=0x31505757 || w<2 || h<2 || w>8192 || h>8192 || f->size<12+(u64)w*h*4) return 0;
  p+=3; if(w==gfx_w && h==gfx_h){ for(u64 i=0;i<(u64)w*h;i++) wallpaper[i]=p[i]&0xFFFFFF; return 1; }
  u64 step= (u64)w*gfx_h<(u64)h*gfx_w? ((u64)(w-1)<<16)/gfx_w : ((u64)(h-1)<<16)/gfx_h, ox=(((u64)(w-1)<<16)-step*(gfx_w-1))/2, oy=(((u64)(h-1)<<16)-step*(gfx_h-1))/2;
  for(u32 y=0;y<gfx_h;y++) for(u32 x=0;x<gfx_w;x++){
    u64 sx=ox+x*step, sy=oy+y*step; u32 ix=(u32)(sx>>16), iy=(u32)(sy>>16); int fx=(int)(sx>>8)&255, fy=(int)(sy>>8)&255;
    if(ix>w-2) ix=w-2; if(iy>h-2) iy=h-2;
    const u32 *q=p+(u64)iy*w+ix; wallpaper[(u64)y*gfx_w+x]=gfx_blend(gfx_blend(q[0],q[1],fx),gfx_blend(q[w],q[w+1],fx),fy); }
  return 1;
}
/* ---- the wallpaper: a deep gradient, soft colour glows and two aurora ribbons (rays streaming upwards), a vignette and a little
   dither against banding. Integer maths only (no floating point in the kernel). Rendered once per theme, with a blurred copy
   (wp_blur) that the frosted-glass panels show through. ---- */
static int isin(int t){                                                  /* sine of t/4096 of a turn, as -1024..1024 (Bhaskara's approximation) */
  t&=4095; int neg=t>=2048; if(neg) t-=2048;
  i64 p=(i64)t*(2048-t); int s=(int)(1024*16*p/(5ll*2048*2048-4*p)); return neg? -s : s;
}
static void blur_pass(const u32 *src,u32 *dst,int W_,int H_,int r,int vert){   /* box blur along rows or columns (running sums) */
  int n= vert? H_ : W_, lines= vert? W_ : H_; int span=2*r+1;
  for(int l=0;l<lines;l++){
    #define PX(i) src[vert? (u64)(i)*W_+l : (u64)l*W_+(i)]
    int sr=0, sg=0, sb=0;
    for(int i=-r;i<=r;i++){ int k= i<0? 0 : i>=n? n-1 : i; u32 c=PX(k); sr+=(c>>16)&255; sg+=(c>>8)&255; sb+=c&255; }
    for(int i=0;i<n;i++){
      dst[vert? (u64)i*W_+l : (u64)l*W_+i]=((u32)(sr/span)<<16)|((u32)(sg/span)<<8)|(u32)(sb/span);
      int ko= i-r<0? 0 : i-r, ki= i+r+1>=n? n-1 : i+r+1; u32 o=PX(ko), c=PX(ki);
      sr+=(int)((c>>16)&255)-(int)((o>>16)&255); sg+=(int)((c>>8)&255)-(int)((o>>8)&255); sb+=(int)(c&255)-(int)(o&255);
    }
    #undef PX
  }
}
static void wallpaper_build(void){
  int W_=gfx_w, H_=gfx_h; u64 n=(u64)W_*H_;
  if(!wallpaper) wallpaper=heap_alloc(n*4);
  if(!wallpaper) return;
  int th_= wp_theme<NTHEMES? wp_theme : 0; u32 T=themes[th_].top, B=themes[th_].bot, c0=themes[th_].g0, c1=themes[th_].g1, c2=themes[th_].g2;
  struct { int cx, cy, r; u32 col; int amax; } g[3]={ {W_*12/100,H_*8/100,W_*45/100,c0,90}, {W_*92/100,H_*20/100,W_*42/100,c1,70}, {W_*55/100,H_*112/100,W_*62/100,c2,120} };
  /* the ribbons: per column, the centre line (two summed waves) and a ray pattern that makes the curtain look */
  static i32 yc[2][4096]; static u8 ray[2][4096]; int nx= W_<4096? W_ : 4096;           /* yc: in 1/16 pixel */
  for(int k=0;k<2;k++) for(int x=0;x<nx;x++){
    int base= k? H_*52/100 : H_*36/100, amp= k? H_/12 : H_/9;
    int wv=isin(x*4096/(W_*(k? 9 : 11)/10)+(k? 1300 : 300))*amp/64 + isin(x*4096/(W_*3/10)+(k? 700 : 2100))*amp/5/64;
    yc[k][x]=base*16+wv;
    int r1=isin(x*4096/37+k*900), r2=isin(x*4096/91+k*1700), r3=isin(x*4096/(W_/3)+k*500);  /* fine rays, broader bands, slow fade along x */
    int v=512+(r1>>2)+(r2>>1); if(v<0) v=0; if(v>1024) v=1024; int f=(r3+1024)>>3; ray[k][x]=(u8)(v*f>>10);
  }
  /* colours and opacities carry 16 bits after the point; the last step rounds to 8 bits with a fine regular pattern (Bayer's), so that dark
     gradients have neither bands nor grain */
  static const u8 bayer[8][8]={{0,32,8,40,2,34,10,42},{48,16,56,24,50,18,58,26},{12,44,4,36,14,46,6,38},{60,28,52,20,62,30,54,22},{3,35,11,43,1,33,9,41},{51,19,59,27,49,17,57,25},{15,47,7,39,13,45,5,37},{63,31,55,23,61,29,53,21}};
  #define CH_(c,s) ((i64)(((c)>>(s))&255)<<16)
  #define TO(c,s,to,a) c[s]+=((to)-c[s])*(a)>>16
  if(wp_theme==THEME_PICTURE && !picture_load()){ wp_theme=0; wallpaper_build(); return; }
  if(wp_theme!=THEME_PICTURE) for(int y=0;y<H_;y++){
    for(int x=0;x<W_;x++){
      i64 c[3]; for(int s=0;s<3;s++) c[s]=CH_(T,s*8)+(CH_(B,s*8)-CH_(T,s*8))*y/H_;
      for(int k=0;k<3;k++){
        int dx=x-g[k].cx, dy=y-g[k].cy; i64 d2=(i64)dx*dx+(i64)dy*dy, R2=(i64)g[k].r*g[k].r; if(d2>=R2) continue;
        i64 t=(R2-d2)*65536/R2, a=(t*t>>16)*g[k].amax/256; for(int s=0;s<3;s++) TO(c,s,CH_(g[k].col,s*8),a);
      }
      if(x<nx) for(int k=0;k<2;k++){                                      /* aurora: a soft glowing band; rays stream up out of it */
        int d=y*16-yc[k][x], th=16*(d<0? H_*(k? 18 : 24)/100 : H_*(k? 7 : 9)/100); int ad= d<0? -d : d; if(ad>=th) continue;
        i64 t=(i64)(th-ad)*65536/th, a=t*t>>16;                           /* smooth falloff on both sides */
        if(d<0) a=a*(65536-((65536-t)*(192-ray[k][x]*3/4)>>8))>>16;       /* rays only away from the core: near it, an even glow */
        a=a*(k? 110 : 140)>>8; u32 p= k? c1 : c0, q= k? c2 : c1;
        for(int s=0;s<3;s++) TO(c,s,CH_(p,s*8)+(CH_(q,s*8)-CH_(p,s*8))*x/W_,a);
      }
      { i64 dx=(i64)(x-W_/2)*65536/W_, dy=(i64)(y-H_/2)*65536/H_, v=(dx*dx+dy*dy)>>15; if(v>65535) v=65535; for(int s=0;s<3;s++) TO(c,s,0,v*90>>8); }   /* vignette */
      u32 o=0; for(int s=0;s<3;s++){ i64 v=(c[s]+(((i64)bayer[y&7][x&7]*2+1)<<9))>>16; o|=(u32)(v<0? 0 : v>255? 255 : v)<<(s*8); }
      wallpaper[(u64)y*W_+x]=o;
    }
  }
  #undef TO
  #undef CH_
  /* the frosted-glass background: three box blurs (close to a Gaussian), r=20 */
  if(!wp_blur) wp_blur=heap_alloc(n*4);
  u32 *tmp=heap_alloc(n*4);
  if(wp_blur && tmp){ const u32 *s=wallpaper; for(int p=0;p<3;p++){ blur_pass(s,tmp,W_,H_,20,0); blur_pass(tmp,wp_blur,W_,H_,20,1); s=wp_blur; } }
  else if(wp_blur) memcpy(wp_blur,wallpaper,n*4);
  heap_free(tmp);
}
void wm_dirty(void){ dirty=1; }
void wm_file_icon(int x,int y,int sz,const char *path,int index){ const u32 *px=file_icon(path,index,sz); if(px) gfx_blit_alpha(x,y,sz,sz,px,sz); else app_icon(x,y,sz,path,0); }
void wm_shadow(int x,int y,int w,int h){ shadow(x,y,w,h); }
static void wm_paint(void){
  int off=gfx_offscreen_begin();
  if(!wallpaper || wp_stale){ wp_stale=0; wallpaper_build(); }
  if(wallpaper) gfx_blit_stride(0,0,gfx_w,gfx_h,wallpaper,gfx_w); else gfx_gradient(0,0,gfx_w,gfx_h,0x0E1B38,0x3E6FB0,0);
  desktop_draw();
  for(int i=0;i<nz;i++){ struct wnd *w=get(Z[i]); if(w && !w->minimized){ int ox,oy; outer_origin(w,&ox,&oy); draw_wnd(w,ox,oy); } }
  desktop_ctx_draw(0);
  { int p=(int)(ticks-start_t0)*256/200; if(p>256) p=256; if(p<0) p=0; int q=256-p; int ease=256-(int)((long)q*q*q>>16);   /* ease-out cubic */
    menu_d= start_open && look_anim?(256-ease)*((BAR_VERT? MW : start_h())+16)/256 : 0; }
  draw_start_menu(); draw_taskbar(); ti_popups(); draw_tray_popups(); desktop_ctx_draw(1);
  if(off) gfx_present();
}

/* ---- GDI surfaces ---- */
int wm_screen_w(void){ return wm_on? work_area().w-120 : (int)gfx_w; }          /* size a GDI program sees as its "screen" */
int wm_screen_h(void){ return wm_on? work_area().h-2*FRAME-TITLE_H-70 : (int)gfx_h; }
static struct wnd *surface(void){
  for(int i=0;i<MAXW;i++) if(W[i].used && W[i].kind==K_SURFACE && W[i].owner==cur->pid) return &W[i];
  int idx=-1; for(int i=0;i<MAXW;i++) if(!W[i].used){ idx=i; break; } if(idx<0) return 0;
  struct wnd *w=&W[idx]; memset(w,0,sizeof *w); NEWGEN(idx); w->used=1; w->owner=cur->pid; w->kind=K_SURFACE; w->proc=4;
  w->pw=wm_screen_w(); w->ph=wm_screen_h(); w->stride=w->pw; w->w=w->pw+2*FRAME; w->h=w->ph+FRAME+TITLE_H+FRAME; w->x=work_area().x+24+16*nz; w->y=work_area().y+16+16*nz; w->style=WS_VISIBLE|WS_CAPTION; cpy(w->cls,"GDI",24);
  w->pix=heap_alloc((u64)w->pw*w->ph*4); if(!w->pix){ w->used=0; return 0; } w->ownpix=1;
  for(i32 k=0;k<w->pw*w->ph;k++) w->pix[k]=0x202020;
  settext(w,cur->name); w->visible=1; Z[nz++]=hof(w); created=1; set_focus(hof(w)); dirty=1; return w;
}
/* Windows with a message loop get a backing bitmap (max screen size) on first GetDC/BeginPaint; the compositor shows it. */
static void fit_backing(struct wnd *w){ client_size(w,&w->pw,&w->ph); if(w->pw>w->stride) w->pw=w->stride; if(w->ph>gfx_h) w->ph=gfx_h; }   /* the part in use; a window can be larger than the bitmap */
static void ensure_backing(struct wnd *w){
  if(w->kind!=K_APP) return;
  if(!w->pix){ w->pix=heap_alloc((u64)gfx_w*gfx_h*4); if(!w->pix) return; w->ownpix=1; w->stride=gfx_w; for(u64 k=0;k<(u64)gfx_w*gfx_h;k++) w->pix[k]=0xFFFFFF; }
  fit_backing(w);
}
u64 wm_get_dc(u64 hwnd){
  struct wnd *w=get(hwnd); if(!w) return gfx_ok? 0x1000 : 0;
  ensure_backing(w); return w->pix? DCBASE+(w-W) : 0;
}
static struct wnd *dc_target(u64 dc){
  if(dc>=DCBASE && dc<DCBASE+MAXW){ struct wnd *w=&W[dc-DCBASE]; if(!w->used || !w->pix) return 0;
    if(w->kind==K_APP && w->ownpix) fit_backing(w); return w; }        /* a DC follows its window's size: SwiftShader gets one at the start and keeps it */
  for(int i=0;i<MAXW;i++) if(W[i].used && (W[i].kind==K_APP || W[i].kind==K_DIALOG) && W[i].owner==cur->pid) return 0;  /* drawing on the screen DC by a program with windows: nothing to show (Windows paints the desktop, briefly) */
  return surface();
}
int dc_clip(u64 dc, int *r);                                          /* gdi.inc: the DC's clip rectangle, if one is set */
void wm_gdi_rect(u64 dc,int x,int y,int w,int h,u32 c){
  if(!wm_on){ gfx_rect(x,y,w,h,c); return; }
  struct wnd *s=dc_target(dc); if(!s) return;
  if(x<0){ w+=x; x=0; } if(y<0){ h+=y; y=0; } if(x+w>s->pw) w=s->pw-x; if(y+h>s->ph) h=s->ph-y;
  { int cl[4]; if(dc_clip(dc,cl)){ if(x<cl[0]){ w-=cl[0]-x; x=cl[0]; } if(y<cl[1]){ h-=cl[1]-y; y=cl[1]; } if(x+w>cl[2]) w=cl[2]-x; if(y+h>cl[3]) h=cl[3]-y; } }
  if(w<=0||h<=0) return;
  for(int j=0;j<h;j++){ u32 *p=s->pix+(u64)(y+j)*s->stride+x; for(int i=0;i<w;i++) p[i]=c; }
  dirty=1;
}
void wm_gdi_pixel(u64 dc,int x,int y,u32 c){
  if(!wm_on){ gfx_pixel(x,y,c); return; }
  struct wnd *s=dc_target(dc); if(s && x>=0&&y>=0&&x<s->pw&&y<s->ph){ s->pix[(u64)y*s->stride+x]=c; dirty=1; }
}
void wm_gdi_text(u64 dc,const struct font *f,int x,int y,const char *str,int n,u32 fg,u32 bg,int opaque){
  if(!wm_on){ ui_text(f,x,y,str,n,fg); return; }
  struct wnd *s=dc_target(dc); if(!s) return;
  if(opaque){ int tw=ui_width(f,str,n); wm_gdi_rect(dc,x,y,tw,ui_lineh(f),bg); }
  ui_text_to(f,s->pix,s->stride,s->pw,s->ph,x,y,str,n,fg); dirty=1;
}
/* StretchDIBits for 32-bit DIBs (top-down if biHeight<0). rop 0x00CC0020 = copy (alpha ignored), 0x00AA0029 = alpha-blend with the source alpha byte. */
static u32 *dib_unpack(const u8 *bits, const u8 *bmi);
static i32 WINAPI w_StretchDIBits(u64 dc,int dx,int dy,int dw,int dh,int sx,int sy,int sw,int sh,const u32 *bits,const u8 *bmi,u32 usage,u32 rop){
  (void)usage; struct wnd *t=dc_target(dc);
  if(!t||!bits||!bmi||!dw||!dh||!sw||!sh) return 0;
  int bw=*(const i32*)(bmi+4), bh=*(const i32*)(bmi+8); int bpp=*(const u16*)(bmi+14);
  if(bpp!=32){ u32 *px=dib_unpack((const u8*)bits,bmi); if(!px) return 0; u32 bi[10]={40,(u32)bw,(u32)(bh<0? bh : -bh),1|32u<<16};
    i32 r=w_StretchDIBits(dc,dx,dy,dw,dh,sx,sy,sw,sh,px,(const u8*)bi,0,rop); heap_free(px); return r; }
  int topdown=bh<0; if(topdown) bh=-bh;
  /* As on Windows (and Wine): the source y is measured from the bottom of the image, for top-down DIBs too; a negative width or
     height mirrors that rectangle (it then spans x+w .. x-1), and the copy is flipped when source and destination signs differ. */
  int syt=bh-sy-sh;                                                  /* top of the source rectangle, counting rows from the top of the image */
  int hflip=(dw<0)!=(sw<0), vflip=(dh<0)!=(sh<0);
  if(dw<0){ dx+=dw; dw=-dw; } if(dh<0){ dy+=dh; dh=-dh; } if(sw<0){ sx+=sw; sw=-sw; } if(sh<0){ syt+=sh; sh=-sh; }
  u64 xs=((u64)sw<<16)/(u64)dw, ys=((u64)sh<<16)/(u64)dh;
  int keep_alpha= !(t->style&WS_CHILD) && (t->style&0x80000000u) && !has_frame(t) && dw>=t->pw && dh>=t->ph;   /* a whole frame for a popup: keep its alpha */
  if(keep_alpha) t->alpha=1;
  for(int j=0;j<dh;j++){
    int y=dy+j; if(y<0||y>=t->ph) continue;
    int oj=(int)(((u64)j*ys)>>16); int srow=syt+(vflip? sh-1-oj : oj); if(srow<0||srow>=bh) continue; if(!topdown) srow=bh-1-srow;
    const u32 *srcrow=bits+(u64)srow*bw; u32 *dstrow=t->pix+(u64)y*t->stride;
    for(int i=0;i<dw;i++){
      int x=dx+i; if(x<0||x>=t->pw) continue;
      int oi=(int)(((u64)i*xs)>>16); int scol=sx+(hflip? sw-1-oi : oi); if(scol<0||scol>=bw) continue;
      u32 p=srcrow[scol];
      if(rop==0x00AA0029u){ u32 a=p>>24; if(a==0) continue; if(a==255){ dstrow[x]=p&0xFFFFFF; continue; }
        u32 d=dstrow[x]; u32 r=(((p>>16)&255)*a+((d>>16)&255)*(255-a))/255, g=(((p>>8)&255)*a+((d>>8)&255)*(255-a))/255, b=((p&255)*a+(d&255)*(255-a))/255; dstrow[x]=(r<<16)|(g<<8)|b; }
      else dstrow[x]= keep_alpha? p : (p&0xFFFFFF);
    }
  }
  dirty=1; return dh;
}
static u64 WINAPI w_BeginPaint(u64 h, u8 *ps){
  struct wnd *w=get(h); if(!w||!ps) return 0; ensure_backing(w); w->paint_pending=0;
  memset(ps,0,72); *(u64*)ps=w->pix? DCBASE+(w-W) : 0; *(i32*)(ps+12)=0; *(i32*)(ps+16)=0; *(i32*)(ps+20)=w->pw; *(i32*)(ps+24)=w->ph;
  if(w->pix && w->erase[2]>w->erase[0]){ *(u32*)(ps+8)= send(h,WM_ERASEBKGND,*(u64*)ps,0)==0; if(!get(h)) return 0; memset(w->erase,0,16); }        /* fErase: the program has to do it itself */
  return *(u64*)ps;
}
static i32 WINAPI w_EndPaint(u64 h, const u8 *ps){ (void)h;(void)ps; dirty=1; return 1; }
/* the mouse in the coordinates of the calling program's GDI surface */
void wm_cursor_pos(int *x,int *y){
  *x=mouse_x; *y=mouse_y; if(!wm_on) return;
  for(int i=0;i<MAXW;i++) if(W[i].used && W[i].kind==K_SURFACE && W[i].owner==cur->pid){ int cx,cy; client_origin(&W[i],&cx,&cy); *x-=cx; *y-=cy; return; }
}
int wm_proc_windows(int pid){ int n=0; for(int i=0;i<MAXW;i++) if(W[i].used && W[i].owner==pid) n++; return n; }
/* background processes don't see the keyboard/mouse (GetAsyncKeyState semantics) */
int wm_proc_focused(void){ struct wnd *t=get(top_visible()); return !t || t->owner==cur->pid; }
/* GetKeyState: is the key down as of the message the program is handling? Not as of now: a program that is a little late would find Ctrl
   released already and take Ctrl+S for an S. */
int wm_key_state(int vk){
  if(vk==0xA0 || vk==0xA2 || vk==0xA4) vk=0x10+(vk-0xA0)/2;            /* VK_LSHIFT, VK_LCONTROL, VK_LMENU */
  if(vk>=0x10 && vk<=0x12 && cur && cur->input_seen && wm_proc_focused()) return (cur->input_mods>>(vk-0x10))&1;
  return kb_vk(vk);
}

/* ---- the kernel-owned Console window (text of console programs and kernel errors) ---- */
static void create_console(void){
  int idx=-1; for(int i=0;i<MAXW;i++) if(!W[i].used){ idx=i; break; } if(idx<0) return;
  struct wnd *w=&W[idx]; memset(w,0,sizeof *w); NEWGEN(idx); w->used=1; w->owner=0; w->kind=K_CONSOLE; w->proc=4;
  w->style=WS_CAPTION|WS_VISIBLE; w->exstyle=0; cpy(w->cls,"CONSOLE",24);
  mono_init(); w->x=work_area().x+120+20*nz; w->y=work_area().y+60+20*nz; w->w=CON_COLS*cell_w+4+2*FRAME; w->h=CON_ROWS*cell_h+4+FRAME+TITLE_H+FRAME;
  settext(w,tr("Console")); w->visible=1; con_win=hof(w); Z[nz++]=con_win; created=1; dirty=1;
  if(!get(g_focus)) set_focus(con_win);        /* it appears when something prints: the keyboard stays with the window being used */
}
void wm_console_dirty(void){
  if(!wm_on) return;
  if(!get(con_win) && !con_quiet) create_console();
  dirty=1;
}
int wm_desktop_on(void){ return wm_on; }
void wm_start_menu(void){ start_open=1; start_t0=ticks; demo_open=0; start_hover=-1; dirty=1; }
void wm_desktop_start(void){ wm_on=1; kb_desktop=1; console_desktop(1); dirty=1; }

/* ---- input -> messages ---- */
static u64 modal_of(int owner);
static u64 hit(int mx, int my, int *part, int *lx, int *ly){
  for(int i=nz-1;i>=0;i--){
    struct wnd *w=get(Z[i]); if(!w||!w->visible||w->minimized) continue;
    { u64 md=modal_of(w->owner); if(md && md!=Z[i]) continue; }
    int ox,oy; outer_origin(w,&ox,&oy);
    if(mx<ox||my<oy||mx>=ox+w->w||my>=oy+w->h) continue;
    if(has_frame(w) && my<oy+FRAME+TITLE_H && my>=oy+FRAME){
      *part=1;                                                           /* 1 title, 2 close, 3 maximize, 4 minimize */
      for(int k=0;k<ncap(w);k++){ int dc=ox+w->w-FRAME-DOT_EDGE-DOT_PITCH*k; if(mx>=dc-DOT_PITCH/2 && mx<dc+DOT_PITCH/2){ *part= k==0? 2 : (w->kind==K_APP? (k==1? 3 : 4) : 4); } }
      *lx=mx-ox; *ly=my-oy; return Z[i];
    }
    if(menu_h(w) && my>=oy+FRAME+TITLE_H && my<oy+FRAME+TITLE_H+MENU_H){ *part=5; *lx=mx-ox; *ly=my-oy; return Z[i]; }      /* 5 the menu bar */
    u64 best=Z[i];
    for(int pass=0;pass<4;pass++){                                    /* deepest child under the pointer */
      u64 found=0;
      for(int j=MAXW-1;j>=0;j--) if(W[j].used && W[j].parent==best && W[j].visible && !(W[j].kind==K_CTRL && (W[j].ctype==CT_GROUP||W[j].ctype==CT_LINE||W[j].ctype==CT_STATIC))){
        int cx,cy; client_origin(&W[j],&cx,&cy);
        if(mx>=cx&&my>=cy&&mx<cx+W[j].w&&my<cy+W[j].h){ found=HW(j); break; }
      }
      if(!found) break; best=found;
    }
    struct wnd *b=get(best); int cx,cy; client_origin(b,&cx,&cy);
    *part=0; *lx=mx-cx; *ly=my-cy; return best;
  }
  return 0;
}
/* maximize / restore. In the window's own thread (ShowWindow, WM_SYSCOMMAND, a click on its own caption buttons) it is told at once
   with WM_WINDOWPOSCHANGED (then WM_SIZE with SIZE_MAXIMIZED / SIZE_RESTORED), as on Windows - programs such as Firefox take their
   size from that; from elsewhere (our own caption buttons, handled in whichever thread runs the input) WM_SIZE is posted. */
static void set_max(struct wnd *w, int on, int in_thread){
  if(on==w->maximized) return;
  if(on){ w->rx=w->x; w->ry=w->y; w->rw=w->w; w->rh=w->h; struct area a=work_area(); w->x=a.x; w->y=a.y; w->w=a.w; w->h=a.h; w->maximized=1; }
  else { w->x=w->rx; w->y=w->ry; w->w=w->rw; w->h=w->rh; w->maximized=0; }
  if(in_thread && w->kind==K_APP) pos_changed(w,4);
  else { int cw,ch; client_size(w,&cw,&ch); post(hof(w),WM_SIZE,w->maximized?2:0,((i64)ch<<16)|(cw&0xFFFF)); }
  invalidate(w); dirty=1;
}
static void toggle_max(struct wnd *w){ set_max(w,!w->maximized,0); }
static void minimize(struct wnd *w){
  w->minimized=1; if(g_focus==hof(w) || get(g_focus)==0 || get(g_focus)->minimized){ u64 t=top_visible(); g_focus=0; if(t){ u64 e=first_edit(t); set_focus(e? e : t); } }
  dirty=1;
}
static void restore_and_focus(u64 h){ struct wnd *w=get(h); if(!w) return; w->minimized=0; raise_top(h); u64 e=first_edit(h); set_focus(e? e : h); dirty=1; }
static void start_action(int code){
  if(code==101) power_restart();
  else if(code==102) power_off();
  else if(code>=200){ if(code-200<ndemo) proc_spawn(app_name(demo_idx[code-200])); }
  else if(code<nmain){
    int idx=main_idx[code];
    if(idx==SC_GET_LW) proc_spawn_cmd("terminal","terminal -c getlibrewolf");      /* the terminal downloads and installs it */
    else if(idx==SC_LOG) proc_spawn_cmd("terminal","terminal -c dmesg -s usb");
    else if(idx>=SC_BASE) link_open(&sc[idx-SC_BASE]);
    else proc_spawn(app_name(idx));
  }
}
static u64 WINAPI w_GetKeyboardLayout(u32 t);
static i64 key_lp(void){ return (i64)((u32)(kb_event_sc&0xFF)<<16|(kb_event_sc&0x100? 1u<<24 : 0)); }      /* lParam of a key message: the scancode, and whether it is an extended one */
static void pump_input(void){
  int vk, ch, up;
  { static int lay; int l=kb_current(); if(l!=lay){ lay=l; dirty=1; if(get(g_focus)) post(g_focus,0x51,l==2? 204 : 0,(i64)w_GetKeyboardLayout(0)); } }      /* WM_INPUTLANGCHANGE: Firefox reads the layout again */
  while(kb_event2(&vk,&ch,&up)){
    if(vk>=0xAD && vk<=0xAF){ if(!up) volume_key(vk); continue; }        /* the volume keys work everywhere */
    if(up){                                                              /* a release: WM_KEYUP (WM_SYSKEYUP for Alt) to the window with the keyboard */
      if(start_open || desktop_has_focus()) continue;
      u64 t=g_focus; if(!get(t)) t=top_visible(); struct wnd *tw=get(t); if(!tw || tw->kind==K_CONSOLE) continue;
      int sys= vk==0x12 || (kb_event_mods&6)==4;
      post(t,sys? 0x105 : 0x101,vk,(i64)0xC0000001u|key_lp());
      continue;
    }
    if(start_open && vk==0x1B){ start_open=0; demo_open=0; dirty=1; continue; }
    if(vk==0x54 && (kb_event_mods&3)==3){ proc_spawn("terminal"); continue; }          /* Ctrl+Shift+T */
    if(tray_key(vk,kb_event_latin)) continue;                         /* (it only takes passwords: in Latin letters whatever the layout) */
    if(desktop_key(vk,ch)) continue;
    if(desktop_has_focus()) continue;                                 /* the desktop has the keyboard: typing goes nowhere */
    u64 t=g_focus; if(!get(t)) t=top_visible(); if(!t) continue;
    struct wnd *tw=get(t);
    if(tw->kind==K_CONSOLE){ ci_key(vk,ch); if(ch){ if(ch==13) ch='\n'; if(ch=='\n'||ch==8||ch>=32) { kb_inject(ch); } } continue; }
    if(wm_trace()) kdbg("  [wm] key %x '%c' -> hwnd %p (%s, visible %d, pid %d, tid %x)\n",vk,ch>=32&&ch<127?ch:'.',(void*)t,tw->cls,tw->visible,tw->owner,tw->tid);
    { int sys= vk==0x12 || (kb_event_mods&6)==4;                       /* Alt (not AltGr = Ctrl+Alt): WM_SYSKEYDOWN */
      post(t,sys? 0x104 : WM_KEYDOWN,vk,1|key_lp()|((i64)(u16)ch<<32)); }   /* the character rides along; TranslateMessage turns it into WM_CHAR like on Windows */
  }
  clip_check(); int mx=mouse_x, my=mouse_y, b=mouse_buttons&1;
  static int lb; int ti_clicked=ti_over(mx,my); ti_mouse(mx,my);
  if(start_open){ menu_build(); int it=start_item_at(mx,my); if(it!=start_hover){ start_hover=it; dirty=1; } }
  int over_tray= tray_open? tray_ui(0,mx,my) : T_NONE;                    /* the tray's panel lies over everything */
  if(tray_open && over_tray!=tray_hover){ tray_hover=over_tray; dirty=1; }
  if(tray_drag){ static int lx=-1; if(!b) tray_drag=0, dirty=1; else if(mx!=lx) tray_slide(mx); lx=mx; }
  static int fine_rest; int fine=mouse_fine? __atomic_exchange_n(&mouse_fine,0,__ATOMIC_RELAXED) : 0;       /* a touchpad scrolls in 1/120 of a wheel's step */
  if((mouse_wheel || fine) && (over_tray!=T_NONE || in_tray(mx,my))){ int d=mouse_wheel; mouse_wheel=0; fine_rest+=fine; fine=0; d+=fine_rest/120; fine_rest%=120; if(d) tray_wheel(over_tray,d); }
  desktop_hover(mx,my);
  { static int lrb; static u64 rtarget; int rb=(mouse_buttons>>1)&1;      /* right button: the desktop's context menu, or the program's window */
    if((rb && !lrb) || (b && !lb)){ struct wnd *m=get(g_menu_win); if(m && (mx<m->x || mx>=m->x+m->w || my<m->y || my>=m->y+m->h)) set_focus(0); }      /* a program's open menu goes away when the click is anywhere else */
    if(rb && !lrb && desktop_ctx_open() && (start_open || over_bar(mx,my))) desktop_ctx_click(-1,-1);
    if(rb && !lrb && start_open){ menu_build(); start_rclick(mx,my,start_item_at(mx,my)); }
    else if(rb && !lrb && over_bar(mx,my) && !tray_open){ if(!ti_over(mx,my)) dock_rclick(mx,my); }
    else if(rb && !lrb && !over_bar(mx,my) && !tray_open && !ti_over(mx,my)){ int part=0,ax=0,ay=0; u64 h=hit(mx,my,&part,&ax,&ay);
      if(!h){ if(g_focus) set_focus(0); desktop_rclick(mx,my); }
      else { struct wnd *w=get(h); rtarget=0; if(w && part==0 && w->owner!=0){ int cx,cy; client_origin(w,&cx,&cy); rtarget=h; post(h,0x204,2,((i64)((my-cy)&0xFFFF)<<16)|((mx-cx)&0xFFFF)); } } }   /* WM_RBUTTONDOWN */
    if(!rb && lrb && get(rtarget)){ struct wnd *w=get(rtarget); int cx,cy; client_origin(w,&cx,&cy);
      post(rtarget,0x205,0,((i64)((my-cy)&0xFFFF)<<16)|((mx-cx)&0xFFFF));                                       /* WM_RBUTTONUP */
      post(rtarget,0x7B,rtarget,((i64)(my&0xFFFF)<<16)|(mx&0xFFFF)); rtarget=0; }                                  /* WM_CONTEXTMENU (screen coordinates) */
    lrb=rb; }
  { int nt=-1; u64 nw=0; int np=0;                                      /* hover state for taskbar and caption buttons */
    if(over_bar(mx,my)){ nt= in_start_btn(mx,my)? -2 : tb_button_at(mx,my); }
    else if(!(start_open && start_item_at(mx,my)>=0) && over_tray==T_NONE){ int part=0,ax=0,ay=0; u64 hh=hit(mx,my,&part,&ax,&ay); if(hh && part>=2){ nw=hh; np=part; if(part==5){ int it=menubar_at(get(hh),mx); np=16+it; menubar_hover(get(hh),it); } } }
    if(nt!=hover_tb || nw!=hover_win || np!=hover_part){ hover_tb=nt; hover_win=nw; hover_part=np; dirty=1; } }
  { static int lmx=-1, lmy=-1; static u64 last_win;                  /* WM_MOUSEMOVE to the window under (or capturing) the pointer */
    if(mx!=lmx||my!=lmy){
      lmx=mx; lmy=my; u64 target=g_capture; int part=0,ax=0,ay=0;
      if((over_bar(mx,my) && !target) || (start_open && start_item_at(mx,my)>=0) || (!target && over_tray!=T_NONE)) target=0;
      else if(!target) target=hit(mx,my,&part,&ax,&ay);
      if(target!=last_win){ gfx_cursor_shape(0); last_win=target; }
      if(g_track_leave && g_track_leave!=target){ if(get(g_track_leave)) post(g_track_leave,0x2A3,0,0); g_track_leave=0; }   /* TrackMouseEvent(TME_LEAVE): WM_MOUSELEAVE */
      struct wnd *tw=get(target);
      if(tw && part==0 && tw->owner!=0){ int cx,cy; client_origin(tw,&cx,&cy); post(target,WM_MOUSEMOVE,(mouse_buttons&1)|((mouse_buttons&2)?2:0),((i64)(my-cy)<<16)|((mx-cx)&0xFFFF)); }
    }
    int wz=mouse_wheel;
    if(wz || fine){ mouse_wheel=0; int part=0,ax=0,ay=0; u64 target= over_bar(mx,my)? 0 : hit(mx,my,&part,&ax,&ay); if(!get(target)) target=g_focus; if(!get(target)) target=top_visible();
      struct wnd *tw=get(target); if(tw && tw->owner!=0){ int d=wz*120+fine;
        if(fine && (tw->kind!=K_APP || procs[tw->owner].img.is32)){ static u64 last; if(last!=target){ last=target; fine_rest=0; } fine_rest+=fine; d=wz*120+fine_rest/120*120; fine_rest%=120; }   /* lists and old programs know only whole steps */
        if(d) post_wheel(target,-d,((i64)my<<16)|(mx&0xFFFF)); } }
  }
  if(g_drag){ struct wnd *w=get(g_drag); if(w && b){ w->x=mx-drag_dx; w->y=my-drag_dy; struct area a=work_area(); if(w->y>a.y+a.h-TITLE_H) w->y=a.y+a.h-TITLE_H; if(w->y<a.y) w->y=a.y; dirty=1; }      /* (the title bar stays within reach) */ if(!b) g_drag=0; }
  int was=lb; lb=b;                                                   /* remember before acting: acting may never return (process killed) */
  if(b && !was){                                                      /* button down */
    int handled=0;
    if(desktop_ctx_open()){ handled=desktop_ctx_click(mx,my); }
    else if(ti_clicked){ if(start_open){ start_open=demo_open=0; dirty=1; } if(tray_open) tray_close(); handled=1; }      /* a program's icon in the tray, or its message: it has been told */
    else if(tray_open) handled=tray_click(mx,my);
    else if(start_open){
      menu_build(); int it=start_item_at(mx,my); dirty=1;
      if(it==100){ demo_open=!demo_open; handled=1; }                 /* toggles the side panel, menu stays open */
      else { start_open=0; demo_open=0; if(it>=0){ handled=1; start_action(it); } else if(over_bar(mx,my)) handled=1; }   /* closing click is consumed on the taskbar */
    } else if(in_start_btn(mx,my)){ start_open=1; start_t0=ticks; demo_open=0; start_hover=-1; dirty=1; handled=1; }
    else if(in_lang(mx,my)){ kb_switch(); handled=1; }
    else if(in_tray(mx,my)){ tray_toggle(); handled=1; }
    else if(over_bar(mx,my)){
      int bi=tb_button_at(mx,my);
      if(bi>=0){ struct dk d[MAXDK]; int n=dock_items(d); if(bi<n){ u64 h=d[bi].win; struct wnd *tw=get(h); if(!tw) link_open(d[bi].st? &starts[d[bi].st-1].l : &pins[d[bi].pin]); else if(tw->minimized) restore_and_focus(h); else if(h==top_visible()){ if(!just_started(tw)) minimize(tw); } else restore_and_focus(h); } }
      handled=1;
    }
    if(!handled){
      int part=0, ax=0, ay=0; u64 h=hit(mx,my,&part,&ax,&ay);
      if(h){
        struct wnd *w=get(h); u64 top=h; while(get(top) && (get(top)->style&WS_CHILD)) top=get(top)->parent;
        if(get(top)->kind==K_APP && part==0){                               /* a program's window: it decides (in its own thread) whether */
          g_capture=h;                                                       /* the click activates it and whether it hit its own title bar */
          post(h,WM_W_CLICK,((u64)(u32)ay<<32)|(u32)ax,((i64)(u32)my<<32)|(u32)mx);
          return;
        }
        raise_top(top);
        if(part==2){ if(w->kind==K_CONSOLE) destroy(h); else if(w->kind==K_SURFACE) proc_kill(w->owner); else post(h,WM_CLOSE,0,0); }
        else if(part==3) toggle_max(w);
        else if(part==4) minimize(w);
        else if(part==5){ int it=menubar_at(w,mx); if(it>=0 && w->menu_hot!=it+1){ if(!get(g_focus)) set_focus(first_edit(h)?:h); post(h,0x112,0xF090,((i64)(my&0xFFFF)<<16)|(mx&0xFFFF)); } }   /* (a click on the open one only closes it) */
        else if(part==1){ if(!w->maximized){ g_drag=h; drag_dx=mx-w->x; drag_dy=my-w->y; } if(w->kind==K_CONSOLE||!first_edit(h)) set_focus(h); }
        else { g_capture=h; post(h,WM_LBUTTONDOWN,1,((i64)ay<<16)|(ax&0xFFFF)); if(w->kind!=K_EDIT && !(w->style&WS_CHILD)) set_focus(first_edit(h)?:h); }
        if(w->kind==K_EDIT) set_focus(h);
      } else { if(g_focus) set_focus(0); desktop_click(mx,my); }       /* clicked the bare desktop */
    }
  } else if(!b && was){
    if(g_capture){ struct wnd *w=get(g_capture); if(w){ int cx,cy; client_origin(w,&cx,&cy); post(g_capture,WM_LBUTTONUP,0,(((i64)(my-cy))<<16)|((mx-cx)&0xFFFF)); } g_capture=0; }
  }
}
/* Called by every waiting loop: route input, repaint if anything changed. */
static void timers_service(void);
void wm_post_msg(u64 hwnd,u32 msg,u64 wp,i64 lp){ post(hwnd,msg,wp,lp); }
void wm_service(void){
  if(!wm_on) return;
  static u32 blink, clk_sec;
  pump_input(); timers_service(); ws_async_poll(); tray_service();
  struct wnd *f=get(g_focus);
  if(((ticks/500)&1)!=blink && f && (f->kind==K_EDIT||f->kind==K_CONSOLE)){ blink=(ticks/500)&1; dirty=1; }
  if(ticks/1000!=clk_sec){ clk_sec=ticks/1000; dirty=dirty||0; char c[12]; static char last[12]; clock_text(c); if(strcmp(c,last)){ memcpy(last,c,12); dirty=1; } }
  { static struct battery shown; if(memcmp(&shown,&battery,sizeof shown)){ shown=battery; dirty=1; } }
  if(start_open && (u32)(ticks-start_t0)<260) dirty=1;                 /* keep repainting while the menu slides in */
  static u32 last_paint;
  if(dirty && (u32)(ticks-last_paint)>=16){ dirty=0; last_paint=ticks; wm_paint(); }
}
/* the first queued message for the calling thread that matches the filters (hwnd: 0 = any, -1 = thread messages only;
   lo..hi: message range, 0..0 = all); remove = PM_REMOVE */
static int msg_matches(const struct msg *m, u32 me, u64 h, u32 lo, u32 hi){
  if(m->tid && m->tid!=me) return 0;
  if(h==(u64)-1){ if(m->hwnd) return 0; } else if(h && m->hwnd!=h) return 0;
  if((lo||hi) && (m->msg<lo || m->msg>hi)) return 0;
  return 1;
}
/* A click on a program's window, handled in the window's own thread (its window procedure may only run there):
   WM_MOUSEACTIVATE decides whether it takes the focus (menus say no), WM_NCHITTEST whether a program that draws its own title
   bar was hit there (drag, close, maximize, minimize). Returns 1 if the click goes on as WM_LBUTTONDOWN. */
static int click_in_context(u64 h, int mx, int my){
  struct wnd *w=get(h); if(!w) return 0;
  u64 top=h; while(get(top) && (get(top)->style&WS_CHILD)) top=get(top)->parent; struct wnd *tw=get(top); if(!tw) return 0;
  i64 ma=send(top,0x21,top,((i64)WM_LBUTTONDOWN<<16)|1);                 /* WM_MOUSEACTIVATE, HTCLIENT */
  if(ma==4){ g_capture=0; return 0; }                                      /* MA_NOACTIVATEANDEAT */
  if(ma==3) return 1;                                                      /* MA_NOACTIVATE */
  raise_top(top);
  if(tw->custom_frame){
    i64 ht=send(top,0x84,0,((i64)(my&0xFFFF)<<16)|(mx&0xFFFF));            /* WM_NCHITTEST */
    if(wm_trace()) kdbg("  [wm] click at %d,%d: hit test %d\n",mx,my,(int)ht);
    if(ht==2){ g_capture=0; if(!tw->maximized){ g_drag=top; drag_dx=mx-tw->x; drag_dy=my-tw->y; } set_focus(top); return 0; }   /* HTCAPTION */
    if(ht==20){ g_capture=0; post(top,WM_CLOSE,0,0); return 0; }           /* HTCLOSE */
    if(ht==9){ g_capture=0; set_max(tw,!tw->maximized,1); return 0; }      /* HTMAXBUTTON */
    if(ht==8){ g_capture=0; minimize(tw); return 0; }                      /* HTMINBUTTON */
  }
  if(w->kind!=K_EDIT && !(w->style&WS_CHILD)) set_focus(first_edit(h)?:h);
  return 1;
}
int wm_has_msg(void){ if(sent_waiting()) return 1; struct proc *p=cur; u32 me=thread_cur_tid(); for(u32 i=p->qt;i!=p->qh;i=(i+1)&(MSGQ-1)) if(msg_matches(&p->q[i],me,0,0,0)) return 1; return 0; }
static i32 pop_msg_ex(u8 *msg, u64 h, u32 lo, u32 hi, int remove){
  struct proc *p=cur; u32 me=thread_cur_tid();
  for(u32 i=p->qt;i!=p->qh;i=(i+1)&(MSGQ-1)){
    if(p->q[i].msg==WM_W_CLICK && p->q[i].tid==me){                      /* our click: decide now, in the window's thread */
      struct msg c=p->q[i]; int mx=(int)(u32)c.lp, my=(int)(u32)((u64)c.lp>>32), ax=(int)(u32)c.wp, ay=(int)(u32)(c.wp>>32);
      if(click_in_context(c.hwnd,mx,my)){ p->q[i].msg=WM_LBUTTONDOWN; p->q[i].wp=1; p->q[i].lp=((i64)(ay&0xFFFF)<<16)|(ax&0xFFFF); }
      else { for(u32 j=i;j!=p->qt;j=(j-1)&(MSGQ-1)) p->q[j]=p->q[(j-1)&(MSGQ-1)]; p->qt=(p->qt+1)&(MSGQ-1); i=(p->qt-1)&(MSGQ-1); continue; }   /* dropped: rescan */
    }
    if(!msg_matches(&p->q[i],me,h,lo,hi)) continue;
    struct msg m=p->q[i]; if(m.msg==WM_KEYDOWN || m.msg==0x104){ key_char[p->pid].vk=(u32)m.wp; key_char[p->pid].ch=(u32)((u64)m.lp>>32)&0xFFFF; }
    if(remove){ for(u32 j=i;j!=p->qt;j=(j-1)&(MSGQ-1)) p->q[j]=p->q[(j-1)&(MSGQ-1)]; p->qt=(p->qt+1)&(MSGQ-1);   /* close the gap */
      if((m.msg>=0x100 && m.msg<=0x109) || (m.msg>=0x200 && m.msg<=0x20E)){ p->input_mods=m.mods; p->input_seen=1; }
      struct wnd *tw=get(m.hwnd); if(tw && m.msg==WM_PAINT) tw->paint_pending=0;
      { static int t=-1; if(t<0){ struct ramfile *f=fs_find("/System/apitrace.cfg"); t= f && !f->isdir; } if(t && (m.msg>=0x8000 || m.msg==WM_MOUSEWHEEL)) kdbg("  [msg] got %x hwnd %p (tid %x, pid %d)\n",m.msg,(void*)m.hwnd,me,p->pid); } }
    *(u64*)(msg+0)=m.hwnd; *(u32*)(msg+8)=m.msg; *(u64*)(msg+16)=m.wp; *(i64*)(msg+24)=m.lp; *(u32*)(msg+32)=ticks;
    *(i32*)(msg+36)=mouse_x; *(i32*)(msg+40)=mouse_y; return 1;
  }
  return 0;
}
static i32 pop_msg(u8 *msg){ return pop_msg_ex(msg,0,0,0,1); }
static i32 WINAPI w_GetMessageA(u8 *msg, u64 h, u32 lo, u32 hi){
  thread_note_wait("GetMessage",h,(u64)CALLER());
  for(;;){
    if(cur->quit){ cur->quit=0; memset(msg,0,48); *(u32*)(msg+8)=WM_QUIT; *(u64*)(msg+16)=cur->quit_code; thread_end_wait(); return 0; }
    wm_service(); if(sent_waiting()){ sent_service(); thread_note_wait("GetMessage",h,(u64)CALLER()); continue; }
    if(pop_msg_ex(msg,h,lo,hi,1)){ thread_end_wait(); return 1; }
    idle_wait();
  }
}
static i32 WINAPI w_PeekMessageA(u8 *msg, u64 h, u32 lo, u32 hi, u32 rm){
  if(cur->quit){ if(rm&1) cur->quit=0; memset(msg,0,48); *(u32*)(msg+8)=WM_QUIT; *(u64*)(msg+16)=cur->quit_code; return 1; }
  wm_service(); sent_service(); return pop_msg_ex(msg,h,lo,hi,rm&1);                /* PM_REMOVE = 1; PM_NOREMOVE leaves it queued */
}
/* PostThreadMessage: a message with no window for one thread (of any process) */
static i32 WINAPI w_PostThreadMessageA(u32 tid, u32 m, u64 wp, i64 lp){
  for(int i=0;i<MAXTHR;i++) if(threads[i].used && !threads[i].done && threads[i].tid==tid){ post_to(&procs[threads[i].pid],tid,0,m,wp,lp); return 1; }
  for(int p=1;p<MAXPROC;p++) if(procs[p].used && procs[p].teb && *(u32*)((u8*)procs[p].teb+0x48)==tid){ post_to(&procs[p],tid,0,m,wp,lp); return 1; }
  win32_set_last_error(1444); return 0;                                     /* ERROR_INVALID_THREAD_ID */
}
static i32 WINAPI w_TranslateMessage(const u8 *msg){
  u32 m=*(const u32*)(msg+8);
  if(m==WM_KEYDOWN || m==0x104){ u64 lp=*(const u64*)(msg+24); u32 ch=(u32)((lp>>32)&0xFFFF); if(cur->img.is32) ch= key_char[cur->pid].vk==(u32)*(const u64*)(msg+16)? key_char[cur->pid].ch : 0;
    /* WM_SYSCHAR after WM_SYSKEYDOWN. It goes to the front of the queue: on Windows the character comes before all later keys, and programs look at
       the next message to see if the key gives one (winit; behind a release that was waiting already, the character was lost) */
    struct wnd *w=get(*(const u64*)msg); struct proc *p= w? &procs[w->owner] : cur; u32 f=(p->qt-1)&(MSGQ-1);
    if(ch && f!=p->qh){ p->q[f]=(struct msg){*(const u64*)msg,m==0x104? 0x106 : WM_CHAR,ch,(i64)(lp&0xFFFFFFFFu),w? w->tid : thread_cur_tid(),p->input_mods}; p->qt=f; SCHED_WAKE(); } }
  return 1;
}
static i64 WINAPI w_DispatchMessageA(const u8 *msg){
  u64 h=*(u64*)msg; u32 m=*(u32*)(msg+8);                            /* hooks see sent messages only; Windows sends WM_SIZE, Willows posts some */
  return (m==WM_SIZE? send : send_now)(h,m,*(u64*)(msg+16),*(i64*)(msg+24));
}

#define U(n) {"user32", #n, w_##n}
#include "dialog2.inc"
#include "boxes.inc"
#include "gdi.inc"
#include "gdi2.inc"
#include "opengl.inc"
#include "icons.inc"
#include "menu.inc"
#include "notify.inc"
const struct export wm_exports[]={
  ICON_EXPORTS
  NOTIFY_EXPORTS
  MENU_EXPORTS
  GDI_EXPORTS
  GDI2_EXPORTS
  OPENGL_EXPORTS
  DLG_EXPORTS
  {"gdi32","StretchDIBits",w_StretchDIBits},
  U(RegisterClassA), {"user32","RegisterClassExA",w_RegisterClassA}, U(CreateWindowExA), U(DefWindowProcA), U(DestroyWindow),
  U(ShowWindow), U(MoveWindow), U(GetClientRect), U(GetWindowRect), U(GetParent), U(IsWindow), U(SetWindowTextA),
  U(GetWindowTextA), U(GetWindowTextLengthA), U(GetWindowLongPtrA), U(SetWindowLongPtrA), U(CallWindowProcA),
  U(PostThreadMessageA), {"user32","PostThreadMessageW",w_PostThreadMessageA},
  {"user32","GetWindowLongPtrW",w_GetWindowLongPtrA}, {"user32","SetWindowLongPtrW",w_SetWindowLongPtrA}, U(GetWindowLongA), U(SetWindowLongA),
  {"user32","GetWindowLongW",w_GetWindowLongA}, {"user32","SetWindowLongW",w_SetWindowLongA}, U(GetAncestor),
  U(SendMessageA), U(PostMessageA), U(PostQuitMessage), U(LoadCursorA), {"user32","LoadCursorW",w_LoadCursorA},
  U(SetFocus), U(GetFocus), U(InvalidateRect), U(UpdateWindow), U(BeginPaint), U(EndPaint), U(SetCursor), U(GetMessageA), U(PeekMessageA), U(TranslateMessage), U(DispatchMessageA),
  {"comdlg32","GetOpenFileNameA",cd_GetOpenFileNameA}, {"comdlg32","GetSaveFileNameA",cd_GetSaveFileNameA},
};
const unsigned wm_nexports=sizeof wm_exports/sizeof *wm_exports;
