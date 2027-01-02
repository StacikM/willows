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
static int name_matches(const char *app, const char *want);
const void *app_data(const char *name, u64 *size){ for(int i=0;i<napps;i++) if(name_matches(apps[i].name,name)){ *size=apps[i].size; return apps[i].data; } return 0; }     /* a built-in program's file */

int procs_alive(void){ int n=0; for(int i=1;i<MAXPROC;i++) if(procs[i].used) n++; return n; }

/* Preemption (timer interrupt, boot.S irq0_stub): a thread that keeps running its own code for a whole time slice gives the CPU
   to the others, as on Windows - programs spin-wait for other threads (Firefox at shutdown) and would otherwise freeze the system.
   Only program code is interrupted this way: the kernel is not written to be re-entered halfway through one of its functions. */
#define SLICE_MS 10
/* Several CPU cores (smp.c): each picks its next thread here by itself, with the kernel's lock. The first core runs everything the others
   cannot: the desktop, which is also the first core's idle loop, and 32-bit programs. The others take the threads that have something to
   compute, look after the waiting ones when they are woken up for it (smp_kick), and sleep in sched_idle_loop when there is nothing. */
struct sched scs[MAXCPU]={ [1 ... MAXCPU-1]={.slot=-1} };
static u8 on[MAXPROC+MAXTHR];                                        /* the core that runs this slot, +1 */
static struct sched *mine(void){ return &scs[smp_on? cpu_no() : 0]; }
static int slot_pid(int q){ return q<MAXPROC? q : threads[q-MAXPROC].pid; }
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
volatile int tick_sweep;                                             /* the timer wants a sweep (for Sleep and timeouts), but may not touch the rest */
static int sweep, sweep_left, ring;                                  /* a sweep: the slot looked at last, and how many are left; the slot whose turn it was last in the round. For each core, in struct sched: in_ring: its thread's turn is one in the round; ring_t: when its last such turn ended */
static u32 desk_t, desk_in, desk_ms;                                 /* when the desktop last had the CPU, got it, and how long it kept it */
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
/* Ctrl+Alt+Shift+F12: the panic screen at once, like Linux's SysRq+C, for a PC that hangs in a way nothing else notices. The keyboard is read in the
   timer interrupt, so it works while everything else is stuck. The report is about what was interrupted: on the core that has the kernel's
   lock, where a hang usually is, or on any core if that one does not answer for half a second. */
volatile u32 panic_key;
static int panic_wanted(void){ return panic_key && (bkl_mine() || (u32)(ticks-panic_key)>500); }
static void freeze_check(const u64 *fr){                                /* fr: irq0_stub's saved registers: rbp r11 r10 r9 r8 rdi rsi rdx rcx rax, rip cs rflags rsp */
  static u32 said; u32 stuck=ticks-alive_t; if(!watching || !cur || stuck<5000) return;
  int prog= cur!=&procs[0], user= fr[11]!=0x08;                          /* (user: 32-bit code) */
  if(said!=alive_t){ said=alive_t; kdbg("  [freeze] nothing else has run for 5 s: %s is at %s%p%s%s\n",prog? cur->name : "the kernel itself",user? "" : "k",(void*)fr[10],disk_doing? ", waiting for the disk: " : "",disk_doing? disk_doing : ""); }
  if(user || stuck<FREEZE_MS) return;
  static struct panic_regs r; r.rip=fr[10]; r.rsp=fr[13]; r.rbp=fr[0];
  if(prog){                                                              /* (interrupts stay off here, as after a crash in a kernel function) */
    kdbg("  [freeze!] %s is closed: its call into the kernel does not end (k%x)\n",cur->name,(u32)r.rip);
    for(u64 *s=(u64*)r.rsp, *e=s+512, n=0; s<e && ((u64)s&~4095ull)==(r.rsp&~4095ull) && n<16; s++) if(IN_KERNEL(*s)){ kdbg(" k%x",(u32)*s); n++; }
    kdbg("\n"); alive_t=ticks; proc_terminate(0xCFFFFFFF); }               /* (the code Windows gives a program that hung) */
  watching=0; kernel_panic_regs("the kernel is stuck in a loop: nothing else has run for 40 seconds",&r);
}
/* Why did the desktop stand still? The main loop calls stall_check() every time round. If the last time was over a second ago, the log
   says who had the CPU meanwhile (counted here, at every timer tick), how long the kernel waited for a disk, and the longest time without a
   thread switch, with the place in the code: long means one call held everything up, short that too many threads wanted the CPU. */
const char *volatile disk_doing;                                         /* disk.c: "reading" or "writing" while the kernel waits for a disk and nothing else can run */
static struct { u32 ms[MAXPROC], disk, hold; u64 rip; int who; } st;
static void stall_count(u64 rip){                                        /* (of the first core, where the desktop runs) */
  int i=slot_pid(scs[0].slot); u32 hold=ticks-scs[0].slice_t0; st.ms[i]++; if(disk_doing) st.disk++;
  if(hold>st.hold){ st.hold=hold; st.rip=rip; st.who=i; }
}
void stall_check(void){
  static u32 seen, said, min_t, min_n, min_ms; u32 gap=ticks-seen;
  if(seen && gap>1000){ min_n++; min_ms+=gap;
    if(said<60){ said++; kdbg("  [stall] the desktop stood still for %u ms, until %u s after boot: waiting for the disk %u ms; longest without a switch %u ms (%s at %s%p); CPU:",
        gap,ticks/1000,st.disk,st.hold,st.who? procs[st.who].name : "the desktop",IN_KERNEL(st.rip)? "k" : "",(void*)st.rip);
      for(int k=0;k<3;k++){ int b=0; for(int i=1;i<MAXPROC;i++) if(st.ms[i]>st.ms[b]) b=i; if(!st.ms[b]) break; kdbg(" %s (%d) %u ms",b? procs[b].name : "desktop",b,st.ms[b]); st.ms[b]=0; }
      kdbg("\n"); } }
  if((u32)(ticks-min_t)>=60000){ if(min_n) kdbg("  [stall] in the last minute: %u times, %u ms in all (%u s after boot)\n",min_n,min_ms,ticks/1000); min_t=ticks; min_n=min_ms=0; }
  memset(&st,0,sizeof st); seen=ticks;
}
static int slot_runnable(int q){
  int k=procs[slot_pid(q)].killer; if(k && k!=q+1) return 0;           /* (its process is ending) */
  if(q<MAXPROC) return procs[q].used && !procs[q].main_done && !procs[q].main_suspended;
  return thread_runnable(q-MAXPROC);
}
int preempts(u64 rip, u64 cs){                                       /* (without the lock: only looks) */
  struct sched *s=mine();
  if((cs!=0x08 && cs!=0x18) || s->slot<=0) return 0;               /* a program's code, 64-bit or 32-bit (not the kernel's own loop) */
  if(IN_KERNEL(rip)){ if(smp_on && preempts(~0ull,cs)){ s->late=1; bkl_work=1; } return 0; }      /* inside the kernel: when its call ends (gate_work) */
  return (u32)(ticks-s->slice_t0)>=SLICE_MS || (wake_pending && s==&scs[ticks%(u32)ncpu]) || !slot_runnable(s->slot);      /* (woken threads: the cores take turns in looking for them, so that nobody's slices are always cut short) */
}
/* Every tick, still on the interrupt stack: is there something for timer_preempt to do? It runs on the thread's own stack, as it may
   switch threads or end the program. */
int timer_wants(u64 rip, u64 cs){
  stall_count(rip); return panic_wanted() || preempts(rip,cs) || (watching && ticks-alive_t>=5000 && (bkl_mine() || cs!=0x08));      /* (when another core has the lock for so long, that core looks: smp.c) */
}
int freeze_wants(void){ return panic_wanted() || (watching && ticks-alive_t>=5000 && bkl_mine()); }
void timer_preempt(u64 rip, u64 cs, const u64 *frame){
  if(panic_wanted()){ static struct panic_regs r; r.rip=frame[10]; r.rsp=frame[13]; r.rbp=frame[0]; kernel_panic_regs("asked for with Ctrl+Alt+Shift+F12: this is what was running",&r); }      /* (before waiting for the lock: whoever has it may be stuck) */
  int had=bkl_mine();
  if(!had){ __asm__ volatile("sti"); bkl_lock(); }                     /* (on the thread's own stack: waiting for the lock need not hold up the clock) */
  if(had || cs!=0x08) freeze_check(frame);
  if(preempts(rip,cs)) schedule();
  bkl_leave(had);
}
/* A program's call into the kernel ends, and bkl_work is set (gate_leave in boot.S). A thread that makes one call after the other, or waits for the lock
   most of the time, is hardly ever met in its own code by the timer: it would keep its core forever. */
void gate_work(void){
  struct sched *s=mine(); if(s->late && s->slot>0) schedule();
  bkl_unlock();
}
int sched_late(void){ for(int i=0;i<ncpu;i++) if(scs[i].late) return 1; return 0; }
static int can(int q, int me){                                         /* may core `me` run this slot now? */
  if(!slot_runnable(q) || (on[q] && on[q]!=me+1)) return 0;
  return !me || (q && !procs[slot_pid(q)].img.is32);
}
int sched_running(int slot){ return on[slot]; }
void sched_new(int slot){ waits[slot]=0; bkl_work=1; }                    /* a new thread: not waiting (as the last one in this slot may have been) */
int sched_idle_cpu(void){ for(int i=1;i<ncpu;i++) if(scs[i].idle) return i; return 0; }
/* bkl_work: is there something for a sleeping core? */
int sched_work(void){
  if(wake_pending || sweep_left) return 1;
  for(int q=1, N=MAXPROC+thr_top;q<N;q++) if(!waits[q] && !on[q] && can(q,1)) return 1;
  return 0;
}
/* Take a process's threads off the other cores (one slot, or all but the caller's), before something they use goes away or because they are
   suspended. The caller has made sure that slot_runnable() refuses them. A thread inside the kernel first finishes its call: the lock is given back
   for that, so what the caller knew may have changed afterwards. */
void sched_stop(int pid, int slot){
  if(!smp_on) return;
  for(;;){
    int me=cpu_no(), busy=0;
    for(int i=0;i<ncpu;i++){ int q=scs[i].slot; if(i!=me && q>0 && (slot>=0? q==slot : slot_pid(q)==pid)){ busy=1; smp_kick(i); } }
    if(!busy) return;
    bkl_unlock(); for(int i=0;i<200;i++) __asm__ volatile("pause"); bkl_lock();
    if(scs[me].slot>0 && !slot_runnable(scs[me].slot)) schedule();         /* (somebody stops this thread meanwhile) */
  }
}
/* Run the next runnable thread: slots 0..MAXPROC-1 are the processes' main threads, MAXPROC.. the extra threads (thread.c). */
void schedule(void){
  struct sched *s=mine(); const int me=(int)(s-scs);
  s->slice_t0=alive_t=ticks; s->late=0;
  const int N=MAXPROC+thr_top; int pos=s->slot;
  if(pos>=0) waits[pos]= pos && from_wait;
  from_wait=0;
  if(tick_sweep){ tick_sweep=0; wake_pending=1; }
  if(!pos){ desk_t=ticks; desk_ms=ticks-desk_in; if(desk_ms>50) desk_ms=50; }
  if(s->in_ring || wake_pending){ if(!sweep_left && pos>=0) sweep=pos; sweep_left=N; wake_pending=0; if(s->in_ring) s->ring_t=ticks; s->in_ring=0; }               /* (woken again during a sweep: it goes on from where it is, so that everybody gets a turn) */
  int pick=-1;
  if(!me && pos && (u32)(ticks-desk_t)>=(desk_ms*2>DESK_MS? desk_ms*2 : DESK_MS) && slot_runnable(0)) pick=0;
  const int help= !me && sched_idle_cpu();                                /* threads that compute are better off on a core that sleeps: the desktop keeps this one */
  for(int late=0;late<2 && pick<0;late++){
    while(pick<0 && sweep_left && (late || (u32)(ticks-s->ring_t)<SLICE_MS)){       /* the next waiting thread */
      sweep=(sweep+1)%N; sweep_left--;
      if(sweep!=pos && waits[sweep] && can(sweep,me)) pick=sweep; }
    for(int k=1;k<=N && pick<0 && !late;k++){                              /* the round: the threads that are not waiting */
      int q=(ring+k)%N;
      if(waits[q] || !can(q,me)) continue;
      if(help && q && can(q,1)){ bkl_work=1; continue; }
      pick=ring=q; s->in_ring=1;
    }
  }
  if(pick<0 && !me) pick=0;                                               /* (never: the desktop does not wait) */
  if(!pick) desk_in=ticks;
  if(sweep_left && ncpu>1) bkl_work=1;                                    /* this one may go on for long: another core does the rest */
  {
    int q=pick;                                                           /* -1: nothing to do for this core, it goes to sleep */
    if(q==pos) return;
    u64 *save= pos<0? &s->idle_rsp : cur_thr? &cur_thr->rsp : &cur->rsp, next;
    __asm__ volatile("cli");
    if(pos>=0) on[pos]=0;
    if(q<0){ cur=&procs[0]; cur_thr=0; cur_teb=0; next=s->idle_rsp; }
    else if(q<MAXPROC){ cur=&procs[q]; cur_thr=0; cur_teb=cur->teb; next=cur->rsp; }
    else { struct thread *t=&threads[q-MAXPROC]; cur=&procs[t->pid]; cur_thr=t; cur_teb=t->teb; next=t->rsp; }
    s->slot=q; if(q>=0) on[q]=(u8)(me+1);
    win32_set_context(cur); bkl_sync_cur();
    ctx_switch(save,next);
    __asm__ volatile("sti");                       /* resumed: back in the previous thread's context */
    return;
  }
}
/* Sleep until an interrupt. `idle` is only set while the core has the lock, and interrupts stay off until it sleeps: a kick cannot get lost. */
static void sleep_core(struct sched *s){
  __asm__ volatile("cli"); s->idle=1; bkl_unlock(); __asm__ volatile("sti; hlt"); bkl_lock(); s->idle=0;
}
void sched_idle_loop(void){                                               /* the other cores (smp.c) start and rest here */
  struct sched *s=mine(); bkl_lock();
  for(;;){ schedule(); sleep_core(s); }
}
/* Wait for something to happen: let other processes run; sleep the CPU if nobody else wants it. */
void idle_wait(void){
  static u32 last;
  net_poll(); disk_pump();
  if(procs_alive()==0 || cur==&procs[0]){ if(last==ticks && !wake_pending && !sweep_left) sleep_core(scs); last=ticks; }   /* (not while a woken thread waits for its turn) */
  from_wait=1; schedule();
}

void proc_main(void){
  struct proc *p=cur;
  dll_init_owner(p->pid);
  if(p->img.is32) wow_main(p);                                             /* a 32-bit program: run in compatibility mode (wow.c) */
  win32_run_tls_callbacks(p);
  int code=PROG(p->img.entry,((int (WINAPI*)(void))p->img.entry)());
  proc_exit(code);
}
static void release_pipes(struct proc *p){                 /* the child's copies of its redirected stdin/stdout go away with it: readers then see end-of-file */
  fs_proc_exit(p->pid);                                            /* a big file it was reading in */
  { void std_proc_exit(struct proc *p); std_proc_exit(p); }
  pipe_proc_exit(p->pid);                                          /* pending pipe reads go (their buffers are gone), then every pipe end it held */
  { void ws_proc_exit(int pid); ws_proc_exit(p->pid); }            /* and its sockets */
  for(int k=0;k<p->ninh;k++){ u64 h=p->inh[k]; if(map_is_handle(h)) map_close(h); }   /* inherited mappings (objects: kobj_proc_exit) */
  p->ninh=0;
}
/* Whoever started a program can ask how it ended for as long as it keeps the process handle, also after the end (git: OpenProcess on a helper that
   was quicker than git itself). So a slot, which is the process's id, goes to another program only when nobody holds it, or nothing else is free */
static u8 held_by[MAXPROC], held_n[MAXPROC];
void proc_hold(int pid, int first){ if(first){ held_by[pid]=(u8)cur->pid; held_n[pid]=1; } else if(held_n[pid] && held_by[pid]==cur->pid && held_n[pid]<255) held_n[pid]++; }
void proc_let_go(int pid){ if(held_n[pid] && held_by[pid]==cur->pid) held_n[pid]--; }
int proc_held(int pid){ return held_n[pid] && held_by[pid]==cur->pid; }
static void held_exit(int pid){ for(int i=0;i<MAXPROC;i++) if(held_by[i]==pid) held_n[i]=0; }
void proc_exit(int code){
  struct proc *p=cur; int slot=mine()->slot;
  if(p->killer && p->killer!=slot+1) for(;;) schedule();                 /* another of its threads is ending it already, or somebody else is */
  p->killer=slot+1; sched_stop(p->pid,-1);
  proc_last_exit[p->pid]=code;
  release_pipes(p);
  p->cap_on=0;                                        /* nothing it has left to say belongs in the terminal's output */
  knote("\n< %s exited with code %u (0x%x)\n",p->name,(u32)code,(u32)code);
  wm_cleanup(p->pid);
  winmm_proc_exit(p->pid); audio_proc_exit(p->pid);   /* its sound devices and streams (before its memory goes) */
  thread_kill_all(p->pid); install_finish(p->pid);    /* (an update it was writing) */
  int detach=!p->exiting && !p->crashed; p->exiting=1;            /* DllMain(DETACH) runs once, and not after a crash (as on Windows) */
  if(detach) dll_exit(p->pid); else dll_cleanup(p->pid);
  vmem_cleanup(p->pid);
  heap_free_process(p->pid); pe_proc_exit(p->pid);    /* its HeapAlloc / malloc memory it never freed */
  kobj_proc_exit(p->pid);                             /* and the events, mutexes, threads ... it still had handles to */
  { extern void veh_proc_exit(int); veh_proc_exit(p->pid); seh_proc_exit(p->pid); }   /* its exception handlers, function tables and filter */
  pe_unload(p->img.base); if(p->cr3){ p->cr3=0; mm_space_use(0); mm_space_free(p->pid); }
  held_exit(p->pid); p->used=0;
  for(;;) schedule();                                /* never resumed */
}

void proc_terminate(int code){ cur->crashed=1; proc_exit(code); }   /* end the program without running its DLLs' detach code (crashes, fail-fast) */
void proc_kill(int pid){                             /* close button on a window whose program has no message loop */
  if(pid<=0||pid>=MAXPROC||!procs[pid].used) return;
  struct proc *p=&procs[pid];
  if(p==cur) proc_exit(0xC000013A);
  p->killer=-1; sched_stop(pid,-1);
  if(!p->used || p->killer!=-1) return;                                   /* (it ended by itself meanwhile) */
  release_pipes(p);
  knote("\n< %s closed\n",p->name);
  held_exit(pid); wm_cleanup(pid); p->used=0; thread_kill_all(pid); install_finish(pid); dll_cleanup(pid); vmem_cleanup(pid); heap_free_process(pid); pe_proc_exit(pid); kobj_proc_exit(pid); { extern void veh_proc_exit(int); veh_proc_exit(pid); seh_proc_exit(pid); } pe_unload(p->img.base); if(p->cr3){ p->cr3=0; mm_space_free(pid); }
}

static int name_matches(const char *app, const char *want){             /* "notepad" matches "notepad.exe" */
  if(!stricmp(app,want)) return 1;
  unsigned l=strlen(app); return l>4 && !stricmp(app+l-4,".exe") && strlen(want)==l-4 && !strncmp_ci(app,want,l-4);
}
static char next_exe[FS_PATH];                       /* canonical path of the .exe about to start (proc_set_next_exe) */
void proc_set_next_exe(const char *canon){ unsigned k=0; if(canon) for(;canon[k]&&k<FS_PATH-1;k++) next_exe[k]=canon[k]; next_exe[k]=0; }
static int spawn_core(const char *display, const void *data, u64 size, const char *cmdline, const char *cwd){
  char exe[FS_PATH]; memcpy(exe,next_exe,sizeof exe); next_exe[0]=0;
  int slot=-1; for(int i=1;i<MAXPROC;i++) if(!procs[i].used){ if(!held_n[i]){ slot=i; break; } if(slot<0) slot=i; }
  if(slot>0) held_n[slot]=0;
  if(slot<0){ kdbg("  [proc!] %s cannot start: %d programs are running already\n",display,MAXPROC-1); return -1; }
  struct proc *p=&procs[slot];
  knote("\n> Starting %s (%u bytes)\n",display,(u32)size); con_quiet++;
  struct pe_image img; dll_cleanup(slot); memcpy(procs[slot].exe,exe,sizeof exe); pe_owner=slot;
  u64 mine_=mm_space_use(cur->cr3); int bad=pe_load(data,size,&img); pe_owner=0; con_quiet--;
  u64 cr3=mm_space_use(mine_); if(cr3==mine_) cr3=0;                      /* (a 32-bit program was loaded into page tables of its own) */
  if(bad){ mm_space_free(slot); dll_cleanup(slot); return -1; }
  if(p->cap) heap_free(p->cap);
  if(vmem_owns(p->img.stack_lo)) vmem_release((void*)p->img.stack_lo);       /* the previous program's stack in this slot (it no longer runs) */
  memset(p,0,sizeof *p); p->used=1; p->pid=slot; p->launch=cur->launch; p->con_w=cur->con_w; p->con_h=cur->con_h; memcpy(p->exe,exe,sizeof exe); ucrt_proc_reset(slot); thread_proc_reset(slot); com_proc_reset(slot); { void win32_atexit_reset(int pid); win32_atexit_reset(slot); void env_reset(int pid); env_reset(slot); }
  unsigned i=0; for(;display[i]&&i<31;i++) p->name[i]=display[i]; proc_last_exit[slot]=259;
  if(cwd) fs_canon_root(cwd,p->cwd,sizeof p->cwd);                      /* ("C:\Programs\x" from CreateProcess, "/Desktop" or "Desktop" from Willows itself) */
  p->img=img; p->cr3=cr3;
  win32_init_proc(p,&img,cmdline? cmdline : display);
  int quiet= name_matches(p->name,"wificon");                           /* its argument is a network's name, which the log leaves out: people share logs */
  kdbg("  [proc] pid %d command line: %s (%d arguments)\n",slot,quiet? "wificon ..." : p->cmdline,p->argc);
  u64 *sp=(u64*)(img.stack_top&~15ull); sp-=8;        /* r15 r14 r13 r12 rbx rbp ret + pad */
  for(int k=0;k<6;k++) sp[k]=0;
  sp[6]=(u64)proc_start;
  sp-=20; for(int k=0;k<20;k++) sp[k]=0;              /* the saved xmm6-xmm15 area that ctx_switch restores first */
  p->rsp=(u64)sp; sched_new(slot);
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
