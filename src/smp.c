#include "kernel.h"
/* More CPU cores. The firmware lists them in the ACPI table "APIC" (the MADT); all but the one that booted sleep until they get an INIT
   and a start-up message through the local APIC (Intel SDM vol. 3, "Multiple-Processor Initialization"). They wake up in 16-bit real mode
   at a page below 1 MB: ap_boot in boot.S, copied there, brings them to 64-bit mode and ap_main.

   So far the other cores only get that far and then sleep: nothing runs on them yet (docs/INTERNALS.md, "CPU cores"). They are left
   alone unless C:\System\cores.cfg says how many to use ("4", or "all"). "gates" there uses one core, but with the lock below. */
struct cpu cpus[MAXCPU]; int ncpu=1, ncpu_found=1;
static u64 apic_base; static int x2;                                      /* x2: the firmware chose x2APIC mode, where the registers are MSRs */

static u64 rdmsr(u32 r){ u32 lo, hi; __asm__ volatile("rdmsr":"=a"(lo),"=d"(hi):"c"(r)); return (u64)hi<<32|lo; }
static void wrmsr(u32 r, u64 v){ __asm__ volatile("wrmsr"::"c"(r),"a"((u32)v),"d"((u32)(v>>32))); }
static u64 rdtsc(void){ u32 lo, hi; __asm__ volatile("rdtsc":"=a"(lo),"=d"(hi)); return (u64)hi<<32|lo; }
static u32 apic_rd(u32 r){ return x2? (u32)rdmsr(0x800+(r>>4)) : *(volatile u32*)(apic_base+r); }
static void apic_wr(u32 r, u32 v){ if(x2) wrmsr(0x800+(r>>4),v); else *(volatile u32*)(apic_base+r)=v; }
static u32 apic_id(void){ u32 v=apic_rd(0x20); return x2? v : v>>24; }
static int apic_send(u32 to, u32 cmd){                                     /* 0: delivered (or on its way) */
  if(x2){ __asm__ volatile("mfence; lfence"); wrmsr(0x830,(u64)to<<32|cmd); return 0; }
  apic_wr(0x310,to<<24); apic_wr(0x300,cmd);
  for(int i=0;i<1000000;i++){ if(!(apic_rd(0x300)&(1u<<12))) return 0; __asm__ volatile("pause"); }
  return -1;
}

/* ---- the kernel's lock ----
   Only one core at a time runs kernel code, so everything that relies on "the kernel is never preempted" stays true. It belongs to a core, not to a
   thread: schedule() switches threads with the lock held, and the next thread gives it back when it returns to its program's code. The
   core that takes it puts its own thread into cur, cur_thr and cur_teb. */
int smp_on; volatile int bkl_owner=-1; u64 bkl_waits, gate_odd;
_Static_assert(sizeof(struct cpu)==256,"struct cpu: gate_enter in boot.S finds a core's by shifting its number");
int cpu_no(void){ u32 v; __asm__ volatile("lsl %1,%0":"=r"(v):"r"(0x38):"cc"); return (int)v; }
int bkl_mine(void){ return !smp_on || bkl_owner==cpu_no(); }
static int bkl_try(void){
  int none=-1, me=cpu_no(); if(!__atomic_compare_exchange_n(&bkl_owner,&none,me,0,__ATOMIC_ACQUIRE,__ATOMIC_RELAXED)) return 0;
  struct cpu *c=&cpus[me]; cur=c->cur; cur_thr=c->thr; cur_teb=c->teb; return 1;
}
void bkl_lock(void){ if(!smp_on) return; while(!bkl_try()) __asm__ volatile("pause"); }
void bkl_unlock(void){ if(smp_on) __atomic_store_n(&bkl_owner,-1,__ATOMIC_RELEASE); }
int bkl_enter(void){ if(bkl_mine()) return 1; bkl_lock(); return 0; }        /* for code that may have it already: bkl_leave(bkl_enter()) */
void bkl_leave(int was){ if(!was) bkl_unlock(); }
void bkl_sync_cur(void){ if(smp_on){ struct cpu *c=&cpus[cpu_no()]; c->cur=cur; c->thr=cur_thr; c->teb=cur_teb; } }      /* after a thread switch */
/* around calls into programs (PROG in kernel.h). A thread or callback whose function is the kernel's own keeps the lock. */
int prog_out(u64 fn){ if(!smp_on || (fn>=0x100000 && fn<(u64)kernel_text_end) || !bkl_mine()) return 0; bkl_unlock(); return 1; }
void prog_in(int was){ if(was) bkl_lock(); }
/* continue a program from a CONTEXT (exceptions, unwinding): it goes on without the lock */
extern void ctx_resume(void *ctx) __attribute__((noreturn));
void ctx_restore(void *ctx) __attribute__((noreturn));
void ctx_restore(void *ctx){ if(smp_on && *(u64*)((u8*)ctx+0xf8)>=(u64)kernel_text_end && bkl_mine()) bkl_unlock(); ctx_resume(ctx); }

/* ---- gates ----
   What a program gets instead of the address of a kernel function (imports, GetProcAddress, COM vtables): code that takes the lock
   (gate_enter in boot.S). Without smp_on it gets the function itself. */
extern char gate_enter[], gate_enter_va[]; static char *const gate_to[2]={gate_enter,gate_enter_va};
static int has(const char *s, const char *w){ for(;*s;s++){ const char *a=s, *b=w; while(*b && *a==*b){ a++; b++; } if(!*b) return 1; } return 0; }
static int ungated(const char *name){
  /* these look at their caller's frame, and take the lock themselves (seh.c); or they only touch the memory they are given: quicker without */
  static const char *const no[]={"RtlCaptureContext","RaiseException","RtlRaiseException","RtlUnwind","RtlUnwindEx",
    "memcpy","memmove","memset","memcmp","memchr","strlen","strcmp","strncmp","strcpy","strncpy","strcat","strchr","strrchr","strstr","lstrlenA","lstrlenW",
    "wcslen","wcscmp","wcsncmp","wcscpy","wcsncpy","wcschr","wcsrchr","wcsstr","wmemcpy","wmemmove","wmemset","wmemcmp","wmemchr",
    "InterlockedIncrement","InterlockedDecrement","InterlockedExchange","InterlockedExchangeAdd","InterlockedCompareExchange","InterlockedCompareExchange64",
    "InterlockedExchange64","InterlockedExchangeAdd64","InterlockedIncrement64","InterlockedDecrement64","InterlockedOr","InterlockedAnd",
    "InterlockedExchangePointer","InterlockedCompareExchangePointer"};
  for(unsigned i=0;i<sizeof no/sizeof *no;i++) if(!strcmp(name,no[i])) return 1;
  return 0;
}
void *gate_for(void *fn, const char *name){
  u64 a=(u64)fn; if(!smp_on || a<0x100000 || a>=(u64)kernel_text_end || (name && ungated(name))) return fn;      /* (imports can also be variables, or functions of the program's DLLs) */
  static struct { void *fn; u8 *gate; } tab[16384]; static u8 *room; static u32 left, n;
  u32 h=(u32)(a*2654435761u>>7)&16383; for(;tab[h].fn;h=(h+1)&16383) if(tab[h].fn==fn) return tab[h].gate;
  if(!left){ room=kmalloc(65536,32); left= room? 65536/32 : 0; }
  if(!left || n>=16000) kernel_panic("no room for a gate (%s)",name? name : "?");
  u8 *g=room; room+=32; left--; n++;
  int va= name && (has(name,"printf") || has(name,"scanf"));
  g[0]=0x49; g[1]=0xBB; *(u64*)(g+2)=a;                                      /* mov r11, fn */
  g[10]=0xFF; g[11]=0x24; g[12]=0x25; *(u32*)(g+13)=(u32)(u64)&gate_to[va];     /* jmp [gate_to+va] */
  tab[h].fn=fn; tab[h].gate=g; return g;
}
/* CALLER(): a function called through a gate returns into the gate, whose own return address lies above the arguments it copied */
void *caller_of(void *ret, u64 cfa){
  extern char gate_leave[], gate_leave_va[];
  if(ret==gate_leave) return *(void**)(cfa+128+8);
  if(ret==gate_leave_va) return *(void**)(cfa+560+8);
  return ret;
}
void gate_table(void **t, u64 n){ for(u64 i=0;i<n;i++) t[i]=gate_for(t[i],0); }        /* a COM object's functions; other words stay as they are */
static void gates_on(void){
  extern void *wasapi_ro[], *wasapi_ro_end[]; extern void dwrite_gates(void);
  cpus[0].cur=cur; cpus[0].thr=cur_thr; cpus[0].teb=cur_teb; bkl_owner=0; smp_on=1;
  gate_table(wasapi_ro,(u64)(wasapi_ro_end-wasapi_ro)); dwrite_gates();
}
/* a program's call that came in with the lock held: somewhere a call into the program lacks its PROG(). Harmless, but the other cores waited. */
void smp_check(void){
  static u64 said[32]; static int n; u64 a=gate_odd; if(!a) return; gate_odd=0;
  for(int i=0;i<n;i++) if(said[i]==a) return;
  if(n==32) return; said[n++]=a; char at[64]; if(!dll_addr_name(a,at,sizeof at)) ksnprintf(at,sizeof at,"%p",(void*)a);
  kdbg("  [smp!] %s calls the kernel from a callback that still has the kernel's lock\n",at);
}

/* the cores in the MADT; entries that are switched off are places for cores the PC does not have */
static void add_cpu(u32 id, u32 flags){
  if(!(flags&1) || id==cpus[0].apic) return;
  for(int i=0;i<ncpu_found;i++) if(cpus[i].apic==id) return;               /* (some firmware lists a core as both kinds of entry) */
  if(ncpu_found<MAXCPU){ cpus[ncpu_found].n=ncpu_found; cpus[ncpu_found++].apic=id; }
}
static void read_madt(void){
  const u8 *t=acpi_find_table("APIC"); if(!t) return;
  u32 len=*(const u32*)(t+4); if(len<44 || len>0x10000) return;
  for(u32 o=44; o+2<=len; ){
    const u8 *e=t+o; u32 n=e[1]; if(n<2 || o+n>len) break;
    if(e[0]==0 && n>=8) add_cpu(e[3],*(const u32*)(e+4));                  /* a core with a local APIC */
    if(e[0]==9 && n>=16 && x2) add_cpu(*(const u32*)(e+4),*(const u32*)(e+8));   /* one with an x2APIC (IDs above 254) */
    o+=n;
  }
}

/* ---- starting them ---- */
extern char ap_boot[], ap_boot_end[], ap_boot_args[];
struct ap_args { u64 stack, entry, cpu; u32 cr3; };                        /* as ap_boot_args in boot.S */
static u64 low_page(const struct mb_info *m){                               /* a page of RAM below 640 KB, away from the BIOS data at both ends */
  if(!(m->flags&0x40)) return 0;
  for(u64 p=0x8000; p<0x80000; p+=4096) for(u32 off=0; off+24<=m->mmap_len; ){
    const u8 *e=(const u8*)(u64)(m->mmap_addr+off); u64 base=*(const u64*)(e+4), n=*(const u64*)(e+12);
    if(*(const u32*)(e+20)==1 && p>=base && p+4096<=base+n) return p;
    off+=*(const u32*)e+4; }
  return 0;
}
static void sleep_ms(u32 ms){ u32 t=ticks; while((u32)(ticks-t)<=ms) __asm__ volatile("hlt"); }
static u64 boot_pat, boot_cr0, boot_cr4;
void ap_main(struct cpu *c){
  __asm__ volatile("mov %0,%%cr4; mov %1,%%cr0"::"r"(boot_cr4),"r"(boot_cr0));     /* as on the first core: SSE, write protection */
  __asm__ volatile("fninit"); wrmsr(0x277,boot_pat);                       /* (and the same meaning of the page tables' cache bits) */
  idt_init_cpu(c);
  if(x2 && !(rdmsr(0x1B)&0x400)) wrmsr(0x1B,rdmsr(0x1B)|0xC00);
  apic_wr(0xF0,0x1FF); apic_wr(0x350,0x10000); apic_wr(0x360,0x400); if(!x2) apic_wr(0x80,0);   /* on; the 8259 stays the first core's; NMI; accept everything */
  c->tsc0=rdtsc(); __atomic_store_n(&c->online,1,__ATOMIC_RELEASE);
  for(;;) __asm__ volatile("cli; hlt");
}
static int start_cpu(struct cpu *c, u64 page){
  c->stack=kmalloc(16384,16); if(!c->stack) return -1;
  struct ap_args *a=(struct ap_args *)(page+(u64)(ap_boot_args-ap_boot));
  extern u64 pml4[]; a->stack=(u64)c->stack+16384; a->entry=(u64)ap_main; a->cpu=(u64)c; a->cr3=(u32)(u64)pml4;
  __atomic_thread_fence(__ATOMIC_SEQ_CST);
  apic_send(c->apic,0x4500); sleep_ms(10);                                 /* INIT */
  for(int k=0;k<2 && !c->online;k++){ apic_send(c->apic,0x4600|(u32)(page>>12)); sleep_ms(k? 100 : 2); }     /* start-up; once more for a core that missed it */
  if(!__atomic_load_n(&c->online,__ATOMIC_ACQUIRE)){ apic_send(c->apic,0x4500); return -1; }      /* (back to sleep: it must not wake up later, when the page has other contents) */
  return 0;
}
static int gates;
static int wanted(void){                                                    /* C:\System\cores.cfg */
  struct ramfile *f=fs_find("/System/cores.cfg"); if(!f || f->isdir || !fs_load(f) || !f->size) return 1;
  if((f->data[0]|32)=='g'){ gates=1; return 1; }                            /* "gates": one core, but with the lock and the gates (tests) */
  if((f->data[0]|32)=='a') return MAXCPU;
  int n=0; for(u64 i=0;i<f->size && f->data[i]>='0' && f->data[i]<='9' && n<1000;i++) n=n*10+f->data[i]-'0';
  return n<1? 1 : n>MAXCPU? MAXCPU : n;
}
void smp_init(const struct mb_info *m){
  u64 b=rdmsr(0x1B); if(!(b&0x800)){ kdbg("  [smp] no local APIC: one core\n"); return; }
  apic_base=b&0xFFFFFF000ull; x2=(b&0x400)!=0; if(!x2 && apic_base>=0x100000000ull) return;
  cpus[0].apic=apic_id(); cpus[0].online=1; read_madt();
  int want=wanted(); if(want>ncpu_found) want=ncpu_found;
  if(want>1){
    u64 page=low_page(m); if(!page){ kdbg("  [smp!] no free memory below 640 KB to start the other cores from\n"); want=1; }
    else {
      static u8 keep[4096]; memcpy(keep,(void*)page,4096); memcpy((void*)page,ap_boot,(u64)(ap_boot_end-ap_boot));
      __asm__ volatile("mov %%cr0,%0; mov %%cr4,%1":"=r"(boot_cr0),"=r"(boot_cr4)); boot_pat=rdmsr(0x277);
      for(int i=1;i<ncpu_found && ncpu<want;i++){
        if(start_cpu(&cpus[i],page)) kdbg("  [smp!] core %d (APIC %u) does not start\n",i,cpus[i].apic); else ncpu++; }
      memcpy((void*)page,keep,4096); } }
  if(ncpu>1 || gates) gates_on();
  kprintf("CPU cores: %d found, %d started%s\n",ncpu_found,ncpu,smp_on? ", gates on" : "");
}
