#include "kernel.h"
/* Installing Willows on a drive inside the PC, and updating it later (the program is apps/install.c; this is what it may ask for).

   A Willows disk is the system (sectors 0 to DATA_LBA: boot code, kernel, programs) and, behind it, the saved files (fs.c). Installing
   erases a drive and copies both from the disk this PC was started from. Updating copies only the system, from a newer Willows
   disk - usually a stick - and leaves the files alone; it works from the stick and on the running, installed Willows, whose system
   is all in memory once it has started.

   What must not go wrong:
   - The wrong drive is erased. Only drives inside the PC can be written to, never a USB drive and never (except for an update) the disk
     this PC runs from. The program shows what is on the drive, and erasing needs the word ERASE, checked here again.
   - It stops halfway (power cut, a broken stick). The system is read into memory whole before the first byte is written, and the boot
     sector is written last, after everything was read back and compared: a half-installed drive is not a Willows disk. An update that
     is cut off needs to be done again from the stick; the files are not touched by it. One from the internet (update.c) may have no stick
     at hand: it is complete and checked in memory first, and only the parts of the system that changed are written, in a second or two.
   - The PC then mixes up the stick and the drive, which hold the same Willows. An installed one gets its own number (disk.c). */
struct inst_disk {                                                         /* (the same in apps/install.c) */
  int d; u32 flags; u64 sectors, built; char name[44], version[64], what[220];
};
#define F_BOOT 1                                                           /* the disk this PC was started from */
#define F_USB 2
#define F_WILLOWS 4                                                        /* has Willows */
#define F_SMALL 8
struct part { u64 start, sectors; u32 kind, pad; };                        /* src/rust/src/parts.rs */
int parts_read(const u8 *head, u64 len, u64 total, struct part *out, u64 max); void parts_name(const u8 *b, u64 len, char *out, u64 max);

static void size_text(char *o, int n, u64 sectors){ u64 mb=sectors/1953; if(mb<1000) ksnprintf(o,(u32)n,"%u MB",(u32)mb); else ksnprintf(o,(u32)n,"%u GB",(u32)((mb+500)/1000)); }
static void contents(int d, char *out, int max){                           /* "Windows (NTFS) 230 GB, EFI system 100 MB" */
  static u8 b[136*512]; static struct part p[16]; out[0]=0; u64 total=disk_sectors(d);
  if(disk_read(d,0,34,b)){ ksnprintf(out,(u32)max,"cannot be read"); return; }
  int n=parts_read(b,34*512,total,p,16);
  if(n<=0){ char nm[40]; int r=disk_read(d,0,136,b); parts_name(b,136*512,nm,sizeof nm);      /* no table: one file system on the whole drive? */
    ksnprintf(out,(u32)max,"%s",r? "cannot be read" : n==0? "an empty partition table" : !strcmp(nm,"empty")? "nothing (empty drive)" : nm); return; }
  for(int i=0;i<n;i++){ char nm[40], sz[16]; size_text(sz,sizeof sz,p[i].sectors);
    if(p[i].kind==2) continue;                                             /* (Microsoft's reserved partition: always empty) */
    if(p[i].kind) ksnprintf(nm,sizeof nm,"%s",p[i].kind==1? "startup files" : "recovery");
    else if(p[i].start+136>total || p[i].start>0xFFFFFF00u || disk_read(d,(u32)p[i].start,136,b)) ksnprintf(nm,sizeof nm,"unknown");
    else parts_name(b,136*512,nm,sizeof nm);
    int l=(int)strlen(out); if(l>max-60){ ksnprintf(out+l,(u32)(max-l)," ..."); break; }
    ksnprintf(out+l,(u32)(max-l),"%s%s %s",l? ", " : "",nm,sz); }
}
/* WillowsDisks(list, max): the drives; with no list, only how many there are (cheap: the program asks every second) */
static int WINAPI p_WillowsDisks(struct inst_disk *out, int max){
  int n=0;
  for(int d=disk_next(-1); d>=0; d=disk_next(d)){
    if(!out){ n++; continue; }
    if(n>=max) break;
    struct inst_disk *o=&out[n++]; struct disk_info di; memset(o,0,sizeof *o); o->d=d; o->sectors=disk_sectors(d);
    ksnprintf(o->name,sizeof o->name,"%s",disk_name(d));
    if(d==fs_disk()) o->flags|=F_BOOT;
    if(disk_is_usb(d)) o->flags|=F_USB;
    if(o->sectors<DATA_LBA+DATA_SECTORS) o->flags|=F_SMALL;
    if(fs_willows_disk(d,0)){ o->flags|=F_WILLOWS; if(disk_info(d,&di)){ o->built=di.built; memcpy(o->version,di.version,sizeof o->version); }
      ksnprintf(o->what,sizeof o->what,"Willows"); }
    else contents(d,o->what,sizeof o->what);
  }
  return n;
}

/* ---- the job: started once, then done in steps of up to 1 MB that the program asks for, so that its window (and everything else) goes on ---- */
enum { IDLE, READ, CLEAR, SYSTEM, FILES, CHECK_SYSTEM, CHECK_FILES, FINISH, DONE };
#define STEP 2048u
static struct { int stage, from, to, erase, files, held; u32 at, end, hold_t; u64 sum; u8 *sys, *buf; const u8 *net; struct update_head head; u32 wrote; int pid; } J;      /* net: an update from the internet, in the memory of the program pid */
static char why[200];
static int fail(const char *s){                                            /* what went wrong, and what that means for the drive */
  ksnprintf(why,sizeof why,"%s%s",s,J.stage<CLEAR || J.stage==DONE? "" : J.erase? " Nothing can start from the drive now; install again to use it." : J.net? tr(" Your files are safe, but update again before you restart this PC.") : " Your files are safe, but update again before you restart this PC."); kdbg("  [install!] %s\n",why); if(J.held) fs_hold(0); if(J.sys) heap_free(J.sys); if(J.buf) heap_free(J.buf); memset(&J,0,sizeof J); return -1; }
static int fail_tr(const char *s){ return fail(J.net? tr(s) : s); }          /* (Settings, which updates from the internet, speaks Russian too; the installer does not) */
static u64 mix(u64 h, const u8 *b, u32 sectors){ const u64 *q=(const u64*)b; for(u64 n=(u64)sectors*64;n--;) h=((h<<7|h>>57)^*q++)*0x9E3779B97F4A7C15ull; return h; }
static int is_word(const char *s, const char *w){ for(;*w;s++,w++) if((*s&~32)!=*w) return 0; return !*s; }
/* WillowsInstallStart(from, to, sectors of to, erase, files too, typed word): 1, or 0 (WillowsInstallError says why) */
static int WINAPI p_WillowsInstallStart(int from, int to, u64 sectors, int erase, int files, const char *typed){
  if(J.stage!=IDLE && J.stage!=DONE && (u32)(ticks-J.hold_t)<10000){ ksnprintf(why,sizeof why,"An installation is already running."); return 0; }
  if(J.stage!=IDLE) fail("the one before was given up");
  J.from=from; J.to=to; J.erase=erase; J.files=erase && files;
  if(!disk_exists(from) || !disk_exists(to) || disk_sectors(to)!=sectors){ fail("The drives changed. Look at the list again."); return 0; }
  if(from==to || disk_is_usb(to)){ fail("Willows can only be installed on a drive inside the PC."); return 0; }
  if(!fs_willows_disk(from,0)){ fail("There is no Willows to copy on that disk."); return 0; }
  if(erase){
    if(to==fs_disk()){ fail("This PC is running from that drive: it cannot be erased."); return 0; }
    if(from!=fs_disk()){ fail("Willows is installed from the disk this PC was started from."); return 0; }
    if(!typed || !is_word(typed,"ERASE")){ fail("The word ERASE was not typed."); return 0; }
    if(sectors<DATA_LBA+DATA_SECTORS){ fail("The drive is too small."); return 0; }
  } else if(!fs_willows_disk(to,0)){ fail("There is no Willows to update on that drive."); return 0; }
  J.sys=heap_alloc((u64)DATA_LBA*512); J.buf=heap_alloc(STEP*512);
  if(!J.sys || !J.buf){ fail("Not enough memory. Close some programs first."); return 0; }
  kdbg("  [install] %s from disk %d (%s) to disk %d (%s)%s\n",erase? "installing" : "updating",from,disk_name(from),to,disk_name(to),J.files? ", with the saved files" : "");
  J.stage=READ; J.hold_t=ticks; return 1;
}
/* WillowsUpdateStart(head, its length, the unpacked system): replaces the system this PC runs from. The program goes on with WillowsInstallStep and keeps both until it is done */
static int WINAPI p_WillowsUpdateStart(const u8 *h, u64 n, const u8 *image){
  static u8 *copy; struct disk_info di; int d=fs_disk();
  if(J.stage!=IDLE && J.stage!=DONE && (u32)(ticks-J.hold_t)<10000){ ksnprintf(why,sizeof why,"An installation is already running."); return 0; }
  if(J.stage!=IDLE) fail("the one before was given up");
  heap_free(copy); copy= n && n<=65536? heap_alloc(n) : 0; if(!copy || !image){ fail(tr("There is not enough memory. Close some programs first.")); return 0; }
  memcpy(copy,h,n);                                                        /* (checked and used: the same bytes) */
  if(!update_head(copy,n,&J.head)){ fail(tr("What the server sent is not a genuine update.")); return 0; }
  if(d<0 || !disk_info(d,&di)){ fail(tr("This PC was not started from a Willows disk.")); return 0; }
  if(J.head.built<=di.built){ fail(tr("This PC has this version already, or a newer one.")); return 0; }
  J.sys=heap_alloc((u64)DATA_LBA*512); J.buf=heap_alloc(STEP*512);
  if(!J.sys || !J.buf){ fail(tr("There is not enough memory. Close some programs first.")); return 0; }
  J.from=-1; J.to=d; J.net=image; J.pid=cur->pid; update_sum(0,0);
  kdbg("  [install] updating disk %d (%s) from the internet: %s -> %s\n",d,disk_name(d),di.version,J.head.version);
  J.stage=READ; J.hold_t=ticks; return 1;
}
static const char *stamp(void){                                           /* the copy in memory gets the number of the disk it goes to; 0, or what is wrong with it */
  struct disk_info di; u8 *s=J.sys; u32 id=0;
  if(s[510]!=0x55 || s[511]!=0xAA || *(u32*)(s+DISK_INFO_LBA*512)!=0x44494C57) return "The Willows on that disk is too old to install from. Make the stick again.";
  if(!J.erase && disk_info(J.to,&di)) id=di.id;
  if(!J.erase && !disk_read(J.to,2045,1,J.buf)) memcpy(s+2045*512,J.buf,512);      /* an update keeps the screen's size (screen.c) */
  while(!id) random_bytes(&id,4);
  static const char line[]="set wdisk=00000000 # Willows disk number\n"; int n=0;
  for(u32 l=2048;l<104448;l++){ u8 *q=s+(u64)l*512; if(memcmp(q,line,10) || memcmp(q+18,line+18,sizeof line-19)) continue;
    int k=sizeof line-1; while(k<512 && !q[k]) k++;
    if(k<512) continue;                                                  /* the file is this line and nothing else. The kernel on the disk contains the same text (above), and it can start a sector too */
    for(int i=0;i<8;i++) q[10+i]=(u8)"0123456789ABCDEF"[id>>(28-4*i)&15];
    n++; }
  if(n!=1) return "The Willows on that disk is damaged. Make the stick again.";
  *(u32*)(s+DISK_INFO_LBA*512+4)=id; return 0;
}
static int progress(int from, int to){ return from+(int)((u64)J.at*(u64)(to-from)/(J.end? J.end : 1)); }
static void next_stage(int s, u32 at, u32 end){ J.stage=s; J.at=at; J.end=end; }
/* WillowsInstallStep(text, size): one step. Returns 0-100 (100: finished), or -1 when it failed */
static int install_step(char *text, int max){
  #define SAY(...) do{ if(text && max>0) ksnprintf(text,(u32)max,__VA_ARGS__); }while(0)
  static u64 seen; static u8 info[512]; u32 k; J.hold_t=ticks;
  if(J.held && !fs_held()) return fail("The installation stood still for too long. Start it again.");
  switch(J.stage){
    case READ:
      k=J.at+STEP>DATA_LBA? DATA_LBA-J.at : STEP; J.end=DATA_LBA; SAY("Reading Willows...");
      if(J.net){ SAY("Checking the update..."); memcpy(J.sys+(u64)J.at*512,J.net+(u64)J.at*512,(u64)k*512); update_sum(J.sys+(u64)J.at*512,(u64)k*512); }
      else if(disk_read(J.from,J.at,k,J.sys+(u64)J.at*512)) return fail("Willows could not be read. Nothing was changed.");
      if((J.at+=k)<DATA_LBA) return progress(0,15);
      if(J.net && !update_sum_is(J.head.sum)) return fail_tr("The update was damaged on the way. Nothing was changed.");
      { const char *e=stamp(); if(e) return fail(e); }
      if(J.net && !update_keep(J.head.names)) return fail_tr("There is not enough room on the disk for programs that have to be kept. Nothing was changed.");
      if(J.net){ u8 *q=J.sys+DISK_INFO_LBA*512; memcpy(info,q,512); *(u64*)(q+8)=0; }      /* no version until all of it is there: cut off halfway, the update can be done again */
      if(J.files){ fs_hold(1); J.held=1; }                                 /* what is saved from now on waits until the copy is done */
      if(J.files && disk_sectors(J.to)<fs_disk_end()) return fail("Your files do not fit on that drive. Nothing was changed.");
      next_stage(J.erase? CLEAR : SYSTEM,1,DATA_LBA); return 15;
    case CLEAR: {                                                          /* the old partition tables: the drive's first sectors, and GPT's copy at the end */
      SAY("Erasing the drive..."); memset(J.buf,0,STEP*512); u64 total=disk_sectors(J.to);
      if(disk_write(J.to,0,2048,J.buf) || disk_write(J.to,DATA_LBA,1,J.buf) || (total<0xFFFFFFFFull && disk_write(J.to,(u32)total-34,34,J.buf))) return fail("The drive cannot be written to.");
      disk_drain(); next_stage(SYSTEM,1,DATA_LBA); return 16; }
    case SYSTEM:
      k=J.at+STEP>J.end? J.end-J.at : STEP; SAY("Copying Willows...");
      if(J.net){ u32 a=J.at; if(!disk_read(J.to,a,k,J.buf)){                /* what is there already need not be written */
          while(k && !memcmp(J.buf+(u64)(k-1)*512,J.sys+(u64)(a+k-1)*512,512)) k--;
          if(!k){ k=a+STEP>J.end? J.end-a : STEP; if((J.at+=k)<J.end) return progress(16,40); goto written; } }
        J.wrote+=k; }
      if(disk_write(J.to,J.at,k,J.sys+(u64)J.at*512)) return fail_tr("The drive did not take the data. It may be broken.");
      if((J.at+=k)<J.end) return progress(16,40);
      written: if(J.net) kdbg("  [install] %u KB of the system changed\n",J.wrote/2);
      seen=0; J.sum=0; next_stage(J.files? FILES : CHECK_SYSTEM,J.files? DATA_LBA : 1,J.files? fs_disk_end() : DATA_LBA); return 40;
    case FILES:
      k=J.at+STEP>J.end? J.end-J.at : STEP; SAY("Copying your files: %u of %u MB",(J.at-DATA_LBA)>>11,(J.end-DATA_LBA)>>11);
      if(disk_read(J.from,J.at,k,J.buf)) return fail("Your files could not be read from the stick.");
      J.sum=mix(J.sum,J.buf,k);
      if(disk_write(J.to,J.at,k,J.buf)) return fail("The drive did not take the data. It may be broken.");
      if((J.at+=k)<J.end) return 40+(int)((u64)(J.at-DATA_LBA)*35/(J.end-DATA_LBA));
      next_stage(CHECK_SYSTEM,1,DATA_LBA); return 75;
    case CHECK_SYSTEM:
      if(J.at==1){ disk_drain(); if(disk_write_failed(J.to)) return fail_tr("The drive did not take the data. It may be broken."); }
      k=J.at+STEP>J.end? J.end-J.at : STEP; SAY("Checking the copy...");
      if(disk_read(J.to,J.at,k,J.buf) || memcmp(J.buf,J.sys+(u64)J.at*512,(u64)k*512)) return fail_tr("The copy is not the same as the original. The drive may be broken.");
      if((J.at+=k)<J.end) return progress(75,85);
      if(J.files) next_stage(CHECK_FILES,DATA_LBA,fs_disk_end()); else next_stage(FINISH,0,1);
      return 85;
    case CHECK_FILES:
      k=J.at+STEP>J.end? J.end-J.at : STEP; SAY("Checking your files: %u of %u MB",(J.at-DATA_LBA)>>11,(J.end-DATA_LBA)>>11);
      if(disk_read(J.to,J.at,k,J.buf)) return fail("The copied files cannot be read back. The drive may be broken.");
      seen=mix(seen,J.buf,k);
      if((J.at+=k)<J.end) return 85+(int)((u64)(J.at-DATA_LBA)*14/(J.end-DATA_LBA));
      if(seen!=J.sum) return fail("The copied files are not the same as the originals. The drive may be broken.");
      next_stage(FINISH,0,1); return 99;
    case FINISH:                                                           /* the boot sector: from now on it is a Willows disk */
      if((J.net && disk_write(J.to,DISK_INFO_LBA,1,info)) || disk_write(J.to,0,1,J.sys)) return fail_tr("The drive did not take the boot sector.");
      disk_drain();
      if(disk_write_failed(J.to) || disk_read(J.to,0,1,J.buf) || memcmp(J.buf,J.sys,512)) return fail_tr("The drive did not take the boot sector.");
      kdbg("  [install] done, disk number %x\n",*(u32*)(J.sys+DISK_INFO_LBA*512+4));
      if(J.held) fs_hold(0);
      heap_free(J.sys); heap_free(J.buf); memset(&J,0,sizeof J); J.stage=DONE; SAY("Done"); return 100;
    case DONE: return 100;
    default: return -1;
  }
}
static int stepping, finishing;
static int WINAPI p_WillowsInstallStep(char *text, int max){ if(finishing) return 99; stepping++; int r=install_step(text,max); stepping--; return r; }
/* The program that updates is closed, or the PC is being turned off, and half of the system is written: the rest follows now, from the kernel's own
   copy. pid: the program that ends, or -1. From the start again: its thread may have been stopped within a step, and what is there is skipped. */
void install_finish(int pid){
  if(!J.net || J.stage<SYSTEM || J.stage>=DONE || finishing || (pid>=0 && pid!=J.pid)) return;
  finishing=1; if(pid<0) for(u32 t=ticks; stepping && (u32)(ticks-t)<3000;) idle_wait();
  if(J.net && J.stage>=SYSTEM && J.stage<DONE){ kdbg("  [install] the update is finished without its program\n"); next_stage(SYSTEM,1,DATA_LBA); for(int r=0;r>=0 && r<100;) r=install_step(0,0); }
  finishing=0; stepping=0;
}
static u32 WINAPI p_WillowsDiskTrouble(void){ return (u32)disk_unusable; }      /* why a drive may be missing from the list (ahci.c) */
static int WINAPI p_WillowsInstallError(char *buf, int n){ if(!buf || n<=0) return 0; ksnprintf(buf,(u32)n,"%s",why); return (int)strlen(buf); }
const struct export install_exports[]={ {"kernel32","WillowsDisks",(void*)p_WillowsDisks}, {"kernel32","WillowsDiskTrouble",(void*)p_WillowsDiskTrouble}, {"kernel32","WillowsInstallStart",(void*)p_WillowsInstallStart}, {"kernel32","WillowsUpdateStart",(void*)p_WillowsUpdateStart},
  {"kernel32","WillowsInstallStep",(void*)p_WillowsInstallStep}, {"kernel32","WillowsInstallError",(void*)p_WillowsInstallError} };
const unsigned install_nexports=sizeof install_exports/sizeof *install_exports;
