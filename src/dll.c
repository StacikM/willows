/* Real DLL loading: LoadLibrary/GetProcAddress/FreeLibrary and static imports of DLLs that are files in the Willows file system.
   Built-in DLLs (kernel32, user32, ...) stay built in; a DLL file is used for names the built-ins do not provide (msvcp140, app libraries, ...).
   Each process gets its own copy of a DLL (all processes share one address space, so every copy has its own base). */
#include "kernel.h"
struct mod { int used, owner, refs, inited; char key[40], path[FS_PATH]; u64 base, entry; u32 exp_rva, exp_size, size;
  int tls_idx; u64 tls_start, tls_end, tls_cb; u32 tls_zero; };                   /* tls_idx: slot in ThreadLocalStoragePointer (0 = no TLS) */
#define MAXMOD 1024                                              /* LibreWolf: 10 in each process */
static struct mod mods[MAXMOD]; static int depth;
static int lower(int c){ return c>='A'&&c<='Z'? c+32 : c; }
static void normalize(const char *name, char *out, int max){                        /* "C:\x\Foo.DLL" -> "foo" */
  for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') name=p+1;
  int n=0; for(;name[n]&&n<max-1;n++) out[n]=(char)lower(name[n]); out[n]=0;
  if(n>4 && out[n-4]=='.' && out[n-3]=='d' && out[n-2]=='l' && out[n-1]=='l') out[n-4]=0;
}
static struct mod *find_mod(int owner, const char *key){ for(int i=0;i<MAXMOD;i++) if(mods[i].used && mods[i].owner==owner && !strcmp(mods[i].key,key)) return &mods[i]; return 0; }
static struct mod *mod_of(u64 h){ if(!cur) return 0; for(int i=0;i<MAXMOD;i++) if(mods[i].used && mods[i].base==h && mods[i].owner==cur->pid) return &mods[i]; return 0; }
static struct ramfile *find_file(const char *name, int owner){
  static const char *const dirs[]={"","/","/Downloads/","/Documents/","/Desktop/","/System/","/System32/","/Windows/System32/"};
  int has_dir=0; for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') has_dir=1;
  if(has_dir){ struct ramfile *f=fs_find(name); if(f && !f->isdir && f->size>64) return f; }       /* LoadLibrary("C:\\full\\path\\x.dll") */
  if(owner>0 && owner<MAXPROC && procs[owner].exe[0]){                                              /* the program's own folder comes first, as on Windows */
    char path[400]; unsigned k=1; path[0]='/'; for(const char *s=procs[owner].exe;*s&&k<FS_PATH;) path[k++]=*s++; while(k>1 && path[k-1]!='/') k--;
    const char *b=name; for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') b=p+1;
    int ext=0; for(const char *s=b;*s&&k<390;s++){ path[k++]=*s; if(*s=='.') ext=1; } path[k]=0; if(!ext && k<390){ memcpy(path+k,".dll",5); }
    struct ramfile *f=fs_find(path); if(f && !f->isdir && f->size>64) return f;
  }
  char base[100]; for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') name=p+1;
  int n=0; for(;name[n]&&n<90;n++) base[n]=name[n]; base[n]=0;
  int has_ext=0; for(int i=0;i<n;i++) if(base[i]=='.') has_ext=1; if(!has_ext){ memcpy(base+n,".dll",5); }
  for(int d= pe_bits32? -1 : 0;d<(int)(sizeof dirs/sizeof *dirs);d++){           /* 32-bit programs: their own system folder first */
    char path[128]; unsigned k=0; for(const char *s= d<0? "/Windows/SysWOW64/" : dirs[d];*s;) path[k++]=*s++; for(const char *s=base;*s&&k<126;) path[k++]=*s++; path[k]=0;
    struct ramfile *f=fs_find(path); if(f && !f->isdir && f->size>64) return f;
  }
  return 0;
}
static void tls_block(struct mod *m, u64 *arr){
  if(!arr || !m->tls_idx || arr[m->tls_idx]) return;
  u64 raw=m->tls_end-m->tls_start; u8 *b=heap_alloc_for64(m->owner,raw+m->tls_zero+16); if(!b) return;   /* freed with the process */
  if(raw) memcpy(b,(void*)m->tls_start,raw); arr[m->tls_idx]=(u64)b;
}
void dll_tls_fill(int owner, u64 *arr){ for(int i=0;i<MAXMOD;i++) if(mods[i].used && mods[i].owner==owner && mods[i].tls_idx) tls_block(&mods[i],arr); }
static int is32(int owner){ return owner>0 && owner<MAXPROC && procs[owner].used && procs[owner].img.is32; }
static int dll_main(struct mod *m, u32 reason, u64 reserved){ return is32(m->owner)? wow_dll_main(m->entry,m->base,reason,(u32)reserved) : PROG(m->entry,((int (WINAPI*)(u64,u32,void*))m->entry)(m->base,reason,(void*)reserved)); }
static void tls_callbacks(u64 list, u64 base, u32 reason){ if(cur && cur->img.is32) wow_tls_callbacks(list,base,reason); else if(list) for(u64 *cb=(u64*)list; *cb; cb++) PROGV(*cb,((void (WINAPI*)(u64,u32,void*))*cb)(base,reason,0)); }
void dll_thread_notify(int owner, u32 reason){                                       /* DLL_THREAD_ATTACH (2) / DETACH (3): TLS callbacks, then DllMain */
  if(owner>0 && owner<MAXPROC) tls_callbacks(procs[owner].img.tls_callbacks,procs[owner].img.base,reason);
  for(int i=0;i<MAXMOD;i++){ struct mod *m=&mods[i]; if(!m->used || m->owner!=owner || !m->inited) continue;
    tls_callbacks(m->tls_cb,m->base,reason);
    if(m->entry) dll_main(m,reason,0); }
}
static void *export_of(struct mod *m, const char *name, int owner, int hops);
void *dll_find_export(int owner, const char *name){                                   /* look a name up in every DLL of a process */
  for(int i=0;i<MAXMOD;i++) if(mods[i].used && mods[i].owner==owner){ void *a=export_of(&mods[i],name,owner,0); if(a) return a; }
  return 0;
}
u64 dll_module_at(u64 a){                                                             /* base of the module (DLL or program) that contains a */
  for(int i=0;i<MAXMOD;i++) if(mods[i].used && mods[i].owner==(cur? cur->pid : 0) && a>=mods[i].base && a<mods[i].base+mods[i].size) return mods[i].base;
  if(cur && cur->img.base && a>=cur->img.base && a<cur->img.base+cur->img.size) return cur->img.base;
  return win32_fake_at(a);                                                           /* a built-in DLL's image */
}
int dll_addr_name(u64 a, char *out, int max){                                        /* "xul.dll+0x1234" for backtraces */
  const char *nm=0; u64 base=0;
  for(int i=0;i<MAXMOD;i++) if(mods[i].used && a>=mods[i].base && a<mods[i].base+mods[i].size){ nm=mods[i].path; base=mods[i].base; break; }
  if(!nm && cur && cur->img.base && a>=cur->img.base && a<cur->img.base+cur->img.size){ nm=cur->name; base=cur->img.base; }
  if(!nm) return 0;
  for(const char *p=nm;*p;p++) if(*p=='/'||*p=='\\') nm=p+1;
  ksnprintf(out,(u32)max,"%s+%x",nm,(u32)(a-base)); return 1;
}
static struct mod *dll_load(const char *name, int owner){
  char key[40]; normalize(name,key,sizeof key); if(!key[0]) return 0;
  struct mod *m=find_mod(owner,key); if(m){ m->refs++; return m; }
  if(depth>=8) return 0;
  struct ramfile *f=find_file(name,owner);
  if(!f){ static char said[48][40]; static int nsaid; int dup=0; for(int i=0;i<nsaid;i++) if(!strcmp(said[i],key)) dup=1;      /* say it once per DLL */
    if(!dup){ if(nsaid<48) memcpy(said[nsaid++],key,40); kdbg("  [dll] %s: no such file\n",name); } return 0; }
  if(!depth && cur && owner==cur->pid && !pe_owner){ fs_prepare(f,1);                                   /* LoadLibrary of a big DLL: the others go on while it is read (another thread may have loaded it meanwhile) */
    if((m=find_mod(owner,key))){ m->refs++; return m; } if(!(f=find_file(name,owner))) return 0; }
  if(!fs_load(f)) return 0;
  struct pe_image img; int saved=pe_owner; pe_owner=owner; depth++;
  int bad=pe_load_ex(f->data,f->size,&img,1); depth--; pe_owner=saved;
  if(bad){ kdbg("  [dll] %s: load failed\n",f->name); return 0; }
  int slot=-1; for(int i=0;i<MAXMOD;i++) if(!mods[i].used){ slot=i; break; } if(slot<0) return 0;   /* only now: loading its imports may have used slots */
  m=&mods[slot]; memset(m,0,sizeof *m); m->used=1; m->owner=owner; m->refs=1; memcpy(m->key,key,sizeof m->key);
  unsigned k=0; for(;f->name[k]&&k<FS_PATH-1;k++) m->path[k]=f->name[k]; m->path[k]=0;
  m->base=img.base; m->entry=img.entry; m->exp_rva=img.exp_rva; m->exp_size=img.exp_size; m->size=img.size;
  if(img.tls_end>img.tls_start || img.tls_index){                                  /* implicit TLS: give the DLL the next free slot of this process */
    int idx=1; for(int i=0;i<MAXMOD;i++) if(mods[i].used && mods[i].owner==owner && mods[i].tls_idx>=idx) idx=mods[i].tls_idx+1;
    if(idx<64){ m->tls_idx=idx; m->tls_start=img.tls_start; m->tls_end=img.tls_end; m->tls_zero=img.tls_zero; m->tls_cb=img.tls_callbacks;
      if(img.tls_index) *(u32*)img.tls_index=(u32)idx;
      if(owner>0 && owner<MAXPROC && procs[owner].used){                          /* loaded at run time: every running thread needs its block */
        if(procs[owner].teb){ tls_block(m,(u64*)procs[owner].teb[0x58/8]); wow_tls_sync(procs[owner].teb); }
        for(int t=0;t<MAXTHR;t++) if(threads[t].used && !threads[t].done && threads[t].pid==owner){ tls_block(m,(u64*)threads[t].teb[0x58/8]); wow_tls_sync(threads[t].teb); }
      } }
  }
  kdbg("  [dll] loaded %s at %p (pid %d)\n",f->name,(void*)m->base,owner);
  return m;
}
#pragma pack(push,1)
struct expdir { u32 chars, ts; u16 maj, min; u32 name, base, nfuncs, nnames, aof, aon, aoo; };
#pragma pack(pop)
static void *export_of(struct mod *m, const char *name, int owner, int hops);
static void *forward(const char *fwd, int owner, int hops){                            /* "OTHER.Func" or "OTHER.#12" */
  char d[40], fn[80]; int i=0; while(fwd[i] && fwd[i]!='.' && i<39){ d[i]=fwd[i]; i++; } d[i]=0; if(fwd[i]=='.') i++;
  int j=0; while(fwd[i] && j<79) fn[j++]=fwd[i++]; fn[j]=0;
  if(pe_bits32 && win32_dll_is_builtin(d)) return (void*)(u64)wow_import(d,fn,owner);
  void *a= pe_bits32? 0 : win32_resolve(d,fn); if(a) return a;
  if(hops>6 || win32_dll_is_builtin(d)) return 0;
  struct mod *o=dll_load(d,owner); return o? export_of(o,fn,owner,hops+1) : 0;
}
static void *export_of(struct mod *m, const char *name, int owner, int hops){
  if(!m->exp_rva) return 0;
  u8 *b=(u8*)m->base; const struct expdir *e=(void*)(b+m->exp_rva);
  u32 *aof=(u32*)(b+e->aof), *aon=(u32*)(b+e->aon); u16 *aoo=(u16*)(b+e->aoo); int idx=-1;
  u64 want=0; int byord=0;
  if(name[0]=='#'){ byord=1; for(const char *p=name+1;*p>='0'&&*p<='9';p++) want=want*10+(*p-'0'); }
  else if((u64)name<0x10000){ byord=1; want=(u64)name; }
  if(byord){ if(want>=e->base && want-e->base<e->nfuncs) idx=(int)(want-e->base); }
  else for(u32 i=0;i<e->nnames;i++) if(!strcmp((const char*)(b+aon[i]),name)){ idx=aoo[i]; break; }
  if(idx<0 || (u32)idx>=e->nfuncs) return 0;
  u32 rva=aof[idx]; if(!rva) return 0;
  if(rva>=m->exp_rva && rva<m->exp_rva+m->exp_size) return forward((const char*)(b+rva),owner,hops);
  return b+rva;
}
/* ---- used by the PE loader for static imports ---- */
void *dll_import(const char *dll, const char *fn, int owner){
  if(win32_dll_is_builtin(dll)) return 0;
  struct mod *m=dll_load(dll,owner); return m? export_of(m,fn,owner,0) : 0;
}
void dll_init_owner(int owner){                                                       /* DllMain(DLL_PROCESS_ATTACH) in load order */
  for(int i=0;i<MAXMOD;i++){ struct mod *m=&mods[i]; if(!m->used||m->owner!=owner||m->inited) continue; m->inited=1;
    tls_callbacks(m->tls_cb,m->base,1);
    if(m->entry){ int ok=dll_main(m,1,0); if(!ok) kdbg("  [dll] %s: DllMain returned FALSE\n",m->path); } }
}
void dll_exit(int owner){                                                              /* DLL_PROCESS_DETACH in reverse order, then free */
  for(int i=MAXMOD-1;i>=0;i--){ struct mod *m=&mods[i]; if(m->used&&m->owner==owner&&m->inited&&m->entry) dll_main(m,0,1); }
  dll_cleanup(owner);
}
void dll_cleanup(int owner){ for(int i=0;i<MAXMOD;i++) if(mods[i].used&&mods[i].owner==owner){ pe_unload(mods[i].base); mods[i].used=0; } }
/* ---- kernel32 side ---- */
/* The Windows App SDK (WinUI 3: Microsoft.UI.*, Microsoft.WindowsAppRuntime*, its CoreMessagingXP and FrameworkUdk) is built on WinRT,
   which Willows does not have. Loading it at run time fails as if it were absent, so programs that treat it as optional use their
   fallback (Firefox: "Skipping SetIsTitlebarCollapsed()") instead of crashing inside it. */
static int unsupported_dll(const char *name){
  for(const char *p=name;*p;p++) if(*p=='\\'||*p=='/') name=p+1;
  static const char *const pre[]={"microsoft.ui.","microsoft.windowsappruntime","coremessagingxp","microsoft.internal.frameworkudk"};
  for(unsigned i=0;i<sizeof pre/sizeof *pre;i++){ const char *a=name, *b=pre[i]; while(*b && lower(*a)==*b){ a++; b++; } if(!*b) return 1; }
  return 0;
}
u64 dll_loadlib(const char *name){
  if(!cur||!name) return 0; if(win32_dll_is_builtin(name)) return 0;
  if(unsupported_dll(name)){ kdbg("  [dll] %s: Windows App SDK (WinUI 3) is not supported, not loading it\n",name); return 0; }
  int was=pe_bits32; pe_bits32=cur->img.is32; struct mod *m=dll_load(name,cur->pid); pe_bits32=was; if(!m) return 0;
  dll_init_owner(cur->pid); return m->base;
}
u64 dll_modhandle(const char *name){ if(!cur||!name) return 0; char key[40]; normalize(name,key,sizeof key); struct mod *m=find_mod(cur->pid,key); return m? m->base : 0; }
void *dll_getproc(u64 h, const char *name, int *real){
  struct mod *m=mod_of(h); if(cur) pe_bits32=cur->img.is32;                       /* (for exports that are forwarded to another DLL) */
  if(!m && cur && h && h==cur->img.base){                    /* the program's own exports (GetModuleHandle(NULL)) */
    static struct mod self; memset(&self,0,sizeof self); self.used=1; self.owner=cur->pid; self.base=h; self.exp_rva=cur->img.exp_rva; self.exp_size=cur->img.exp_size;
    *real=1; return export_of(&self,name,cur->pid,0);
  }
  *real=m!=0; return m? export_of(m,name,cur->pid,0) : 0;
}
const char *dll_modpath(u64 h){ struct mod *m=mod_of(h); return m? m->path : 0; }
int dll_freelib(u64 h){ struct mod *m=mod_of(h); if(!m) return 1; if(--m->refs>0) return 1;
  if(m->inited&&m->entry) dll_main(m,0,0);
  for(int i=1;i<128;i++) if(cur->fls_cb[i]>=m->base && cur->fls_cb[i]<m->base+m->size) cur->fls_cb[i]=0;   /* its FLS callbacks go with it: a thread that ends later would jump into nothing */
  pe_unload(m->base); m->used=0; return 1; }
void dll_hold(u64 h, int for_good){ struct mod *m=mod_of(h); if(m) m->refs= for_good? 1<<30 : m->refs+1; }   /* GetModuleHandleEx: a thread of a DLL keeps it loaded this way */
