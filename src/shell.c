#include "kernel.h"
static int WINAPI fmt_(char *b, u32 n, const char *f, ...){ margs ap; __builtin_ms_va_start(ap,f); int r=kvsnprintf(b,n,f,ap); __builtin_ms_va_end(ap); return r; }
#define snprintf_ fmt_
/* The shell: decides what opens a file or folder (what a double-click does). */
static int ends_with(const char *s, const char *ext){ int n=(int)strlen(s), e=(int)strlen(ext); return n>e && !stricmp(s+n-e,ext); }
static int is_text(const char *n){
  static const char *const x[]={".txt",".md",".log",".c",".h",".cpp",".py",".sh",".json",".xml",".ini",".cfg",".csv",".bat",".yml",".yaml",".toml",".rs",".js",".css"};
  for(unsigned i=0;i<sizeof x/sizeof *x;i++) if(ends_with(n,x[i])) return 1; return 0;
}
/* ---- shortcuts: .lnk, and .url (a web address, which installers like to put into the Start menu) ---- */
int shell_is_link(const char *n){ return ends_with(n,".lnk") || ends_with(n,".url"); }
static const char *leaf_of(const char *p){ const char *l=p; for(;*p;p++) if(*p=='/'||*p=='\\') l=p+1; return l; }
static void copy(char *d, const char *s, u32 n){ u32 i=0; for(;s[i]&&i<n-1;i++) d[i]=s[i]; d[i]=0; }
static void text16(const u16 *w, char *out, u32 n){                       /* a shortcut's text, with %variables% filled in */
  char t[1040]; u32 i=0; for(;w[i]&&i<sizeof t-1;i++) t[i]= w[i]<0x80? (char)w[i] : '?'; t[i]=0;
  u32 (WINAPI *expand)(const char*,char*,u32)=win32_resolve("kernel32","ExpandEnvironmentStringsA"); char e[512]; int var=0; for(u32 k=0;t[k];k++) var|= t[k]=='%';
  copy(out, var && expand && i<400 && expand(t,e,sizeof e)<=sizeof e? e : t, n);
}
int shell_link(const char *path, struct link *l){
  struct ramfile *f=fs_find(path); if(!f || f->isdir || f->size>1u<<20 || !fs_load(f)) return 0;
  memset(l,0,sizeof *l); copy(l->file,path,sizeof l->file); copy(l->name,fs_leaf(f),sizeof l->name); u32 n=(u32)strlen(l->name); if(n>4 && l->name[n-4]=='.') l->name[n-4]=0;
  if(ends_with(path,".url")){                                               /* an .ini file: URL=https://... */
    const char *p=(const char*)f->data, *end=p+f->size;
    while(p<end){ const char *e=p; while(e<end && *e!='\n' && *e!='\r') e++;
      if(e-p>4 && (p[0]|32)=='u' && (p[1]|32)=='r' && (p[2]|32)=='l' && p[3]=='='){ u32 k=0; for(p+=4;p<e&&k<sizeof l->args-1;) l->args[k++]=*p++; l->args[k]=0; copy(l->target,"browser",sizeof l->target); copy(l->icon,"browser",sizeof l->icon); return 1; }
      p=e+1; }
    return 0; }
  static struct lnk raw; if(!lnk_read(f->data,f->size,&raw)) return 0;       /* (static: 4 KB, and nothing here waits) */
  text16(raw.target,l->target,sizeof l->target); text16(raw.args,l->args,sizeof l->args); text16(raw.dir,l->dir,sizeof l->dir); text16(raw.icon,l->icon,sizeof l->icon); l->icon_index=raw.icon_index;
  if(!l->icon[0] || !fs_find(l->icon)){ copy(l->icon,l->target,sizeof l->icon); l->icon_index=0; }
  return l->target[0]!=0;
}
static void wide(u16 *d, const char *s, u32 n){ u32 i=0; for(;s[i]&&i<n-1;i++) d[i]=(u8)s[i]; d[i]=0; }
int shell_link_write(const char *path, const struct link *l){
  static struct lnk raw; static u8 out[16384]; memset(&raw,0,sizeof raw); raw.show=1; raw.icon_index=l->icon_index;
  wide(raw.target,l->target,260); wide(raw.args,l->args,1040); wide(raw.dir,l->dir,260); if(stricmp(l->icon,l->target)) wide(raw.icon,l->icon,260);
  u64 n=lnk_write(&raw,out,sizeof out); struct ramfile *f= n? fs_create(path) : 0; if(!f || fs_append(f,out,n)) return 0;
  fs_flush(); return 1;
}
/* what a shortcut leads to: a program with its arguments (one that is built in counts wherever the shortcut says it is), or anything else, opened */
int shell_run(const char *target, const char *args, const char *dir){
  char cmd[FS_PATH+530]; struct ramfile *f=fs_find(target); const char *lf=leaf_of(target);
  snprintf_(cmd,sizeof cmd, args[0]? "\"%s\" %s" : "\"%s\"",target,args);
  if(f && !f->isdir && ends_with(target,".exe")){
    char own[FS_PATH+4]; copy(own,target,sizeof own); own[lf-target>0? lf-target-1 : 0]=0;
    if(!fs_load(f)) return -1; proc_set_next_exe(f->name); return proc_spawn_data(lf,f->data,f->size,cmd,dir[0]? dir : own); }
  if(!f && !fs_isdir(target)) return proc_spawn_cwd(lf,cmd,dir);
  return shell_is_link(target)? -1 : shell_open(target);                     /* (a shortcut to a shortcut could go round for ever) */
}
int shell_open(const char *path){
  if(shell_is_link(path)){ static struct link l; if(fs_find(path)) return shell_link(path,&l)? shell_run(l.target,l.args,l.dir) : -1; }
  char c[FS_PATH]; fs_canon(path,c,sizeof c); char full[FS_PATH+1]; unsigned k=0; full[k++]='/'; for(const char *q=c;*q;) full[k++]=*q++; full[k]=0;
  if(!c[0] || fs_isdir(full)){ char cmd[300]; snprintf_(cmd,sizeof cmd,"files %s",full); return proc_spawn_cwd("files",cmd,""); }
  struct ramfile *f=fs_find(full); if(!f) return -1;
  const char *lf=fs_leaf(f); char cmd[300];
  if(ends_with(lf,".exe")){ char dir[FS_PATH]; unsigned n=(unsigned)strlen(c); while(n>0 && c[n-1]!='/') n--; memcpy(dir,c,n? n-1 : 0); dir[n? n-1 : 0]=0; snprintf_(cmd,sizeof cmd,"%s",lf);
    if(!fs_load(f)) return -1; proc_set_next_exe(f->name); return proc_spawn_data(lf,f->data,f->size,cmd,dir); }      /* (this file, also when a built-in program has the same name) */
  if(ends_with(lf,".html")||ends_with(lf,".htm")){ snprintf_(cmd,sizeof cmd,"browser %s",full); return proc_spawn_cwd("browser",cmd,""); }
  (void)is_text; snprintf_(cmd,sizeof cmd,"notes %s",full); return proc_spawn_cwd("notes",cmd,"");     /* text and everything else: the editor */
}
