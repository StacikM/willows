/* Host test of the file system (src/fs.c) on a small pretend disk: files are read when needed, leave memory when unused, and records are
   moved together when the disk is nearly full - all of which could lose files if it went wrong. Thousands of random changes are made,
   with "reboots" in between; some of those are power cuts in the middle of a save, and some writes fail. After each reboot every file
   is compared with a copy the test kept. Run by TESTS.sh, or:
     gcc -g -O1 -w -fsanitize=address,undefined -fno-sanitize=alignment -o build/dev/disktest tools/dev/disktest.c && build/dev/disktest [SEED [ROUNDS]]   (VERBOSE=1: the log) */
#include "../../src/kernel.h"
int printf(const char *, ...); int putchar(int); void *calloc(unsigned long, unsigned long); void free(void *); char *getenv(const char *); int atoi(const char *); void exit(int);

/* ---------- the kernel around fs.c ---------- */
volatile u32 ticks=1000; struct proc procs[MAXPROC]; struct proc *cur=&procs[0]; static int verbose, short_of_ram;
void *heap_alloc(u64 n){ u64 *p=calloc(1,n+16); *p=n; return p+2; }
void *heap_alloc_kernel(u64 n){ u64 *p=calloc(1,n+16); *p=n; return p+2; }
u64 std_target(u64 h){ return h; }
void heap_free(void *p){ if(p) free((u64*)p-2); }
u64 mm_free(void){ return short_of_ram? 1 : 30; } u64 mm_total(void){ return 100; }
/* the kernel's own text functions (names are UTF-8), but the host's memcpy and the like, which the address sanitizer watches */
#define memcpy k_memcpy
#define memmove k_memmove
#define memset k_memset
#define memcmp k_memcmp
#define strlen k_strlen
#define strcmp k_strcmp
#include "../../src/string.c"
#undef memcpy
#undef memmove
#undef memset
#undef memcmp
#undef strlen
#undef strcmp
u64 time_now(void){ return 1800000000ull+ticks/1000; }
static void out(const char *f, margs ap){ for(;*f;f++){ if(*f!='%'){ putchar(*f); continue; } while(f[1]>='0'&&f[1]<='9') f++; switch(*++f){
  case 's': printf("%s",__builtin_va_arg(ap,char*)); break; case 'x': printf("%x",__builtin_va_arg(ap,u32)); break; default: printf("%d",__builtin_va_arg(ap,int)); } } }
void WINAPI kdbg(const char *f, ...){ if(!verbose) return; margs a; __builtin_ms_va_start(a,f); out(f,a); __builtin_ms_va_end(a); }
void WINAPI kprintf(const char *f, ...){ if(!verbose) return; margs a; __builtin_ms_va_start(a,f); out(f,a); __builtin_ms_va_end(a); }
int WINAPI kvsnprintf(char *b, u32 n, const char *f, margs ap){ b[0]=0; return 0; } int WINAPI ksnprintf(char *b, u32 n, const char *f, ...){ b[0]=0; return 0; }
void kputc(char c){} int kb_readline(char *b, int n){ return 0; } void splash_step(const char *t, int p){}
static u32 last_err; void win32_set_last_error(u32 e){ last_err=e; } u32 win32_get_last_error(void){ return last_err; }
int fmap_borrows(const void *d){ return 0; } int fmap_adopt(const void *d){ return 0; } void iocp_forget(u64 h){}
int pipe_is_path(const char *n){ return 0; } u64 pipe_open_client(const char *n){ return 0; }
void ahci_init(void){}
/* no USB drives here (usbtest tests them in a VM) */
const struct vol_drive *vol_drive(int letter){ return 0; } int vol_read(u32 id, const struct vnode *f, u64 pos, void *buf, u64 n){ return -1; }
int vol_list(u32 id, const struct vnode *dir, void *ctx, void (*each)(void*,const char*,int,u64,u64,const struct vnode*)){ return 0; }
u32 usb_write_queued(void){ return 0; }
int vol_writable(u32 id){ return 0; } u64 vol_free(u32 id){ return 0; } u64 vol_max(u32 id){ return 0; } int vol_settled(u32 id){ return 1; } void vol_trouble(u32 id, const char *file, u32 err){}
u32 vol_create(u32 id, const struct vnode *above, struct vnode *dir, const char *name, int folder, u64 time, struct vnode *out){ return 19; }
u32 vol_remove(u32 id, const struct vnode *dir, const struct vnode *f, int folder){ return 19; }
u32 vol_rename(u32 id, const struct vnode *from, struct vnode *f, const struct vnode *above, struct vnode *to, const char *name){ return 19; }
void *vol_store(u32 id, u64 size, u32 *err){ *err=19; return 0; } u32 vol_fill(u32 id, void *s, u64 pos, const void *buf, u64 n){ return 19; }
u32 vol_finish(u32 id, void *s, const struct vnode *dir, struct vnode *f, u64 time){ return 19; } void vol_abort(u32 id, void *s){}

static u32 rnd(u32 n);
/* ---------- the disk: only the saved-data area really exists ---------- */
#define ROOM 100000u
static u8 D[ROOM*512]; static u32 area=3000;                              /* sectors files may use */
static int cut=-1, dead, failed, fail_in=-1; static u64 nwrites, nreads;   /* cut: the power goes after that many more sectors; fail_in: that write is lost */
int disk_next(int d){ return d<0? 1 : -1; } const char *disk_name(int d){ return "pretend disk"; } u64 disk_sectors(int d){ return DATA_LBA+DATA_SECTORS; }
int disk_info(int d, struct disk_info *o){ memset(o,0,sizeof *o); return 1; }
u32 disk_queued(int d){ return 0; } int disk_busy(int d){ return 0; } int disk_ready(int d){ return rnd(3)==0; } void disk_drain(void){} int disk_write_failed(int d){ int r=failed; failed=0; return r; }
int disk_read(int d, u32 lba, u32 n, void *b){ nreads++;
  if(lba<DATA_LBA){ u8 *m=b; memset(b,0,n*512ull); if(!lba){ m[510]=0x55; m[511]=0xAA; m[450]=0x83; *(u32*)(m+454)=2048; *(u32*)(m+458)=1000; *(u32*)(m+0x1B8)=0x574C5753; } return 0; }
  if((u64)lba-DATA_LBA+n>ROOM){ printf("FAIL: read outside the area: sector %u, %u of them\n",lba,n); exit(1); }
  memcpy(b,D+(u64)(lba-DATA_LBA)*512,n*512ull); return 0; }
int disk_write(int d, u32 lba, u32 n, const void *b){ nwrites++;
  if(lba<DATA_LBA || (u64)lba-DATA_LBA+n>area){ printf("FAIL: write outside the area: sector %u, %u of them\n",lba,n); exit(1); }
  if(fail_in>=0 && !fail_in--){ failed=1; return 0; }
  for(u32 i=0;i<n;i++){ if(cut>=0 && !cut--){ dead=1; } if(dead){ cut=-1; return 0; } memcpy(D+(u64)(lba+i-DATA_LBA)*512,(const u8*)b+i*512ull,512); }
  return 0; }
static void meddle(void);
void idle_wait(void){ ticks+=3; meddle(); }
#include "../../src/fs.c"

/* ---------- what the files should contain ---------- */
#define NF 30
struct model { int there, sure, had, full; u32 n; u8 *d; } M_[NF];                    /* sure: it is saved like this, so a power cut must not change it; had: some version of it is saved, so one must be found; full: there was no room for the newest */
static u32 rng=1; static u32 rnd(u32 n){ rng^=rng<<13; rng^=rng>>17; rng^=rng<<5; return n? rng%n : rng; }
static int fails, reboots, no_room, forgotten, checked, lost;
/* "/Documents/f07", or "/Documents/lllll...f07": names around the 127 characters that fit in a record's first part, up to the longest there
   may be. They differ only at the very end, so that cutting one short mixes files up. Every third one is Russian (a letter is two bytes, and
   may be half in one part of the record and half in the other). */
#define NMAX 300
static void nm_len(int i, int len, char *p){ const char *b="/Documents/"; int k=0; for(;b[k];k++) p[k]=b[k]; if(i%3==1) while(k+2<=len+1-3){ p[k++]='\xD0'; p[k++]='\xB6'; } while(k<len+1-3) p[k++]='l'; p[k++]='f'; p[k++]=(char)('0'+i/10); p[k++]=(char)('0'+i%10); p[k]=0; }
static void nm(int i, char *p){ static const int len[7]={13,126,127,128,129,200,FS_PATH-1}; nm_len(i,len[i%7],p); }
static void fail_(int i, const char *w, u32 a, u32 b){ if(fails++<20) printf("FAIL: file %d: %s (%u, %u) after %d reboots\n",i,w,a,b,reboots); }
static void set(int i, u32 n){ u8 *d=calloc(1,n+1); if(M_[i].d) memcpy(d,M_[i].d,n<M_[i].n? n : M_[i].n); free(M_[i].d); M_[i].d=d; M_[i].n=n; M_[i].there=1; M_[i].sure=0; }
static u64 open_(int i, u32 disp){ char p[NMAX]; nm(i,p); return k_CreateFileA(p,0xC0000000u,0,0,disp,0,0); }
static int target=-1; static void meddle(void){ if(target>=0 && !rnd(6)){ char p[NMAX]; nm(target,p); fs_remove(p); M_[target].there=0; M_[target].sure=M_[target].had=0; target=-1; } }
static u32 total_(void){ u32 t=40; for(int i=0;i<NF;i++) if(M_[i].there) t+=2+M_[i].n/512; return t; }
static u32 size_(void){ u32 k=rnd(10); return k<5? rnd(3000) : k<8? rnd(40000) : k<9? rnd(area*60) : rnd(area*20); }
static void check(int i){                                                 /* what a program reads, in pieces */
  static u8 b[70000]; u64 h=open_(i,3); if(h==~0ull){ if(M_[i].there) fail_(i,"is missing",M_[i].n,0); return; }
  checked++; if(!M_[i].there){ fail_(i,"should not exist",0,0); fs_hclose(h); return; }
  u32 sz=k_GetFileSize(h,0); if(sz!=M_[i].n){ fail_(i,"wrong size",sz,M_[i].n); fs_hclose(h); return; }
  u32 at= sz>1u<<20? rnd(sz) : 0; fs_hseek(h,at); for(int k=0;k<40;k++){ u32 want=1+rnd(sizeof b), got=0; if(!fs_hread(h,b,want,&got)) fail_(i,"read error",at,want); if(!got) break; if(memcmp(b,M_[i].d+at,got)){ fail_(i,"wrong bytes",at,got); break; } at+=got; }
  fs_hclose(h); }
static void change(void){
  int i=(int)rnd(NF); char p[NMAX], q[NMAX]; nm(i,p); u32 k=rnd(12), n=size_(); static u8 b[4u<<20];
  if(!M_[i].there){ if(total_()+n/512+2>area*93/100) return; }
  else if(k<3){ if(k_DeleteFileA(p)!=1) fail_(i,"cannot delete",0,0); M_[i].there=0; M_[i].sure=M_[i].had=0; return; }
  else if(k==3){ int j=(int)rnd(NF); if(M_[j].there) return; nm(j,q); if(fs_rename(p,q)) fail_(i,"cannot rename",j,0); int s=M_[i].sure; free(M_[j].d); M_[j]=M_[i]; M_[i].d=0; M_[i].there=0; M_[i].sure=M_[j].sure=M_[i].had=M_[j].had=0; return; }
  else if(k==4){ int j=(int)rnd(NF); if(j==i || total_()+M_[i].n/512+2>area*93/100) return; nm(j,q); if(!k_CopyFileA(p,q,0)) fail_(i,"cannot copy",j,last_err); u32 z=M_[i].n; set(j,z); memcpy(M_[j].d,M_[i].d,z); return; }
  else if(k==5){ nm(i,p); if(fs_rename(p,"/Temp/x")) return; fs_service(); if(rnd(2)){ ticks+=3000; fs_service(); ticks+=70000; fs_service(); } if(fs_rename("/Temp/x",p)) fail_(i,"cannot move back from Temp",0,0); M_[i].sure=M_[i].had=0; return; }
  u64 h=open_(i,k==6 && M_[i].there? 5 : 4); if(h==~0ull){ fail_(i,"cannot open",last_err,0); return; }
  if(k==6 || !M_[i].there) set(i,0);
  if(k==7){ u32 s=rnd(M_[i].n+1); fs_hseek(h,s); if(!fs_set_eof(h)) fail_(i,"cannot shorten",s,0); set(i,s); fs_hclose(h); return; }
  u32 at= k<9? rnd(M_[i].n+1) : M_[i].n+rnd(2000), w=1+(k<10? n%30000 : n); if(at+w>M_[i].n && total_()+(at+w-M_[i].n)/512+2>area*93/100){ fs_hclose(h); return; }
  for(u32 z=0;z<w;z++) b[z]=(u8)(rnd(0)>>8);
  u32 wr=0; fs_hseek(h,at); if(!fs_hwrite(h,b,w,&wr) || wr!=w) fail_(i,"cannot write",at,w);
  if(at+w>M_[i].n) set(i,at+w); memcpy(M_[i].d+at,b,w); M_[i].sure=0;
  if(!rnd(8)){ if(k_DeleteFileA(p)!=1) fail_(i,"cannot delete while open",0,0); fs_hseek(h,at); memset(b,0,w); if(!fs_hread(h,b,w,&wr) || wr!=w || memcmp(b,M_[i].d+at,w)) fail_(i,"deleted but open: wrong bytes",at,w); M_[i].there=M_[i].had=0; }
  fs_hclose(h); }
static void now_sure(void){                                               /* what fs.c says it has saved */
  if(dead || failed) return;
  for(int i=0;i<NF;i++){ char p[NMAX]; nm(i,p); struct ramfile *f=fs_find(p); M_[i].sure= !f || !f->dirty; if(M_[i].sure) M_[i].had= f!=0; M_[i].full= f && f->dirty; if(M_[i].full) no_room++; if(f && !f->data && f->size) forgotten++; } }
static void parse(void){                                                  /* the disk must always be a row of good records */
  u32 end=*(u32*)(D+12), at=1; if(!*(u32*)D) return;
  while(at<end){ u8 *h=D+at*512ull; if(h[128]>2 && h[128]!=4){ fail_(-1,"the disk has a bad record at",at,h[128]); return; } u64 a=*(u64*)(h+144); at+=1+(u32)a; }
  if(at!=end) fail_(-1,"the records do not end where the header says",at,end); }
static void reboot(void){
  parse(); for(int i=0;i<top;i++) if(files[i].used) drop_data(&files[i]);
  memset(files,0,sizeof files); memset(opens,0,sizeof opens); memset(lay,0,sizeof lay); memset(tombs,0,sizeof tombs); top=ntomb=nlay=lay_ok=0; lay_end=0; tomb_saved=-1; tomb_gen=0; hdr_n=-1; hdr_end=0;
  save_wanted=save_more=held=0; rc_n=scan_n=0; int was=dead; dead=0; cut=-1; fail_in=-1; failed=0; disk_ok=0; data_max=DATA_SECTORS; reboots++;
  fs_init(); fs_add("System/boot.txt","boot file",9); if(!fs_load_disk("")) { printf("FAIL: the disk is not accepted after %d reboots\n",reboots); exit(1); } data_max=area;
  for(int i=0;i<NF;i++){ if(M_[i].sure || (!was && !M_[i].full)){ check(i); continue; }      /* (after a power cut, what was not saved yet may be old or new; it is taken as it is) */
    char p[NMAX]; nm(i,p); struct ramfile *f=fs_find(p); M_[i].there=0; if(!f){ if(M_[i].had){ if(was){ lost++; kdbg("LOST: file %d\n",i); } else fail_(i,"there was no room for the new version, and the old one is gone",0,0); } M_[i].had=0; continue; } if(!fs_load(f)){ fail_(i,"cannot be loaded",0,0); continue; } free(M_[i].d); M_[i].d=0; M_[i].n=0; set(i,(u32)f->size); if(f->size) memcpy(M_[i].d,f->data,f->size); }
}
static void settle_(void){ for(int k=0;k<200;k++){ ticks+=2100; fs_service(); if(!save_wanted && !save_more) break; } fs_flush(); }
int main(int argc, char **argv){
  verbose=getenv("VERBOSE")!=0; if(argc>1) rng=(u32)atoi(argv[1])*2654435761u|1; int rounds= argc>2? atoi(argv[2]) : 400; procs[1].used=1; procs[1].pid=1;
  data_max=area; fs_init(); reboot();
  for(int r=0;r<rounds && !fails;r++){
    short_of_ram=(int)rnd(2);
    int end=(int)rnd(10), at=(int)rnd(60);                                /* 0-3: the power goes; 4: a write fails; else an ordinary shutdown */
    for(int s=0;s<60 && !dead;s++){
      if(s==at && end<4) cut=(int)rnd(rnd(3)? 400 : 6000); if(s==at && end==4) fail_in=(int)rnd(20);
      change(); if(dead) break; ticks+=rnd(900); fs_service();
      if(!rnd(5)){ settle_(); now_sure(); ticks+=61000; fs_service(); now_sure(); }
      if(!rnd(10) && !dead) check((int)rnd(NF));
      if(!rnd(20) && !dead){ int i=(int)rnd(NF); char p[NMAX]; nm(i,p); struct ramfile *f=fs_find(p); if(f && f->used){ cur=&procs[1]; fs_prepare(f,1); cur=&procs[0]; check(i); } } }
    if(!dead){ settle_(); settle_(); now_sure(); }
    reboot(); }
  /* a file too big to be read whole for ReadFile, and one read in steps while somebody deletes it */
  if(!fails){ area=ROOM; data_max=area; for(int i=0;i<NF;i++){ char p[NMAX]; nm(i,p); fs_remove(p); M_[i].there=0; }
    static u8 b[4u<<20]; for(int i=0;i<2;i++){ u32 n=i? 3000000 : 20000001; set(i,n); for(u32 z=0;z<n;z++) M_[i].d[z]=(u8)(rnd(0)>>9); u64 h=open_(i,2); for(u32 at=0;at<n;){ u32 k=n-at<sizeof b? n-at : sizeof b, w; memcpy(b,M_[i].d+at,k); if(!fs_hwrite(h,b,k,&w)) fail_(i,"cannot write",at,k); at+=k; } fs_hclose(h); }
    settle_(); now_sure(); reboot(); char p[NMAX]; nm(0,p); for(int k=0;k<300;k++) check(0);
    if(!fs_find(p) || fs_find(p)->data) fail_(0,"a huge file was read into memory",0,0);
    cur=&procs[1]; for(int k=0;k<30;k++){ nm(1,p); struct ramfile *f=fs_find(p); if(!f) break; drop_data(f); target=1; fs_prepare(f,1); target=-1; check(1); } cur=&procs[0];
    if(M_[1].there) fail_(1,"was never deleted while being read (the test did not test it)",0,0); }
  /* paths: too long is refused, never cut; "." and ".." */
  { char p[NMAX], c[FS_PATH]; nm_len(1,FS_PATH,p); if(k_CreateFileA(p,0xC0000000u,0,0,4,0,0)!=~0ull || fs_mkdir(p)!=-1) fail_(-1,"a path that is too long was accepted",0,0);
    fs_mkdir("/Documents/dir"); fs_create("/Documents/dir/a"); fs_create("/Documents/dir/a.txt"); nm_len(2,FS_PATH-3,p);
    if(!fs_rename("/Documents/dir",p) || !fs_find("/Documents/dir/a.txt")) fail_(-1,"a folder was given a name that its files do not fit under",0,0);
    p[FS_PATH-20]=0; if(fs_rename("/Documents/dir",p) || fs_find("/Documents/dir/a.txt")) fail_(-1,"a folder cannot be given a long name",0,0);
    static const char *const t[][2]={{"C:\\A\\.\\b//c","A/b/c"},{"\\\\?\\C:\\x\\..\\y","y"},{"/a/b/../../..","" },{"/a/b/../c/","a/c"},{"q","q"},{"/","" },{"/a/../b/../c","c"}};
    for(unsigned i=0;i<sizeof t/sizeof *t;i++){ fs_canon(t[i][0],c,sizeof c); if(strcmp(c,t[i][1])){ printf("FAIL: \"%s\" is taken as \"%s\"\n",t[i][0],c); fails++; } }
    memcpy(cur->cwd,"Documents",10); fs_canon("..\\x",c,sizeof c); if(strcmp(c,"x")) fail_(-1,"a relative path went wrong",0,0); fs_canon("x\\y",c,sizeof c); if(strcmp(c,"Documents/x/y")) fail_(-1,"a relative path went wrong",1,0); cur->cwd[0]=0; }
  for(int i=0;i<8;i++) if(preps[i].f) fail_(i,"a read never ended",0,0);
  printf("disktest: %d reboots, %d files compared, %d times not in memory, %d without room, %d records moved, %d files lost in a power cut; ",reboots,checked,forgotten,no_room,moves,lost);
  if(fails) printf("%d FAILED\n",fails); else printf("ALL TESTS PASSED\n");
  return fails!=0;
}
