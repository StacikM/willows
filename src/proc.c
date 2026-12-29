#include "kernel.h"
/* Cooperative multitasking: every process has its own stack and Windows context (TEB/PEB, TLS).
   Switches happen only at waiting points, so no locking is needed. Process 0 is the kernel/desktop itself. */
static int strncmp_ci(const char *a,const char *b,unsigned n){ for(;n;n--,a++,b++){ char x=*a|32, y=*b|32; if(x!=y) return 1; } return 0; }
extern void ctx_switch(u64 *save, u64 next); extern void proc_start(void);
struct proc procs[MAXPROC]; struct proc *cur=&procs[0]; int proc_last_exit[MAXPROC];
struct app { char name[32]; const void *data; u64 size; int demo; };
#define MAXAPPS 128                      /* (it was 32, and the 33rd program, the terminal, was dropped without a word) */
static struct app apps[MAXAPPS]; static int napps;

void app_register(const char *name, const void *data, u64 size, int demo){
  if(napps>=MAXAPPS){ kprintf("Programs: no room for %s (at most %d)\n",name,MAXAPPS); return; } unsigned i=0; for(;name[i]&&i<31;i++) apps[napps].name[i]=name[i]; apps[napps].name[i]=0;
  apps[napps].data=data; apps[napps].size=size; apps[napps].demo=demo; napps++;
}
int app_count(void){ return napps; }
const char *app_name(int i){ return apps[i].name; }
int app_is_demo(int i){ return apps[i].demo; }

int procs_alive(void){ int n=0; for(int i=1;i<MAXPROC;i++) if(procs[i].used) n++; return n; }

/* Preemption (timer interrupt, boot.S irq0_stub): a thread that keeps running its own code for a whole time slice gives the CPU
   to the others, as on Windows - programs spin-wait for other threads (Firefox at shutdown) and would otherwise freeze the system.
   Only program code is interrupted this way: the kernel is not written to be re-entered halfway through one of its functions. */
static u32 slice_t0;
#define SLICE_MS 10
/* Waking threads quickly. Waits here are loops that recheck their condition whenever the thread gets the CPU, and the CPU goes round
   all threads in turn; a thread that computes keeps it for a whole slice. So a hand-off between two threads (an event, a condition
   variable, WakeByAddress) used to take until the next timer tick when idle, and 10 ms per busy thread otherwise - far too slow for
   Firefox's media pipeline, whose decoder, state machine and audio sink hand work to each other many times a second (sound came
   out with gaps, video stalled). Windows boosts a thread woken from a wait; here, anything that can end a wait sets wake_pending:
   the running program is then preempted at the next tick, the idle loop does not halt the CPU, and schedule() first gives every
   waiting thread one turn to recheck (a "sweep") before the round goes on.
   Threads that wake each other all the time (a video playing) keep a sweep going forever. The desktop and the threads that compute are not
   waiting for anything, so they never got a turn: the desktop stood still for seconds (latencytest load). So the desktop gets the CPU
   at least every DESK_MS (less often if it needs long itself), and the round goes on when a sweep has taken SLICE_MS. After every
   turn in the round there is a sweep, for the waits that end by themselves (Sleep, timeouts). */
volatile int wake_pending;
static int sweep, sweep_left, ring, in_ring;                         /* a sweep: the slot looked at last, and how many are left; the slot whose turn it was last in the round, and whether it is its turn now */
static u32 ring_t, desk_t, desk_in, desk_ms;                         /* when the last turn in the round ended; when the desktop last had the CPU, got it, and how long it kept it */
#define DESK_MS 20
static u8 waits[MAXPROC+MAXTHR]; static int from_wait;               /* the thread in this slot last gave the CPU away in idle_wait(), so it only wants to look whether its wait is over
                                                                        (not thread.c's notes of what a thread waits for: a thread that is ended in a wait leaves one behind for the next in its slot) */
/* The freeze detector. Kernel code is never preempted, so an endless loop in it stops everything, without a word: the desktop just
   stands still. But the timer goes on, and sees that nobody called schedule() for a long time. After 5 s it logs where the kernel is;
   after FREEZE_MS it gives up: a program whose Windows call never ends is closed, as after a crash; the kernel's own loop (drivers,
   the window manager) ends in the panic screen. Waiting for slow hardware is no freeze: every single wait has a limit below
   FREEZE_MS, and drivers call kernel_alive() when an answer came. A loop with interrupts off is not noticed. */
#define FREEZE_MS 40000
static volatile u32 alive_t; static int watching;
void kernel_alive(void){ alive_t=ticks; }
void freeze_watch(int on){ alive_t=ticks; watching=on; }                /* on once the desktop runs, off while turning off */
static void freeze_check(const u64 *fr){                                 /* fr: irq0_stub's saved registers: rbp r11 r10 r9 r8 rdi rsi rdx rcx rax, rip cs rflags rsp */
  static u32 said; u32 stuck=ticks-alive_t; if(!watching || !cur || stuck<5000) return;
  int prog= cur!=&procs[0], user= fr[11]!=0x08;                          /* (user: 32-bit code, which is not preempted either) */
  if(said!=alive_t){ said=alive_t; kdbg("  [freeze] nothing else has run for 5 s: %s is at %s%p%s%s\n",prog? cur->name : "the kernel itself",user? "" : "k",(void*)fr[10],disk_doing? ", waiting for the disk: " : "",disk_doing? disk_doing : ""); }
  if(user || stuck<FREEZE_MS) return;
  static struct panic_regs r; r.rip=fr[10]; r.rsp=fr[13]; r.rbp=fr[0];
  if(prog){                                                              /* (interrupts stay off here, as after a crash in a kernel function) */
    kdbg("  [freeze!] %s is closed: its call into the kernel does not end (k%x)\n",cur->name,(u32)r.rip);
    for(u64 *s=(u64*)r.rsp, *e=s+512, n=0; s<e && ((u64)s&~4095ull)==(r.rsp&~4095ull) && n<16; s++) if(*s>=0x100000 && *s<(u64)kernel_text_end){ kdbg(" k%x",(u32)*s); n++; }
    kdbg("\n"); alive_t=ticks; proc_terminate(0xCFFFFFFF); }               /* (the code Windows gives a program that hung) */
  watching=0; kernel_panic_regs("the kernel is stuck in a loop: nothing else has run for 40 seconds",&r);
}
/* Why did the desktop stand still? The main loop calls stall_check() every time round. If the last time was over a second ago, the log
   says who had the CPU meanwhile (counted here, at every timer tick), how long the kernel waited for a disk, and the longest time without a
   thread switch, with the place in the code: long means one call held everything up, short that too many threads wanted the CPU. */
const char *volatile disk_doing;                                         /* disk.c: "reading" or "writing" while the kernel waits for a disk and nothing else can run */
static struct { u32 ms[MAXPROC], disk, hold; u64 rip; int who; } st;
static void stall_count(u64 rip){
  int i=cur? (int)(cur-procs) : 0; u32 hold=ticks-slice_t0; st.ms[i]++; if(disk_doing) st.disk++;
  if(hold>st.hold){ st.hold=hold; st.rip=rip; st.who=i; }
}
void stall_check(void){
  static u32 seen, said, min_t, min_n, min_ms; u32 gap=ticks-seen;
  if(seen && gap>1000){ min_n++; min_ms+=gap;
    if(said<60){ said++; kdbg("  [stall] the desktop stood still for %u ms, until %u s after boot: waiting for the disk %u ms; longest without a switch %u ms (%s at %s%p); CPU:",
        gap,ticks/1000,st.disk,st.hold,st.who? procs[st.who].name : "the desktop",st.rip<(u64)kernel_text_end? "k" : "",(void*)st.rip);
      for(int k=0;k<3;k++){ int b=0; for(int i=1;i<MAXPROC;i++) if(st.ms[i]>st.ms[b]) b=i; if(!st.ms[b]) break; kdbg(" %s (%d) %u ms",b? procs[b].name : "desktop",b,st.ms[b]); st.ms[b]=0; }
      kdbg("\n"); } }
  if((u32)(ticks-min_t)>=60000){ if(min_n) kdbg("  [stall] in the last minute: %u times, %u ms in all (%u s after boot)\n",min_n,min_ms,ticks/1000); min_t=ticks; min_n=min_ms=0; }
  memset(&st,0,sizeof st); seen=ticks;
}
static int preempts(u64 rip, u64 cs){
  if(cs!=0x08 || !cur || cur==&procs[0]) return 0;                  /* 64-bit code of a program (not WOW's 32-bit mode, not the kernel's own loop) */
  if(rip<(u64)kernel_text_end) return 0;                             /* inside the kernel */
  return (u32)(ticks-slice_t0)>=SLICE_MS || wake_pending;
}
/* Every tick, still on the interrupt stack: is there something for timer_preempt to do? It runs on the thread's own stack, as it may
   switch threads or end the program. */
int timer_wants(u64 rip, u64 cs){
  stall_count(rip); return preempts(rip,cs) || (watching && ticks-alive_t>=5000);
}
void timer_preempt(u64 rip, u64 cs, const u64 *frame){
  int had=bkl_enter(); freeze_check(frame); if(preempts(rip,cs)) schedule(); bkl_leave(had);
}
static int slot_runnable(int q){
  if(q<MAXPROC) return procs[q].used && !procs[q].main_done && !procs[q].main_suspended;
  return thread_runnable(q-MAXPROC);
}
/* Run the next runnable thread: slots 0..MAXPROC-1 are the processes' main threads, MAXPROC.. the extra threads (thread.c). */
void schedule(void){
  slice_t0=alive_t=ticks;
  const int N=MAXPROC+thr_top; int pos= cur_thr? MAXPROC+(int)(cur_thr-threads) : (int)(cur-procs);
  waits[pos]= pos && from_wait; from_wait=0;
  if(!pos){ desk_t=ticks; desk_ms=ticks-desk_in; if(desk_ms>50) desk_ms=50; }
  if(in_ring || wake_pending){ if(!sweep_left) sweep=pos; sweep_left=N; wake_pending=0; if(in_ring) ring_t=ticks; in_ring=0; }               /* (woken again during a sweep: it goes on from where it is, so that everybody gets a turn) */
  int pick=-1;
  if(pos && (u32)(ticks-desk_t)>=(desk_ms*2>DESK_MS? desk_ms*2 : DESK_MS) && slot_runnable(0)) pick=0;
  while(pick<0 && sweep_left && (u32)(ticks-ring_t)<SLICE_MS){       /* the next waiting thread */
    sweep=(sweep+1)%N; sweep_left--;
    if(sweep!=pos && slot_runnable(sweep) && waits[sweep]) pick=sweep; }
  for(int any=0;any<2 && pick<0;any++) for(int k=1;k<=N && pick<0;k++){                    /* the round: the threads that are not waiting */
    int q=(ring+k)%N;
    if(!slot_runnable(q) || (!any && waits[q])) continue;
    pick=ring=q; in_ring=1;
  }
  if(!pick) desk_in=ticks;
  {
    int q=pick; if(q<0) return;
    if(q==pos) return;
    u64 *save= cur_thr? &cur_thr->rsp : &cur->rsp, next;
    __asm__ volatile("cli");
    if(q<MAXPROC){ cur=&procs[q]; cur_thr=0; cur_teb=cur->teb; next=cur->rsp; }
    else { struct thread *t=&threads[q-MAXPROC]; cur=&procs[t->pid]; cur_thr=t; cur_teb=t->teb; next=t->rsp; }
    win32_set_context(cur); bkl_sync_cur();
    ctx_switch(save,next);
    __asm__ volatile("sti");                       /* resumed: back in the previous thread's context */
    return;
  }
}
/* Wait for something to happen: let other processes run; sleep the CPU if nobody else wants it. */
void idle_wait(void){
  static u32 last;
  net_poll(); disk_pump();
  if(procs_alive()==0 || cur==&procs[0]){ if(last==ticks && !wake_pending && !sweep_left){ bkl_unlock(); __asm__ volatile("hlt"); bkl_lock(); } last=ticks; }   /* (not while a woken thread waits for its turn) */
  from_wait=1; schedule();
}

void proc_main(void){
  struct proc *p=cur;
  dll_init_owner(p->pid);
  if(p->img.is32){ u32 code=(u32)PROG(~0ull,wow_enter(p->img.entry,p->img.stack_top&~15ull,&p->wow_rsp)); proc_exit((int)code); }      /* a 32-bit program: run in compatibility mode */
  win32_run_tls_callbacks(p);
  int code=PROG(p->img.entry,((int (WINAPI*)(void))p->img.entry)());
  proc_exit(code);
}
static void release_pipes(struct proc *p){                 /* the child's copies of its redirected stdin/stdout go away with it: readers then see end-of-file */
  fs_proc_exit(p->pid);                                            /* a big file it was reading in */
  p->out_h=p->in_h=0;
  pipe_proc_exit(p->pid);                                          /* pending pipe reads go (their buffers are gone), then every pipe end it held */
  { void ws_proc_exit(int pid); ws_proc_exit(p->pid); }            /* and its sockets */
  for(int k=0;k<p->ninh;k++){ u64 h=p->inh[k]; if(map_is_handle(h)) map_close(h); }   /* inherited mappings (objects: kobj_proc_exit) */
  p->ninh=0;
}
void proc_exit(int code){
  struct proc *p=cur; proc_last_exit[p->pid]=code;
  release_pipes(p);
  p->cap_on=0;                                        /* the exit note belongs on the Console, not in the terminal output */
  con_quiet++; kprintf("\n< %s exited with code %u (0x%x)\n",p->name,(u32)code,(u32)code); con_quiet--;
  wm_cleanup(p->pid);
  winmm_proc_exit(p->pid); audio_proc_exit(p->pid);   /* its sound devices and streams (before its memory goes) */
  thread_kill_all(p->pid);
  int detach=!p->exiting && !p->crashed; p->exiting=1;            /* DllMain(DETACH) runs once, and not after a crash (as on Windows) */
  if(detach) dll_exit(p->pid); else dll_cleanup(p->pid);
  vmem_cleanup(p->pid);
  heap_free_process(p->pid);                          /* its HeapAlloc / malloc memory it never freed */
  kobj_proc_exit(p->pid);                             /* and the events, mutexes, threads ... it still had handles to */
  { extern void veh_proc_exit(int); veh_proc_exit(p->pid); seh_proc_exit(p->pid); }   /* its exception handlers, function tables and filter */
  pe_unload(p->img.base);
  p->used=0;
  for(;;) schedule();                                 /* never resumed */
}

void proc_terminate(int code){ cur->crashed=1; proc_exit(code); }   /* end the program without running its DLLs' detach code (crashes, fail-fast) */
void proc_kill(int pid){                             /* close button on a window whose program has no message loop */
  if(pid<=0||pid>=MAXPROC||!procs[pid].used) return;
  struct proc *p=&procs[pid];
  if(p==cur) proc_exit(0xC000013A);
  release_pipes(p);
  con_quiet++; kprintf("\n< %s closed\n",p->name); con_quiet--;
  wm_cleanup(pid); p->used=0; thread_kill_all(pid); dll_cleanup(pid); vmem_cleanup(pid); heap_free_process(pid); kobj_proc_exit(pid); { extern void veh_proc_exit(int); veh_proc_exit(pid); seh_proc_exit(pid); } pe_unload(p->img.base);
}

static int name_matches(const char *app, const char *want){             /* "notepad" matches "notepad.exe" */
  if(!stricmp(app,want)) return 1;
  unsigned l=strlen(app); return l>4 && !stricmp(app+l-4,".exe") && strlen(want)==l-4 && !strncmp_ci(app,want,l-4);
}
static char next_exe[FS_PATH];                       /* canonical path of the .exe about to start (proc_set_next_exe) */
void proc_set_next_exe(const char *canon){ unsigned k=0; if(canon) for(;canon[k]&&k<FS_PATH-1;k++) next_exe[k]=canon[k]; next_exe[k]=0; }
static int spawn_core(const char *display, const void *data, u64 size, const char *cmdline, const char *cwd){
  char exe[FS_PATH]; memcpy(exe,next_exe,sizeof exe); next_exe[0]=0;
  int slot=-1; for(int i=1;i<MAXPROC;i++) if(!procs[i].used){ slot=i; break; }
  if(slot<0){ kdbg("  [proc!] %s cannot start: %d programs are running already\n",display,MAXPROC-1); return -1; }
  struct proc *p=&procs[slot];
  con_quiet++; kprintf("\n> Starting %s (%u bytes)\n",display,(u32)size);
  struct pe_image img; dll_cleanup(slot); memcpy(procs[slot].exe,exe,sizeof exe); pe_owner=slot; int bad=pe_load(data,size,&img); pe_owner=0; con_quiet--;
  if(bad){ dll_cleanup(slot); return -1; }
  if(p->cap) heap_free(p->cap);
  if(vmem_owns(p->img.stack_lo)) vmem_release((void*)p->img.stack_lo);       /* the previous program's stack in this slot (it no longer runs) */
  memset(p,0,sizeof *p); p->used=1; p->pid=slot; memcpy(p->exe,exe,sizeof exe); ucrt_proc_reset(slot); thread_proc_reset(slot); com_proc_reset(slot); { void win32_atexit_reset(int pid); win32_atexit_reset(slot); void env_reset(int pid); env_reset(slot); }
  unsigned i=0; for(;display[i]&&i<31;i++) p->name[i]=display[i]; proc_last_exit[slot]=259;
  if(cwd) fs_canon_root(cwd,p->cwd,sizeof p->cwd);                      /* ("C:\Programs\x" from CreateProcess, "/Desktop" or "Desktop" from Willows itself) */
  p->img=img;
  win32_init_proc(p,&img,cmdline? cmdline : display);
  int quiet= name_matches(p->name,"wificon");                           /* its argument is a network's name, which the log leaves out: people share logs */
  kdbg("  [proc] pid %d command line: %s (%d arguments)\n",slot,quiet? "wificon ..." : p->cmdline,p->argc);
  u64 *sp=(u64*)(img.stack_top&~15ull); sp-=8;        /* r15 r14 r13 r12 rbx rbp ret + pad */
  for(int k=0;k<6;k++) sp[k]=0;
  sp[6]=(u64)proc_start;
  sp-=20; for(int k=0;k<20;k++) sp[k]=0;              /* the saved xmm6-xmm15 area that ctx_switch restores first */
  p->rsp=(u64)sp;
  return slot;
}
int proc_spawn_cwd(const char *name, const char *cmdline, const char *cwd){
  struct app *a=0; for(int i=0;i<napps;i++) if(name_matches(apps[i].name,name)){ a=&apps[i]; break; }
  if(!a) return -1;
  return spawn_core(a->name,a->data,a->size,cmdline,cwd);
}
int proc_spawn_cmd(const char *name, const char *cmdline){ return proc_spawn_cwd(name,cmdline,""); }
int proc_spawn(const char *name){ return proc_spawn_cwd(name,0,""); }
int proc_spawn_data(const char *name, const void *data, u64 size, const char *cmdline, const char *cwd){ return spawn_core(name,data,size,cmdline,cwd); }
