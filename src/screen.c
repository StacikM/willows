#include "kernel.h"
/* The screen's size. Only GRUB can set it (through the BIOS or UEFI, before the kernel runs): its menu has one entry per size (tools/gencfg.sh),
   and sector 2045, in the gap before the first partition, tells it which one to start: "set wres=1", read as a piece of its configuration.
   The size in use comes back as screen=1 on the kernel's command line.

   A size the monitor cannot show would leave nobody able to choose another one. So a new size is on trial: as soon as the PC has started with
   it, the sector names the old one again, and only "Keep" in the question on the desktop makes it stay. Without an answer (a black screen,
   the PC turned off) the next start is the old one. The setting "screen" is the size that was kept. It also brings the sector back after an
   update, which writes over it. */
#define SCREEN_LBA 2045
#define NSIZE 4                                                            /* gencfg.sh has the sizes, apps/settings.c their names */
static int booted=-1;                                                      /* -1: started in some other way (make run, an entry that starts a program) */
static const char word[]="set wres=";
static int line_read(u8 *s, int *n){                                       /* 1 when the sector is ours: empty (*n = -1) or with a size in it */
  struct disk_info di; int d=fs_disk(); *n=-1; if(d<0 || !disk_info(d,&di) || disk_read(d,SCREEN_LBA,1,s)) return 0;
  if(!memcmp(s,word,sizeof word-1) && s[9]>='0' && s[9]<'0'+NSIZE && s[10]=='\n'){ *n=s[9]-'0'; return 1; }
  for(int i=0;i<512;i++) if(s[i]) return 0;
  return 1;
}
static int next_size(void){ static u8 s[512]; int n; return line_read(s,&n)? n : -1; }
static int next_set(int size){
  static u8 s[512]; int n; if(size<0 || size>=NSIZE || !line_read(s,&n)) return 0; if(n==size) return 1;
  memset(s,'\n',512); memcpy(s,word,sizeof word-1); s[9]=(u8)('0'+size); kdbg("  [screen] size %d at the next start\n",size);
  return !disk_write(fs_disk(),SCREEN_LBA,1,s);
}
static int kept(void){ const char *v=settings_get("screen"); return v && v[0]>='0' && v[0]<'0'+NSIZE && !v[1]? v[0]-'0' : 0; }
static void answer(int yes){
  if(!yes) power_restart();                                                /* (the sector names the old size already) */
  char v[2]={(char)('0'+booted),0}; settings_set("screen",v); next_set(booted);
}
void screen_start(const char *cmd){                                        /* once the desktop is there */
  for(const char *p=cmd;p && *p;p++) if((p==cmd || p[-1]==' ') && !memcmp(p,"screen=",7) && p[7]>='0' && p[7]<'0'+NSIZE) booted=p[7]-'0';
  int old=kept(), next=next_size(); if(booted<0) return;
  kdbg("  [screen] started with size %d (%d x %d), kept %d, in the sector %d\n",booted,gfx_w,gfx_h,old,next);
  if(next!=old && (next>=0 || old)) next_set(old);
  if(booted!=old && (next>=0 || booted)) desktop_ask( /* lang: question */ "Keep this screen size?","Without an answer, the old one is back next time.","Keep","Go back" /* lang: end */ ,answer);     /* (not after an update, which starts the first entry once) */
}
int screen_query(int which){ int n; return booted<0? -1 : which? ((n=next_size())<0? kept() : n) : booted; }          /* 1: at the next start, 0: now; -1: cannot be chosen */
int screen_choose(int size){ return booted>=0 && next_set(size); }
