#include "kernel.h"
#include "font.h"
/* Built-in Win64 subset. Everything runs in ring 0, single process, flat memory.
   All exported functions use the Windows x64 calling convention (WINAPI = ms_abi). */
typedef u32 DWORD; typedef i32 BOOL; typedef u64 HANDLE; typedef void *LPVOID;
typedef void (WINAPI *msfn)(void);

#define STD_IN  ((DWORD)-10)
#define STD_OUT ((DWORD)-11)
#define STD_ERR ((DWORD)-12)
#define H_STDIN 3
#define H_STDOUT 7
#define H_STDERR 11
#define HEAP_ZERO 8
#define PROCESS_HEAP 0x00B00000

/* ---- TEB / PEB (x64 layout; gs:[0x30]=TEB, gs:[0x60]=PEB, gs:[0x68]=LastError). Per process; `cur` is the running one. ---- */
#define g_teb (cur_teb)            /* the running thread's TEB (thread.c) */
#define g_peb (cur->peb)
#define g_imagebase (cur->imagebase)
#define g_cmdline (cur->cmdline)
#define g_cmdline_w (cur->cmdline_w)
static u64 dummy_teb[0x2000/8];
#define last_error (*(u32*)((u8*)(g_teb? g_teb : dummy_teb)+0x68))

void win32_init_proc(struct proc *p, const struct pe_image *img, const char *name){
  u64 *teb=kmalloc(0x2000,0x1000), *peb=kmalloc(0x1000,16);
  p->teb=teb; p->peb=peb; p->imagebase=img->base;
  u32 n=0; while(name[n] && n<sizeof p->cmdline-1){ p->cmdline[n]=name[n]; n++; } p->cmdline[n]=0; u8to16(p->cmdline,p->cmdline_w,sizeof p->cmdline);
  { char *d=p->argbuf; p->argc=0; const char *c=p->cmdline;                      /* split the command line into argv */
    while(*c && p->argc<64){ while(*c==' ') c++; if(!*c) break; char q=(*c=='"')? *c++ : 0; p->argvp[p->argc++]=d; while(*c && (q? *c!=q : *c!=' ')) *d++=*c++; *d++=0; if(q && *c==q) c++; }
    p->argvp[p->argc]=0; }
  teb[0x00/8]=~0ull;                   /* exception list: end */
  teb[0x08/8]=img->is32? img->stack_top : img->stack_top+64;   /* StackBase: the top of the stack (the first frame starts 64 bytes below) */
  teb[0x10/8]=img->stack_lo;           /* StackLimit */
  teb[0x30/8]=(u64)teb;                /* self       */
  teb[0x40/8]=p->pid; teb[0x48/8]=8+p->pid*4;       /* ClientId: process id, main thread id */
  teb[0x60/8]=(u64)peb;                /* -> PEB     */
  ((u8*)peb)[0x02]=0;                  /* BeingDebugged */
  peb[0x10/8]=img->base;               /* ImageBaseAddress */
  peb[0x30/8]=PROCESS_HEAP;            /* ProcessHeap */
  *(u32*)((u8*)peb+0xB8)=(u32)ncpu;    /* NumberOfProcessors */
  *(u32*)((u8*)peb+0x118)=10; *(u32*)((u8*)peb+0x11C)=0;                     /* Windows 10.0 */
  *(u16*)((u8*)peb+0x120)=19045; *(u32*)((u8*)peb+0x124)=2;
  {                                    /* RTL_USER_PROCESS_PARAMETERS: image path, command line, current directory, environment */
    u8 *pp=kmalloc(0x800,16); u16 *wbuf=(u16*)(pp+0x200);                    /* wide strings live in the same block */
    u32 nl=0; const char *nm=p->name; u16 *img_path=wbuf; const char *pre="C:\\Willows\\"; for(;*pre;pre++) img_path[nl++]=(u16)*pre; nl+=(u32)u8to16(nm,img_path+nl,(int)(121-nl));
    u16 *cl=p->cmdline_w; u32 cn=0; while(cl[cn]) cn++;                         /* the full wide command line */
    u16 *cwd=wbuf+256; const char *dir="C:\\"; u32 dn=0; for(;dir[dn];dn++) cwd[dn]=(u16)dir[dn]; cwd[dn]=0;
    u16 *env=wbuf+320; env[0]=0; env[1]=0;
    *(u32*)(pp+0x00)=0x800; *(u32*)(pp+0x04)=0x800;                          /* MaximumLength, Length */
    *(u16*)(pp+0x38)=(u16)(dn*2); *(u16*)(pp+0x3A)=(u16)(dn*2+2); *(u64*)(pp+0x40)=(u64)cwd;           /* CurrentDirectory.DosPath */
    *(u16*)(pp+0x60)=(u16)(nl*2); *(u16*)(pp+0x62)=(u16)(nl*2+2); *(u64*)(pp+0x68)=(u64)img_path;      /* ImagePathName */
    *(u16*)(pp+0x70)=(u16)(cn*2); *(u16*)(pp+0x72)=(u16)(cn*2+2); *(u64*)(pp+0x78)=(u64)cl;            /* CommandLine */
    *(u64*)(pp+0x80)=(u64)env;                                                                         /* Environment */
    peb[0x20/8]=(u64)pp;
  }
  heap_low=img->is32;
  {                                                                          /* implicit TLS (__declspec(thread)): the program's block is index 0, DLLs follow */
    u64 *arr=heap_alloc_for(p->pid,64*8); teb[0x58/8]=(u64)arr;          /* freed with the process */
    if(!img->is32 && (img->tls_end>img->tls_start || img->tls_index)){        /* (a 32-bit program's image may be in page tables of its own: wow_init_proc) */
      u64 raw=img->tls_end-img->tls_start, total=raw+img->tls_zero;
      u8 *blk=heap_alloc_for64(p->pid,total+16); if(blk && raw) memcpy(blk,(void*)img->tls_start,raw);
      arr[0]=(u64)blk; if(img->tls_index) *(u32*)img->tls_index=0;
    }
    dll_tls_fill(p->pid,arr);
  }
  if(img->is32) wow_init_proc(p,img);                                          /* a 32-bit program also needs its 32-bit TEB/PEB (FS) */
  heap_low=0;
}
void win32_set_context(struct proc *p){            /* GS base = the running thread's TEB (FS = the 32-bit TEB of a 32-bit program) */
  u64 b=cur_teb? (u64)cur_teb : 0;
  __asm__ volatile("wrmsr"::"c"(0xC0000101u),"a"((u32)b),"d"((u32)(b>>32)));
  mm_space_use(p->cr3);
  if(p->img.is32) wow_load_fs(p);
}
void win32_run_tls_callbacks(struct proc *p){
  if(p->img.tls_callbacks) for(u64 *cb=(u64*)p->img.tls_callbacks; *cb; cb++) PROGV(*cb,((void (WINAPI*)(u64,u32,void*))*cb)(p->img.base,1,0));
}

/* ---- kernel32 ---- */
static void exit_note(const char *how, DWORD code, void *ra){            /* an error exit: say who asked for it (serial log) */
  if(!code) return; char at[64]; if(!dll_addr_name((u64)ra,at,sizeof at)) ksnprintf(at,sizeof at,"%p",ra);
  kdbg("  [exit] %s(0x%x) called from %s\n",how,code,at);
  if(code>=0xC0000000u){ void dump_my_stack(void); dump_my_stack(); }      /* (it gave up because of something: an abort, a bad argument) */
  extern u64 api_ring[];                                                   /* with the API trace on: the calls before it (which one broke the program?) */
  if(api_ring[0]){ u64 n=api_ring[0]; const char *pick[24]; int k=0;
    for(u64 i=n; i>0 && i+8192>n && k<24; i--){ u64 e=api_ring[1+((i-1)&8191)]; if((int)(e>>56)==cur->pid) pick[k++]=(const char *)(e&0x00FFFFFFFFFFFFFFull); }
    kdbg("    last API calls (newest last):"); while(k) kdbg(" %s",pick[--k]); kdbg("\n"); }
}
static void WINAPI k_ExitProcess(DWORD code){ exit_note("ExitProcess",code,CALLER()); proc_exit(code); }
/* The standard handles are always 3, 7 and 11, also when a pipe or a file stands in for them; what the program set itself comes back as it is */
static u64 *std_slot(struct proc *p, int k){ return k==0? &p->in_h : k==1? &p->out_h : &p->err_h; }
u64 std_target(u64 h){ if(!cur || (h!=H_STDIN && h!=H_STDOUT && h!=H_STDERR)) return h; u64 t=*std_slot(cur,(int)(h>>2)); return t? t : h; }
static HANDLE WINAPI k_GetStdHandle(DWORD n){ int k=(int)(STD_IN-n); if(k<0 || k>2) return (HANDLE)-1; return cur->std_set[k]? cur->std_set[k] : (HANDLE)(3+4*k); }
/* SetStdHandle only changes what GetStdHandle says and new processes get: 3, 7 and 11 stay what the program was started with, so that it can put them back (_dup, _dup2) */
static BOOL WINAPI k_SetStdHandle(DWORD n, HANDLE h){
  int k=(int)(STD_IN-n); if(k<0 || k>2){ last_error=6; return 0; }
  cur->std_set[k]= h==(HANDLE)(3+4*k)? 0 : h && h!=(HANDLE)-1? h : H_NUL; return 1;
}
static u64 std_real(u64 h){ u64 t=std_target(h); return pipe_is_handle(t) || fs_is_handle(t) || t==H_NUL? t : 0; }      /* 0: the console */
void std_proc_exit(struct proc *p){                                          /* (pipe_proc_exit closes the pipes) */
  for(int k=0;k<3;k++){ u64 *s=std_slot(p,k); if((p->std_own>>k&1) && fs_is_handle(*s)) fs_hclose(*s); *s=0; }
  p->std_own=0; for(int i=1;i<MAXPROC;i++) if(procs[i].term==p->pid) procs[i].term=0;
}
/* A new process: the handles it was given (STARTUPINFO), or else its parent's */
static void std_inherit(struct proc *c, const u8 *si, DWORD fl){
  u64 h[3]; for(int k=0;k<3;k++) h[k]=std_real(cur->std_set[k]? cur->std_set[k] : (u64)(3+4*k));
  if(si && (*(const u32*)(si+60)&0x100)){                                    /* STARTF_USESTDHANDLES */
    const u64 *s=(const u64*)(si+80); for(int k=0;k<3;k++) h[k]=std_real(s[k]);
    if(!s[2] || s[2]==(u64)-1) h[2]=h[1]; }
  else if(fl&0x08000018) h[0]=h[1]=h[2]=0;                                   /* DETACHED_PROCESS, CREATE_NEW_CONSOLE, CREATE_NO_WINDOW */
  for(int k=0;k<3;k++) if(h[k]){ *std_slot(c,k)=h[k]; c->std_own|=(u8)(1<<k); pipe_addref_for(h[k],c->pid); fs_haddref(h[k]); }
  if(!(fl&0x08000018) && !c->img.gui) c->term= cur->cap_on? cur->pid : cur->term;
}
void con_reads(void){ cur->con_in=1; if(cur->term) procs[cur->term].con_in=1; }
/* OVERLAPPED {Internal, InternalHigh, Offset, OffsetHigh, hEvent}: on a file it gives the position of the transfer (SQLite and
   others use it even on ordinary handles). Willows completes the I/O at once: the result goes into the structure, its event is
   set, and a handle attached to a completion port gets a completion packet, as on Windows. */
int iocp_complete(u64 h, u32 bytes, u64 ov);
static void ov_begin(HANDLE h, u8 *ov){ if(ov && fs_is_handle(h)) fs_hseek(h,(u64)*(u32*)(ov+16)|(u64)*(u32*)(ov+20)<<32); }
static void ov_end(HANDLE h, u8 *ov, DWORD n, BOOL ok){
  if(!ov) return; *(u64*)ov= ok? 0 : 0xC0000001ull; *(u64*)(ov+8)=n;
  u64 ev=*(u64*)(ov+24)&~1ull; if(ev){ BOOL (WINAPI *se)(HANDLE)=win32_resolve("kernel32","SetEvent"); if(se) se(ev); }
  if(ok && !(*(u64*)(ov+24)&1)) iocp_complete(h,n,(u64)ov);                /* hEvent with the low bit set: no completion packet */
}
int pipe_read_ov(u64 h, void *buf, u32 n, u32 *got, u8 *ov); int pipe_write_ov(u64 h, const void *buf, u32 n, u32 *wrote, u8 *ov);
static BOOL WINAPI k_WriteFile(HANDLE h, const char *buf, DWORD n, DWORD *written, LPVOID ov){
  h=std_target(h); if(h==H_NUL){ if(written) *written=n; if(ov) ov_end(h,ov,n,1); return 1; }
  if(fs_is_handle(h)) fs_hprepare(h,1);                                    /* (others may run here, before the position is set; the handle may be closed after it) */
  if(fs_is_handle(h)){ DWORD w=0; ov_begin(h,ov); BOOL r=fs_hwrite(h,buf,n,&w); if(written) *written=w; ov_end(h,ov,w,r); return r; }
  if(pipe_is_handle(h)) return pipe_write_ov(h,buf,n,written,ov);
  if(h!=H_STDOUT && h!=H_STDERR && h!=H_CONOUT){ last_error=6; return 0; }   /* ERROR_INVALID_HANDLE */
  u64 sv=cur->out_h; cur->out_h=0;                                         /* (stderr can be the console while stdout is a pipe) */
  PROG_OUT(for(DWORD i=0;i<n;i++) kputc(buf[i])); cur->out_h=sv;
  if(written) *written=n;
  return 1;
}
static BOOL WINAPI k_WriteConsoleA(HANDLE h, const char *b, DWORD n, DWORD *w, LPVOID r){ (void)r; return k_WriteFile(h,b,n,w,0); }
static BOOL WINAPI k_WriteConsoleW(HANDLE h, const u16 *b, DWORD n, DWORD *w, LPVOID r){
  (void)r; if((h!=H_STDOUT&&h!=H_STDERR&&h!=H_CONOUT) || std_target(h)!=h){ last_error=6; return 0; }
  u64 sv=cur->out_h; cur->out_h=0; PROG_OUT(for(DWORD i=0;i<n;i++){ u32 c=b[i]; if(c>=0xD800 && c<0xDC00 && i+1<n && (b[i+1]&0xFC00)==0xDC00) c=0x10000+((c&0x3FF)<<10)+(b[++i]&0x3FF); char t[4]; int l=u8put(t,c); for(int k=0;k<l;k++) kputc(t[k]); }); cur->out_h=sv;
  if(w) *w=n;
  return 1;
}
static int trace_files(void){ struct ramfile *f=fs_find("/System/apitrace.cfg"); return f && !f->isdir; }
static BOOL WINAPI k_ReadFile(HANDLE h, char *buf, DWORD n, DWORD *got, LPVOID ov){
  h=std_target(h); if(h==H_NUL){ if(got) *got=0; if(ov) ov_end(h,ov,0,1); return 1; }
  if(fs_is_handle(h)) fs_hprepare(h,0);
  if(fs_is_handle(h)){ DWORD g=0; ov_begin(h,ov); BOOL r=fs_hread(h,buf,n,&g); if(got) *got=g; ov_end(h,ov,g,r);
    if(trace_files()) kdbg("  [file] ReadFile(%p, %u bytes%s) = %d, read %u\n",(void*)h,n,ov? ", overlapped" : "",r,g);
    if(r && ov && !g && n){ last_error=38; return 0; }                       /* ERROR_HANDLE_EOF: reading at or past the end with an offset */
    return r; }
  if(pipe_is_handle(h)) return pipe_read_ov(h,buf,n,got,ov);
  if(h!=H_STDIN && h!=H_CONIN){ last_error=6; return 0; }
  con_reads();
  DWORD r=n? kb_readline(buf,n):0; if(got) *got=r;
  return 1;
}
static BOOL WINAPI k_ReadConsoleA(HANDLE h, char *b, DWORD n, DWORD *g, LPVOID r){ (void)r; return k_ReadFile(h,b,n,g,0); }
static DWORD WINAPI k_GetLastError(void){ return last_error; }
static void WINAPI k_SetLastError(DWORD e){ last_error=e; }
static const char *WINAPI k_GetCommandLineA(void){ return g_cmdline; }
static const u16 *WINAPI k_GetCommandLineW(void){ return g_cmdline_w; }
static int dll_known(const char *name);
static BOOL WINAPI k_CloseHandle(HANDLE h);
static void *resolve_any(const char *name);
static int is_self_name(const char *n){                                    /* "librewolf.exe", "C:\\x\\librewolf.exe", "librewolf" */
  const char *b=n; for(const char *p=n;*p;p++) if(*p=='\\'||*p=='/') b=p+1;
  const char *me=cur->name; unsigned k=0; while(b[k] && me[k] && (b[k]|32)==(me[k]|32)) k++;
  return (!b[k] && !me[k]) || (!b[k] && !stricmp(me+k,".exe"));
}
static HANDLE WINAPI k_GetModuleHandleA(const char *n){ if(!n || is_self_name(n)) return g_imagebase; u64 r=dll_modhandle(n); if(r) return r; r=win32_fake_module(n); if(!r) last_error=126; return r; }
static HANDLE WINAPI k_GetModuleHandleW(const u16 *n){
  if(!n) return g_imagebase; char b[FS_PATH+8]; u16to8(n,b,sizeof b); return k_GetModuleHandleA(b);
}
static HANDLE WINAPI k_GetProcessHeap(void){ return PROCESS_HEAP; }
static HANDLE WINAPI k_HeapCreate(DWORD f, u64 i, u64 m){ (void)f;(void)i;(void)m; return PROCESS_HEAP; }
static LPVOID WINAPI k_HeapAlloc(HANDLE h, DWORD fl, u64 sz){ (void)h; (void)fl; void *p=heap_alloc_prog(sz); if(!p) last_error=8; return p; }   /* freed when the process ends */
static BOOL WINAPI k_HeapFree(HANDLE h, DWORD fl, LPVOID p){ (void)h;(void)fl; heap_free(p); return 1; }
static u64 WINAPI k_HeapSize(HANDLE h, DWORD fl, LPVOID p){ (void)h;(void)fl; return p? heap_size(p) : (u64)-1; }
static LPVOID WINAPI k_HeapReAlloc(HANDLE h, DWORD fl, LPVOID p, u64 sz){ (void)h;(void)fl; void *n= p? heap_realloc(p,sz) : heap_alloc_prog(sz); if(!n) last_error=8; return n; }
static DWORD WINAPI k_GetTickCount(void){ return ticks; }
static u64 WINAPI k_GetTickCount64(void){ return ticks; }
static u32 WINAPI k_lstrlenA(const char *s){ return strlen(s); }
static BOOL WINAPI k_SetConsoleTitleA(const char *s){ (void)s; return 1; }
static long WINAPI n_NtClose(HANDLE h){ k_CloseHandle(h); return 0; }
static HANDLE WINAPI k_LoadLibraryA(const char *n){ u64 r=dll_loadlib(n); if(r) return r; r=win32_fake_module(n); if(!r) last_error=126; return r; }
static LPVOID WINAPI k_GetProcAddress(HANDLE m, const char *n){
  int real; void *rf=dll_getproc(m,n,&real); if(real){ if(!rf) last_error=127; return pe_for_prog((u64)n<0x10000? 0 : n,rf,0); } if((u64)n<0x10000) return 0;
  const char *fake=win32_fake_name(m); void *f= fake? win32_resolve(fake,n) : 0;       /* a built-in DLL: its own functions first */
  if(!f) f=resolve_any(n); int soft=!f; if(!f){ f=pe_make_soft_stub(n); }
  if(trace_files()){ int hit=0; for(const char *q=n;*q;q++) if(((q[0]|32)=='a'&&q[1]=='d'&&q[2]=='d'&&q[3]=='r')||(q[0]=='h'&&q[1]=='o'&&q[2]=='s'&&q[3]=='t')) hit=1;
    if(hit) kdbg("  [gpa] GetProcAddress(%s, %s) = %p\n",fake? fake : "?",n,f); }
  return pe_trace_wrap(fake? fake : "GetProcAddress",n,f,soft); }
static HANDLE WINAPI k_GetCurrentProcess(void){ return (HANDLE)-1; }
static BOOL WINAPI k_CloseHandle(HANDLE h){
  for(int i=0;i<cur->ninh;i++) if(cur->inh[i]==h){ cur->inh[i]=cur->inh[--cur->ninh]; break; }   /* an inherited handle closed by the child itself: not again at exit */
  if(kobj_close(h)) return 1; if(fs_is_handle(h)) fs_hclose(h);
  else if(pipe_is_handle(h)) pipe_close(h);
  else if(map_is_handle(h)) map_close(h); else if(h>=0x8000 && h<0x8000+MAXPROC) proc_let_go((int)(h-0x8000));
  return 1; }
static BOOL WINAPI k_TerminateProcess(HANDLE h, DWORD c){
  if(h==(HANDLE)-1 || h==0x8000+(HANDLE)cur->pid) exit_note("TerminateProcess",c,CALLER());
  if(h>=0x8000 && h<0x8000+MAXPROC){ int pid=(int)(h-0x8000); if(pid!=cur->pid){ proc_last_exit[pid]=c; proc_kill(pid); return 1; } }
  proc_terminate((int)c);   /* as on Windows: no DllMain(DETACH), so no C runtime exit callbacks (Firefox's ran off the main thread and crashed) */
}
static HANDLE WINAPI k_OpenProcess(DWORD acc, BOOL inh, DWORD pid){ (void)acc;(void)inh; if(pid>0 && pid<MAXPROC && (procs[pid].used || proc_held((int)pid))){ proc_hold((int)pid,0); return 0x8000+pid; } last_error=87; return 0; }
/* cmd.exe: the Terminal stands in for it. "cmd /c X" runs X with the caller's output and ends, "cmd" and "cmd /k X" open a window (git-cmd.exe:
   its X only makes "git" a doskey macro, and the folder it puts into PATH does the same here). full: the command line, rewritten */
static int cmd_alias(const char *name, char *full, int max){
  if(stricmp(name,"cmd.exe") && stricmp(name,"cmd")) return 0;
  static char t[2048]; const char *p=full; int n=0, how=0; if(*p=='"'){ p++; while(*p && *p!='"') p++; if(*p) p++; } else while(*p && *p!=' ') p++;
  for(;;){ while(*p==' ') p++; if(*p!='/' || !p[1]) break; char c=(char)(p[1]|32); p+=2; if(c=='c' || c=='k'){ how=c; while(*p==' ') p++; break; } while(*p && *p!=' ' && *p!='/') p++; }      /* (/s, /d, /q, /v:on) */
  while(p[n] && n<2047){ t[n]=p[n]; n++; } while(n && t[n-1]==' ') n--; t[n]=0;
  char *x=t; if(t[0]=='"'){                                                                          /* cmd takes the first and the last quote away, except around one file's name */
    int last=0, q=0; for(int i=0;i<n;i++) if(t[i]=='"'){ last=i; q++; }
    struct ramfile *f=0; if(q==2 && last==n-1 && n<FS_PATH){ t[last]=0; f=fs_find(t+1); t[last]='"'; }
    if(!(f && !f->isdir)){ if(last) memmove(t+last,t+last+1,(u64)(n-last)); x=t+1; } }
  int doskey=0; for(const char *q=x;*q && !doskey;q++){ int k=0; while(k<6 && (q[k]|32)=="doskey"[k]) k++; doskey= k==6; }
  if(how=='c') ksnprintf(full,max,"terminal.exe --cmd %s",x); else ksnprintf(full,max,how && *x && !doskey? "terminal.exe --here -c %s" : "terminal.exe --here",x);
  return 1;
}
/* a program named without a folder that is not in the current one: the folder of the program that asks, then those of PATH */
static struct ramfile *path_search(const char *name){
  const char *env_get(const char*); char t[FS_PATH+264]; const char *v=env_get("PATH"); int k=(int)strlen(cur->exe); while(k && cur->exe[k-1]!='/') k--;
  if(k){ ksnprintf(t,sizeof t,"/%.*s%s",k,cur->exe,name); struct ramfile *f=fs_find(t); if(f && !f->isdir) return f; }
  while(v && *v){ int n=0; while(v[n] && v[n]!=';') n++; if(n && n<FS_PATH){ ksnprintf(t,sizeof t,"%.*s\\%s",n,v,name); struct ramfile *f=fs_find(t); if(f && !f->isdir) return f; } v+=n; if(*v) v++; }
  return 0;
}
static BOOL WINAPI k_CreateProcessA(const char *app, char *cmd, void *pa, void *ta, BOOL inh, DWORD fl, void *env, const char *dir, void *si, u32 *pi){
  (void)pa;(void)ta;(void)inh;(void)env;(void)si;
  char name[260]; const char *src=app? app : cmd; if(!src){ last_error=87; return 0; }
  int n=0; if(app){ while(*src && n<259) name[n++]=*src++; } else if(*src=='"'){ src++; while(*src && *src!='"' && n<259) name[n++]=*src++; if(*src=='"') src++; } else while(*src && *src!=' ' && n<259) name[n++]=*src++;
  name[n]=0; char path[260]; memcpy(path,name,(unsigned)n+1);                                              /* the path as typed, before it is reduced to a file name */
  { const char *b=name; for(const char *q=name;*q;q++) if(*q=='\\'||*q=='/') b=q+1; if(b!=name){ int k=0; while(b[k]){ name[k]=b[k]; k++; } name[k]=0; } }
  { struct ramfile *e=fs_find(path); if(e && !e->isdir) fs_prepare(e,1); }                                   /* (a big program is read here, while the others go on; nothing below lets them) */
  static char full[2048]; int fn=0; if(cmd){ while(cmd[fn] && fn<2047){ full[fn]=cmd[fn]; fn++; } } else { for(int i=0;i<=n;i++) full[i]=name[i]; fn=n; } full[fn]=0;
  int own=0; for(const char *q=path;*q;q++) if(*q=='\\'||*q=='/') own=1;                                     /* a path to a file that is there means that file, not a built-in program of the same name */
  if(own){ struct ramfile *e=fs_find(path); if((!e||e->isdir) && n<250){ char t[264]; ksnprintf(t,sizeof t,"%s.exe",path); e=fs_find(t); } own= e && !e->isdir; }
  if(!own && cmd_alias(name,full,sizeof full)) memcpy(name,"terminal.exe",13);
  int pid= own? -1 : proc_spawn_cwd(name,full,dir? dir : cur->cwd);
  struct ramfile *f=0;
  if(pid<0){ f=fs_find(path); if((!f||f->isdir) && n<250){ int dot=0; for(const char *q=path;*q;q++){ if(*q=='.') dot=1; if(*q=='\\'||*q=='/') dot=0; } if(!dot){ memcpy(path+strlen(path),".exe",5); f=fs_find(path); } }      /* "prog" means "prog.exe" */
    if(!f||f->isdir) f=fs_find(name); if((!f||f->isdir) && !own){ int dir_in=0; for(const char *q=path;*q;q++) if(*q=='\\'||*q=='/') dir_in=1; if(!dir_in){ f=path_search(path); if(f) fs_prepare(f,1); } }
    if(f && !f->isdir && fs_load(f)){ proc_set_next_exe(f->name); pid=proc_spawn_data(fs_leaf(f),f->data,f->size,full,dir? dir : cur->cwd); } }       /* an .exe stored on disk */
  if(pid<0){ last_error= (f && !f->isdir)? 193 : 2; kdbg("  [proc] CreateProcess by %s failed (error %u): %s\n",cur->name,last_error,full); return 0; }
  if(f && !f->isdir && pid>0 && pid<MAXPROC) memcpy(procs[pid].exe,f->name,FS_PATH);                     /* so GetModuleFileName can name the file it was started from */
  else if(pid>0 && pid<MAXPROC){ struct ramfile *g=fs_find(path); if(g && !g->isdir) memcpy(procs[pid].exe,g->name,FS_PATH); }             /* 193 = ERROR_BAD_EXE_FORMAT: the file exists but cannot run (32-bit or damaged) */
  if((fl&0x40000000u) && pid>0 && pid<MAXPROC){ struct proc *c=&procs[pid]; c->cap=heap_alloc(32768); c->cap_w=c->cap_r=0; c->cap_on=c->cap!=0; }      /* Willows extension: capture the child's console output */
  if(!(fl&0x40000000u) && pid>0 && pid<MAXPROC) std_inherit(&procs[pid],si,fl);
  { void env_inherit(int child, int parent, const void *block, int wide); if(pid>0 && pid<MAXPROC) env_inherit(pid,cur->pid,env,(fl&0x400)!=0); }   /* its environment: the parent's, or the block it was given */
  if(si && inh && (fl&0x80000) && pid>0 && pid<MAXPROC){                                     /* EXTENDED_STARTUPINFO_PRESENT: the handle list to inherit */
    extern u64 *proc_attr_find(const u8 *list, u64 attr, u64 *size); u64 sz=0;
    u64 *hl=proc_attr_find(*(u8**)((u8*)si+104),0x20002,&sz); struct proc *c=&procs[pid];    /* PROC_THREAD_ATTRIBUTE_HANDLE_LIST */
    for(u64 i=0; hl && i<sz/8 && c->ninh<64; i++){ u64 h=hl[i];
      if(pipe_is_handle(h)){ pipe_addref_for(h,pid); continue; }                 /* pipes: per-process references (ipc.c) */
      if(map_is_handle(h)) map_addref(h); else if(!kobj_addref_for(h,pid)) continue;   /* the child's own reference (released when it exits) */
      c->inh[c->ninh++]=h; }
  }
  if(fl&4) procs[pid].main_suspended=1;                                                      /* CREATE_SUSPENDED: runs after ResumeThread(hThread) */
  if(pi){ proc_hold(pid,1); memset(pi,0,24); *(u64*)pi=0x8000+pid; *(u64*)((u8*)pi+8)=thread_main_handle(pid); pi[4]=pid; pi[5]=8+pid*4; }   /* hProcess, hThread, ids */
  kdbg("  [proc] CreateProcess by %s: pid %d%s (inherit %d, flags %x, %d handles:",cur->name,pid,(fl&4)? " (suspended)" : "",inh,fl,procs[pid].ninh);
  for(int i=0;i<procs[pid].ninh;i++) kdbg(" %p",(void*)procs[pid].inh[i]); kdbg(")\n");
  return 1;
}
static BOOL WINAPI k_GetExitCodeProcess(HANDLE h, DWORD *code){ if(h<0x8000||h>=0x8000+MAXPROC||!code) return 0; int pid=(int)(h-0x8000); *code= procs[pid].used? 259 : (DWORD)proc_last_exit[pid]; return 1; }
static HANDLE WINAPI k_CreateToolhelp32Snapshot(DWORD fl, DWORD pid){ (void)fl;(void)pid; return 0x9000; }
static int ps_next_i;
static BOOL ps_fill(u8 *pe){
  while(ps_next_i<MAXPROC && !procs[ps_next_i].used) ps_next_i++;
  if(ps_next_i>=MAXPROC) return 0;
  struct proc *p=&procs[ps_next_i]; *(u32*)(pe+8)=p->pid; *(u32*)(pe+28)=1; *(u32*)(pe+32)=0;
  int n=0; while(p->name[n] && n<259){ pe[44+n]=p->name[n]; n++; } pe[44+n]=0; ps_next_i++; return 1;
}
static BOOL WINAPI k_Process32First(HANDLE h, u8 *pe){ (void)h; ps_next_i=0; return ps_fill(pe); }
static BOOL WINAPI k_Process32Next(HANDLE h, u8 *pe){ (void)h; return ps_fill(pe); }
static BOOL ps_wide(u8 *pe){ u8 a[304]; if(!ps_fill(a)){ win32_set_last_error(18); return 0; } *(u32*)(pe+8)=*(u32*)(a+8); *(u32*)(pe+28)=1; *(u32*)(pe+32)=0; int n=0; do ((u16*)(pe+44))[n]=a[44+n]; while(a[44+n++]); return 1; }      /* 18: ERROR_NO_MORE_FILES */
static BOOL WINAPI k_Process32FirstW(HANDLE h, u8 *pe){ (void)h; ps_next_i=0; return ps_wide(pe); }
static BOOL WINAPI k_Process32NextW(HANDLE h, u8 *pe){ (void)h; return ps_wide(pe); }
static BOOL WINAPI k_GlobalMemoryStatusEx(u8 *ms){
  u64 total=mm_total(), freeb=mm_free(); memset(ms+4,0,60); *(u32*)ms=64; *(u32*)(ms+4)=total? (u32)((total-freeb)*100/total) : 0;
  *(u64*)(ms+8)=total; *(u64*)(ms+16)=freeb; *(u64*)(ms+24)=total; *(u64*)(ms+32)=freeb;    /* physical, page file */
  *(u64*)(ms+40)=0x7FFFFFFE0000ull; *(u64*)(ms+48)=0x7FFFFFFE0000ull-vmem_reserved(); return 1;     /* virtual: a 128 TB address space */
}
static BOOL WINAPI k_GetComputerNameA(char *b, DWORD *n){ const char *h="WILLOWS"; if(!b||!n||*n<8){ if(n) *n=8; return 0; } memcpy(b,h,8); *n=7; return 1; }
static BOOL WINAPI k_GetUserNameA(char *b, DWORD *n){ const char *h="user"; if(!b||!n||*n<5){ if(n) *n=5; return 0; } memcpy(b,h,5); *n=5; return 1; }
static u64 WINAPI sh_ShellExecuteA(u64 hwnd, const char *verb, const char *file, const char *params, const char *dir, i32 show){
  (void)hwnd;(void)show; if(!file) return 2;
  if(verb && !stricmp(verb,"willows.desktop")) return wm_to_desktop(file)? 33 : 2;                         /* (ours: "Add to the desktop" in Files) */
  if(verb && (!stricmp(verb,"taskbarpin")|| !stricmp(verb,"taskbarunpin"))) return wm_pin(file,!stricmp(verb,"taskbarpin"))? 33 : 5;       /* what installers used to pin themselves with */
  char cmd[600]; unsigned n=0; for(const char *p=file;*p&&n<290;) cmd[n++]=*p++;                    /* the command line is "file params" */
  if(params&&*params){ cmd[n++]=' '; for(const char *p=params;*p&&n<598;) cmd[n++]=*p++; } cmd[n]=0;
  if(!(params&&*params) && (cur->exe[0]? shell_open(file) : wm_open(file))>=0) return 33;      /* (Willows' own programs, such as Files, leave the rest to the desktop) */
  int pid=proc_spawn_cwd(file,cmd,dir&&*dir? dir : cur->cwd); if(pid<0 && shell_open(file)>=0) return 33; return pid>=0? 33 : 2;
}
static BOOL WINAPI u_ExitWindowsEx(DWORD flags, DWORD reason){ (void)reason; if(flags&2) power_restart(); power_off(); }
static void WINAPI k_GetStartupInfoA(u32 *si){ memset(si,0,104); si[0]=104; }
static void WINAPI k_GetStartupInfoW(u32 *si){ memset(si,0,104); si[0]=104; }
static BOOL WINAPI k_QueryPerformanceCounter(u64 *v){ *v=(u64)ticks*1000; return 1; }   /* microseconds */
static BOOL WINAPI k_QueryPerformanceFrequency(u64 *v){ *v=1000000; return 1; }
void win32_set_last_error(u32 e){ last_error=e; }
u32 win32_get_last_error(void){ return last_error; }
u64 *win32_cur_teb(void){ return cur_teb; }
static void WINAPI k_GetSystemTimeAsFileTime(u64 *ft){ *ft=(time_now()+11644473600ull)*10000000ull+(u64)(ticks%1000)*10000ull; }
static void WINAPI k_GetSystemTime(u16 *st){
  int y,mo,d,h,mi,s,wd; unix_to_civil(time_now(),&y,&mo,&d,&h,&mi,&s,&wd);
  st[0]=y; st[1]=mo; st[2]=wd; st[3]=d; st[4]=h; st[5]=mi; st[6]=s; st[7]=ticks%1000;
}
/* (really atomic, and called without the kernel's lock (smp.c): programs also change the same variables with their own locked instructions) */
#define SEQ __ATOMIC_SEQ_CST
static i32 WINAPI k_InterlockedIncrement(volatile i32 *p){ return __atomic_add_fetch(p,1,SEQ); }
static i32 WINAPI k_InterlockedDecrement(volatile i32 *p){ return __atomic_sub_fetch(p,1,SEQ); }
static i32 WINAPI k_InterlockedExchange(volatile i32 *p, i32 v){ return __atomic_exchange_n(p,v,SEQ); }
static i32 WINAPI k_InterlockedExchangeAdd(volatile i32 *p, i32 v){ return __atomic_fetch_add(p,v,SEQ); }
static i32 WINAPI k_InterlockedCompareExchange(volatile i32 *p, i32 x, i32 c){ __atomic_compare_exchange_n(p,&c,x,0,SEQ,SEQ); return c; }
static void WINAPI k_InitializeSListHead(u64 *h){ h[0]=h[1]=0; }
static BOOL WINAPI k_IsProcessorFeaturePresent(DWORD f){ switch(f){ case 6: case 10: case 12: case 13: case 14: case 17: return 1; default: return 0; } }   /* SSE, SSE2, NX, SSE3, CMPXCHG128, 64-bit; not FASTFAIL (23) */
static BOOL WINAPI k_IsDebuggerPresent(void){ return 0; }
static DWORD WINAPI k_GetVersion(void){ return 0x4A610A00; }
static void WINAPI k_OutputDebugStringA(const char *s){ kdbg("%s",s); }   /* (for a debugger, not the console: serial log only) */
static DWORD WINAPI k_GetModuleFileNameA(HANDLE m, char *b, DWORD n){
  const char *fake=win32_fake_name(m);
  if(fake){ char t[80]; int l=ksnprintf(t,sizeof t,"C:\\Windows\\System32\\%s.dll",fake); u32 i=0; for(;i<(u32)l && i+1<n;i++) b[i]=t[i]; if(n) b[i]=0; return i; }
  const char *mp=dll_modpath(m); char t[2100]; int nl=(int)strlen(cur->name);
  if(mp || cur->exe[0]) fs_winpath(mp? mp : cur->exe,t,sizeof t); else ksnprintf(t,sizeof t,"C:\\Windows\\System32\\%s%s",cur->name,nl>4 && !stricmp(cur->name+nl-4,".exe")? "" : ".exe");      /* a built-in program: where Windows has its own (shell_run starts it from there) */
  u32 i=0; for(;t[i]&&i+1<n;i++) b[i]=t[i]; if(n) b[i]=0; return i; }
static BOOL WINAPI k_SetConsoleCtrlHandler(LPVOID h, BOOL a){ (void)h;(void)a; return 1; }
static BOOL WINAPI k_GetConsoleMode(HANDLE h, DWORD *m){ h=std_target(h); if(pipe_is_handle(h) || fs_is_handle(h) || h==H_NUL){ last_error=6; return 0; } if(m) *m=7; return 1; }   /* (how programs tell a console from a pipe or a file) */
static BOOL WINAPI k_SetConsoleMode(HANDLE h, DWORD m){ (void)h;(void)m; return 1; }
/* The narrow functions' text is UTF-8 here, whatever the language (Windows 10 has this as an option): every name can be written in it */
static DWORD WINAPI k_GetConsoleOutputCP(void){ return 65001; }
static DWORD WINAPI k_GetACP(void){ return 65001; }
static DWORD WINAPI k_GetFileType(HANDLE h){                              /* FILE_TYPE_CHAR / DISK / PIPE */
  h=std_target(h); if(h==H_STDIN||h==H_STDOUT||h==H_STDERR||h==H_NUL||h==H_CONOUT||h==H_CONIN) return 2;
  if(fs_is_handle(h)) return 1; if(pipe_is_handle(h)) return 3;
  last_error=6; return 0; }
static void WINAPI k_GetSystemInfo(u32 *si){
  memset(si,0,48); si[0]=9; si[1]=4096; *(u64*)(si+2)=0x10000; *(u64*)(si+4)=0x7FFFFFFEFFFFull; *(u64*)(si+6)=(1ull<<ncpu)-1; si[8]=(u32)ncpu; si[9]=8664; si[10]=65536; si[11]=6;
}
static LPVOID WINAPI k_EncodePointer(LPVOID p){ return p; }
static int WINAPI k_MultiByteToWideChar(u32 cp, DWORD fl, const char *s, int n, u16 *w, int wn){
  if(!s || !n){ last_error=87; return 0; }                               /* ERROR_INVALID_PARAMETER, as Windows (Firefox's audio code passes NULL) */
  if(n<0) n=strlen(s)+1; if(!wn) w=0; int o=0, utf=cp_is_utf8(cp);        /* (no room given: only the length is wanted) */
  for(int i=0;i<n;){
    u32 c=(u8)s[i]; int len=1;
    if(c>=0x80 && utf){ char t[5]; int k=0; for(;k<4 && i+k<n;k++) t[k]=s[i+k]; t[k]=0; const char *p=t; c=u8next(&p); len=(int)(p-t);
      if(len==1){ if(fl&8){ last_error=1113; return 0; } if(cp==65001) c=0xFFFD; } }      /* not UTF-8. MB_ERR_INVALID_CHARS: ERROR_NO_UNICODE_TRANSLATION (how editors tell UTF-8 from older text); CP_ACP: an old Western text, see string.c */
    else if(c>=0x80) c=cp_char(cp,(u8)c);
    int u= c>=0x10000? 2 : 1; if(w && o+u>wn){ last_error=122; return 0; }
    if(w){ if(u==2){ c-=0x10000; w[o]=(u16)(0xD800|(c>>10)); w[o+1]=(u16)(0xDC00|(c&0x3FF)); } else w[o]=(u16)c; }
    o+=u; i+=len;
  }
  return o;
}
static int WINAPI k_WideCharToMultiByte(u32 cp, DWORD fl, const u16 *w, int n, char *s, int sn, const char *d, int *u){
  if(!w || !n){ last_error=87; return 0; }                                /* ERROR_INVALID_PARAMETER, as Windows */
  if(n<0){ n=0; while(w[n]) n++; n++; } if(!sn) s=0; if(u) *u=0; int o=0, utf=cp_is_utf8(cp);
  for(int i=0;i<n;i++){
    u32 c=w[i];
    if(c>=0xD800 && c<0xDC00 && i+1<n && w[i+1]>=0xDC00 && w[i+1]<0xE000){ c=0x10000+((c&0x3FF)<<10)+(w[i+1]&0x3FF); i++; }
    else if(c>=0xD800 && c<0xE000 && utf){ if(fl&0x80){ last_error=1113; return 0; } c=0xFFFD; }       /* half a pair; WC_ERR_INVALID_CHARS */
    char t[4]; int l=1;
    if(utf) l=u8put(t,c); else { int b=cp_byte(cp,c); if(b<0){ b= d? (u8)*d : '?'; if(u) *u=1; } t[0]=(char)b; }
    if(s){ if(o+l>sn){ last_error=122; return 0; } for(int k=0;k<l;k++) s[o+k]=t[k]; } o+=l;
  }
  return o;
}
static u32 WINAPI k_lstrcmpA(const char *a, const char *b){ return strcmp(a,b); }
static char *WINAPI k_lstrcpyA(char *d, const char *s){ char *r=d; while((*d++=*s++)); return r; }
/* SEH-related Rtl* functions: no unwinding support yet, report "nothing found" */

/* ---- user32 / gdi32 (draws straight onto the framebuffer; no window manager yet) ---- */
typedef struct { i32 left, top, right, bottom; } RECT;
static u32 rgb(DWORD c){ return ((c&0xFF)<<16)|(c&0xFF00)|((c>>16)&0xFF); }   /* COLORREF 0x00BBGGRR -> 0xRRGGBB */
#define H_DC 0x1000
#define H_BRUSH 0x2000
#define H_FONT 0x3000
static struct { u8 used, style; i32 px; } gfonts[24]; static HANDLE sel_font;      /* sel_font: 0 = default UI font */
static u32 brushes[64]; static u8 brush_used[64];
static DWORD text_fg=0x000000, text_bg=0xFFFFFF; static int bk_opaque=1;

static HANDLE WINAPI u_GetDC(HANDLE w){ return gfx_ok? wm_get_dc(w) : 0; }
static int WINAPI u_ReleaseDC(HANDLE w, HANDLE dc){ (void)w;(void)dc; return 1; }
static int WINAPI u_GetSystemMetrics(int i){ return i==0? wm_screen_w() : i==1? wm_screen_h() : 0; }
static HANDLE WINAPI g_CreateSolidBrush(DWORD c){
  for(int i=0;i<64;i++) if(!brush_used[i]){ brush_used[i]=1; brushes[i]=rgb(c); return H_BRUSH+i; }
  last_error=8; return 0;
}
static BOOL WINAPI g_DeleteObject(HANDLE o){
  if(o>=H_FONT&&o<H_FONT+24){ gfonts[o-H_FONT].used=0; if(sel_font==o) sel_font=0; return 1; }
  if(o>=H_BRUSH&&o<H_BRUSH+56){ brush_used[o-H_BRUSH]=0; return 1; } return o>=H_BRUSH&&o<H_BRUSH+64; }
static int WINAPI u_FillRect(HANDLE dc, const RECT *r, HANDLE br){
  (void)dc; if(!gfx_ok||br<H_BRUSH||br>=H_BRUSH+64||!brush_used[br-H_BRUSH]) return 0;
  wm_gdi_rect(dc,r->left,r->top,r->right-r->left,r->bottom-r->top,brushes[br-H_BRUSH]); return 1;
}
static DWORD WINAPI g_SetPixel(HANDLE dc, int x, int y, DWORD c){ wm_gdi_pixel(dc,x,y,rgb(c)); return c; }
static DWORD WINAPI g_SetTextColor(HANDLE dc, DWORD c){ (void)dc; DWORD o=text_fg; text_fg=c; return o; }
static DWORD WINAPI g_SetBkColor(HANDLE dc, DWORD c){ (void)dc; DWORD o=text_bg; text_bg=c; return o; }
static int WINAPI g_SetBkMode(HANDLE dc, int m){ (void)dc; int o=bk_opaque?2:1; bk_opaque=(m==2); return o; }   /* TRANSPARENT=1 OPAQUE=2 */
/* ---- GDI fonts and stock objects ---- */
static HANDLE new_font(int style, int px){
  for(int i=0;i<24;i++) if(!gfonts[i].used){ gfonts[i].used=1; gfonts[i].style=style; gfonts[i].px=px; return H_FONT+i; }
  return 0;
}
static const struct font *cur_font(void){
  if(sel_font>=H_FONT && sel_font<H_FONT+24 && gfonts[sel_font-H_FONT].used) return font_find(gfonts[sel_font-H_FONT].style,gfonts[sel_font-H_FONT].px);
  return font_find(FS_REGULAR,13);
}
static int ci_has(const char *s, const char *needle){ if(!s) return 0; unsigned n=strlen(needle); for(;*s;s++){ unsigned i=0; while(i<n && s[i] && (s[i]|32)==(needle[i]|32)) i++; if(i==n) return 1; } return 0; }
static HANDLE WINAPI g_CreateFontA(int h, int w, int esc, int ori, int weight, DWORD italic, DWORD under, DWORD strike, DWORD cs, DWORD op, DWORD cp, DWORD q, DWORD pitch, const char *face){
  (void)w;(void)esc;(void)ori;(void)under;(void)strike;(void)cs;(void)op;(void)cp;(void)q;(void)pitch;
  int px= h<0? -h : (h? h*85/100 : 13); int mono=ci_has(face,"courier")||ci_has(face,"consolas")||ci_has(face,"mono")||ci_has(face,"console")||ci_has(face,"fixed");
  int bold=weight>=600; int style= mono? (bold? FS_MONOBOLD : FS_MONO) : bold? FS_BOLD : italic? FS_ITALIC : FS_REGULAR;
  return new_font(style,px);
}
static HANDLE WINAPI g_GetStockObject(int i){
  static HANDLE stock[24];
  if(i>=0&&i<=5){ static const u32 col[6]={0xFFFFFF,0xC0C0C0,0x808080,0x404040,0x000000,0xFFFFFF};
    for(int k=56;k<62;k++) if(!brush_used[k]){} brush_used[56+i]=1; brushes[56+i]=col[i]; return H_BRUSH+56+i; }
  if(i==11||i==16){ if(!stock[i]) stock[i]=new_font(FS_MONO,13); return stock[i]; }
  if(i==12||i==13||i==14||i==17){ if(!stock[i]) stock[i]=new_font(FS_REGULAR,13); return stock[i]; }
  return 0x2F00+i;                                                                 /* pens and the rest: opaque handles */
}
static HANDLE WINAPI g_SelectObject(HANDLE dc, HANDLE o){
  (void)dc;
  if(o>=H_FONT && o<H_FONT+24){ HANDLE old=sel_font; sel_font=o; return old? old : 0x3F00; }
  return 0x2F10;                                                                    /* brush/pen/bitmap selection is accepted and ignored */
}
static BOOL WINAPI g_GetTextExtentPoint32A(HANDLE dc, const char *s, int n, i32 *sz){
  (void)dc; if(n<0) n=strlen(s); const struct font *f=cur_font(); sz[0]=ui_width(f,s,n); sz[1]=ui_lineh(f); return 1;
}
static BOOL WINAPI g_GetTextMetricsA(HANDLE dc, i32 *tm){
  (void)dc; const struct font *f=cur_font(); memset(tm,0,56);
  tm[0]=ui_lineh(f); tm[1]=ui_ascent(f); tm[2]=ui_lineh(f)-ui_ascent(f); tm[5]=ui_width(f,"x",1); tm[6]=ui_width(f,"W",1); return 1;
}
static BOOL WINAPI g_TextOutA(HANDLE dc, int x, int y, const char *s, int n){
  if(!gfx_ok) return 0; if(n<0) n=strlen(s); wm_gdi_text(dc,cur_font(),x,y,s,n,rgb(text_fg),rgb(text_bg),bk_opaque); return 1;
}
static int WINAPI u_GetAsyncKeyState(int vk){
  if(wm_desktop_on() && !wm_proc_focused()) return 0;
  int d = vk==1? mouse_buttons&1 : vk==2? (mouse_buttons>>1)&1 : vk==4? (mouse_buttons>>2)&1 : kb_vk(vk);
  return d? (int)0x8000 : 0;
}
static int WINAPI u_GetKeyState(int vk){
  if(vk==1 || vk==2 || vk==4 || !wm_desktop_on()) return u_GetAsyncKeyState(vk);
  return wm_proc_focused() && wm_key_state(vk)? (int)0x8000 : 0; }
static BOOL WINAPI u_GetCursorPos(i32 *pt){ if(!pt) return 0; wm_cursor_pos(&pt[0],&pt[1]); return 1; }
static int WINAPI u_ShowCursor(BOOL on){ static int cnt=0; cnt+= on?1:-1; gfx_cursor_show(cnt>=0); return cnt; }

static int WINAPI u_MessageBoxA(HANDLE hwnd, const char *text, const char *caption, DWORD type){
  extern int wm_messagebox(u64 owner, const char *text, const char *caption, u32 type);      /* boxes.inc */
  if(!text) text=""; if(!caption) caption="Error";                         /* (as on Windows) */
  if(gfx_ok) return wm_messagebox(hwnd,text,caption,type);
  DWORD b=type&0xF; int yesno=(b==4||b==3);
  kprintf("\n+--[ %s ]--\n| %s\n+--", caption, text);
  kprintf(yesno ? " [Yes] [No] ->Yes\n" : b==1 ? " [OK] [Cancel] ->OK\n" : " [OK]\n");
  return yesno? 6 : 1;
}

int win32_messagebox(u64 owner, const char *text, const char *caption, unsigned type){ return u_MessageBoxA(owner,text,caption,type); }

/* ---- msvcrt / ucrt (all ms_abi) ---- */
static char iob[3*64];                                  /* FILE objects: stdin, stdout, stderr */
static int fmode_, commode_, argc_=1, errno_; static char *argv_[2]; static char **argv_p;
static msfn atexit_fns[MAXPROC][64]; static int natexit[MAXPROC];
static void *WINAPI c___iob_func(void){ return iob; }
static void *WINAPI c___acrt_iob_func(u32 i){ return iob+(i%3)*64; }
static int WINAPI c___getmainargs(int *argc, char ***argv, char ***env, int wild, void *si){
  (void)wild;(void)si; *argc=cur->argc; *argv=cur->argvp; *env=(char**)*env_list(0,0); return 0;
}
static void WINAPI c___set_app_type(int t){ (void)t; }
static int WINAPI c__configure_narrow_argv(int m){ (void)m; return 0; }
static char **WINAPI c__get_initial_narrow_environment(void){ return (char**)*env_list(0,0); }
static int fmodes[MAXPROC];                                                  /* _O_BINARY or _O_TEXT: what files are opened as when the program does not say (Git: binary) */
int crt_fmode(void){ return cur? fmodes[cur->pid] : 0; } void crt_fmode_reset(int pid){ fmodes[pid]=0; }
static int *WINAPI c___p__fmode(void){ return cur? &fmodes[cur->pid] : &fmode_; }
static int WINAPI c__set_fmode(int m){ if(m!=0x4000 && m!=0x8000) return 22; *c___p__fmode()=m; return 0; }
static int WINAPI c__get_fmode(int *m){ if(!m) return 22; *m=crt_fmode(); return 0; }
static int *WINAPI c___p__commode(void){ return &commode_; }
static int *WINAPI c___p___argc(void){ argc_=cur->argc; return &argc_; }
static char ***WINAPI c___p___argv(void){ argv_p=cur->argvp; return &argv_p; }
static char ***WINAPI c___p__environ(void){ return (char***)env_list(0,0); }
static int *WINAPI c__errno(void){ return &errno_; }
static u32 WINAPI c__controlfp(u32 n, u32 m){ (void)n;(void)m; return 0x9001F; }
static int WINAPI c__controlfp_s(u32 *cur, u32 n, u32 m){ (void)n;(void)m; if(cur) *cur=0x9001F; return 0; }
static void WINAPI c__fpreset(void){}
static void WINAPI c__initterm(msfn *b, msfn *e){ for(;b<e;b++) if(*b) PROGV(*b,(*b)()); }
typedef int (WINAPI *msfn_i)(void);
static int WINAPI c__initterm_e(msfn_i *b, msfn_i *e){ for(;b<e;b++) if(*b){ int r=PROG(*b,(*b)()); if(r) return r; } return 0; }
static void WINAPI c__amsg_exit(int c){ kprintf("\nruntime error R%04d\n",c); k_ExitProcess(255); }
/* atexit: one list per process (run by exit()); _register_onexit_function: the table the caller passes - a DLL's C runtime keeps
   its own and runs it when the DLL unloads, so its functions must not end up in the process list (they would run after the DLL
   is gone) */
static int  WINAPI c_atexit(msfn f){ int p=cur->pid; if(natexit[p]>=64) return -1; atexit_fns[p][natexit[p]++]=f; return 0; }
static int  WINAPI c__crt_atexit(msfn f){ return c_atexit(f); }
static LPVOID WINAPI c__onexit(LPVOID f){ c_atexit((msfn)f); return f; }
struct onexit_tab { msfn *first, *last, *end; };
static int  WINAPI c__initialize_onexit_table(struct onexit_tab *t){ if(!t) return -1; t->first=t->last=t->end=0; return 0; }
static int  WINAPI c__register_onexit_function(struct onexit_tab *t, msfn f){
  if(!t) return -1;
  if(t->last==t->end){ u64 used=t->first? (u64)(t->last-t->first) : 0, n= used? used*2 : 16; msfn *nb=heap_alloc(n*sizeof *nb); if(!nb) return -1;
    if(t->first){ memcpy(nb,t->first,used*sizeof *nb); heap_free(t->first); } t->first=nb; t->last=nb+used; t->end=nb+n; }
  *t->last++=f; return 0;
}
static int  WINAPI c__execute_onexit_table(struct onexit_tab *t){
  if(!t || !t->first) return 0; msfn *f=t->first, *l=t->last; t->first=t->last=t->end=0;
  while(l>f){ msfn fn=*--l; if(fn) PROGV(fn,fn()); } heap_free(f); return 0;
}
static void WINAPI c__cexit(void){ int p=cur->pid; while(natexit[p]){ msfn f=atexit_fns[p][--natexit[p]]; PROGV(f,f()); } }
void win32_atexit_reset(int pid){ natexit[pid]=0; }                    /* a new process in this slot */
static void WINAPI c__exit(int c){ k_ExitProcess(c); }
static void WINAPI c_exit(int c){ c__cexit(); k_ExitProcess(c); }
static void WINAPI c_abort(void){ kputs("\nabnormal program termination\n"); k_ExitProcess(3); }
static LPVOID WINAPI c_signal(int s, LPVOID f){ (void)s;(void)f; return 0; }
static void WINAPI c_nop(void){}
static int  WINAPI c_zero(void){ return 0; }
static int  WINAPI c_one(void){ return 1; }
static int WINAPI c_printf(const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); PROG_OUT(kvprintf(f,ap)); __builtin_ms_va_end(ap); return 0; }
static int WINAPI c_sprintf(char *b, const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); int r=kvsnprintf(b,0x7FFFFFFF,f,ap); __builtin_ms_va_end(ap); return r; }
static int WINAPI c_snprintf(char *b, u64 n, const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); int r=kvsnprintf(b,(u32)n,f,ap); __builtin_ms_va_end(ap); return r; }
static int WINAPI c_vprintf(const char *f, margs ap){ PROG_OUT(kvprintf(f,ap)); return 0; }
static int WINAPI c_vsnprintf(char *b, u64 n, const char *f, margs ap){ return kvsnprintf(b,(u32)n,f,ap); }
/* what MSVC's printf/sprintf expand to in the UCRT */
static int WINAPI c___stdio_common_vfprintf(u64 opt, void *fp, const char *f, LPVOID loc, margs ap){ (void)opt;(void)fp;(void)loc; PROG_OUT(kvprintf(f,ap)); return 0; }
static int WINAPI c___stdio_common_vsprintf(u64 opt, char *b, u64 n, const char *f, LPVOID loc, margs ap){ (void)opt;(void)loc; return kvsnprintf(b,(u32)(n>0x7FFFFFFF?0x7FFFFFFF:n),f,ap); }
static int WINAPI c_puts(const char *s){ PROG_OUT(kputs(s); kputc('\n')); return 1; }
static int WINAPI c_putchar(int c){ PROG_OUT(kputc(c)); return c; }
static int WINAPI c_getch(void){ con_reads(); return kb_getc(); }
static int WINAPI c_kbhit(void){ return kb_poll(); }
static int WINAPI c_setvbuf(void *fp, char *b, int m, u64 s){ (void)fp;(void)b;(void)m;(void)s; return 0; }
static void *WINAPI c_malloc(u64 n){ return k_HeapAlloc(0,0,n); }
static void WINAPI c_free(void *p){ heap_free(p); }
static void *WINAPI c_calloc(u64 n, u64 s){ return k_HeapAlloc(0,HEAP_ZERO,n*s); }
static void *WINAPI c_realloc(void *p, u64 n){ return p? heap_realloc(p,n) : heap_alloc_prog(n); }
static u64 WINAPI c_strlen(const char *s){ return strlen(s); }
static int WINAPI c_strcmp(const char *a,const char *b){ return strcmp(a,b); }
static void *WINAPI c_memcpy(void *d,const void *s,u64 n){ return memcpy(d,s,n); }
static void *WINAPI c_memmove(void *d,const void *s,u64 n){ return memmove(d,s,n); }
static void *WINAPI c_memset(void *d,int c,u64 n){ return memset(d,c,n); }
static char *WINAPI c_strcpy(char *d, const char *s){ char *r=d; while((*d++=*s++)); return r; }
static char *WINAPI c_strncpy(char *d, const char *s, u64 n){ u64 i=0; for(;i<n&&s[i];i++) d[i]=s[i]; for(;i<n;i++) d[i]=0; return d; }
static char *WINAPI c_strcat(char *d, const char *s){ c_strcpy(d+strlen(d),s); return d; }
static char *WINAPI c_strchr(const char *s, int c){ for(;;s++){ if(*s==(char)c) return (char*)s; if(!*s) return 0; } }
static char *WINAPI c_strstr(const char *h, const char *n){ u64 l=strlen(n); for(;*h;h++){ u64 i=0; while(i<l&&h[i]==n[i]) i++; if(i==l) return (char*)h; } return l? 0:(char*)h; }
static int WINAPI c_strncmp(const char *a, const char *b, u64 n){ for(;n;n--,a++,b++){ if(*a!=*b) return (u8)*a-(u8)*b; if(!*a) return 0; } return 0; }
static int WINAPI c_memcmp(const void *a, const void *b, u64 n){ const u8 *x=a,*y=b; for(;n;n--,x++,y++) if(*x!=*y) return *x-*y; return 0; }
static int WINAPI c_atoi(const char *s){ int n=0, neg=0; while(*s==' ') s++; if(*s=='-'){ neg=1; s++; } while(*s>='0'&&*s<='9') n=n*10+(*s++-'0'); return neg?-n:n; }
static int WINAPI c_abs(int x){ return x<0?-x:x; }
static u32 rng=1; static void WINAPI c_srand(u32 s){ rng=s; } static int WINAPI c_rand(void){ rng=rng*1103515245+12345; return (rng>>16)&0x7FFF; }
static int WINAPI c_toupper(int c){ return (c>='a'&&c<='z')? c-32:c; }
static int WINAPI c_tolower(int c){ return (c>='A'&&c<='Z')? c+32:c; }
static int WINAPI c_isdigit(int c){ return c>='0'&&c<='9'; }
static int WINAPI c_isalpha(int c){ return (c|32)>='a'&&(c|32)<='z'; }
static int WINAPI c_isspace(int c){ return c==' '||(c>=9&&c<=13); }

#define K(n) {"kernel32", #n, k_##n}
#define U(n) {"user32", #n, u_##n}
#define G(n) {"gdi32", #n, g_##n}
#define C(n) {"msvcrt", #n, c_##n}
#define CX(name, fn) {"msvcrt", name, c_##fn}
static const struct export exports[] = {
  K(ExitProcess), K(GetStdHandle), K(SetStdHandle), K(WriteFile), K(WriteConsoleA), K(WriteConsoleW), K(ReadFile), K(ReadConsoleA),
  K(GetLastError), K(SetLastError), K(GetCommandLineA), K(GetCommandLineW), K(GetModuleHandleA), K(GetModuleHandleW),
  K(GetProcessHeap), K(HeapCreate), K(HeapAlloc), K(HeapFree), K(HeapSize), K(HeapReAlloc),
    K(GetTickCount), K(GetTickCount64),   K(lstrlenA), K(SetConsoleTitleA), K(LoadLibraryA), K(GetProcAddress),
        K(GetCurrentProcess), K(CloseHandle), {"ws2_32","WSACloseEvent",k_CloseHandle}, K(TerminateProcess), K(OpenProcess), K(CreateProcessA), K(GetExitCodeProcess), K(CreateToolhelp32Snapshot),
  K(Process32First), K(Process32Next), K(Process32FirstW), K(Process32NextW), K(GlobalMemoryStatusEx), K(GetComputerNameA),
  {"ntdll","NtClose",n_NtClose},
  {"advapi32","GetUserNameA",k_GetUserNameA}, {"shell32","ShellExecuteA",sh_ShellExecuteA}, {"user32","ExitWindowsEx",u_ExitWindowsEx},
  K(GetStartupInfoA), K(GetStartupInfoW),
  K(QueryPerformanceCounter), K(QueryPerformanceFrequency), K(GetSystemTimeAsFileTime), K(GetSystemTime),
  {"kernel32","GetLocalTime",k_GetSystemTime},
  K(InterlockedIncrement), K(InterlockedDecrement), K(InterlockedExchange), K(InterlockedExchangeAdd), K(InterlockedCompareExchange),
  K(InitializeSListHead), K(IsProcessorFeaturePresent), K(IsDebuggerPresent), K(GetVersion), K(OutputDebugStringA),
  K(GetModuleFileNameA), K(SetConsoleCtrlHandler), K(GetConsoleMode), K(SetConsoleMode), K(GetConsoleOutputCP), K(GetACP),
  K(GetFileType), K(GetSystemInfo), K(EncodePointer), K(MultiByteToWideChar), K(WideCharToMultiByte), K(lstrcmpA), K(lstrcpyA),
  {"kernel32","GetNativeSystemInfo",k_GetSystemInfo}, {"kernel32","DecodePointer",k_EncodePointer},
  U(MessageBoxA), U(GetDC), U(ReleaseDC), U(GetSystemMetrics), U(FillRect), U(GetAsyncKeyState), U(GetKeyState),
  U(GetCursorPos), U(ShowCursor),
  G(CreateSolidBrush), G(DeleteObject), G(CreateFontA), G(GetStockObject), G(SelectObject), G(GetTextExtentPoint32A), G(GetTextMetricsA),
  {"gdi32","GetTextExtentPointA",g_GetTextExtentPoint32A}, G(SetPixel), G(SetTextColor), G(SetBkColor), G(SetBkMode), G(TextOutA),
  C(printf), C(sprintf), C(snprintf), C(vprintf), C(vsnprintf), C(puts), C(putchar),
  C(setvbuf), C(malloc), C(free), C(calloc), C(realloc), C(exit), C(abort), C(atexit), C(signal),
  C(strlen), C(strcmp), C(strcpy), C(strncpy), C(strcat), C(strchr), C(strstr), C(strncmp), C(memcpy), C(memmove), C(memset),
  C(memcmp), C(atoi), C(abs), C(srand), C(rand), C(toupper), C(tolower), C(isdigit), C(isalpha), C(isspace),
  CX("_getch",getch), CX("_kbhit",kbhit), CX("_snprintf",snprintf), CX("__iob_func",__iob_func), CX("__acrt_iob_func",__acrt_iob_func),
  CX("__getmainargs",__getmainargs), CX("__set_app_type",__set_app_type), CX("_set_app_type",__set_app_type),
  CX("_configure_narrow_argv",_configure_narrow_argv), CX("_get_initial_narrow_environment",_get_initial_narrow_environment),
  CX("_initialize_narrow_environment",zero), CX("__p__fmode",__p__fmode), CX("__p__commode",__p__commode),
  CX("__p___argc",__p___argc), CX("__p___argv",__p___argv), CX("__p__environ",__p__environ), CX("_errno",_errno),
  CX("_controlfp",_controlfp), CX("_controlfp_s",_controlfp_s), CX("_fpreset",_fpreset), CX("_initterm",_initterm),
  CX("_initterm_e",_initterm_e), CX("_amsg_exit",_amsg_exit), CX("_onexit",_onexit), CX("_crt_atexit",_crt_atexit),
  CX("_initialize_onexit_table",_initialize_onexit_table), CX("_register_onexit_function",_register_onexit_function), CX("_execute_onexit_table",_execute_onexit_table),
  CX("_cexit",_cexit), CX("_c_exit",_cexit), CX("_exit",_exit), CX("__setusermatherr",nop), CX("_lock",nop), CX("_unlock",nop),
  CX("__lconv_init",zero), CX("_set_fmode",_set_fmode), CX("_get_fmode",_get_fmode), CX("_set_new_mode",zero), CX("_seh_filter_exe",zero),
  CX("_set_invalid_parameter_handler",zero), CX("_configthreadlocale",zero), CX("_set_abort_behavior",zero),
  CX("__stdio_common_vfprintf",__stdio_common_vfprintf), CX("__stdio_common_vsprintf",__stdio_common_vsprintf),
  CX("_isatty",one),
  {"msvcrt","_fmode",&fmode_}, {"msvcrt","_commode",&commode_},             /* data imports: the slot receives the variable's address */
};

static int dll_eq(const char *a, const char *b){   /* case-insensitive, ".dll" optional on a */
  while(*b && (*a|32)==(*b|32)){a++;b++;}
  return !*b && (!*a || stricmp(a,".dll")==0);
}
static const struct export *tab(int t, unsigned *n){
  switch(t){
    case 0: *n=wm_nexports; return wm_exports;                          /* the window manager comes first: its GDI/user32 versions win */
    case 16: *n=thread_nexports; return thread_exports;                 /* threads and synchronisation (thread.c) */
    case 17: *n=vmem_nexports; return vmem_exports;                     /* VirtualAlloc & co. (vmem.c) */
    case 18: *n=math2_nexports; return math2_exports;
    case 19: *n=ucrt_nexports; return ucrt_exports;                     /* the C runtime (ucrt.c) before the older versions */
    case 20: *n=sec_nexports; return sec_exports;                       /* SIDs, ACLs, tokens (security.c) before the stubs in win32x.c */
    case 21: *n=dwrite_nexports; return dwrite_exports;                 /* DirectWrite (dwrite.c) */
    case 22: *n=seh_nexports; return seh_exports;                       /* exceptions and unwinding (seh.c) */
    case 23: *n=panic_nexports; return panic_exports;                   /* WillowsTestPanic (panic.c) */
    case 24: { extern const struct export winmm_exports[]; extern const unsigned winmm_nexports; *n=winmm_nexports; return winmm_exports; }   /* sound (winmm.c): before win32x's silent Beep */
    case 25: { extern const struct export wasapi_exports[]; extern const unsigned wasapi_nexports; *n=wasapi_nexports; return wasapi_exports; }   /* avrt (wasapi.cpp) */                   /* musl math (crtfloat.c) before the simple versions in crtmath.c */
    case 26: *n=wifi_nexports; return wifi_exports;                     /* WillowsWifiScan (wifi.c) */
    case 27: *n=install_nexports; return install_exports;               /* WillowsInstallStart (install.c) */
    case 28: { extern const struct export shellapi_exports[]; extern const unsigned shellapi_nexports; *n=shellapi_nexports; return shellapi_exports; }   /* (shellapi.cpp) */
    case 29: { extern const struct export schannel_exports[]; extern const unsigned schannel_nexports; *n=schannel_nexports; return schannel_exports; }   /* TLS for programs (schannel.c) */
    case 30: { extern const struct export crypt32_exports[]; extern const unsigned crypt32_nexports; *n=crypt32_nexports; return crypt32_exports; }   /* certificates (crypt32.c) */
    case 31: { extern const struct export lang_exports[]; extern const unsigned lang_nexports; *n=lang_nexports; return lang_exports; }   /* locales and code pages (lang.c) */
    case 32: *n=update_nexports; return update_exports;                 /* WillowsUpdateInfo (update.c) */
    case 1: *n=sizeof exports/sizeof *exports; return exports;
    case 2: *n=fs_nexports; return fs_exports;
    case 3: *n=net_nexports; return net_exports;
    case 5: *n=x_nexports; return x_exports;
    case 6: *n=crt2_nexports; return crt2_exports;
    case 7: *n=math_nexports; return math_exports;
    case 8: *n=nt2_nexports; return nt2_exports;
    case 9: *n=hw_nexports; return hw_exports;
    case 10: *n=settings_nexports; return settings_exports;
    case 11: *n=reg_nexports; return reg_exports;
    case 12: *n=y_nexports; return y_exports;
    case 13: *n=ipc_nexports; return ipc_exports;
    case 14: *n=nt_nexports; return nt_exports;
    case 15: *n=con_nexports; return con_exports;
    default: *n=inet_nexports; return inet_exports;
  }
}
static const signed char tab_order[33]={0,24,25,22,16,17,19,20,18,21,23,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,26,27,28,29,30,31,32};   /* lookup order: first match wins */
#define FOR_ALL(e) for(int _o=0,_t;_o<33&&(_t=tab_order[_o],1);_o++) for(unsigned _n, _i=(tab(_t,&_n),0); _i<_n; _i++) for(const struct export *e=tab(_t,&_n)+_i; e; e=0)
static void *resolve_exact(const char *dll, const char *name){
  FOR_ALL(e) if(dll_eq(dll,e->dll) && strcmp(name,e->name)==0) return e->fn;
  return NULL;
}
/* Many DLL names map onto one implementation: api-ms-win-crt-*, ucrtbase, vcruntime140 -> msvcrt; api-ms-win-core-*, kernelbase -> kernel32 */
/* Imports by ordinal: Winsock (ws2_32 and wsock32 share these numbers, except 10-12) and oleaut32's BSTR/VARIANT functions are often imported that way */
static const char *ordinal_name(const char *dll, int ord){
  static const struct { short o; const char *n; } ws[]={
    {1,"accept"},{2,"bind"},{3,"closesocket"},{4,"connect"},{5,"getpeername"},{6,"getsockname"},{7,"getsockopt"},{8,"htonl"},{9,"htons"},{10,"ioctlsocket"},
    {11,"inet_addr"},{12,"inet_ntoa"},{13,"listen"},{14,"ntohl"},{15,"ntohs"},{16,"recv"},{17,"recvfrom"},{18,"select"},{19,"send"},{20,"sendto"},{21,"setsockopt"},
    {22,"shutdown"},{23,"socket"},{51,"gethostbyaddr"},{52,"gethostbyname"},{53,"getprotobyname"},{54,"getprotobynumber"},{55,"getservbyname"},{56,"getservbyport"},
    {57,"gethostname"},{111,"WSAGetLastError"},{112,"WSASetLastError"},{115,"WSAStartup"},{116,"WSACleanup"},{151,"__WSAFDIsSet"},{500,"WEP"}};
  static const struct { short o; const char *n; } ole[]={
    {2,"SysAllocString"},{3,"SysReAllocString"},{4,"SysAllocStringLen"},{5,"SysReAllocStringLen"},{6,"SysFreeString"},{7,"SysStringLen"},{8,"VariantInit"},
    {9,"VariantClear"},{10,"VariantCopy"},{12,"VariantChangeType"},{147,"VariantChangeTypeEx"},{149,"SysStringByteLen"},{150,"SysAllocStringByteLen"},
    {418,"OleLoadPicture"},{419,"OleCreatePictureIndirect"},{420,"OleCreateFontIndirect"},{421,"OleTranslateColor"},{422,"OleLoadPictureFile"},{423,"OleSavePictureFile"},{424,"OleLoadPicturePath"}};
  char k[16]; unsigned i=0; for(;dll[i] && dll[i]!='.' && i<15;i++) k[i]=(char)(dll[i]|32); k[i]=0;
  if(!strcmp(k,"wsock32")){ if(ord==10) return "inet_addr"; if(ord==11) return "inet_ntoa"; if(ord==12) return "ioctlsocket"; }   /* the old DLL numbers these three differently */
  if(!strcmp(k,"ws2_32") || !strcmp(k,"wsock32")){ for(unsigned j=0;j<sizeof ws/sizeof *ws;j++) if(ws[j].o==ord) return ws[j].n; }
  if(!strcmp(k,"comctl32") && ord==17) return "InitCommonControls"; if(!strcmp(k,"shlwapi") && ord==437) return "IsOS"; if(!strcmp(k,"shell32")){ if(ord==680) return "IsUserAnAdmin"; if(ord==89) return "SHCloneSpecialIDList"; }
  if(!strcmp(k,"oleaut32")){ for(unsigned j=0;j<sizeof ole/sizeof *ole;j++) if(ole[j].o==ord) return ole[j].n; }
  return 0;
}
const char *win32_ordinal(const char *dll, const char *name){ int o=0; for(const char *p=name+1;*p>='0'&&*p<='9';p++) o=o*10+(*p-'0'); return ordinal_name(dll,o); }      /* "#17" -> its name, 0: unknown */
void *win32_resolve(const char *dll, const char *name){
  if(cur && cur->pid>=0 && cur->pid<MAXPROC && (!strcmp(name,"_acmdln") || !strcmp(name,"_wcmdln"))){   /* msvcrt data: char *_acmdln, the command line (regedit) */
    static char *acmdln_[MAXPROC]; static u16 *wcmdln_[MAXPROC]; int p=cur->pid;           /* per process: imports are bound while the program loads */
    acmdln_[p]=g_cmdline; wcmdln_[p]=g_cmdline_w; return name[1]=='a'? (void *)&acmdln_[p] : (void *)&wcmdln_[p];
  }
  if(name[0]=='#'){ const char *n=win32_ordinal(dll,name); if(n) name=n; }
  void *f=resolve_exact(dll,name); if(f) return f;
  if((dll[0]|32)=='w' && (dll[1]|32)=='s' && (dll[2]|32)=='o'){ f=resolve_exact("ws2_32",name); if(f) return f; }   /* wsock32 = the old ws2_32 */
  static const char *const alias[]={"api-ms-win-","ucrtbase","vcruntime","msvcp","kernelbase","ntdll","msvcr","wsock32","combase"};   /* combase: ole32's COM functions */
  for(unsigned a=0;a<sizeof alias/sizeof *alias;a++){
    unsigned n=strlen(alias[a]); char p[16]; unsigned k=0; for(;k<n&&dll[k];k++) p[k]=dll[k]|32;
    p[k]=0; if(k==n && strcmp(p,alias[a])==0){ f=resolve_any(name); if(f) return f; }
  }
  /* api-ms-win-crt-private: ucrtbase's _o_<name> entries are <name> itself (Windows' own programs, notepad and regedit, import them) */
  if(name[0]=='_' && name[1]=='o' && name[2]=='_' && name[3] && (dll[0]|32)=='a'){ f=resolve_any(name+3); if(f) return f; }
  return NULL;
}
int win32_dll_is_builtin(const char *name){                       /* true for DLLs that Willows implements itself; real files are never loaded for these */
  for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') name=p+1;
  static const char *const alias[]={"api-ms-win-","ucrtbase","kernelbase","msvcr"};
  for(unsigned a=0;a<sizeof alias/sizeof *alias;a++){ unsigned n=strlen(alias[a]); unsigned k=0; while(k<n && name[k] && (name[k]|32)==alias[a][k]) k++; if(k==n) return 1; }
  FOR_ALL(e) if(dll_eq(name,e->dll)) return 1; return 0; }
static int dll_known(const char *name){
  for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') name=p+1;                 /* "C:\\Windows\\System32\\ws2_32.dll" -> "ws2_32.dll" */
  static const char *const alias[]={"api-ms-win-","ucrtbase","vcruntime","msvcp","kernelbase","msvcr","combase"};
  for(unsigned a=0;a<sizeof alias/sizeof *alias;a++){ unsigned n=strlen(alias[a]); unsigned k=0; while(k<n && name[k] && (name[k]|32)==alias[a][k]) k++; if(k==n) return 1; }
  FOR_ALL(e) if(dll_eq(name,e->dll)) return 1; return 0; }
static void *resolve_any(const char *name){ FOR_ALL(e) if(strcmp(name,e->name)==0) return e->fn; return NULL; }

/* ---- module images for the built-in DLLs ----
   GetModuleHandle/LoadLibrary of a built-in DLL (ntdll, kernel32, user32 ...) return the base of a small, real PE image built on first
   use: DOS and PE headers, one section, and an export table that lists the built-in functions of that DLL. Each export points at a
   16-byte stub in the image (jmp [rip]; address), so export addresses lie inside the module as programs expect, and programs that
   patch function entries (Firefox's DLL interceptor) patch the stub. The images are shared by all processes. */
struct fakemod { char key[72]; u64 base; u32 size; };
static struct fakemod fakes[64]; static int nfakes;
static void norm_dll(const char *name, char *out, int max){
  for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') name=p+1;
  int n=0; for(;name[n]&&n<max-1;n++) out[n]=(char)((name[n]>='A'&&name[n]<='Z')? name[n]+32 : name[n]); out[n]=0;
  if(n>4 && !strcmp(out+n-4,".dll")) out[n-4]=0;
}
static int has_pfx(const char *s, const char *p){ while(*p) if(*s++!=*p++) return 0; return 1; }
u64 win32_fake_module(const char *name){
  char key[72]; norm_dll(name,key,sizeof key); if(!key[0]) return 0;
  for(int i=0;i<nfakes;i++) if(!strcmp(fakes[i].key,key)) return fakes[i].base;
  if(!dll_known(name) || nfakes>=64) return 0;
  const char *table= (has_pfx(key,"api-ms-win-crt")||has_pfx(key,"ucrtbase")||has_pfx(key,"msvcr")||has_pfx(key,"vcruntime")||has_pfx(key,"msvcp"))? "msvcrt"
                   : (has_pfx(key,"api-ms-win-")||has_pfx(key,"kernelbase"))? "kernel32" : key;
  static const struct export *list[4096]; u32 n=0;
  FOR_ALL(e) if(dll_eq(table,e->dll) && n<4096){ int dup=0; for(u32 k=0;k<n;k++) if(!strcmp(list[k]->name,e->name)){ dup=1; break; } if(!dup) list[n++]=e; }
  for(u32 i=1;i<n;i++){ const struct export *x=list[i]; u32 j=i; while(j>0 && strcmp(list[j-1]->name,x->name)>0){ list[j]=list[j-1]; j--; } list[j]=x; }   /* names sorted: loaders binary-search them */
  u32 strbytes=0; for(u32 i=0;i<n;i++) strbytes+=strlen(list[i]->name)+1;
  u32 exp=0x1000, funcs=exp+40, names=funcs+4*n, ords=names+4*n, dname=ords+2*n, strs=dname+48, thunks=(strs+strbytes+15)&~15u, end=thunks+16*n;
  u32 size=(end+0xFFF)&~0xFFFu; if(size<0x2000) size=0x2000;
  u8 *b=kmalloc(size,0x10000); if(!b) return 0; u64 base=(u64)b;
  b[0]='M'; b[1]='Z'; *(u32*)(b+0x3C)=0x80;                             /* DOS header */
  u8 *pe=b+0x80; pe[0]='P'; pe[1]='E';                                   /* PE signature, COFF header */
  *(u16*)(pe+4)=0x8664; *(u16*)(pe+6)=1; *(u16*)(pe+20)=240; *(u16*)(pe+22)=0x2022;
  u8 *o=pe+24;                                                            /* PE32+ optional header */
  *(u16*)o=0x20B; *(u64*)(o+24)=base; *(u32*)(o+32)=0x1000; *(u32*)(o+36)=0x200; *(u16*)(o+40)=10; *(u16*)(o+48)=10;
  *(u32*)(o+56)=size; *(u32*)(o+60)=0x400; *(u16*)(o+68)=3; *(u16*)(o+70)=0x160; *(u32*)(o+108)=16;
  *(u32*)(o+112)=exp; *(u32*)(o+116)=thunks-exp;                          /* data directory 0: exports */
  u8 *sec=o+240; memcpy(sec,".text",6); *(u32*)(sec+8)=size-0x1000; *(u32*)(sec+12)=0x1000; *(u32*)(sec+16)=size-0x1000; *(u32*)(sec+20)=0x400; *(u32*)(sec+36)=0x60000020;
  u8 *ed=b+exp; *(u32*)(ed+12)=dname; *(u32*)(ed+16)=1; *(u32*)(ed+20)=n; *(u32*)(ed+24)=n; *(u32*)(ed+28)=funcs; *(u32*)(ed+32)=names; *(u32*)(ed+36)=ords;
  { u32 k=0; for(;key[k]&&k<40;k++) b[dname+k]=(u8)key[k]; memcpy(b+dname+k,".dll",5); }     /* (dname has 48 bytes) */
  u32 sp=strs;
  for(u32 i=0;i<n;i++){
    u32 l=strlen(list[i]->name)+1; memcpy(b+sp,list[i]->name,l); ((u32*)(b+names))[i]=sp; sp+=l; ((u16*)(b+ords))[i]=(u16)i;
    u8 *t=b+thunks+16*i; t[0]=0xFF; t[1]=0x25; *(u32*)(t+2)=0; *(u64*)(t+6)=(u64)gate_for(list[i]->fn,list[i]->name);   /* jmp [rip+0]; dq target */
    ((u32*)(b+funcs))[i]=thunks+16*i;
  }
  struct fakemod *f=&fakes[nfakes++]; memcpy(f->key,key,sizeof f->key); f->base=base; f->size=size;
  pe_register_mapping(base,size);
  kdbg("  [dll] built-in %s.dll: image at %p with %u exports\n",key,(void*)base,n);
  return base;
}
const char *win32_fake_name(u64 h){ for(int i=0;i<nfakes;i++) if(fakes[i].base==h) return fakes[i].key; return 0; }
u64 win32_fake_at(u64 a){ for(int i=0;i<nfakes;i++) if(a>=fakes[i].base && a<fakes[i].base+fakes[i].size) return fakes[i].base; return 0; }
