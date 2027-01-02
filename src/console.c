#include "kernel.h"
static volatile u16 *const vga = (u16*)0xB8000;
static int cx, cy, cols=80, rows=25; static const u8 attr = 0x07;
#define FG 0xC0C0C0
#define BG 0x000000

u16 con_buf[CON_ROWS][CON_COLS]; int con_cx, con_cy, con_on, con_quiet, prog_out_silent;
static void blank(int row, int from, int to){ for(int i=from;i<to;i++) con_buf[row][i]=' '; }
void console_desktop(int on){ con_on=on; for(int r=0;r<CON_ROWS;r++) blank(r,0,CON_COLS); con_cx=con_cy=0; }
static void con_put(char c){
  static char part[5]; static int have8;                 /* a UTF-8 character arrives byte by byte; a cell holds one character */
  u32 ch=(u8)c; if(have8 && (ch&0xC0)!=0x80) have8=0;
  if(ch>=0x80){ if(!have8 && ch<0xC2) return; part[have8++]=c; part[have8]=0; int want= (u8)part[0]>=0xF0? 4 : (u8)part[0]>=0xE0? 3 : 2; if(have8<want) return; const char *p=part; ch=u8next(&p); have8=0; if(ch>=0x10000) ch=0xFFFD; }
  static int esc, par[4], np, have;                     /* ANSI escapes: cursor moves and erase are honoured, colours and the rest are swallowed */
  static char priv, osc;
  if(esc==0 && c==0x1B){ esc=1; return; }
  if(esc==1){ esc = (c=='[') ? 2 : (c==']' || c=='(') ? 3 : 0; osc=(c==']'); np=0; have=0; priv=0; par[0]=par[1]=0; return; }
  if(esc==3){ if(osc? (c==7 || c=='\\') : 1) esc=0; return; }
  if(esc==2){
    if(c=='?'){ priv=1; return; }
    if(c>='0' && c<='9'){ par[np]=par[np]*10+(c-'0'); have=1; return; }
    if(c==';'){ if(np<3) np++; par[np]=0; return; }
    esc=0; if(priv) return;
    int n=par[0]? par[0] : 1;
    switch(c){
      case 'H': case 'f': con_cy=(par[0]? par[0]:1)-1; con_cx=(np>=1 && par[1]? par[1]:1)-1; if(con_cy>=CON_ROWS) con_cy=CON_ROWS-1; if(con_cx>=CON_COLS) con_cx=CON_COLS-1; break;
      case 'A': con_cy-=n; if(con_cy<0) con_cy=0; break;
      case 'B': con_cy+=n; if(con_cy>=CON_ROWS) con_cy=CON_ROWS-1; break;
      case 'C': con_cx+=n; if(con_cx>=CON_COLS) con_cx=CON_COLS-1; break;
      case 'D': con_cx-=n; if(con_cx<0) con_cx=0; break;
      case 'J': if(par[0]==2 || par[0]==3){ for(int r=0;r<CON_ROWS;r++) blank(r,0,CON_COLS); } else if(par[0]==0){ blank(con_cy,con_cx,CON_COLS); for(int r=con_cy+1;r<CON_ROWS;r++) blank(r,0,CON_COLS); } break;
      case 'K': blank(con_cy,par[0]? 0 : con_cx,par[0]==1? con_cx+1 : CON_COLS); break;
      default: break;
    }
    (void)have; wm_console_dirty(); return;
  }
  if(c=='\n'){ con_cx=0; con_cy++; } else if(c=='\r') con_cx=0; else if(c=='\b'){ if(con_cx) con_cx--; }
  else if(c=='\t'){ con_cx=(con_cx+8)&~7; } else if(ch>=32){ con_buf[con_cy][con_cx]=(u16)ch; con_cx++; }
  if(con_cx>=CON_COLS){ con_cx=0; con_cy++; }
  if(con_cy>=CON_ROWS){ memmove(con_buf,con_buf[1],(CON_ROWS-1)*sizeof con_buf[0]); blank(CON_ROWS-1,0,CON_COLS); con_cy=CON_ROWS-1; }
  wm_console_dirty();
}
static void scroll(void){
  if(gfx_ok){ gfx_scroll_up(16,BG); cy=rows-1; return; }
  for(int i=0;i<80*24;i++) vga[i]=vga[i+80];
  for(int i=80*24;i<80*25;i++) vga[i]=(attr<<8)|' ';
  cy=24;
}
void console_init(void){
  outb(0x3F9,0); outb(0x3FB,0x80); outb(0x3F8,1); outb(0x3F9,0); outb(0x3FB,3); outb(0x3FA,0xC7); outb(0x3FC,0x0B);
  if(gfx_ok){ cols=gfx_w/8; rows=gfx_h/16; gfx_rect(0,0,gfx_w,gfx_h,BG); }
  else for(int i=0;i<80*25;i++) vga[i]=(attr<<8)|' ';
  cx=cy=0;
}
/* The kernel log: everything that goes to the serial port is also kept in memory, for the Terminal's dmesg command (real PCs have no
   serial port to read it from). The first part, the boot messages, is kept for good; after that the newest replaces the oldest. */
#define KLOG_BOOT 49152
#define KLOG_RING 131072
static char klog[KLOG_BOOT+KLOG_RING]; static u64 klog_n;               /* klog_n: characters logged so far */
static void ser_put(char c){
  while(!(inb(0x3FD)&0x20)); outb(0x3F8,c);
  if(klog_n<KLOG_BOOT) klog[klog_n]=c; else klog[KLOG_BOOT+(klog_n-KLOG_BOOT)%KLOG_RING]=c;
  klog_n++;
}
/* copies the log (at most n bytes) and returns its length; with buf=0 only the length */
u32 klog_read(char *buf, u32 n){
  u64 all=klog_n, rn= all>KLOG_BOOT? all-KLOG_BOOT : 0, bn=all-rn, lost=0; char gap[64]; int gn=0;
  if(rn>KLOG_RING){ lost=rn-KLOG_RING; gn=ksnprintf(gap,sizeof gap,"\n[... %llu characters not kept ...]\n",lost); }
  u32 len=(u32)(bn+(u64)gn+rn-lost); if(!buf) return len;
  u32 k=0; for(u64 i=0;i<bn && k<n;i++) buf[k++]=klog[i];
  for(int i=0;i<gn && k<n;i++) buf[k++]=gap[i];
  for(u64 i=lost;i<rn && k<n;i++) buf[k++]=klog[KLOG_BOOT+i%KLOG_RING];
  return k;
}
/* Saves the log 20, 60 and 120 seconds after boot, to the disk Willows booted from: a PC where no keyboard or mouse works can still be
   diagnosed, by reading the stick on another one (tools/dev/datafs.py) */
volatile int klog_save;                                 /* set by usb.c: save the log again soon */
void klog_service(void){
  static const u32 at[3]={20000,60000,120000}; static int n, extra; static u32 last;
  if(n<3 && ticks>=at[n]) n++;
  else if(klog_save && extra<30 && ticks>=at[0] && (u32)(ticks-last)>=10000) extra++;   /* a USB device dropped out: worth keeping (not endlessly: sticks wear) */
  else return;
  last=ticks; if(!fs_persistence()){ n=3; extra=30; klog_save=0; return; }
  klog_write();
}
void klog_write(void){                                  /* (also at shutdown, power.c: what happened after the last of those) */
  klog_save=0; if(!fs_persistence()) return;
  usb_log_state(); nic_log_state(); hda_log_state(); ps2_log_state(); tp_log_state();
  u32 len=klog_read(0,0); char *b=heap_alloc(len+1); if(!b) return;
  len=klog_read(b,len); fs_mkdir("/System"); struct ramfile *f=fs_create("/System/boot-log.txt");
  if(f){ fs_append(f,b,len); fs_commit(f); } heap_free(b);
}
#define CAPSZ 32768
void kputc(char c){
  if(cur && cur->out_h){                                                                       /* stdout is a pipe or a file (its parent's choice) */
    if(pipe_is_handle(cur->out_h)) pipe_write(cur->out_h,&c,1,0); else if(fs_is_handle(cur->out_h)) fs_hwrite(cur->out_h,&c,1,0);
    return; }
  if(cur && (cur->cap_on || cur->term)){ struct proc *o= cur->cap_on? cur : &procs[cur->term];                                              /* a program started from the terminal, or by such a program: its output goes there */
    if(o->cap_on && o->cap){ u32 w=o->cap_w; if(w-o->cap_r<CAPSZ){ o->cap[w%CAPSZ]=c; o->cap_w=w+1; } return; } }
  ser_put(c);                                          /* serial mirror */
  if(prog_out_silent) return;                          /* (prog_putc: a GUI program's own output) */
  if(con_on){ con_put(c); return; }                    /* desktop mode: text goes to the Console window */
  if(splash_on) return;                                /* the boot screen is up: the log only */
  if(c=='\n'){ cx=0; cy++; }
  else if(c=='\r') cx=0;
  else if(c=='\b'){ if(cx) cx--; }
  else if(c=='\t'){ cx=(cx+8)&~7; }
  else if(gfx_ok){ gfx_char(cx*8,cy*16,c,FG,BG,1); cx++; }
  else { vga[cy*80+cx]=(attr<<8)|(u8)c; cx++; }
  if(cx>=cols){ cx=0; cy++; }
  if(cy>=rows) scroll();
}
void kputs(const char *s){ while(*s) kputc(*s++); }

typedef void (*putfn)(char, void*);
static void pad_out(putfn put, void *cx, const char *s, int n, int width, int left, char pad){
  if(!left) while(width>n){ put(pad,cx); width--; }
  for(int i=0;i<n;i++) put(s[i],cx);
  if(left) while(width>n){ put(' ',cx); width--; }
}
/* Win64 varargs: every argument occupies one 8-byte slot, ap walks them. */
static void WINAPI vfmt(putfn put, void *cx, const char *f, margs ap0){
  char *ap=(char*)ap0;
  #define NEXT() (*(u64*)((ap+=8)-8))
  for(;*f;f++){
    if(*f!='%'){ put(*f,cx); continue; }
    f++; char pad=' '; int w=0, left=0, wide=0;
    if(*f=='-'){ left=1; f++; }
    if(*f=='0'){ pad='0'; f++; }
    while(*f>='0'&&*f<='9') w=w*10+(*f++-'0');
    if(*f=='*'){ f++; w=(int)NEXT(); if(w<0){ left=1; w=-w; } }
    int prec=-1; if(*f=='.'){ f++; prec=0; if(*f=='*'){ f++; prec=(int)NEXT(); } while(*f>='0'&&*f<='9') prec=prec*10+(*f++-'0'); }       /* %.3s: at most 3 characters (numbers ignore it) */
    for(;;){                                   /* length modifiers: ll, I64, z, j, t are 64-bit; l, h are 32-bit */
      if(*f=='l'&&f[1]=='l'){ wide=1; f+=2; }
      else if(*f=='l'||*f=='h'){ f++; }
      else if(*f=='I'&&f[1]=='6'&&f[2]=='4'){ wide=1; f+=3; }
      else if(*f=='z'||*f=='j'||*f=='t'){ wide=1; f++; }
      else break;
    }
    char tmp[24]; int n=0; u64 v; unsigned base=10; int neg=0, upper=0;
    switch(*f){
      case 'd': case 'i': { i64 x= wide? (i64)NEXT() : (i64)(i32)NEXT(); neg=x<0; v=neg?0-(u64)x:(u64)x; goto number; }
      case 'u': v= wide? NEXT() : (u32)NEXT(); goto number;
      case 'x': v= wide? NEXT() : (u32)NEXT(); base=16; goto number;
      case 'X': v= wide? NEXT() : (u32)NEXT(); base=16; upper=1; goto number;
      case 'p': put('0',cx); put('x',cx); v=NEXT(); base=16; goto number;
      number: {
        do { tmp[n++]=(upper? "0123456789ABCDEF" : "0123456789abcdef")[v%base]; v/=base; } while(v);
        if(neg){ if(pad=='0'){ put('-',cx); w--; } else tmp[n++]='-'; }
        char rev[24]; for(int k=0;k<n;k++) rev[k]=tmp[n-1-k];
        pad_out(put,cx,rev,n,w,left,pad); break; }
      case 'c': { char c=(char)NEXT(); pad_out(put,cx,&c,1,w,left,' '); break; }
      case 's': { const char *t=(const char*)NEXT(); if(!t) t="(null)"; int l=0; while((prec<0 || l<prec) && t[l]) l++; pad_out(put,cx,t,l,w,left,' '); break; }
      case '%': put('%',cx); break;
      case 0: return;
      default: put('%',cx); put(*f,cx);
    }
  }
  #undef NEXT
}
static void put_con(char c, void *cx){ (void)cx; kputc(c); }
static void put_ser(char c, void *cx){ (void)cx; ser_put(c); }
void WINAPI kdbg(const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); vfmt(put_ser,0,f,ap); __builtin_ms_va_end(ap); }
/* "X started", "X ended": the log, and the Console window unless switched off in Settings. Never the running program's own output: git reads
   what its helpers write through pipes, and such a line in the middle would be taken for data */
int con_notes=1;
static void put_note(char c, void *cx){ (void)cx; ser_put(c); if(con_on && con_notes) con_put(c); }
void WINAPI knote(const char *f, ...){ margs ap; con_quiet++; __builtin_ms_va_start(ap,f); vfmt(put_note,0,f,ap); __builtin_ms_va_end(ap); con_quiet--; }      /* (quiet: no Console window opens for it) */
void WINAPI kvprintf(const char *f, margs ap){ vfmt(put_con,0,f,ap); }
void WINAPI kprintf(const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); vfmt(put_con,0,f,ap); __builtin_ms_va_end(ap); }

struct sbuf { char *p; u32 left; int total; };
static void put_buf(char c, void *cx){ struct sbuf *b=cx; b->total++; if(b->left>1){ *b->p++=c; b->left--; } }
int WINAPI kvsnprintf(char *buf, u32 n, const char *f, margs ap){
  struct sbuf b={buf,n,0}; vfmt(put_buf,&b,f,ap); if(n) *b.p=0; return b.total;
}
int WINAPI ksnprintf(char *b, u32 n, const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); int r=kvsnprintf(b,n,f,ap); __builtin_ms_va_end(ap); return r; }
