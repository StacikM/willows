#include "kernel.h"
/* A hierarchical filesystem rooted at "C:\". Paths use '\' or '/', are case-insensitive and stored canonically
   ("Desktop/notes.txt"). Directories are entries with isdir. Relative paths resolve against the calling process's current
   directory; a path starting with '/', '\' or a drive letter is absolute. The names of all files are in memory; what is in a file is
   read from the disk when it is first needed (fs_load) and forgotten again when nobody has used it for a while (fs_forget). Changes
   are made in memory and written to the boot disk soon after (see fs_sync).
   USB drives (vol.c) are folders called "D:", "E:" ... in the same table: "D:/Photos/a.jpg". A folder's contents come into the table when
   somebody first looks into it. New names, deleting and renaming go to the drive at once; what programs write into a file stays in memory
   until they have been quiet for a second, and then goes there as a whole (fs_vol_save). Copying to a drive writes straight to it. */
#define heap_alloc heap_alloc_kernel                                 /* programs get no pointers to anything here: not from a 32-bit program's small memory */
#define MAXFILES 16384                                              /* files and folders (Python's embeddable zip alone is 30; LibreWolf with a profile 400+) */
#define MAXOPEN 1024                                      /* file handles 0x5000.. (find handles start at 0x5800) */
#define MAXTOMB 64
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
static struct ramfile files[MAXFILES]; static int top;               /* top: entries from here on were never used */
static int strncmp_ci(const char *a,const char *b,int n){                 /* the first n bytes of b, capitals or not (a capital takes as many bytes as its small letter) */
  const char *e=b+n; while(b<e){ u32 x=ch_lower(u8next(&a)), y=ch_lower(u8next(&b)); if(x!=y) return 1; if(!x) return 0; } return 0; }
int fs_gen;                                             /* bumped on every change; the desktop re-reads when it changes */
static char tombs[MAXTOMB][FS_PATH]; static int ntomb;      /* boot files the user deleted/renamed away: must stay gone after reboot */

/* The full path below C:\, with single '/' between the parts and "." and ".." worked out. A path that does not fit in max is never cut
   short, because then different files would become one: YouTube's databases in LibreWolf's profile (146 characters, telling themselves
   apart only at the end: x.sqlite, x.sqlite-wal) were all the same file while names were cut at 127. It becomes BAD_PATH instead: no
   file is ever called that ('?' is not allowed in names), so opening it finds nothing, and making it is refused. */
#define BAD_PATH "?"
static int bad_path(const char *c){ return c[0]=='?' && !c[1]; }
static void canon_from(const char *cwd, const char *in, char *out, int max){
  char tmp[1024]; int n=0; const char *p=in; int absolute=0;
  if((p[0]=='\\'||p[0]=='/') && (p[1]=='\\'||p[1]=='/') && (p[2]=='?'||p[2]=='.') && (p[3]=='\\'||p[3]=='/')) p+=4;   /* \\?\C:\x and \\.\C:\x (long-path forms) */
  if(p[0]=='\\' && p[1]=='?' && p[2]=='?' && p[3]=='\\') p+=4;                                                       /* \??\C:\x (native paths) */
  if(p[0] && p[1]==':'){ int l=p[0]&~32; if(l>'C' && l<='Z'){ tmp[n++]=(char)l; tmp[n++]=':'; tmp[n++]='/'; } p+=2; absolute=1; }       /* (A: and B: are C:, as always here) */
  else if(*p=='/'||*p=='\\') absolute=1;
  if(!absolute && cwd && *cwd){ while(*cwd && n<FS_PATH) tmp[n++]=*cwd++; tmp[n++]='/'; }
  while(*p && n<(int)sizeof tmp-1) tmp[n++]=*p++; tmp[n]=0;
  int o=0, bad= *p!=0; char *t=tmp;                                       /* tmp is worked out in place (o never passes t), so that "long/.." only has to fit at the end */
  while(*t){
    char *e=t; while(*e && *e!='/' && *e!='\\') e++;
    int l=(int)(e-t); char *next=e; while(*next=='/'||*next=='\\') next++;
    if(l==0 || (l==1&&t[0]=='.')){}
    else if(l==2 && o==0 && t[1]==':'){ int d=t[0]&~32; if(d!='C'){ tmp[o++]=(char)d; tmp[o++]=':'; } }       /* "/D:/x", as the Files app writes it */
    else if(l==2 && t[0]=='.' && t[1]=='.'){ if(o==2 && tmp[1]==':'){ t=next; continue; } while(o>0 && tmp[o-1]!='/') o--; if(o>0) o--; }
    else { if(o) tmp[o++]='/'; for(int k=0;k<l;k++) tmp[o++]=t[k]; }
    t=next;
  }
  if(bad || o>=max){ out[0]=BAD_PATH[0]; out[1]=0; return; }
  memcpy(out,tmp,(u64)o); out[o]=0;
}
void fs_canon(const char *in, char *out, int max){ canon_from(cur? cur->cwd : "", in, out, max); }
void fs_canon_root(const char *in, char *out, int max){ canon_from("",in,out,max); if(bad_path(out)) out[0]=0; }      /* relative to C:\, for a program's first current folder */
static void parent_of(const char *c, char *out){ int n=(int)strlen(c); while(n>0 && c[n-1]!='/') n--; if(n>0) n--; memcpy(out,c,n); out[n]=0; }
static const char *leaf_of(const char *c){ const char *b=c; for(;*c;c++) if(*c=='/') b=c+1; return b; }
const char *fs_leaf(const struct ramfile *f){ return leaf_of(f->name); }
int fs_count(void){ int n=0; for(int i=0;i<top;i++) if(files[i].used) n++; return n; }
struct ramfile *fs_get(int k){ for(int i=0;i<top;i++) if(files[i].used && k--==0) return &files[i]; return NULL; }
static struct ramfile *lookup(const char *c){ for(int i=0;i<top;i++) if(files[i].used && stricmp(files[i].name,c)==0) return &files[i]; return NULL; }
static int on_vol(const char *c){ return c[0] && c[1]==':'; }
static void vol_folder(struct ramfile *d);
static struct ramfile *find_canon(const char *c){
  if(!*c) return NULL;
  struct ramfile *f=lookup(c); if(f || !on_vol(c)) return f;
  char p[FS_PATH]; for(int n=0;c[n];n++){ if(c[n]=='/'){ p[n]=0; f=lookup(p); if(!f || !f->isdir) return NULL; vol_folder(f); } p[n]=c[n]; }      /* on a USB drive: perhaps in a folder nobody has looked into yet */
  return lookup(c);
}
int fs_winpath(const char *c, char *out, int max){
  int n=ksnprintf(out,(u32)max,on_vol(c)? c[2]? "%s" : "%s\\" : "C:\\%s",c); if(n>=max) n=max-1;
  for(char *q=out;*q;q++) if(*q=='/') *q='\\';
  return n;
}
struct ramfile *fs_find(const char *path){ char c[FS_PATH]; fs_canon(path,c,sizeof c); return find_canon(c); }
int fs_isdir(const char *path){ char c[FS_PATH]; fs_canon(path,c,sizeof c); if(!*c) return 1; struct ramfile *f=find_canon(c); return f && f->isdir; }
static int dir_canon_ok(const char *c){ if(!*c) return 1; struct ramfile *f=find_canon(c); return f && f->isdir; }
static struct ramfile *alloc_from(const char *c, int from){
  for(int i=from;i<MAXFILES;i++) if(!files[i].used){ struct ramfile *f=&files[i]; if(i>=top) top=i+1; memset(f,0,sizeof *f); f->used=1; unsigned k=0; for(;c[k]&&k<FS_PATH-1;k++) f->name[k]=c[k]; f->name[k]=0; return f; }
  return NULL;
}
static struct ramfile *alloc_entry(const char *c){ return alloc_from(c,0); }
static int tomb_gen;                                                   /* bumped when the tombstones change (the save rewrites them) */
static void untomb(const char *c){ for(int i=0;i<ntomb;i++) if(!stricmp(tombs[i],c)){ ntomb--; if(i<ntomb) memcpy(tombs[i],tombs[ntomb],FS_PATH); tomb_gen++; return; } }
static int is_temp(const struct ramfile *f);
static void tomb_add(const char *c){ for(int i=0;i<ntomb;i++) if(!stricmp(tombs[i],c)) return; if(ntomb<MAXTOMB){ unsigned k=0; for(;c[k]&&k<FS_PATH-1;k++) tombs[ntomb][k]=c[k]; tombs[ntomb][k]=0; ntomb++; tomb_gen++; } }
static int fs_sync(void); static int fs_sync_soon(void);
/* modification times: a FILETIME taken when a file changes; files unchanged since boot report the boot time. Each change gets a
   distinct value (programs such as Firefox compare times to notice that a file changed under them, or did not). */
static u64 boot_ft, last_ft;
static u64 now_ft(void){ u64 t=(time_now()+11644473600ull)*10000000ull+(u64)(ticks%1000)*10000ull; if(t<=last_ft) t=last_ft+1; last_ft=t; return t; }
static void touch(struct ramfile *f){ f->mtime=now_ft(); f->dirty_t=ticks; f->refused=0; }
u64 fs_mtime(const struct ramfile *f){ if(f->mtime) return f->mtime; if(!boot_ft) boot_ft=now_ft(); return boot_ft; }
/* ---- changing a USB drive ---- */
static u32 why;                                                         /* the Windows error for what fs_create, fs_mkdir, fs_remove, fs_rename or fs_write just refused; 0: the usual one */
static u32 because(u32 usual){ return why? why : usual; }
static void vol_evict(void); static void stop_saving(struct ramfile *f); static int is_open(const struct ramfile *f);
static struct ramfile *folder_of(const struct ramfile *f){ char p[FS_PATH]; parent_of(f->name,p); return *p? lookup(p) : NULL; }      /* (0 for the drive itself) */
static const struct vnode *above(const struct ramfile *d){ struct ramfile *u=folder_of(d); return u? &u->node : 0; }
static int may_change(const struct ramfile *f){ if(!vol_writable(f->vol)){ why= vol_drive(f->name[0])? 19 : 3; return 0; } if((f->node.flags&VNODE_READONLY) || !f->name[2]){ why=5; return 0; } return 1; }      /* (and never the drive itself) */
static struct ramfile *vol_new(const char *c, int folder){
  char par[FS_PATH]; parent_of(c,par); struct ramfile *d=find_canon(par), *f; if(!d || !d->isdir){ why=3; return NULL; }
  if(!vol_writable(d->vol)){ why=19; return NULL; }
  vol_folder(d); if(lookup(c)){ why=80; return NULL; }
  if(!(f=alloc_entry(c))){ vol_evict(); if(!(f=alloc_entry(c))){ why=8; return NULL; } }
  touch(f); why=vol_create(d->vol,above(d),&d->node,leaf_of(c),folder,f->mtime,&f->node); if(why){ f->used=0; return NULL; }
  f->vol=d->vol; f->isdir=!!folder; f->listed=!!folder; f->used_t=ticks; fs_gen++; return f;      /* (a new folder is empty: nothing to look up) */
}
static int vol_room(const struct ramfile *f, u64 size){                     /* would it still fit, with everything else that waits to be saved there? */
  if(size>vol_max(f->vol)){ why=223; return 0; }
  u64 sum=size+4096; for(int i=0;i<top;i++) if(files[i].used && files[i].vol==f->vol && files[i].dirty && &files[i]!=f) sum+=files[i].size+4096;
  if(sum>vol_free(f->vol)+4096){ why=112; return 0; } return 1;
}
struct ramfile *fs_create(const char *path){
  char c[FS_PATH]; fs_canon(path,c,sizeof c); why=0; if(!*c||bad_path(c)) return NULL;
  struct ramfile *f=find_canon(c);
  if(on_vol(c)){ if(!f) return vol_new(c,0); if(f->isdir){ why=5; return NULL; } if(!may_change(f)) return NULL;
    stop_saving(f); f->size=0; f->dirty=1; touch(f); fs_gen++; return f; }
  if(f){ if(f->isdir) return NULL; f->size=0; f->persist=1; f->dirty=1; touch(f); fs_gen++; return f; }
  char par[FS_PATH]; parent_of(c,par); if(!dir_canon_ok(par)) return NULL;
  f=alloc_entry(c); if(!f) return NULL; f->persist=1; f->dirty=1; touch(f); untomb(c); fs_gen++; return f;
}
int fs_mkdir(const char *path){
  char c[FS_PATH]; fs_canon(path,c,sizeof c); why=0; if(!*c||bad_path(c)||find_canon(c)) return -1;
  if(on_vol(c)) return vol_new(c,1)? 0 : -1;
  char par[FS_PATH]; parent_of(c,par); if(!dir_canon_ok(par)) return -1;
  struct ramfile *f=alloc_entry(c); if(!f) return -1; f->isdir=1; f->persist=1; f->dirty=1; touch(f); untomb(c); fs_gen++; if(!is_temp(f)) fs_sync_soon(); return 0;
}
static void ensure_dirs(const char *c){                 /* mkdir -p for the parents of c (boot files) */
  char par[FS_PATH]; parent_of(c,par); if(!*par||find_canon(par)) return;
  ensure_dirs(par); struct ramfile *f=alloc_entry(par); if(f){ f->isdir=1; f->boot=1; }
}
void fs_init(void){
  static const char *const dirs[]={"Desktop","Documents","Downloads"};
  for(int i=0;i<3;i++) if(!find_canon(dirs[i])){ struct ramfile *f=alloc_entry(dirs[i]); if(f){ f->isdir=1; f->boot=1; } }
}
void fs_add(const char *name, const void *data, u64 size){
  char c[FS_PATH]; canon_from("",name,c,sizeof c); if(!*c||bad_path(c)) return; ensure_dirs(c);
  struct ramfile *f=find_canon(c); if(!f) f=alloc_entry(c); if(!f) return;
  f->isdir=0; f->boot=1; f->persist=0; f->dirty=0; f->part=0; f->data=(u8*)data; f->size=size; f->cap=size; fs_gen++;
}
int fs_keep_boot(const char *names, int (*listed)(const char*, const char*)){
  int n=0; for(int i=0;i<top;i++){ struct ramfile *f=&files[i]; if(!f->used || !f->boot || f->isdir || f->vol || listed(names,f->name) || (f->disk && !f->dirty)) continue; f->persist=1; f->dirty=1; n++; }
  return n;
}
int fs_list(const char *dir, struct ramfile **out, int max){
  char d[FS_PATH]; fs_canon(dir,d,sizeof d); int n=0, l=(int)strlen(d);
  if(on_vol(d)){ struct ramfile *f=find_canon(d); if(f && f->isdir) vol_folder(f); }
  for(int i=0;i<top && n<max;i++) if(files[i].used){ const char *e=files[i].name;
    if(l){ int k=0; while(k<l && (e[k]==d[k] || ((e[k]|32)==(d[k]|32) && (e[k]|32)>='a' && (e[k]|32)<='z'))) k++; if(k<l || e[l]!='/') continue; e+=l+1; }else if(on_vol(e)) continue;       /* (USB drives are not in C:\) */
    const char *s=e; while(*s && *s!='/') s++; if(!*s) out[n++]=&files[i]; }
  return n;
}
static int has_children(const char *c){ int n=(int)strlen(c); for(int i=0;i<top;i++) if(files[i].used && !strncmp_ci(files[i].name,c,n) && files[i].name[n]=='/') return 1; return 0; }
static int is_default_dir(const char *c){ return !stricmp(c,"Desktop")||!stricmp(c,"Documents")||!stricmp(c,"Downloads"); }
static int orphan_if_open(struct ramfile *f);
int fmap_borrows(const void *data); int fmap_adopt(const void *data);
/* the file's bytes in memory are not needed (by the file) any more. A mapping that shows them frees them when it is closed (fmap_adopt);
   pinned ones have been given away for good (fs_data: fonts, resources) and stay. Boot files are in module memory, never freed. */
static void drop_data(struct ramfile *f){ if(f->heapd && !f->pin && !fmap_adopt(f->data)) heap_free(f->data); f->data=0; f->cap=0; f->heapd=0; f->pin=0; }
static int vol_gone(struct ramfile *f){                                     /* delete a file or an empty folder on a USB drive */
  if(!may_change(f)) return -1;
  if(f->isdir){ vol_folder(f); if(has_children(f->name)){ why=145; return -1; } }
  else if(is_open(f) && !fs_load(f)){ why=32; return -1; }                      /* open: the handles keep the data, so it must fit in memory (ERROR_SHARING_VIOLATION) */
  struct ramfile *d=folder_of(f); if(!d){ why=3; return -1; }
  stop_saving(f); if((why=vol_remove(f->vol,&d->node,&f->node,f->isdir))) return -1;
  f->vol=0; f->persist=0; if(!f->isdir) orphan_if_open(f); drop_data(f); f->used=0; fs_gen++; return 0;
}
static int vol_tree_gone(struct ramfile *f){
  int n=(int)strlen(f->name); char c[FS_PATH]; memcpy(c,f->name,(u64)n+1);
  #define BELOW(e) ((e)->used && !strncmp_ci((e)->name,c,n) && (e)->name[n]=='/')
  for(int again=1;again;){ again=0; if(f->isdir && !f->listed){ vol_folder(f); again=1; } for(int i=0;i<top;i++) if(BELOW(&files[i]) && files[i].isdir && !files[i].listed){ vol_folder(&files[i]); again=1; } }
  for(;;){ struct ramfile *b=0; u64 len=0; for(int i=0;i<top;i++) if(BELOW(&files[i]) && strlen(files[i].name)>len){ b=&files[i]; len=strlen(b->name); }      /* the longest name first: what is in a folder goes before the folder */
    if(!b) break; if(vol_gone(b)) return -1; }
  return vol_gone(f);
}
int fs_remove(const char *path){
  char c[FS_PATH]; fs_canon(path,c,sizeof c); struct ramfile *f=find_canon(c); why=0; if(!f) return -1;
  if(f->vol) return vol_gone(f);
  if(f->isdir && (has_children(c) || is_default_dir(c))) return -1;
  if(f->boot) tomb_add(c);
  if(!f->isdir) orphan_if_open(f);                                              /* still open: the handles keep the data (Windows' delete-pending) */
  drop_data(f);                                                                  /* give the memory back (a deleted 150 MB download) */
  f->used=0; fs_gen++; if(!is_temp(f)) fs_sync_soon(); return 0;
}
static void remove_entry(struct ramfile *f){ if(f->boot) tomb_add(f->name); if(!f->isdir) orphan_if_open(f); drop_data(f); f->used=0; }
int fs_remove_tree(const char *path){
  char c[FS_PATH]; fs_canon(path,c,sizeof c); struct ramfile *f=find_canon(c); why=0; if(!f) return -1;
  if(f->vol) return vol_tree_gone(f);
  int n=(int)strlen(c); for(int i=0;i<top;i++) if(files[i].used && !strncmp_ci(files[i].name,c,n) && files[i].name[n]=='/') remove_entry(&files[i]);
  if(is_default_dir(c) && f->isdir){ fs_gen++; fs_sync_soon(); return 0; }       /* (only emptied) */
  remove_entry(f); fs_gen++; if(!is_temp(f)) fs_sync_soon(); return 0;
}
int fs_rename(const char *from, const char *to){
  char a[FS_PATH], b[FS_PATH]; fs_canon(from,a,sizeof a); fs_canon(to,b,sizeof b);
  struct ramfile *f=find_canon(a); why=0; if(!f||!*b||bad_path(b)||find_canon(b)||is_default_dir(a)) return -1;
  if((on_vol(a) || on_vol(b)) && !(on_vol(a) && on_vol(b) && a[0]==b[0])){ why=17; return -1; }      /* ERROR_NOT_SAME_DEVICE */
  char par[FS_PATH]; parent_of(b,par); if(!dir_canon_ok(par)) return -1;
  int na=(int)strlen(a); if(f->isdir && !strncmp_ci(b,a,na) && b[na]=='/') return -1;       /* into itself */
  int nb=(int)strlen(b); if(f->isdir && nb>na) for(int i=0;i<top;i++)             /* what is in the folder must still fit under its new name */
    if(files[i].used && !strncmp_ci(files[i].name,a,na) && files[i].name[na]=='/' && strlen(files[i].name)-na+nb>=FS_PATH) return -1;
  if(f->vol){ struct ramfile *s=folder_of(f), *d=find_canon(par); if(!may_change(f)) return -1; if(!s || !d){ why=3; return -1; }
    vol_folder(d); if(lookup(b)){ why=183; return -1; }
    struct vnode from_dir=s->node; if((why=vol_rename(f->vol,&from_dir,&f->node,above(d),&d->node,leaf_of(b)))) return -1; }
  for(int i=0;i<top;i++){
    struct ramfile *e=&files[i]; if(!e->used) continue;
    int self= e==f, kid= f->isdir && !strncmp_ci(e->name,a,na) && e->name[na]=='/';
    if(!self && !kid) continue;
    char old[FS_PATH]; memcpy(old,e->name,FS_PATH); if(e->boot) tomb_add(old);
    char nn[FS_PATH]; int k=0; for(const char *q=b; *q && k<FS_PATH-1;) nn[k++]=*q++; for(const char *q=old+na; *q && k<FS_PATH-1;) nn[k++]=*q++; nn[k]=0;
    memcpy(e->name,nn,(u64)k+1); if(!e->vol){ e->boot=0; e->persist=1; e->dirty=1; }
  }
  if(f->vol){ fs_gen++; return 0; }
  untomb(b); fs_gen++; fs_sync_soon(); return 0;
}
int fs_chdir(const char *path){ char c[FS_PATH]; fs_canon(path,c,sizeof c); if(*c && !dir_canon_ok(c)) return -1; unsigned k=0; for(;c[k]&&k<FS_PATH-1;k++) cur->cwd[k]=c[k]; cur->cwd[k]=0; return 0; }
const char *fs_cwd(void){ return cur->cwd; }
/* Which pieces of a file changed since it was last saved: 64 of them, one bit each in f->parts, of 1<<pshift bytes (bigger as the file
   grows). Only valid with f->part set, i.e. when the rest of the file is on the disk already; otherwise the whole file has to be
   written. Browsers change a few bytes at a time in databases of many megabytes, every few seconds. */
#define PSHIFT 16
static void changed(struct ramfile *f, u64 from, u64 to){
  if(!f->part || to<=from) return;
  while((to-1)>>f->pshift>=64){ u64 n=0; for(int i=0;i<32;i++) if((f->parts>>(2*i))&3) n|=1ull<<i; f->parts=n; f->pshift++; }
  for(u64 i=from>>f->pshift;i<=(to-1)>>f->pshift;i++) f->parts|=1ull<<i;
}
static int fs_write(struct ramfile *f, u64 pos, const void *buf, u64 n){
  why=0; if(f->isdir || (f->vol && (!may_change(f) || (pos+n>f->size && !vol_room(f,pos+n)))) || !fs_load(f)) return -1;
  stop_saving(f); changed(f,pos<f->size? pos : f->size,pos+n);
  if(pos+n>f->cap){
    u64 need=pos+n, nc= need<(8u<<20)? need*2+64 : need+need/4+64;                 /* double small files, grow big ones by 25% (a 160 MB download must not need 400 MB) */
    u8 *nd=heap_alloc(nc); if(!nd){ kdbg("  [fs!] %s cannot grow to %u KB: out of memory\n",f->name,(u32)(nc>>10)); return -1; }
    if(f->size) memcpy(nd,f->data,f->size);
    drop_data(f); f->data=nd; f->cap=nc; f->heapd=1;
  }
  if(pos>f->size) memset(f->data+f->size,0,pos-f->size);
  memcpy(f->data+pos,buf,n); if(pos+n>f->size) f->size=pos+n;
  f->dirty=1; f->persist=!f->vol; touch(f); fs_gen++;
  return 0;
}

/* ---- persistence: records = [512B header: path[128], flags@128 (1=dir, 2=deleted), size@136, the rest of a long path@256][data padded to 512] ---- */
static int disk_ok;
int fs_persistence(void){ return disk_ok; }
/* The disk the files are saved on (disk.c's number): an IDE, SATA or USB one, whichever is the Willows disk this PC was started from;
   see fs_load_disk(). */
static int dsk=-1;
int fs_disk(void){ return disk_ok? dsk : -1; }
static int dk_read(u32 lba, u32 n, void *b){ return disk_read(dsk,lba,n,b); }
static u32 rc_at, rc_n;                                                    /* read_at's piece of the disk */
static int dk_write(u32 lba, u32 n, const void *b){ rc_n=0; return disk_write(dsk,lba,n,b); }
static u32 data_sectors(u64 size){ return (u32)((size+511)/512); }

/* ---- what is in a file: read when needed ----
   f->disk is where the file's bytes are on the disk (0: nowhere yet), as they were when it was last saved. An unchanged file needs no
   copy in memory: f->data is 0 until somebody wants it. All of the kernel gets at the bytes through these:
     fs_load(f)     f->data is there now (0: the disk could not be read). Only good until the caller waits for something: an idle
                    file's memory is taken back by the main loop (fs_forget).
     fs_data(f)     the same, for a pointer that is kept or given to a program: that copy is never freed.
     read_at        ReadFile: a file over HUGE bytes is read from the disk piece by piece and does not have to fit in RAM.
     fs_prepare(f)  first, in a program's call that will need the whole of a big file: reads it in steps, and the desktop and the other
                    programs go on meanwhile. Only a hint: when it returns, anything may have happened to the file. */
#define HUGE (16u<<20)
static void got_data(struct ramfile *f, u8 *b){ f->data=b; f->cap=(u64)data_sectors(f->size)*512; f->heapd=1; f->pin=0; }
static int get_part(const struct ramfile *f, u32 at, u32 n, u8 *b){           /* n sectors of the file from the one numbered "at", from wherever it is */
  if(!f->vol) return dk_read(f->disk+at,n,b);
  u64 pos=(u64)at*512, k=(u64)n*512; if(pos+k>f->size){ k=f->size-pos; memset(b+k,0,(u64)n*512-k); }
  return vol_read(f->vol,&f->node,pos,b,k);
}
int fs_load(struct ramfile *f){
  f->used_t=ticks; if(f->data || !f->size || f->isdir) return 1;
  static u32 said; u32 n=data_sectors(f->size); u8 *b= f->disk || f->vol? heap_alloc((u64)n*512) : 0;
  if(b && !get_part(f,0,n,b)){ got_data(f,b); return 1; }
  if(said++<50) kdbg("  [fs!] %s (%u KB) cannot be read: %s\n",f->name,(u32)(f->size>>10),b? "the disk does not answer" : f->disk || f->vol? "out of memory" : "lost");
  if(b) heap_free(b);
  return 0;
}
u8 *fs_data(struct ramfile *f){ if(!fs_load(f)) return 0; f->pin=1; return f->data; }
const void *fs_owner(const void *data){ for(int i=0;i<top;i++) if(files[i].used && files[i].data==data) return &files[i]; return data; }   /* the file that has these bytes (pe.c: they may be somewhere else the next time) */
#define RC 512u                                                            /* sectors */
static int read_at(struct ramfile *f, u64 pos, u8 *buf, u64 n){             /* 0, or -1 if the disk cannot be read */
  static u8 *rc;
  if(f->vol && !f->data && f->size>HUGE){                                      /* the same for a USB drive, where a file may be in pieces: with a piece of its own */
    static u8 *vc; static u32 vc_vol, vc_first; static u64 vc_at, vc_n;
    if(!vc && !(vc=heap_alloc(RC*512))) return -1;
    while(n){ u64 k; int in= vc_vol==f->vol && vc_first==f->node.first && pos>=vc_at && pos<vc_at+vc_n;
      if(!in && n>=RC*512ull){ k=n; if(vol_read(f->vol,&f->node,pos,buf,k)) return -1; }
      else { if(!in){ vc_vol=0; vc_at=pos&~511ull; vc_n=f->size-vc_at<RC*512ull? f->size-vc_at : RC*512ull; if(vol_read(f->vol,&f->node,vc_at,vc,vc_n)) return -1; vc_vol=f->vol; vc_first=f->node.first; }
        k=vc_at+vc_n-pos; if(k>n) k=n; memcpy(buf,vc+(pos-vc_at),k); }
      pos+=k; buf+=k; n-=k; }
    return 0; }
  if(f->data || !f->disk || f->size<=HUGE || (!rc && !(rc=heap_alloc(RC*512)))){ if(!fs_load(f)) return -1; if(n) memcpy(buf,f->data+pos,n); return 0; }
  u32 end=f->disk+data_sectors(f->size);
  while(n){ u32 at=f->disk+(u32)(pos/512), off=(u32)(pos%512); u64 k;
    if(!off && n>=RC*512ull && !(rc_n && at>=rc_at && at<rc_at+rc_n)){ k=n/512>8192? 8192 : n/512; if(dk_read(at,(u32)k,buf)) return -1; k*=512; }
    else { if(!rc_n || at<rc_at || at>=rc_at+rc_n){ rc_n=0; u32 c=end-at<RC? end-at : RC; if(dk_read(at,c,rc)) return -1; rc_at=at; rc_n=c; }
      k=(u64)(rc_at+rc_n-at)*512-off; if(k>n) k=n; memcpy(buf,rc+(u64)(at-rc_at)*512+off,k); }
    pos+=k; buf+=k; n-=k; }
  return 0;
}
static struct { struct ramfile *f; u8 *buf; int pid; } preps[8];           /* the files being read by fs_prepare */
static int home(const struct ramfile *f){ return f->vol? 16 : dsk; }        /* which disk it is on (for waiting, all USB drives are the same) */
static void wait_disk(int d){ for(u32 t=ticks; !disk_ready(d) &&(u32)(ticks-t)<30000;) idle_wait(); }              /* a stick may take seconds over a write, and a read has to wait for the one under way */
void fs_prepare(struct ramfile *f, int whole){                              /* whole=0: for ReadFile */
  #define NEEDED (f->used && !f->data && f->size && (f->disk || f->vol) && !f->isdir)
  if(!f || !NEEDED || !cur || cur==&procs[0]) return;
  if(f->size<=1u<<20 || (f->size>HUGE && !whole)){ wait_disk(home(f)); return; }
  int s=-1; for(u32 t=ticks;;){ int busy=0; for(int i=0;i<8;i++) if(preps[i].f==f) busy=1; if(!busy) break; if((u32)(ticks-t)>60000) return; idle_wait(); }
  if(NEEDED) wait_disk(home(f));
  if(!NEEDED) return;
  for(int i=0;i<8;i++) if(preps[i].f==f) return; else if(!preps[i].f) s=i;
  u32 lba=f->disk, vol=f->vol, first=f->node.first, n=data_sectors(f->size); u64 size=f->size; u8 *b= s>=0? heap_alloc((u64)n*512) : 0; if(!b) return;
  preps[s].f=f; preps[s].buf=b; preps[s].pid=cur->pid; int ok=1;
  for(u32 at=0;at<n && ok;){ u32 k=n-at>2048? 2048 : n-at; ok=!get_part(f,at,k,b+(u64)at*512); at+=k; if(at<n && ok){ idle_wait(); wait_disk(home(f)); ok= NEEDED && f->disk==lba && f->size==size && f->vol==vol && f->node.first==first; } }
  preps[s].f=0; if(ok){ got_data(f,b); f->used_t=ticks; } else heap_free(b);
}
static void copies_exit(int pid);
void fs_proc_exit(int pid){ copies_exit(pid); for(int i=0;i<8;i++) if(preps[i].f && preps[i].pid==pid){ heap_free(preps[i].buf); preps[i].f=0; } }
static int saved_ok(const struct ramfile *f);
/* The main loop: while less than a third of the RAM is free, files that are on the disk as they are in memory leave memory, the one that nobody
   has used for the longest time first - at least a minute (5 s when RAM is really short). Programs and DLLs count as used four times
   as recently: LibreWolf's xul.dll (160 MB) is needed again for every new tab, and takes a stick 5 s. */
static u64 want_free;                                                       /* somebody waits for this much (want_memory) */
static void fs_forget(void){
  static u32 last; if((u32)(ticks-last)<1000 || disk_busy(dsk)) return; last=ticks;
  u64 sum=0, total=mm_total();
  for(int n=0;n<64;n++){ u64 left=mm_free(); if(left>=total/3 && left>=want_free) break;
    int low=left<total/5 || left<want_free; u32 idle= want_free? 1000 : low? 5000 : 60000, most=0; struct ramfile *b=0;
    for(int i=0;i<top;i++){ struct ramfile *f=&files[i]; u32 age=ticks-f->used_t;
      if(!f->used || !f->heapd || !f->data || f->pin || (f->vol? f->dirty || f->moving : f->dirty || !f->part || f->parts || !f->disk) || f->size<(low? 1u : 32768u) || age<idle) continue;
      if(f->size>1 && f->data[0]=='M' && f->data[1]=='Z') age/=4;
      if((b && age<=most) || (!f->vol && !saved_ok(f)) || fmap_borrows(f->data)) continue;
      b=f; most=age; }
    if(!b) break;
    sum+=b->cap; drop_data(b); }
  if(sum>>23) kdbg("  [fs] %u MB of files not in use left memory\n",(u32)(sum>>20));
}
/* In a program's call, before a big file comes into memory: what was copied before it may still be there, waiting to be saved. Up to 60 s */
static void want_memory(u64 size){
  u64 need=size+size/16+(64u<<20); if(!cur || cur==&procs[0] || size<4u<<20 || need>mm_total()) return;
  for(u32 t=ticks; mm_free()<need && (u32)(ticks-t)<60000;){ want_free=need; idle_wait(); }
  want_free=0;
}
/* The same for the desktop, which must not wait for anything: every call reads on for a few milliseconds. 1: f->data is there now, 0: not yet,
   -1: it cannot be read. One file at a time; asking for another one drops the first. */
int fs_load_some(struct ramfile *f, u32 ms){
  static struct ramfile *lf; static u8 *lb; static u32 at, n, lba, vol, first, asked; static u64 size; static int s;
  if(lf && (lf!=f || !NEEDED || f->disk!=lba || f->size!=size || f->vol!=vol || f->node.first!=first)){ preps[s].f=0; heap_free(lb); lf=0; }
  if(!NEEDED){ asked=0; return fs_load(f)? 1 : -1; }
  if(!lf){
    u64 need=f->size+f->size/16+(64u<<20); if(!asked) asked=ticks|1;
    if(f->size>=4u<<20 && need<=mm_total() && mm_free()<need && (u32)(ticks-asked)<60000){ want_free=need; return 0; }
    want_free=0; s=-1; for(int i=0;i<8;i++) if(preps[i].f==f) return 0; else if(!preps[i].f) s=i;
    if(s<0) return 0;
    asked=0; n=data_sectors(f->size); if(!(lb=heap_alloc((u64)n*512))) return -1;
    lf=f; at=0; lba=f->disk; vol=f->vol; first=f->node.first; size=f->size; preps[s].f=f; preps[s].buf=lb; preps[s].pid=0; }
  for(u32 t=ticks; at<n && (u32)(ticks-t)<ms;){
    if(!disk_ready(home(f))) return 0;
    u32 k=n-at>512? 512 : n-at; if(get_part(f,at,k,lb+(u64)at*512)){ preps[s].f=0; heap_free(lb); lf=0; return -1; } at+=k; }
  if(at<n) return 0;
  preps[s].f=0; lf=0; got_data(f,lb); f->used_t=ticks; return 1;
}
/* a file bigger than half of the saved-data area stays in RAM only (it would otherwise make every save fail and so lose all the other saved files and settings) */
static int is_temp(const struct ramfile *f){ const char *n=f->name; return (n[0]|32)=='t' && (n[1]|32)=='e' && (n[2]|32)=='m' && (n[3]|32)=='p' && (n[4]=='/' || n[4]==0); }   /* C:\Temp is never saved */
static int fits_on_disk(const struct ramfile *f);
/* The data area is the rest of the disk after DATA_LBA: at least DATA_SECTORS (1 GB, the size of disks made before), at most 2 TB
   (sector numbers have 32 bits). A bigger disk image (truncate -s) gives more room without losing anything. */
#define DATA_SECTORS_MAX (0xFFFFFF00u-DATA_LBA)
static u32 data_max=DATA_SECTORS;
/* the saved-data area: how much the files that are saved take (one header sector each + their data), and its size (GetDiskFreeSpaceEx) */
void fs_disk_usage(u64 *used, u64 *total){
  u64 s=1+ntomb; for(int i=0;i<top;i++) if(files[i].used && files[i].persist && !files[i].vol && fits_on_disk(&files[i])) s+=1+data_sectors(files[i].isdir? 0 : files[i].size);
  if(used) *used=s*512; if(total) *total=(u64)data_max*512;
}
static int fits_on_disk(const struct ramfile *f){ return !is_temp(f) && (f->isdir || f->size <= (u64)data_max*256); }
static int fs_batch, fs_batch_pending;                      /* while > 0, saving is postponed (extracting an archive writes hundreds of files) */
/* The data area (format 4; format 3 is the same without paths over 127 characters, and an older Willows must not cut those short): a
   header sector ("WLFS", version, number of records, sectors in use), then records in a row. A record is a header sector (name, kind, size, sectors reserved for the data) and its data. Kinds: file, folder, tombstone (a boot file
   the user deleted), free space. A save writes only what changed: a changed file goes back into its own record when it still fits
   (new files get room to grow), a deleted file's record turns into free space, and new files take free space that fits or go at
   the end. Only when the end of the area is reached are records moved from there into the gaps (make_room).
   Formats 1 and 2 (still read) were packed with no gaps, so a change rewrote everything after it: with a browser profile near the
   start of the area, saves rewrote 550 MB every few seconds while browsing, with the whole system waiting for the disk.
   Crash safety: every step leaves records that parse (a split writes the remainder's header before the new record). And since most files
   are not in memory, a record is never given up or written over before its file is either in memory or in a new record. */
#define R_FILE 0
#define R_DIR 1
#define R_TOMB 2
#define R_FREE 4
#define MAXSLOT (MAXFILES*2+MAXTOMB)
struct slot { struct ramfile *f; u32 lba, alloc; u64 size; u8 kind, pending, stale; u32 seq; };     /* pending: a new record still being written piece by piece; on the disk it is free space until it is complete.
   stale: the file outgrew it; it stays until the new record is complete, so that a power cut leaves one of them. seq: which of two records of a file is newer (when loading) */
static struct slot lay[MAXSLOT]; static int nlay, lay_ok; static u32 lay_end;      /* lay: the records in disk order; lay_end: the sector after the last */
static int tomb_saved=-1;
static int saved_ok(const struct ramfile *f){ return f->used && f->persist && !f->vol && fits_on_disk(f); }
static u32 put_sectors;                                                           /* (how much a save wrote, for the log) */
static u32 save_seq;                                                              /* counts the headers written, across reboots */
#define NAME1 127                                                                 /* a path's first characters are at the start of the header, the others at NAME2 */
#define NAME2 256
static void head_sector(u8 *sec, const char *name, int kind, u64 size, u32 alloc){ memset(sec,0,512);
  if(name){ u64 l=strlen(name); memcpy(sec,name,l<NAME1? l : NAME1); if(l>NAME1) memcpy(sec+NAME2,name+NAME1,l-NAME1); }
  sec[128]=(u8)kind; *(u64*)(sec+136)=size; *(u64*)(sec+144)=alloc; *(u32*)(sec+152)=++save_seq; }
static int put_head(u32 lba, const char *name, int kind, u64 size, u32 alloc){ static u8 sec[512]; head_sector(sec,name,kind,size,alloc); put_sectors++; return dk_write(lba,1,sec); }
static int put_record(u32 lba, const char *name, int kind, u64 size, u32 alloc, const u8 *data){
  static u8 sec[512]; head_sector(sec,name,kind,size,alloc);
  static u8 small[65536];                                                         /* a small file goes out in one write with its header: USB sticks take as long for 1 sector as for 100 */
  if(kind==R_FILE && size && size<=sizeof small-512){ u32 n=1+data_sectors(size);
    memcpy(small,sec,512); memcpy(small+512,data,size); memset(small+512+size,0,(u64)n*512-512-size);
    put_sectors+=n; return dk_write(lba,n,small)? -1 : 0; }
  if(dk_write(lba++,1,sec)) return -1; put_sectors++;
  if(kind!=R_FILE || !size) return 0;
  u64 whole=size/512;                                                             /* full sectors go straight from the file's memory, in big runs (one cache flush per run) */
  for(u64 done=0;done<whole;){ u64 run=whole-done; if(run>2048) run=2048; if(dk_write(lba,(u32)run,data+done*512)) return -1; lba+=(u32)run; done+=run; }
  if(size%512){ memset(sec,0,512); memcpy(sec,data+whole*512,size%512); if(dk_write(lba,1,sec)) return -1; }
  put_sectors+=data_sectors(size); return 0;
}
static int slot_kind(const struct ramfile *f){ return f->isdir? R_DIR : R_FILE; }
static int write_slot(struct slot *s){ return s->kind==R_FREE? put_record(s->lba,0,R_FREE,0,s->alloc,0) : s->kind==R_TOMB? 0 : !fs_load(s->f)? -1 : put_record(s->lba,s->f->name,s->kind,s->size,s->alloc,s->f->data); }
/* Everything waits while a save runs. The deferred ones (fs_service) therefore stop after a time slice, between two files or two pieces
   of a big one, and carry on a moment later: what is left stays marked as changed. */
static int sliced, save_more; static u32 slice_end;
static int slice_over(void){ if(!sliced || ((i32)(ticks-slice_end)<0 && disk_queued(dsk)<4u<<20)) return 0;                          /* (or enough for the disk to do for now) */ save_more=1; return 1; }
#define BIG_SECTORS 128                                                            /* files over 64 KB are written in pieces */
static void saved(struct ramfile *f, u32 lba){ f->disk= f->isdir? 0 : lba+1; f->moving=0; f->used_t=ticks; f->dirty=0; f->part=!f->isdir; f->parts=0; f->pshift=PSHIFT; while(f->size>>f->pshift>=64) f->pshift++; }   /* (lba: its record's) */
/* the changed pieces of a file into its record: 0 done, 1 the time slice ended first, -1 failed. (A file that is not in memory has none: only its name changed.) */
static int write_parts(struct slot *s){
  struct ramfile *f=s->f; s->kind=R_FILE; s->size=f->size;
  if((!f->part || f->parts) && !fs_load(f)) return -1;
  if(!f->part){ int m=f->moving; saved(f,s->lba); f->moving=(u8)m; f->dirty=1; f->parts=~0ull; }
  if(!s->pending && put_head(s->lba,f->name,R_FILE,f->size,s->alloc)) return -1;
  for(int i=0;i<64;i++) if((f->parts>>i)&1){
    u64 from=(u64)i<<f->pshift, to=from+(1ull<<f->pshift); if(to>f->size) to=f->size;
    if(from<to){
      u32 at=s->lba+1+(u32)(from/512), whole=(u32)((to-from)/512), tail=(u32)((to-from)%512); static u8 sec[512];
      if(whole && dk_write(at,whole,f->data+from)) return -1;
      if(tail){ memset(sec,0,512); memcpy(sec,f->data+from+(u64)whole*512,tail); if(dk_write(at+whole,1,sec)) return -1; }
      put_sectors+=whole+!!tail; }
    f->parts&=~(1ull<<i);
    if(f->parts && slice_over()) return 1;
  }
  if(s->pending){ if(put_head(s->lba,f->name,R_FILE,f->size,s->alloc)) return -1; s->pending=0; }
  saved(f,s->lba); return 0;
}
static int hdr_n=-1; static u32 hdr_end;                                          /* what the header on the disk says */
static int write_header(void){
  if(lay_ok && nlay==hdr_n && lay_end==hdr_end) return 0;
  static u8 sec[512]; memset(sec,0,512); hdr_n=nlay; hdr_end=lay_end;
  *(u32*)sec=0x53464C57; *(u32*)(sec+4)=4; *(u32*)(sec+8)=(u32)nlay; *(u32*)(sec+12)=lay_end-DATA_LBA;   /* "WLFS", written last */
  int r=dk_write(DATA_LBA,1,sec); if(r) hdr_n=-1; return r;                       /* (writes reach the disk in this order: the records first, then the header) */
}
/* The disk did not take a write, and which one is not known: every header again, and what is still in memory. What is not was on the
   disk for good before it left memory (fs_forget). */
static int write_again(void){
  hdr_n=-1; if(!lay_ok) return 0;
  for(int k=0;k<nlay;k++){ struct slot *s=&lay[k]; struct ramfile *f=s->f;
    if(s->kind==R_FREE || s->pending){ if(put_head(s->lba,0,R_FREE,0,s->alloc)) return -1; continue; }
    if(s->kind==R_TOMB){ tomb_saved=-1; continue; }                                 /* (written anew by the next save) */
    if(s->stale) continue;
    if(f && f->used && (f->data || f->isdir || !f->size)){ f->part=0; f->dirty=1; }
    else if(f && f->used && put_head(s->lba,f->name,s->kind,s->size,s->alloc)) return -1; }
  return 0;
}
static int tidy(void){                                                            /* free records next to each other become one */
  int j=0; for(int k=0;k<nlay;k++){
    if(lay[k].kind==R_FREE && j && lay[j-1].kind==R_FREE){ lay[j-1].alloc+=1+lay[k].alloc; if(write_slot(&lay[j-1])) return -1; continue; }
    lay[j++]=lay[k]; }
  int was=j; while(j && lay[j-1].kind==R_FREE){ lay_end=lay[j-1].lba; j--; }      /* free space at the end: the end moves back */
  nlay=j; return j<was? write_header() : 0;                                       /* (at once: what is written there next must not be read as records before it is complete) */
}
/* The record lay[k] to the free one lay[j] before it. The copy is on the disk for good before its header makes it a record; the old one
   turns into free space last. (If the PC goes off in between, there are two of it, and the same is in both.) */
static int moves;
static int move_record(int j, int k){
  static u8 *b; static u8 h[512]; if(!b && !(b=heap_alloc(1u<<20))) return -1;
  struct slot *s=&lay[k], *d=&lay[j]; struct ramfile *f=s->f; u32 need= s->kind==R_FILE? data_sectors(s->size) : 0, rest=d->alloc-need;
  for(u32 at=0;at<need;){ u32 c=need-at>2048? 2048 : need-at; if(dk_read(s->lba+1+at,c,b) || dk_write(d->lba+1+at,c,b)) return -1; at+=c; }
  if(dk_read(s->lba,1,h)) return -1;
  if(rest && nlay<MAXSLOT){ if(put_head(d->lba+1+need,0,R_FREE,0,rest-1)) return -1; *(u64*)(h+144)=need; } else { rest=0; *(u64*)(h+144)=d->alloc; }
  disk_drain(); if(disk_write_failed(dsk)){ write_again(); return -1; }
  if(dk_write(d->lba,1,h)) return -1;
  disk_drain(); if(disk_write_failed(dsk)){ write_again(); return -1; }
  if(put_head(s->lba,0,R_FREE,0,s->alloc)) return -1;
  put_sectors+=need; moves++;
  struct slot old=*s; if(f && s->kind==R_FILE && f->disk) f->disk=d->lba+1;
  s->f=0; s->kind=R_FREE; s->size=0; d->stale=0; d->f=f; d->kind=old.kind; d->size=old.size; d->pending=0;
  if(rest){ d->alloc=need; u32 lba=d->lba+1+need; memmove(&lay[j+2],&lay[j+1],(u64)(nlay-j-1)*sizeof *lay); nlay++; lay[j+1]=(struct slot){.lba=lba,.alloc=rest-1,.kind=R_FREE}; }
  return 0;
}
/* The area is full to its end, but there are gaps: the last records that fit into gaps move there, until there is room for need sectors.
   1: there is, 0: there is not, -1: the disk failed */
static int make_room(u32 need){
  for(;;){ int bj=-1, bk=-1; if(tidy()) return -1;
    if((u64)lay_end+1+need<=(u64)DATA_LBA+data_max) return 1;
    for(int k=0;k<nlay;k++) if(lay[k].kind==R_FREE && lay[k].alloc>=need) return 1;
    for(int k=nlay-1;k>0 && bj<0;k--){ if(lay[k].kind==R_FREE || lay[k].pending || lay[k].stale) continue; u32 n= lay[k].kind==R_FILE? data_sectors(lay[k].size) : 0;
      for(int j=0;j<k;j++) if(lay[j].kind==R_FREE && lay[j].alloc>=n){ bj=j; bk=k; break; } }
    if(bj<0) return 0;
    if(move_record(bj,bk)) return -1; }
}
/* The room files got to grow becomes free space. (The free header first: until the record's own header says it is shorter, nobody looks there) */
static int trim(void){
  for(int k=0;k<nlay && nlay<MAXSLOT;k++){ struct slot *s=&lay[k]; if(s->kind==R_FREE || s->kind==R_TOMB || s->pending || s->stale || !s->f) continue;
    u32 need= s->kind==R_FILE? data_sectors(s->size) : 0, rest=s->alloc-need; if(s->alloc<=need) continue;
    if(put_head(s->lba+1+need,0,R_FREE,0,rest-1) || put_head(s->lba,s->f->name,s->kind,s->size,need)) return -1;
    memmove(&lay[k+2],&lay[k+1],(u64)(nlay-k-1)*sizeof *lay); nlay++; s->alloc=need; lay[k+1]=(struct slot){.lba=s->lba+1+need,.alloc=rest-1,.kind=R_FREE}; k++; }
  return 0;
}
/* fill a new record: a big file in a deferred save only gets its place now (free space, as far as the disk is concerned) and is written by the next slices */
static int fill_slot(struct slot *s, const char *name){
  s->pending=0; if(s->kind==R_TOMB) return put_record(s->lba,name,R_TOMB,0,s->alloc,0);
  s->f->part=0;                                                                   /* (nothing of it is in this record yet) */
  if(sliced && s->kind==R_FILE && data_sectors(s->size)>BIG_SECTORS){ s->pending=1; s->f->dirty=1; save_more=1; return put_head(s->lba,0,R_FREE,0,s->alloc); }
  if(write_slot(s)) return -1;
  saved(s->f,s->lba); return 0;
}
static int place(const char *name, struct ramfile *f, int kind, u64 size){       /* a record in free space that fits, or at the end */
  u32 need= kind==R_FILE? data_sectors(size) : 0, slack= kind==R_FILE? (need/4>4096? 4096 : need/4) : 0, want=need+slack;   /* room to grow: a quarter, up to 2 MB */
  for(int k=0;k<nlay;k++){ struct slot *s=&lay[k]; if(s->kind!=R_FREE || s->alloc<need) continue;
    u32 take= s->alloc>=want+1+8? want : s->alloc;                                 /* split off the rest if it is worth a record */
    if(take<s->alloc){ if(nlay>=MAXSLOT) return 1;
      memmove(&lay[k+2],&lay[k+1],(u64)(nlay-k-1)*sizeof *lay); nlay++;
      struct slot *r=&lay[k+1]; *r=(struct slot){.lba=s->lba+1+take,.alloc=s->alloc-take-1,.kind=R_FREE};
      if(write_slot(r)) return -1; s->alloc=take; }                               /* (the remainder's header first: crash safe) */
    s->f=f; s->kind=(u8)kind; s->size=size;
    return fill_slot(s,name);
  }
  u64 lim=(u64)DATA_LBA+data_max; if((u64)lay_end+1+want>lim) want=need;
  if((u64)lay_end+1+want>lim || nlay>=MAXSLOT) return 1;                          /* no room left */
  struct slot *s=&lay[nlay++]; *s=(struct slot){.f=f,.lba=lay_end,.alloc=want,.size=size,.kind=(u8)kind}; lay_end+=1+want;
  return fill_slot(s,name);
}
/* Would there be room without the outgrown records? If not they stay: better the old version of a file than none */
static int stale_helps(u32 need){
  u64 run=0; for(int k=0;k<nlay;k++){ run= lay[k].kind==R_FREE || lay[k].stale? run+1+lay[k].alloc : 0; if(run>=1ull+need) return 1; }
  return lay_end+1ull+need<=DATA_LBA+(u64)data_max+run;
}
/* Outgrown records are free space once the file has its new one (or is gone). all: even before that, because the disk is full */
static int free_stale(int all){
  for(int k=0;k<nlay;k++){ struct slot *s=&lay[k]; if(!s->stale || (!all && s->f->used && s->f->moving)) continue;
    s->stale=0; s->f=0; s->kind=R_FREE; s->size=0; if(write_slot(s)) return -1; }
  return 0;
}
static int place_or_move(const char *name, struct ramfile *f, int kind, u64 size){                                   /* 1: no room for this one, the others go on */
  int r=place(name,f,kind,size); if(r<=0) return r;
  if(write_header() || free_stale(0)) return -1;
  u32 t=ticks, need= kind==R_FILE? data_sectors(size) : 0; r=make_room(need);
  if(!r){ if(trim()) return -1; r=make_room(need); }
  if(!r && stale_helps(need)){ kdbg("  [fs] the disk is full: old versions of files make room for the new ones\n"); if(free_stale(1)) return -1; r=make_room(need); } kdbg("  [fs] the disk is nearly full: moving files together took %u ms, %s\n",ticks-t,r>0? "there is room" : "no room");
  if(r>0) r=place(name,f,kind,size); else if(!r) r=1;
  if(r>0){ kprintf("fs: no room on the disk for %s (%u MB)\n",name? name : f->name,(u32)(size>>20));
    for(int k=0;k<nlay;k++) if(lay[k].stale && lay[k].f==f && f && put_head(lay[k].lba,f->name,lay[k].kind,lay[k].size,lay[k].alloc)) return -1; }      /* the old version stays, under the name the file has now */
  return r;
}
static int fs_sync(void){
  save_more=0; if(!disk_ok) return -1;
  if(fs_batch){ fs_batch_pending=1; return 0; }
  u32 total=1;
  for(int i=0;i<top;i++) if(saved_ok(&files[i])) total+=1+data_sectors(files[i].isdir? 0 : files[i].size);
  total+=ntomb;
  if(total>data_max){ static u32 warned; if(total!=warned){ warned=total;                   /* (said once per size, not at every save attempt) */
      kprintf("fs: saved files do not fit in the data area (%u of %u MB): nothing more is saved until files are deleted\n",total>>11,data_max>>11); }
    return -1; }
  put_sectors=0; int r;
  if(!lay_ok){ nlay=0; lay_end=DATA_LBA+1; lay_ok=1; tomb_saved=-1; }               /* the first save on a new disk */
  static u8 seen[MAXFILES]; memset(seen,0,sizeof seen);
  static struct ramfile *pend[MAXFILES]; int np=0;
  /* where a slice ended, the next one begins, and new files get every other slice when they had to wait: a file that changes all the time must not keep the rest from being saved */
  static int from, new_wait, skipped; int skip= sliced && new_wait && !skipped, stop=-1; skipped=skip; new_wait=0; if(from>=nlay) from=0;
  for(int j=0;j<nlay;j++){ int k=(from+j)%nlay;                                   /* the records already on disk */
    struct slot *s=&lay[k];
    if(s->kind==R_FREE) continue;
    if(s->kind==R_TOMB){ if(tomb_saved!=tomb_gen){ s->kind=R_FREE; if(write_slot(s)) return -1; } continue; }
    if(s->stale) continue;
    struct ramfile *f=s->f; int i=(int)(f-files);
    int there= f && i>=0 && i<MAXFILES && !seen[i];
    if(there && f->used && !saved_ok(f)){ seen[i]=1; if(!f->isdir){ if(!fs_load(f)) continue; f->disk=0; f->part=0; } there=0; }     /* not saved any more (moved to C:\Temp), but still a file: its bytes must be in memory before the record goes */
    if(!there || !f->used){ s->f=0; s->kind=R_FREE; s->size=0; s->pending=0; if(write_slot(s)) return -1; continue; }   /* gone (or a duplicate) */
    seen[i]=1;
    if(!f->dirty && s->size==(f->isdir? 0 : f->size) && s->kind==slot_kind(f)) continue;               /* unchanged */
    if(skip){ save_more=1; continue; }
    if(slice_over()){ if(stop<0) stop=k; continue; }
    u32 need= f->isdir? 0 : data_sectors(f->size);
    if(need<=s->alloc){                                                             /* in place */
      if(!f->isdir && (s->pending || need>BIG_SECTORS || (f->size && !f->data))){ int w=write_parts(s); if(w<0) return -1; if(w && stop<0) stop=(k+1)%nlay; continue; }
      s->kind=(u8)slot_kind(f); s->size=f->isdir? 0 : f->size; f->part=0; if(write_slot(s)) return -1; saved(f,s->lba); continue; }
    if(!fs_load(f)) continue;                                                       /* (never: a file grows in memory) */
    if(s->pending){ s->f=0; s->kind=R_FREE; s->size=0; s->pending=0; } else { s->stale=1; f->moving=1; }                     /* grew: moves. (A pending one is free space on the disk already) */
    f->disk=0; f->part=0; f->dirty=1; pend[np++]=f;
  }
  if(stop>=0) from=stop;
  int moved=np;                                                                   /* these have no record any more: they must be written in this save */
  for(int i=0;i<top;i++) if(!seen[i] && saved_ok(&files[i])) pend[np++]=&files[i];
  if(tidy()) return -1;
  for(int p=0;p<np;p++){ struct ramfile *f=pend[p]; if(p>=moved && slice_over()){ new_wait=1; break; } if(place_or_move(0,f,slot_kind(f),f->isdir? 0 : f->size)<0) return -1; }
  if(tomb_saved!=tomb_gen){ for(int i=0;i<ntomb;i++) if(place_or_move(tombs[i],0,R_TOMB,0)<0) return -1; tomb_saved=tomb_gen; }
  r=write_header(); if(!r) r=free_stale(0);                                       /* (the header first: a new record may be behind the old end) */
  if(put_sectors>8192) kdbg("  [fs] save: wrote %u MB (%d records, %u MB in use)\n",put_sectors>>11,nlay,(lay_end-DATA_LBA)>>11);   /* big saves stall everything */
  return r;
}
/* Saving is deferred: a change asks for a save, and the kernel's main loop (fs_service) does it at most every 2 seconds.
   fs_flush() still saves at once (settings, explicit requests, shutdown). */
static int save_wanted, held; static u32 last_save, held_t;               /* held: see fs_hold */
static int fs_sync_soon(void){ if(!disk_ok) return -1; save_wanted=1; return 0; }
void fs_service(void){
  if(held && (u32)(ticks-held_t)>10000) held=0;
  if(!disk_ok || held) return;
  if(disk_write_failed(dsk)){ kdbg("  [fs!] %s did not take a write: everything is saved again\n",disk_name(dsk)); write_again(); save_wanted=1; }
  fs_forget();
  if(!save_wanted || (u32)(ticks-last_save)<(save_more? 60u : 2000u) || disk_busy(dsk)) return;                                     /* (the last save is still on its way to the disk) */
  u32 t=ticks; save_wanted=0; sliced=1; slice_end=ticks+60; int r=fs_sync(); sliced=0; last_save=ticks;
  if(!r && save_more) save_wanted=1; else save_more=0;
  if(last_save-t>400) kdbg("  [fs] a save held everything up for %u ms (%u KB)\n",last_save-t,put_sectors/2);
}
/* Is the disk dsk a Willows disk? Files are saved from DATA_LBA on, behind the partitions, where any other disk has its own data:
   on a PC whose hard disk runs in IDE mode, or with a USB drive plugged in, saving there would overwrite Windows or Linux. So it
   must have the partition table tools/mkdisk.sh writes (its disk ID, the system partition at sector 2048, no partition reaching
   into the data area; a GPT disk has one that covers the whole disk), or, for disks made before the ID existed, a saved-data
   header already there. Anything else is left alone and the files stay in RAM. */
#define WILLOWS_DISK_ID 0x574C5753u                                       /* tools/mkdisk.sh: label-id */
int fs_willows_disk(int d, const char **why){                             /* (also asked by install.c) */
  static u8 mbr[512], hdr[512]; const char *w; if(!why) why=&w;
  if(disk_sectors(d)<DATA_LBA+DATA_SECTORS){ *why="is too small for saved files"; return 0; }
  if(disk_read(d,0,1,mbr) || mbr[510]!=0x55 || mbr[511]!=0xAA){ *why="has no partition table: not a Willows disk, not touched"; return 0; }
  for(int i=0;i<4;i++){
    const u8 *p=mbr+446+16*i; u8 type=p[4]; u32 start=*(const u32*)(p+8), n=*(const u32*)(p+12);
    if(!type) continue;
    if(type==0xEE || (u64)start+n>DATA_LBA){ *why="has a partition over Willows' saved-files area: not a Willows disk, not touched"; return 0; }
  }
  if(mbr[446+4]!=0x83 || *(const u32*)(mbr+446+8)!=2048){ *why="is not a Willows disk, not touched"; return 0; }          /* (446: the partition table) */
  if(*(const u32*)(mbr+0x1B8)==WILLOWS_DISK_ID) return 1;
  if(!disk_read(d,DATA_LBA,1,hdr) && *(const u32*)hdr==0x53464C57) return 1;     /* "WLFS": a disk made before the ID */
  *why="does not carry the Willows disk ID: not touched (rebuild the image with make img)"; return 0;
}
u32 fs_disk_end(void){ return lay_ok? lay_end : DATA_LBA+1; }              /* the sector after the last saved record */
/* The kernel's command line names the disk it was loaded from (disk=1A2B3C4D, see disk_info in disk.c). With Willows both on the
   PC's own drive and on a stick, the files must come from, and go to, the one that was started; never to the other. */
static int wanted_id(const char *cmd, u32 *id){
  for(const char *p=cmd;p && *p;p++) if((p==cmd || p[-1]==' ') && p[0]=='d' && p[1]=='i' && p[2]=='s' && p[3]=='k' && p[4]=='='){
    u32 v=0; int n=0; for(p+=5;;p++,n++){ int c=*p|32, x= *p>='0' && *p<='9'? *p-'0' : c>='a' && c<='f'? c-'a'+10 : -1; if(x<0) break; v=v<<4|(u32)x; }
    *id=v; return n>0; }
  return 0;
}
/* Something is wrong with what is saved. Whatever it is, writing over it would make it worse: changes stay in memory. */
static int no_saving(const char *why){ kprintf("fs: your saved files: %s. Changes will not be saved!\n",why); disk_ok=0; lay_ok=0; fs_gen++; return 0; }
static u8 scan_b[256*512]; static u32 scan_at, scan_n;                     /* the piece of the disk that was read last */
static const u8 *scanned(u32 lba, u32 n){ return lba>=scan_at && (u64)lba+n<=(u64)scan_at+scan_n? scan_b+(u64)(lba-scan_at)*512 : 0; }
static const u8 *scan(u32 lba, u32 end){
  if(!scanned(lba,1)){ u32 k=end-lba<256? end-lba : 256; scan_n=0; if(dk_read(lba,k,scan_b) && ((k=1),dk_read(lba,1,scan_b))) return 0; scan_at=lba; scan_n=k; }
  return scanned(lba,1);
}
int fs_load_disk(const char *cmd){
  u32 want=0; int have=wanted_id(cmd,&want), found=0; struct disk_info di;
  ahci_init();
  for(int d=disk_next(-1); d>=0 && !found; d=disk_next(d)){ const char *why;
    if(!fs_willows_disk(d,&why)){ kprintf("Disk: %s %s\n",disk_name(d),why); continue; }
    disk_info(d,&di);
    if(have && di.id!=want){ kprintf("Disk: %s has another copy of Willows: left alone\n",disk_name(d)); continue; }
    dsk=d; found=1; }
  if(!found) return 0;
  disk_ok=1; kdbg("  [disk] started from %s (disk %d, number %x, version %s)\n",disk_name(dsk),dsk,di.id,di.version);
  { u64 avail=disk_sectors(dsk)-DATA_LBA; data_max= avail>DATA_SECTORS_MAX? DATA_SECTORS_MAX : (u32)avail;
    kprintf("Disk: %u MB for saved files on the %s\n",data_max>>11,disk_name(dsk)); }
  static u8 hdr[512]; if(dk_read(DATA_LBA,1,hdr)) return no_saving("the disk cannot be read");
  u32 ver=*(u32*)(hdr+4), n=*(u32*)(hdr+8), total=*(u32*)(hdr+12), t=ticks;
  if(*(u32*)hdr!=0x53464C57) return 1;                                       /* nothing saved yet */
  if(ver<1 || ver>4) return no_saving("they were saved by a newer Willows");
  if(total<1 || total>data_max) return no_saving("their list is damaged");
  /* Only the records' headers are read, plus the small files that happen to be in the same piece of the disk: a program that starts reads
     hundreds of them, and one by one that takes long. The records become the layout the next save starts from. */
  u32 lba=DATA_LBA+1, end=DATA_LBA+total; u64 near=0, bytes=0; nlay=0; scan_n=0; lay_end=lba;
  for(u32 i=0;lba<end;i++){                                                     /* (up to the end, not n: a save that was cut off may have made one record into two) */
    char name[FS_PATH]; u64 size; int kind=R_FILE; u32 alloc;
    if(!(i&127)){ char s[64]; ksnprintf(s,sizeof s,"Looking for your files: %u of %u",i,n>i? n : i); splash_step(s,20+(int)((u64)i*75/(n>i? n : i+1))); }
    const u8 *h=scan(lba,end); if(!h) return no_saving("the disk cannot be read any further");       /* (what was found can still be opened) */
    if(ver==1){ char leaf[64]; memcpy(leaf,h,64); leaf[63]=0; name[0]=0; const char *pre="Documents/"; int k=0; for(;pre[k];k++) name[k]=pre[k]; for(int j=0;leaf[j]&&k<127;j++) name[k++]=leaf[j]; name[k]=0; size=*(u64*)(h+64); }
    else { memcpy(name,h,NAME1); name[NAME1]=0; if(name[NAME1-1]){ memcpy(name+NAME1,h+NAME2,FS_PATH-NAME1); name[FS_PATH-1]=0; } kind=h[128]; size=*(u64*)(h+136); }
    u64 want= ver>=3? *(u64*)(h+144) : 0;                                       /* (format 2 records hold exactly their data) */
    if(kind==R_FILE && want<(size+511)/512) want=(size+511)/512;
    if(kind!=R_FILE && kind!=R_DIR && kind!=R_TOMB && kind!=R_FREE){ kdbg("  [fs!] unknown record kind %d at sector %u: the rest is not loaded\n",kind,lba); break; }
    if(want>=end-lba){ kdbg("  [fs!] record %s runs past the saved area: the rest is not loaded\n",name); break; }
    alloc=(u32)want;
    if(nlay>=MAXSLOT) return no_saving("there are too many");
    struct slot *s=&lay[nlay++]; u32 seq= ver>=3? *(u32*)(h+152) : 0; if(seq>save_seq) save_seq=seq;
    *s=(struct slot){.lba=lba,.alloc=alloc,.size=kind==R_FILE? size : 0,.kind=(u8)kind,.seq=seq};
    if(kind==R_TOMB){ struct ramfile *f=find_canon(name); if(f) f->used=0; tomb_add(name); }
    else if(kind==R_DIR){ ensure_dirs(name); struct ramfile *d=find_canon(name); if(!d && (d=alloc_entry(name))) d->isdir=1;
      if(!d) return no_saving("there are too many"); d->persist=1; d->dirty=0; s->f=d; }
    else if(kind==R_FILE){ ensure_dirs(name); struct ramfile *f=find_canon(name); if(!f) f=alloc_entry(name); if(!f) return no_saving("there are too many");
      if(f->disk){                                                              /* twice: the PC went off while a file moved to a new record. The older one is free space */
        struct slot *o=0; for(int k=0;k<nlay-1;k++) if(lay[k].f==f) o=&lay[k];
        if(o && o->seq>seq) o=s; if(o){ o->f=0; o->kind=R_FREE; o->size=0; o->stale=1; }
        if(o==s){ lba+=1+alloc; lay_end=lba; continue; }
        bytes-=f->size; drop_data(f); }
      f->isdir=0; f->data=0; f->cap=0; f->heapd=0; f->size=size; f->persist=1; saved(f,lba); s->f=f; bytes+=size;
      const u8 *d=scanned(lba+1,data_sectors(size));
      if(d && size<=65536 && near<32u<<20){ u8 *b=heap_alloc((u64)data_sectors(size)*512); if(b){ memcpy(b,d,size); got_data(f,b); near+=size; } } }
    lba+=1+alloc; lay_end=lba;
  }
  for(int k=0;k<nlay;k++) if(lay[k].kind==R_FREE && lay[k].stale){ lay[k].stale=0; put_head(lay[k].lba,0,R_FREE,0,lay[k].alloc); }      /* (on the disk too: else the old version is back once the file is deleted) */
  lay_ok=1; tomb_saved=tomb_gen; hdr_n= ver>=4 && (u32)nlay==n && lay_end==end? nlay : -1; hdr_end=lay_end;
  kdbg("  [boot] %d records, %u MB of files found in %u ms (%u KB read already)\n",nlay,(u32)(bytes>>20),ticks-t,(u32)(near>>10));
  if(ver==1){ for(int i=0;i<top;i++) if(files[i].disk){ if(!fs_load(&files[i])) return no_saving("the disk cannot be read"); files[i].disk=0; files[i].part=0; files[i].dirty=1; } lay_ok=0; }      /* (another layout: all of it is written anew) */
  fs_gen++; return 1;
}

/* install.c copies the saved-data area while programs go on running: until it is done, nothing is saved, so that the copy fits together */
void fs_hold(int on){ if(on && !held) fs_sync(); held=on; held_t=ticks; }
int fs_held(void){ held_t=ticks; return held; }                            /* install.c asks before every step; if it stops asking (its program was closed), saving goes on */
void fs_flush(void){ if(held) save_wanted=1; else fs_sync(); }
struct ramfile *fs_open_write(const char *name){ return fs_create(name); }
int fs_append(struct ramfile *f, const void *d, u64 n){ return fs_write(f,f->size,d,n); }
void fs_commit(struct ramfile *f){ if(f && f->dirty && !is_temp(f)) fs_sync_soon(); }

struct kfile { int used, canwrite, append; struct ramfile *f; u64 pos; int refs; };   /* refs: DuplicateHandle copies (same number, same position) */
static struct kfile opens[MAXOPEN];
int fs_is_file(void *fp){ return (u8*)fp>=(u8*)opens && (u8*)fp<(u8*)(opens+MAXOPEN); }
static struct kfile *alloc_open_any(struct ramfile *f, int w, int app){                 /* directories too (CreateFile with FILE_FLAG_BACKUP_SEMANTICS) */
  for(int i=0;i<MAXOPEN;i++) if(!opens[i].used){ opens[i]=(struct kfile){1,w,app,f,app?f->size:0,1}; return &opens[i]; }
  win32_set_last_error(4); return NULL;                                              /* ERROR_TOO_MANY_OPEN_FILES */
}
static struct kfile *alloc_open(struct ramfile *f, int w, int app){ if(f->isdir) return NULL; if(w && f->vol && !may_change(f)){ win32_set_last_error(why); return NULL; } return alloc_open_any(f,w,app); }
static int is_open(const struct ramfile *f){ for(int i=0;i<MAXOPEN;i++) if(opens[i].used && opens[i].f==f) return 1; return 0; }
/* A file deleted while open (SQLite deletes its journals this way) keeps working through the handles that are open, as on Windows:
   its data moves to a nameless entry outside the file table, freed when the last handle closes. The table slot is freed right away. */
static struct ramfile rootdir={.used=1,.isdir=1};                    /* C:\ itself has no entry in the table: programs open it to ask about the drive */
static int is_orphan(const struct ramfile *f){ return f!=&rootdir && (f<files || f>=files+MAXFILES); }
static int orphan_if_open(struct ramfile *f){
  int n=0; for(int i=0;i<MAXOPEN;i++) if(opens[i].used && opens[i].f==f) n++;
  if(!n) return 0;
  struct ramfile *o=heap_alloc(sizeof *o); if(!o) return 0;
  if(!f->vol) fs_load(f);                                                              /* (its place on the disk is given up) */
  *o=*f;o->disk=0; o->part=0; o->persist=0; o->boot=0; o->name[0]=0;
  for(int i=0;i<MAXOPEN;i++) if(opens[i].used && opens[i].f==f) opens[i].f=o;
  f->data=0; f->heapd=0; f->pin=0; f->size=0; f->cap=0; return 1;
}
static void close_kfile(struct kfile *k){
  struct ramfile *f=k->f; k->used=0;
  if(is_orphan(f)){ for(int i=0;i<MAXOPEN;i++) if(opens[i].used && opens[i].f==f) return;
    drop_data(f); heap_free(f); return; }
  if(f->dirty && !is_temp(f)) fs_sync_soon();
}

/* ---- USB drives (vol.c) ---- */
#define FINDS 64
static struct { u8 used, dots; int n, next; struct ramfile **list; } finds[FINDS];        /* FindFirstFile, below */
#ifndef VOL_FILES                                                          /* (a test may set it) */
#define VOL_FILES (MAXFILES-3000)
#endif                                        /* the table is never filled with a stick's files: C: needs room too */
/* The table is full of folders that were looked into: they are forgotten, and read again when somebody comes back. What a program has
   open, is going through or has in memory stays, and so do the folders. */
static void vol_evict(void){
  static u8 keep[MAXFILES]; memset(keep,0,sizeof keep); int n=0;
  #define KEEP(p) do{ u64 at_=(u64)((p)-files); if((p)>=files && at_<MAXFILES) keep[at_]=1; }while(0)
  for(int i=0;i<MAXOPEN;i++) if(opens[i].used) KEEP(opens[i].f);
  for(int i=0;i<FINDS;i++) if(finds[i].used) for(int k=finds[i].next;k<finds[i].n;k++) KEEP(finds[i].list[k]);
  for(int i=0;i<8;i++) if(preps[i].f) KEEP(preps[i].f);
  for(int i=0;i<top;i++){ struct ramfile *f=&files[i]; if(!f->used || !f->vol) continue;
    if(f->isdir){ if(f->listed) f->listed=2; } else if(!keep[i] && !f->dirty && !f->moving && (!f->data || (f->heapd && !f->pin && (u32)(ticks-f->used_t)>1000 && !fmap_borrows(f->data)))){ drop_data(f); f->used=0; n++; } }
  while(top && !files[top-1].used) top--;
  fs_gen++; kdbg("  [fs] the file table was full: %d names on USB drives left it\n",n);
}
struct listing { struct ramfile *d; int from, first, n, again, lost; };
static void vol_entry(void *ctx, const char *name, int dir, u64 size, u64 time, const struct vnode *node){
  struct listing *l=ctx; char c[FS_PATH+16]; const char *dot=0; for(const char *q=name;*q;q++) if(*q=='.' && q>name) dot=q;
  if(strlen(l->d->name)+1+strlen(name)>=FS_PATH || l->n>=VOL_FILES){ l->lost++; return; }
  ksnprintf(c,sizeof c,"%s/%s",l->d->name,name);
  if(l->again){ struct ramfile *f=lookup(c); if(f && f->node.first==node->first && f->isdir==!!dir) return; }
  for(int k=2;k<100;k++){                                                   /* "ete" for "ete" and "été": two files must not have one name */
    int same=0; if(l->again) same=lookup(c)!=0; else for(int i=l->first;i<l->from && !same;i++) same= files[i].used && !stricmp(files[i].name,c);
    if(!same) break;
    ksnprintf(c,sizeof c,"%s/%.*s~%d%s",l->d->name,dot? (int)(dot-name) : (int)strlen(name),name,k,dot? dot : ""); if(strlen(c)>=FS_PATH){ l->lost++; return; } }
  struct ramfile *f=alloc_from(c,l->from); if(!f){ l->lost++; return; }
  l->from=(int)(f-files)+1;
  f->vol=l->d->vol; f->node=*node; f->isdir=!!dir; f->size=dir? 0 : size; f->mtime=time; l->n++;
}
static void vol_folder(struct ramfile *d){                                  /* what is in the folder comes into the table */
  static u32 full_t; if(!d->vol || d->listed==1 || (d->listed==3 && (u32)(ticks-full_t)<2000)) return;
  struct listing l; int ok;
  for(int round=0;round<2;round++){                                         /* a second time when the table got full on the way */
    int n=0, from=-1; for(int i=0;i<top;i++) if(!files[i].used){ if(from<0) from=i; } else n++;
    if(from<0) from=top;
    l=(struct listing){d,from,from,n,d->listed>=2,0};
    ok=vol_list(d->vol,&d->node,&l,vol_entry); d->listed=1; if(!l.lost || l.n<VOL_FILES) break;
    d->listed=3; full_t=ticks; if(!round) vol_evict(); }                    /* (3: some are missing, another try later) */
  if(!ok || l.lost) kdbg("  [fs!] %s: %s, %d names left out\n",d->name,ok? "read" : "could not be read to its end",l.lost);
}
void fs_mount(const char *drive, u32 vol, const struct vnode *root){ struct ramfile *f=alloc_entry(drive); if(f){ f->isdir=1; f->vol=vol; f->node=*root; } fs_gen++; }
/* Changed files go to their drives: each one as a whole into free room, and then it takes the place of the old one (fatwrite.rs), a piece in
   every round of the main loop, one file after the other. A program that goes on writing into it: once more from the start, later. */
static struct { struct ramfile *f; void *s; u32 vol; u64 at; } sv;
static void stop_saving(struct ramfile *f){ if(!sv.f || sv.f!=f) return; vol_abort(sv.vol,sv.s); sv.f->moving=0; sv.f->dirty=1; sv.f=0; }
static void not_saved(struct ramfile *f, u32 err){ f->moving=0; f->dirty=1; f->refused=1; vol_trouble(f->vol,fs_leaf(f),err); }      /* it stays in memory, until the drive is pulled out; changing it tries again */
int fs_vol_save(int all){                                                   /* 1: there is more to do */
  for(u32 t=ticks;;){
    if(!sv.f){ struct ramfile *f=0; int later=0; for(int i=0;i<top && !f;i++) if(files[i].vol && files[i].used && files[i].dirty && !files[i].refused){ if(all || (u32)(ticks-files[i].dirty_t)>=1000) f=&files[i]; else later=1; }
      if(!f) return later;
      u32 e=0; if(f->size && !f->data){ not_saved(f,1117); continue; }
      if(!(sv.s=vol_store(f->vol,f->size,&e))){ not_saved(f,e); continue; }
      sv.f=f; sv.vol=f->vol; sv.at=0; f->dirty=0; f->moving=1; }
    struct ramfile *f=sv.f; u32 e=0;
    while(!e && sv.at<f->size){ u64 k=f->size-sv.at; if(k>256u<<10) k=256u<<10;
      if(!all && ((u32)(ticks-t)>=15 || usb_write_queued()>4u<<20)) return 1;
      e=vol_fill(sv.vol,sv.s,sv.at,f->data+sv.at,k); sv.at+=k; }
    if(e){ stop_saving(f); not_saved(f,e); continue; }
    struct ramfile *d=folder_of(f); sv.f=0;
    if(!d){ vol_abort(sv.vol,sv.s); not_saved(f,3); continue; }
    if((e=vol_finish(sv.vol,sv.s,&d->node,&f->node,fs_mtime(f)))) not_saved(f,e); else f->moving=0; }
}
static struct copy { int pid; u32 vol; void *s; u8 *buf; } copies[8];       /* CopyFile to a USB drive, under way (below) */
int fs_vol_unsaved(u32 vol){
  for(int i=0;i<8;i++) if(copies[i].pid && copies[i].vol==vol) return 1;
  for(int i=0;i<top;i++) if(files[i].vol==vol && files[i].used && (files[i].moving || (files[i].dirty && !files[i].refused))) return 1; return 0; }
static void copy_end(struct copy *c){ if(c->s) vol_abort(c->vol,c->s); heap_free(c->buf); *c=(struct copy){0}; }
static void copies_exit(int pid){ for(int i=0;i<8;i++) if(copies[i].pid==pid) copy_end(&copies[i]); }
int fs_unmount(u32 vol){                                                    /* pulled out: open files stay open, but reading them fails */
  int lost=0; if(sv.f && sv.vol==vol) stop_saving(sv.f);
  for(int i=0;i<8;i++) if(copies[i].pid && copies[i].vol==vol && copies[i].s){ lost++; vol_abort(vol,copies[i].s); copies[i].s=0; }
  for(int i=0;i<top;i++) if(files[i].used && files[i].vol==vol){ lost+=files[i].dirty && !files[i].isdir; if(!files[i].isdir) orphan_if_open(&files[i]); drop_data(&files[i]); files[i].used=0; }
  fs_gen++; return lost;
}
/* CopyFile to a USB drive, straight to it: as big as it likes, the caller waits as long as the drive takes, and the file is there once all of
   it is. Returns a Windows error code. */
static int copy_wait(void){ if(!cur || cur==&procs[0]) return 0; do idle_wait(); while(usb_write_queued()>2u<<20); return 1; }
static u32 copy_to_vol(const char *src, const char *dst){
  #define PIECE (512u<<10)
  struct copy *c=0; for(int i=0;i<8 && !c;i++) if(!copies[i].pid) c=&copies[i]; if(!c) return 8;
  struct ramfile *a=fs_find(src), *b=fs_find(dst), *d; char to[FS_PATH], par[FS_PATH]; fs_canon(dst,to,sizeof to); parent_of(to,par); d=find_canon(par);
  if(!a || a->isdir) return 2; if(!d || !d->isdir) return 3; if(b && !may_change(b)) return why;
  u64 size=a->size, mtime=fs_mtime(a); u32 e=0, vol=d->vol; if(!vol_writable(vol)) return 19;
  u8 *buf=heap_alloc(PIECE); if(!buf) return 8;
  void *s=vol_store(vol,size,&e); if(!s){ heap_free(buf); return e; }
  *c=(struct copy){cur? cur->pid : -1,vol,s,buf};
  for(u64 at=0;at<size && !e;at+=PIECE){
    u32 k= size-at>PIECE? PIECE : (u32)(size-at);
    if(at) copy_wait(); if(cur && cur!=&procs[0]) wait_disk(home(a)); if(!c->s){ e=1117; break; }      /* (pulled out) */
    a=fs_find(src); if(!a || a->isdir || a->size!=size || fs_mtime(a)!=mtime){ e=32; break; }                    /* changed meanwhile */
    if(a->data) memcpy(buf,a->data+at,k); else if(get_part(a,(u32)(at/512),data_sectors(k),buf)){ e=1117; break; }
    e=vol_fill(vol,s,at,buf,k); }
  if(!e && !(b=fs_find(dst)) && !(b=vol_new(to,0))) e=because(3);
  if(!e && b->isdir) e=5;
  if(e || !c->s){ copy_end(c); return e? e : 1117; }
  stop_saving(b); d=folder_of(b); c->s=0; copy_end(c);                                /* (vol_finish takes s) */
  if(!d){ vol_abort(vol,s); return 3; }
  if((e=vol_finish(vol,s,&d->node,&b->node,mtime))) return e;
  drop_data(b); b->size=size; b->dirty=0; b->refused=0; b->mtime=mtime; b->used_t=ticks; fs_gen++; return 0;
}
static void vol_wait(const char *path){                                     /* first, in a program's call that may have to read a folder: not while a stick is busy writing */
  char c[FS_PATH]; fs_canon(path,c,sizeof c); if(on_vol(c) && cur && cur!=&procs[0]) wait_disk(16);
}
static int read_only(const char *path){ char c[FS_PATH]; fs_canon(path,c,sizeof c); if(!on_vol(c)) return 0; const struct vol_drive *v=vol_drive(c[0]); if(v && vol_writable(v->id)) return 0; win32_set_last_error(v? 19 : 3); return 1; }      /* ERROR_WRITE_PROTECT, or no such drive */
static u32 attributes(const struct ramfile *f){ return f->isdir? 0x10 : f->vol && (!vol_writable(f->vol) || (f->node.flags&VNODE_READONLY))? 0x01 : 0x80; }

int fs_peek(struct ramfile *f, u64 pos, void *buf, u64 n){ return f->isdir || pos>f->size || n>f->size-pos? -1 : read_at(f,pos,buf,n); }      /* a piece of a file, without reading the rest of a big one */

/* ---- C stdio (msvcrt/ucrt) ---- */
static void *WINAPI c_fopen(const char *path, const char *mode){
  int w=mode[0]=='w'||mode[0]=='a'||(mode[0]&&mode[1]=='+')||(mode[1]&&mode[2]=='+');
  struct ramfile *f;
  if(mode[0]=='r') f=fs_find(path);
  else f=(mode[0]=='a')? (fs_find(path)?:fs_create(path)) : fs_create(path);
  if(!f) return NULL;
  return alloc_open(f,w,mode[0]=='a');
}
static int WINAPI c_fclose(void *fp){ if(!fs_is_file(fp)) return -1; close_kfile(fp); return 0; }
static u64 file_read(void *buf, u64 sz, u64 n, void *fp){
  if(!fs_is_file(fp)||!sz) return 0; struct kfile *k=fp;
  u64 want=sz*n, have=k->pos<k->f->size? k->f->size-k->pos : 0; if(want>have) want=have;
  if(want && read_at(k->f,k->pos,buf,want)){ win32_set_last_error(1117); return 0; } k->pos+=want; return want/sz;      /* ERROR_IO_DEVICE */
}
static u64 WINAPI c_fread(void *buf, u64 sz, u64 n, void *fp){ if(fs_is_file(fp) && ((struct kfile*)fp)->used) fs_prepare(((struct kfile*)fp)->f,0); return file_read(buf,sz,n,fp); }      /* (the program may have to wait here) */
static u64 WINAPI c_fwrite(const void *buf, u64 sz, u64 n, void *fp){
  if(!fs_is_file(fp)){ const char *b=buf; for(u64 i=0;i<sz*n;i++) kputc(b[i]); return n; }
  struct kfile *k=fp; if(!k->canwrite) return 0;
  if(k->append) k->pos=k->f->size;
  if(fs_write(k->f,k->pos,buf,sz*n)){ if(why) win32_set_last_error(why); return 0; } k->pos+=sz*n; return n;
}
static int WINAPI c_fseek(void *fp, i32 off, int whence){
  if(!fs_is_file(fp)) return -1; struct kfile *k=fp;
  i64 np= whence==SEEK_SET? off : whence==SEEK_CUR? (i64)k->pos+off : (i64)k->f->size+off;
  if(np<0) return -1; k->pos=np; return 0;
}
static i32 WINAPI c_ftell(void *fp){ return fs_is_file(fp)? (i32)((struct kfile*)fp)->pos : -1; }
static void WINAPI c_rewind(void *fp){ c_fseek(fp,0,SEEK_SET); }
static int WINAPI c_feof(void *fp){ if(!fs_is_file(fp)) return 0; struct kfile *k=fp; return k->pos>=k->f->size; }
static int WINAPI c_fgetc(void *fp){ u8 c; return c_fread(&c,1,1,fp)? c : -1; }
static char *WINAPI c_fgets(char *b, int n, void *fp){
  if(fs_is_file(fp)){
    int i=0; for(;i<n-1;){ int c=c_fgetc(fp); if(c<0) break; b[i++]=c; if(c=='\n') break; }
    if(!i) return NULL; b[i]=0; return b;
  }
  if(n<3) return 0; int r=kb_readline(b,n-1); int o=0;
  for(int i=0;i<r;i++) if(b[i]!='\r') b[o++]=b[i];       /* text mode: \r\n -> \n */
  b[o]=0; return b;
}
static int WINAPI c_fputs(const char *s, void *fp){ c_fwrite(s,1,strlen(s),fp); return 1; }
static int WINAPI c_fputc(int c, void *fp){ char ch=c; c_fwrite(&ch,1,1,fp); return c; }
static int WINAPI c_fprintf(void *fp, const char *f, ...){
  margs ap; __builtin_ms_va_start(ap,f); char tmp[1024]; int n=kvsnprintf(tmp,sizeof tmp,f,ap); __builtin_ms_va_end(ap);
  if(n>1023) n=1023; c_fwrite(tmp,1,n,fp); return n;
}
static int WINAPI c_fflush(void *fp){ (void)fp; return 0; }
static int WINAPI c_remove(const char *p){ struct ramfile *f=fs_find(p); if(!f||f->isdir) return -1; return fs_remove(p); }
static int WINAPI c_rename(const char *a, const char *b){ return fs_rename(a,b); }
static int WINAPI c__mkdir(const char *p){ return fs_mkdir(p); }
static int WINAPI c__rmdir(const char *p){ struct ramfile *f=fs_find(p); if(!f||!f->isdir) return -1; return fs_remove(p); }
static int WINAPI c__chdir(const char *p){ return fs_chdir(p); }
static char *WINAPI c__getcwd(char *b, int n){ char t[FS_PATH+3]; int k=fs_winpath(cur->cwd,t,sizeof t); if(!b||n<=k) return 0; memcpy(b,t,k+1); return b; }

/* ---- kernel32 file handles: 0x5000+i ---- */
#define H_FILE 0x5000
extern void win32_set_last_error(u32 e);
int fs_is_handle(u64 h){ return h>=H_FILE && h<H_FILE+MAXOPEN && opens[h-H_FILE].used; }
void fs_hseek(u64 h, u64 pos){ if(fs_is_handle(h)) opens[h-H_FILE].pos=pos; }        /* the position of an OVERLAPPED transfer */
void fs_hprepare(u64 h, int whole){ if(fs_is_handle(h)) fs_prepare(opens[h-H_FILE].f,whole); }        /* ReadFile and WriteFile, first of all: here the program may have to wait */
int fs_hread(u64 h, void *buf, u32 n, u32 *got){ struct kfile *k=&opens[h-H_FILE]; int some= n && k->pos<k->f->size && !k->f->isdir; u64 r=file_read(buf,1,n,k); if(got) *got=(u32)r; return r || !some; }   /* (nothing at the end is fine, nothing before it is an error) */
int fs_hwrite(u64 h, const void *buf, u32 n, u32 *wr){ u64 r=c_fwrite(buf,1,n,&opens[h-H_FILE]); if(wr) *wr=(u32)r; return r==n; }
int fs_hclose(u64 h){
  struct kfile *k=&opens[h-H_FILE]; if(--k->refs>0) return 1;                    /* a DuplicateHandle copy is still open */
  close_kfile(k); extern void iocp_forget(u64); iocp_forget(h); return 1;        /* (file handle numbers are reused) */
}
/* DuplicateHandle of a file: Windows makes a second handle to the same file object (shared position). Handle numbers are global here,
   so the copy is the same number with one more reference. Without it, Firefox duplicated a file, closed the original, and then found
   the copy invalid when passing it to a child process - and dropped the connection to that process. */
void fs_haddref(u64 h){ if(fs_is_handle(h)) opens[h-H_FILE].refs++; }
/* SetEndOfFile: the file ends at the current position. Growing allocates the exact size once (a large download is pre-sized this way instead of grown step by step). */
int fs_set_eof(u64 h){
  if(!fs_is_handle(h)) return 0; struct kfile *k=&opens[h-H_FILE]; struct ramfile *f=k->f; u64 pos=k->pos; if(f->vol && (!may_change(f) || (pos>f->size && !vol_room(f,pos)))){ win32_set_last_error(why); return 0; }
  if(pos && !fs_load(f)) return 0; stop_saving(f);
  if(pos>f->cap){ u8 *nd=heap_alloc(pos+64); if(!nd) return 0; if(f->size) memcpy(nd,f->data,f->size); drop_data(f); f->data=nd; f->cap=pos+64; f->heapd=1; }
  if(pos>f->size){ changed(f,f->size,pos); memset(f->data+f->size,0,pos-f->size); }
  f->size=pos; f->dirty=1; f->persist=!f->vol; touch(f); fs_gen++; return 1;
}
struct ramfile *fs_handle_file(u64 h){ return fs_is_handle(h)? opens[h-H_FILE].f : NULL; }
/* SetFileInformationByHandle: rename the file behind a handle (FileRenameInfo), size it (FileEndOfFileInfo).
   0 = done, else a Windows error code. A file deleted while open (an orphan) has no name to rename. */
int fs_handle_rename(u64 h, const char *dst, int replace){
  struct ramfile *f=fs_handle_file(h); if(!f) return 6; if(is_orphan(f)) return 2;
  char src[FS_PATH+1]; src[0]='/'; unsigned k=0; for(;f->name[k];k++) src[k+1]=f->name[k]; src[k+1]=0;
  struct ramfile *b=fs_find(dst); if(b==f) return 0;
  if(b){ if(!replace) return 183; if(b->isdir) return 5; fs_remove(dst); }
  return fs_rename(src,dst)? (int)because(3) : 0;
}
int fs_handle_setsize(u64 h, u64 size){
  if(!fs_is_handle(h)) return 6; struct kfile *k=&opens[h-H_FILE]; u64 pos=k->pos; k->pos=size; int ok=fs_set_eof(h); k->pos=pos; return ok? 0 : 8;
}
int fs_handle_delete(u64 h){                                                  /* FileDispositionInfo: deleted now; the open handles keep the data until closed */
  struct ramfile *f=fs_handle_file(h); if(!f) return 6; if(is_orphan(f)) return 0;
  char p[FS_PATH+1]; p[0]='/'; unsigned k=0; for(;f->name[k];k++) p[k+1]=f->name[k]; p[k+1]=0;
  return fs_remove(p)? 5 : 0;
}
int fs_file_write_at(struct ramfile *f, u64 pos, const void *d, u64 n){ int r=fs_write(f,pos,d,n); if(!r){ f->persist=1; f->dirty=1; fs_gen++; } return r; }
static u64 WINAPI k_CreateFileA(const char *name, u32 access, u32 share, void *sa, u32 disp, u32 fl, u64 tmpl){
  (void)share;(void)sa;(void)fl;(void)tmpl;
  { const char *l=name; for(const char *p=name;*p;p++) if(*p=='\\' || *p=='/') l=p+1; int d= !stricmp(l,"nul")? H_NUL : !stricmp(l,"conout$")? H_CONOUT : !stricmp(l,"conin$")? H_CONIN : 0;      /* devices: in every folder, as "\\.\NUL" too */
    if(d){ win32_set_last_error(0); return (u64)d; } }
  if(pipe_is_path(name)){ u64 ph=pipe_open_client(name); if(!ph) win32_set_last_error(2); return ph? ph : (u64)-1; }          /* \\\\.\\pipe\\name */
  { const char *p=name; if(p[0]=='\\' && p[1]=='\\' && (p[2]=='?' || p[2]=='.') && p[3]=='\\') p+=4; else if((p[0]=='/' || p[0]=='\\') && p[1] && p[2]==':') p++;      /* (/D:/x) */ if(p[0] && p[1]==':') p+=2;
    for(;*p;p++) if(*p==':'){ win32_set_last_error(123); return (u64)-1; } }   /* "file:stream" - no alternate data streams here, as on a FAT32 drive (ERROR_INVALID_NAME) */
  vol_wait(name); struct ramfile *f=fs_find(name); int w=(access&0x50000006)!=0, app=(access&0x50000006)==4;      /* GENERIC_WRITE, GENERIC_ALL, FILE_WRITE_DATA; FILE_APPEND_DATA alone: every write goes to the end (git's logs) */
  if((w || disp==1 || disp==2 || disp==5 || (disp==4 && !f)) && !(f && f->isdir) && read_only(name)) return (u64)-1;
  if(!f && name[0]){ char c[FS_PATH]; fs_canon(name,c,sizeof c); if(!*c) f=&rootdir; }
  if(f && f->isdir){                                                 /* a directory: only with FILE_FLAG_BACKUP_SEMANTICS (to query it) */
    if(!(fl&0x02000000) || disp==1 || disp==2){ win32_set_last_error(5); return (u64)-1; }
    struct kfile *k=alloc_open_any(f,0,0); if(!k) return (u64)-1; win32_set_last_error(0); return H_FILE+(k-opens);
  }
  int existed=f!=0;
  if(!f){ char c[FS_PATH], par[FS_PATH]; fs_canon(name,c,sizeof c); parent_of(c,par); if(!dir_canon_ok(par)){ win32_set_last_error(3); return (u64)-1; } }   /* ERROR_PATH_NOT_FOUND */
  switch(disp){
    case 1: if(f){ win32_set_last_error(80); return (u64)-1; } f=fs_create(name); break;       /* CREATE_NEW */
    case 2: f=fs_create(name); break;                                /* CREATE_ALWAYS */
    case 3: if(!f){ win32_set_last_error(2); return (u64)-1; } break;/* OPEN_EXISTING */
    case 4: if(!f) f=fs_create(name); break;                         /* OPEN_ALWAYS */
    case 5: if(!f){ win32_set_last_error(2); return (u64)-1; } if(f->vol) f=fs_create(name); else f->size=0; break;   /* TRUNCATE_EXISTING */
    default: win32_set_last_error(87); return (u64)-1;
  }
  if(!f){ win32_set_last_error(because(3)); return (u64)-1; }
  struct kfile *k=alloc_open(f,w,0); if(!k) return (u64)-1; k->append=app;
  win32_set_last_error(existed && (disp==2||disp==4)? 183 : 0);      /* ERROR_ALREADY_EXISTS still means success here */
  return H_FILE+(k-opens);
}
static u32 WINAPI k_GetFileSize(u64 h, u32 *hi){ if(!fs_is_handle(h)){ win32_set_last_error(6); return 0xFFFFFFFF; } u64 s=opens[h-H_FILE].f->isdir? 0 : opens[h-H_FILE].f->size; if(hi) *hi=(u32)(s>>32); return (u32)s; }
static int seek64(u64 h, i64 off, u32 how, u64 *np){                                  /* FILE_BEGIN 0, FILE_CURRENT 1, FILE_END 2 */
  h=std_target(h); if(h==H_NUL){ if(np) *np=0; return 1; }
  if(!fs_is_handle(h)){ win32_set_last_error(6); return 0; } struct kfile *k=&opens[h-H_FILE];
  i64 base= how==0? 0 : how==1? (i64)k->pos : how==2? (i64)k->f->size : -1; if(base<0){ win32_set_last_error(87); return 0; }
  i64 p=base+off; if(p<0){ win32_set_last_error(131); return 0; }                       /* ERROR_NEGATIVE_SEEK */
  k->pos=(u64)p; if(np) *np=(u64)p; win32_set_last_error(0); return 1;
}
static u32 WINAPI k_SetFilePointer(u64 h, i32 lo, i32 *hi, u32 how){
  i64 off= hi? (i64)(((u64)(u32)*hi<<32)|(u32)lo) : (i64)lo; u64 np;
  if(!seek64(h,off,how,&np)) return 0xFFFFFFFF; if(hi) *hi=(i32)(np>>32); return (u32)np;
}
static int WINAPI k_SetFilePointerEx(u64 h, i64 off, u64 *np, u32 how){ return seek64(h,off,how,np); }
static int WINAPI k_GetFileSizeEx(u64 h, u64 *sz){ h=std_target(h); if(!fs_is_handle(h)){ win32_set_last_error(6); return 0; } *sz=opens[h-H_FILE].f->isdir? 0 : opens[h-H_FILE].f->size; return 1; }
static u32 WINAPI k_GetFileAttributesA(const char *p){
  vol_wait(p); char c[FS_PATH]; fs_canon(p,c,sizeof c); if(!*c) return 0x10;
  struct ramfile *f=find_canon(c); if(!f && !stricmp(c,"Willows/System32/cmd.exe")) return 0x20;      /* (%COMSPEC%: CreateProcess has the Terminal stand in for it, but programs look first) */
  if(!f){ win32_set_last_error(2); return 0xFFFFFFFF; } return attributes(f);
}
static int WINAPI k_DeleteFileA(const char *p){ if(read_only(p)) return 0; struct ramfile *f=fs_find(p); if(!f){ win32_set_last_error(2); return 0; } if(f->isdir){ win32_set_last_error(5); return 0; } if(fs_remove(p)){ win32_set_last_error(because(5)); return 0; } return 1; }
static void WINAPI k_WillowsFsBatch(int on){            /* Willows extension: 1 = postpone disk saves, 0 = save once now */
  if(on){ fs_batch++; return; }
  if(fs_batch && --fs_batch==0 && fs_batch_pending){ fs_batch_pending=0; fs_sync_soon(); }
}
static int WINAPI k_CreateDirectoryA(const char *p, void *sa){ (void)sa; if(fs_find(p)){ win32_set_last_error(183); return 0; } if(read_only(p)) return 0; if(fs_mkdir(p)){ win32_set_last_error(because(3)); return 0; } win32_set_last_error(0); return 1; }
static int WINAPI k_RemoveDirectoryA(const char *p){ if(read_only(p)) return 0; struct ramfile *f=fs_find(p); if(!f||!f->isdir){ win32_set_last_error(3); return 0; } if(fs_remove(p)){ win32_set_last_error(because(145)); return 0; } return 1; }

/* directory listing */
static int glob_ci(const char *p, const char *s){
  if(!*p) return !*s;
  if(*p=='*') return glob_ci(p+1,s) || (*s && glob_ci(p,s+1));
  if(!*s) return 0; u32 x=u8next(&p), y=u8next(&s); return (x=='?' || ch_lower(x)==ch_lower(y)) && glob_ci(p,s);
}
/* Directory listings. As on Windows, a folder other than the drive root lists "." and ".." first, so an empty folder is a
   successful listing, not an error (Firefox's storage code treats a failed listing of its empty storage\temporary as fatal). */
#define MAXFIND FINDS
#define H_FIND 0x5800
static void find_end(int h){ if(finds[h].used){ finds[h].used=0; heap_free(finds[h].list); finds[h].list=0; } }
static int find_fill(int h, u8 *fd){
  memset(fd,0,320);
  if(finds[h].dots){ int two= finds[h].dots==2; finds[h].dots--; *(u32*)fd=0x10; fd[44]='.'; if(two) fd[45]='.'; return 1; }   /* "." then ".." */
  if(finds[h].next>=finds[h].n) return 0;
  struct ramfile *f=finds[h].list[finds[h].next++];
  *(u32*)fd=attributes(f); *(u32*)(fd+28)=(u32)(f->size>>32); *(u32*)(fd+32)=(u32)f->size;
  u64 t=fs_mtime(f); memcpy(fd+4,&t,8); memcpy(fd+12,&t,8); memcpy(fd+20,&t,8);       /* creation, access, write time */
  const char *lf=fs_leaf(f); unsigned n=0; while(lf[n] && n<259){ fd[44+n]=lf[n]; n++; } fd[44+n]=0; return 1;
}
/* NtQueryDirectoryFile: many names at once from an open folder (Git reads its folders this way). The handle's position counts the names given out. */
static u32 WINAPI n_NtQueryDirectoryFile(u64 h, u64 ev, void *apc, void *actx, u64 *iosb, u8 *buf, u32 len, u32 cls, int single, const u16 *mask, int restart){
  (void)ev;(void)apc;(void)actx; int at= cls==1? 64 : cls==2? 68 : cls==3? 94 : cls==12? 12 : cls==37? 104 : cls==38? 80 : 0;      /* where the name is */
  if(!at) return 0xC0000003; if(!fs_is_handle(h)) return 0xC0000008; struct kfile *k=&opens[h-H_FILE]; if(!k->f->isdir) return 0xC000000D;
  char leaf[260]="*"; if(mask && mask[0] && *(const u16*const*)(mask+4)){ const u16 *m=*(const u16*const*)(mask+4); int n=mask[0]/2; u16nto8(m,n,leaf,sizeof leaf); if(!strcmp(leaf,"*.*")) leaf[1]=0; }
  char dir[FS_PATH+2]; ksnprintf(dir,sizeof dir,"%s%s",k->f->name[0] && k->f->name[1]==':'? "" : "/",k->f->name); if(restart) k->pos=0;
  vol_wait(dir); struct ramfile **all=heap_alloc(MAXFILES*sizeof *all); if(!all) return 0xC0000017;
  int cnt=fs_list(dir,all,MAXFILES), dots= k->f->name[0]? 2 : 0; u32 o=0, last=0, r=0; int got=0;
  for(;k->pos<(u64)(cnt+dots);k->pos++){
    struct ramfile *f= k->pos<(u64)dots? k->f : all[k->pos-(u64)dots]; const char *nm= k->pos<(u64)dots? (k->pos? ".." : ".") : fs_leaf(f); if(!glob_ci(leaf,nm)) continue;
    u16 wn[FS_PATH+1]; u32 n=(u32)u8to16(nm,wn,FS_PATH+1), start= got? (o+7)&~7u : 0; if(start+(u32)at+2*n>len){ if(!got) r=0x80000005; break; }              /* STATUS_BUFFER_OVERFLOW: not even one fits */
    u8 *e=buf+start; memset(e,0,(u64)at); if(got) *(u32*)(buf+last)=start-last;
    if(cls==12) *(u32*)(e+8)=2*n;
    else { u64 t=fs_mtime(f), sz= f->isdir? 0 : f->size; for(int i=8;i<40;i+=8) *(u64*)(e+i)=t; *(u64*)(e+40)=sz; *(u64*)(e+48)=(sz+4095)&~4095ull; *(u32*)(e+56)= f->isdir? 0x10 : 0x20|(attributes(f)&1); *(u32*)(e+60)=2*n;
      if(cls>=37) *(u64*)(e+at-8)=(u64)(f-files)+1; }
    memcpy(e+at,wn,2*n);
    last=start; o=start+(u32)at+2*n; got++; if(single){ k->pos++; break; }
  }
  heap_free(all); if(!got && !r) r=0x80000006;                                 /* STATUS_NO_MORE_FILES */
  if(iosb){ iosb[0]=r; iosb[1]=o; } return r;
}
static u64 WINAPI k_FindFirstFileA(const char *pat, u8 *fd){
  vol_wait(pat);
  for(int i=0;i<MAXFIND;i++) if(!finds[i].used){
    char dirp[520]; unsigned k=0; int cut=-1; for(;pat[k];k++) if(pat[k]=='/'||pat[k]=='\\') cut=(int)k;
    if(cut>=(int)sizeof dirp){ win32_set_last_error(206); return (u64)-1; }                       /* ERROR_FILENAME_EXCED_RANGE */
    if(cut>=0){ memcpy(dirp,pat,cut); dirp[cut]=0; if(cut==0){ dirp[0]='/'; dirp[1]=0; } } else { dirp[0]='.'; dirp[1]=0; }
    if(!fs_isdir(dirp)){ win32_set_last_error(3); return (u64)-1; }                               /* ERROR_PATH_NOT_FOUND */
    const char *lp= cut>=0? pat+cut+1 : pat; char leaf[260]; unsigned n=0; while(lp[n] && n<259){ leaf[n]=lp[n]; n++; } leaf[n]=0;
    if(!n || !strcmp(leaf,"*.*")){ leaf[0]='*'; leaf[1]=0; }
    char canon[FS_PATH]; fs_canon(dirp,canon,sizeof canon);
    static struct ramfile *all[MAXFILES]; int cnt=fs_list(dirp,all,MAXFILES), m=0;
    for(int j=0;j<cnt;j++) if(glob_ci(leaf,fs_leaf(all[j]))) all[m++]=all[j];
    struct ramfile **list=heap_alloc((u64)(m+1)*sizeof *list); if(!list){ win32_set_last_error(8); return (u64)-1; }
    memcpy(list,all,(u64)m*sizeof *list); finds[i].list=list; finds[i].n=m; finds[i].used=1; finds[i].next=0;
    finds[i].dots= (canon[0] && !(on_vol(canon) && !canon[2]) && glob_ci(leaf,"."))? 2 : 0;   /* the root has no "." and ".." */
    if(find_fill(i,fd)) return H_FIND+i; find_end(i); win32_set_last_error(2); return (u64)-1;  /* nothing matches: ERROR_FILE_NOT_FOUND */
  }
  win32_set_last_error(4); return (u64)-1;
}
static int WINAPI k_FindNextFileA(u64 h, u8 *fd){ if(h<H_FIND||h>=H_FIND+MAXFIND||!finds[h-H_FIND].used) return 0; if(find_fill((int)(h-H_FIND),fd)) return 1; win32_set_last_error(18); return 0; }
static int WINAPI k_FindClose(u64 h){ if(h>=H_FIND&&h<H_FIND+MAXFIND) find_end((int)(h-H_FIND)); return 1; }
static int WINAPI k_CopyFileA(const char *src, const char *dst, int failIfExists){
  vol_wait(src); if(read_only(dst)) return 0;
  struct ramfile *a=fs_find(src); if(!a||a->isdir){ win32_set_last_error(2); return 0; }
  if(a->vol && disk_ok){ u64 used, total; char c[FS_PATH]; fs_canon(dst,c,sizeof c); fs_disk_usage(&used,&total);      /* from a USB drive: it must fit, or nothing more is saved at all (fs_sync) */
    if(strncmp_ci(c,"temp/",5) && (a->size>total/2 || used+a->size+(1u<<20)>total)){ win32_set_last_error(112); return 0; } }            /* ERROR_DISK_FULL */
  struct ramfile *ex=fs_find(dst); if(ex && (failIfExists||ex->isdir)){ win32_set_last_error(80); return 0; }
  if(a==ex){ win32_set_last_error(32); return 0; }                               /* ERROR_SHARING_VIOLATION: onto itself */
  { char c[FS_PATH]; fs_canon(dst,c,sizeof c); if(on_vol(c)){ u32 e=copy_to_vol(src,dst); win32_set_last_error(e); return !e; } }
  if(a->vol && !a->data){ want_memory(a->size); if(!(a=fs_find(src)) || a->isdir){ win32_set_last_error(2); return 0; } }
  fs_prepare(a,1); if(!(a=fs_find(src)) || a->isdir){ win32_set_last_error(2); return 0; }
  if(!fs_load(a)){ win32_set_last_error(a->size>mm_free()? 8 : 1117); return 0; }
  u8 *data=a->data; u64 size=a->size;
  struct ramfile *b=fs_create(dst); if(!b){ win32_set_last_error(3); return 0; } b->size=0;
  if(a->vol && a->heapd && !a->pin && !a->dirty && !a->moving && !fmap_borrows(data)){                       /* it was only read for this: the copy takes the memory over (a film must not need room twice) */
    drop_data(b); b->data=data; b->size=size; b->cap=a->cap; b->heapd=1; b->part=0; a->data=0; a->cap=0; a->heapd=0; b->dirty=1; fs_sync_soon(); return 1; }
  if(size && fs_write(b,0,data,size)){ win32_set_last_error(8); return 0; } b->persist=1; b->dirty=1; fs_sync_soon(); return 1;
}
/* A file moves to another drive: a copy, and the old one goes once the copy is on the drive for good */
static int move_across(const char *src, const char *dst){
  if(!k_CopyFileA(src,dst,0)) return 0;
  struct ramfile *b=fs_find(dst); u32 vol= b? b->vol : 0, t=ticks;
  while(vol && !vol_settled(vol) && cur && cur!=&procs[0] && (u32)(ticks-t)<120000) idle_wait();
  if(!(b=fs_find(dst)) || b->vol!=vol || (vol && !vol_settled(vol))){ win32_set_last_error(1117); return 0; }
  if(fs_remove(src)){ win32_set_last_error(because(5)); return 0; } return 1;
}
static char drive_letter(const char *p){ char c[FS_PATH]; fs_canon(p,c,sizeof c); return on_vol(c)? c[0] : 'C'; }
static int WINAPI k_MoveFileA(const char *src, const char *dst){
  if(read_only(src) || read_only(dst)) return 0;
  if(!fs_find(src)){ win32_set_last_error(2); return 0; } if(fs_find(dst)){ win32_set_last_error(183); return 0; }
  if(fs_rename(src,dst)){ struct ramfile *a=fs_find(src); if(why==17 && a && !a->isdir) return move_across(src,dst); win32_set_last_error(because(3)); return 0; } return 1;
}
static int move_trace(void){ struct ramfile *f=fs_find("/System/apitrace.cfg"); return f && !f->isdir; }
static int WINAPI k_MoveFileExA(const char *src, const char *dst, u32 fl){                 /* MOVEFILE_REPLACE_EXISTING (1): an existing file at dst is replaced */
  if(!dst){ return fs_remove(src)? (win32_set_last_error(2),0) : 1; }                     /* (a NULL target deletes, as with MOVEFILE_DELAY_UNTIL_REBOOT) */
  struct ramfile *a=fs_find(src), *b=fs_find(dst);
  if(a && b && a!=b && (fl&1)){ if(b->isdir){ win32_set_last_error(5); return 0; } if(read_only(src) || read_only(dst)) return 0;
    if(drive_letter(src)!=drive_letter(dst) && !a->isdir) return move_across(src,dst);                  /* (the old one is replaced by the copy, not deleted before there is one) */
    if(fs_remove(dst)){ win32_set_last_error(because(5)); return 0; } }
  int r=k_MoveFileA(src,dst);
  if(move_trace()) kdbg("  [file] MoveFileEx(%s, %s, %x) = %d (error %u)\n",src,dst,fl,r,win32_get_last_error());
  return r;
}
static u32 WINAPI k_GetCurrentDirectoryA(u32 n, char *b){
  char t[FS_PATH+3]; int k=fs_winpath(cur->cwd,t,sizeof t);
  if(n<=(u32)k) return k+1; memcpy(b,t,k+1); return k;
}
static int WINAPI k_SetCurrentDirectoryA(const char *p){ if(fs_chdir(p)){ win32_set_last_error(2); return 0; } return 1; }
static u32 WINAPI k_GetFullPathNameA(const char *p, u32 n, char *b, char **filepart){
  char c[FS_PATH]; fs_canon(p,c,sizeof c); if(bad_path(c)){ win32_set_last_error(206); return 0; }                    /* ERROR_FILENAME_EXCED_RANGE */
  char t[FS_PATH+3]; int k=fs_winpath(c,t,sizeof t), lp=k; while(lp>0 && t[lp-1]!='\\') lp--;
  if(n<=(u32)k) return k+1; memcpy(b,t,k+1); if(filepart) *filepart=b+lp; return k;
}

#define C(n) {"msvcrt", #n, c_##n}
const struct export fs_exports[]={
  C(fopen), C(fclose), C(fread), C(fwrite), C(fseek), C(ftell), C(rewind), C(feof), C(fgetc), C(fgets), C(fputs), C(fputc),
  C(fprintf), C(fflush), C(remove), C(rename), C(_mkdir), C(_rmdir), C(_chdir), C(_getcwd),
  {"msvcrt","getc",c_fgetc}, {"msvcrt","putc",c_fputc},
  {"kernel32","CreateFileA",k_CreateFileA}, {"kernel32","GetFileSize",k_GetFileSize}, {"kernel32","SetFilePointer",k_SetFilePointer},
  {"kernel32","SetFilePointerEx",k_SetFilePointerEx}, {"kernel32","GetFileSizeEx",k_GetFileSizeEx},
  {"kernel32","GetFileAttributesA",k_GetFileAttributesA}, {"kernel32","DeleteFileA",k_DeleteFileA},
  {"kernel32","WillowsFsBatch",k_WillowsFsBatch}, {"kernel32","CreateDirectoryA",k_CreateDirectoryA}, {"kernel32","RemoveDirectoryA",k_RemoveDirectoryA},
  {"ntdll","NtQueryDirectoryFile",n_NtQueryDirectoryFile}, {"ntdll","ZwQueryDirectoryFile",n_NtQueryDirectoryFile},
  {"kernel32","FindFirstFileA",k_FindFirstFileA}, {"kernel32","FindNextFileA",k_FindNextFileA}, {"kernel32","FindClose",k_FindClose},
  {"kernel32","CopyFileA",k_CopyFileA}, {"kernel32","MoveFileA",k_MoveFileA}, {"kernel32","MoveFileExA",k_MoveFileExA},
  {"kernel32","GetCurrentDirectoryA",k_GetCurrentDirectoryA}, {"kernel32","SetCurrentDirectoryA",k_SetCurrentDirectoryA},
  {"kernel32","GetFullPathNameA",k_GetFullPathNameA},
};
const unsigned fs_nexports=sizeof fs_exports/sizeof *fs_exports;
