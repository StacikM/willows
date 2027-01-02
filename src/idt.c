#include "kernel.h"
struct idt_ent { u16 lo, sel; u8 ist, flags; u16 mid; u32 hi, zero; } __attribute__((packed));
static struct idt_ent idt[256];
extern u64 isr_table[32]; extern void irq0_stub(void), irq1_stub(void), irq12_stub(void);
volatile u32 ticks;

static void set_gate(int n, u64 h){ idt[n]=(struct idt_ent){h&0xFFFF,0x08,0,0x8E,(h>>16)&0xFFFF,(u32)(h>>32),0}; }
/* TSS with an interrupt stack (IST1) for page faults and double faults: programs' stacks grow on demand (vmem.c), and the page fault
   that grows one happens on that very stack - the CPU could not push the exception frame there.
   IST2 is for the interrupts, for the same reason and a worse one: when the CPU faults while it pushes an interrupt's frame, the page
   fault is handled and the program goes on, but the interrupt is gone. The 8259 has already handed it out and waits for its
   end-of-interrupt forever: no timer any more, everything stands still (or no keyboard and touchpad). */
struct tss64 { u32 r0; u64 rsp[3]; u64 r1; u64 ist[7]; u64 r2; u16 r3, iomap; } __attribute__((packed));
static struct tss64 tss __attribute__((aligned(16)));
static u8 ist_stack[32768] __attribute__((aligned(16))), irq_stack[32768] __attribute__((aligned(16)));
static void tss_load(struct tss64 *t, u64 *desc, u8 *ist1_end, u8 *ist2_end){
  memset(t,0,sizeof *t); t->ist[0]=(u64)ist1_end; t->ist[1]=(u64)ist2_end; t->iomap=sizeof *t;
  u64 b=(u64)t, lim=sizeof *t-1;
  desc[0]=(lim&0xFFFF)|((b&0xFFFFFF)<<16)|(0x89ull<<40)|(((lim>>16)&0xF)<<48)|(((b>>24)&0xFF)<<56);   /* present, 64-bit TSS (available) */
  desc[1]=b>>32;
  __asm__ volatile("ltr %w0"::"r"((u16)0x28));
}
/* another core: the same interrupt table, its own GDT, TSS and interrupt stacks */
void idt_init_cpu(struct cpu *c){
  extern u64 gdt64[]; _Static_assert(sizeof c->tss==sizeof(struct tss64),"struct cpu: the TSS's size");
  for(int i=0;i<5;i++) c->gdt[i]=gdt64[i];
  c->gdt[7]=0x0040920000000000ull|(u64)c->n;                             /* its number, for cpu_no() */
  struct { u16 lim; u64 base; } __attribute__((packed)) g={sizeof c->gdt-1,(u64)c->gdt}, d={sizeof idt-1,(u64)idt};
  __asm__ volatile("lgdt %0; mov %1,%%ds; mov %1,%%es; mov %1,%%ss"::"m"(g),"r"(0x10));      /* (CS 0x08 is the same as in ap_boot's own GDT) */
  u8 *s=kmalloc(65536,16); if(s) tss_load((struct tss64 *)c->tss,c->gdt+5,s+32768,s+65536);
  __asm__ volatile("lidt %0"::"m"(d));
}
static void tss_init(void){
  extern u64 gdt64_tss[2]; tss_load(&tss,gdt64_tss,ist_stack+sizeof ist_stack,irq_stack+sizeof irq_stack);
  idt[14].ist=1; idt[8].ist=1;                                          /* page fault, double fault */
  u64 cr0; __asm__ volatile("mov %%cr0,%0":"=r"(cr0)); cr0|=1ull<<16; __asm__ volatile("mov %0,%%cr0"::"r"(cr0));   /* WP: read-only pages hold for the kernel too (shared image pages, pe.c) */
}
void idt_init(void){
  for(int i=0;i<32;i++) set_gate(i,isr_table[i]);
  tss_init();
  set_gate(0x20,(u64)irq0_stub); set_gate(0x21,(u64)irq1_stub); set_gate(0x2C,(u64)irq12_stub);
  /* Spurious interrupts: a real 8259 delivers IRQ 7 (or 15 from the second chip) when a request goes away before it is
     acknowledged, which happens on real hardware even with the line masked; the local APIC has its own spurious vector. Without
     a gate they would be an empty IDT entry: a crash. */
  extern void irq_spurious_stub(void), irq_spurious15_stub(void);
  extern void ipi_stub(void); set_gate(0xF0,(u64)ipi_stub); idt[0xF0].ist=2;      /* from another core (IPI_VECTOR in smp.c) */
  set_gate(0x27,(u64)irq_spurious_stub); set_gate(0x2F,(u64)irq_spurious15_stub); set_gate(0xFF,(u64)irq_spurious_stub);
  idt[0x20].ist=idt[0x21].ist=idt[0x2C].ist=idt[0x27].ist=idt[0x2F].ist=idt[0xFF].ist=2;
  struct { u16 lim; u64 base; } __attribute__((packed)) d={sizeof idt-1,(u64)idt};
  __asm__ volatile("lidt %0"::"m"(d));
}
/* Willows uses the old 8259 interrupt controllers. Their requests reach the CPU through the local APIC's LINT0 input in
   "virtual wire" mode, which BIOS firmware sets up; UEFI firmware does not have to (its own drivers use the APIC timer), and
   then no timer or keyboard interrupt would ever arrive. So: APIC on, LINT0 = ExtINT (the 8259), LINT1 = NMI, as BIOSes leave it. */
void lapic_virtual_wire(void){
  u32 lo, hi; __asm__ volatile("rdmsr":"=a"(lo),"=d"(hi):"c"(0x1B));
  if(!(lo&0x800)) return;                                                /* APIC globally off: the 8259 is wired to the CPU directly */
  u64 base=((u64)hi<<32|lo)&0xFFFFFF000ull; if(base>=0x100000000ull) return;
  volatile u32 *apic=(volatile u32*)base;
  apic[0xF0/4]=0x1FF;                                                    /* enabled, spurious vector 0xFF */
  apic[0x350/4]=0x700;                                                   /* LINT0: ExtINT, unmasked */
  apic[0x360/4]=0x400;                                                   /* LINT1: NMI */
  apic[0x80/4]=0;                                                        /* task priority: accept everything */
}
void timer_init(void){
  outb(0x20,0x11); outb(0xA0,0x11); outb(0x21,0x20); outb(0xA1,0x28);   /* remap PICs */
  outb(0x21,4); outb(0xA1,2); outb(0x21,1); outb(0xA1,1);
  outb(0x21,0xFE); outb(0xA1,0xFF);                                      /* only IRQ0 */
  outb(0x43,0x34); outb(0x40,1193&0xFF); outb(0x40,1193>>8);             /* ~1000 Hz */
  __asm__ volatile("sti");
}
static void sput(const char *s){ for(;*s;s++){ while(!(inb(0x3FD)&0x20)); outb(0x3F8,*s); } }
void timer_tick(void){ ticks++; usd_tick(); smp_tick(); }
void dev_tick(void){                                                    /* (on the core that has the kernel's lock) */
  ps2_tick(); tp_tick();
  usb_poll();                                                           /* USB keyboards and mice: their reports, key repeat */
  audio_tick();                                                         /* keep the sound card's ring filled */
  if(ticks%3000==0 && cur && cur!=&procs[0] && cur->img.is32){                  /* debugging aid: a 32-bit program that is still running -> its latest Windows calls go to the serial log */
    extern u32 wow_ring[32], wow_pos; extern const char *wow_name(u32);
    sput("[wow] last calls, oldest first:"); for(int i=0;i<32;i++){ sput(" "); sput(wow_name(wow_ring[(wow_pos+i)&31])); } sput("\n");
  }
}

static const char *names[]={"divide error","debug","NMI","breakpoint","overflow","bound range","invalid opcode",
  "device n/a","double fault","","invalid TSS","segment not present","stack fault","general protection","page fault"};
/* exception reports go to the program's console (or the terminal that captures it) AND always to the serial log */
static void WINAPI xprintf(const char *f, ...){
  char b[512]; margs ap; __builtin_ms_va_start(ap,f); kvsnprintf(b,sizeof b,f,ap); __builtin_ms_va_end(ap);
  kprintf("%s",b); if(cur && (cur->cap_on || cur->out_h)) kdbg("%s",b);     /* (captured or piped: the serial log gets it too) */
}
/* crash reports: may this address be read without faulting again? */
static int readable(u64 a){
  extern int vmem_readable(u64 a); extern int mm_in_window(u64 a);
  if(a<0x1000) return 0; if(a>=A32_LO && a<A32_HI) return vmem_readable(a);
  if(a>=WIN_LO && a<WIN_HI && cur && cur->cr3) return mm_space_has(a);
  if(a<0xC0000000ull) return 1;                  /* the identity-mapped low memory (page 0 is unmapped) */
  if(mm_in_window(a)) return 1;
  if(a<0x8000000000ull) return (vm_page_entry(a)&1)!=0;                   /* program and DLL images */
  return vmem_readable(a);
}
/* the C++ class of an object, from MSVC's RTTI: vtable[-1] -> complete object locator -> type descriptor (".?AVname@ns@@") */
static int rtti_name(u64 obj, char *out, int n){
  if(!readable(obj) || !readable(obj+7)) return 0; u64 vt=*(u64*)obj; u64 base, span;
  if(!pe_find_mapping(vt,&base,&span) || !readable(vt-8)) return 0;
  u64 col=*(u64*)(vt-8);
  if(!pe_find_mapping(col,&base,&span) || !readable(col+24)){             /* built without RTTI (Firefox): name the vtable itself */
    char m[64]; if(!dll_addr_name(vt,m,sizeof m)) return 0; int k=0; const char *pre="vtable "; while(*pre && k<n-1) out[k++]=*pre++;
    for(int i=0;m[i] && k<n-1;i++) out[k++]=m[i]; out[k]=0; return 1; }
  u32 sig=*(u32*)col, self=*(u32*)(col+20); if(sig!=1 || col-self!=base) return 0;           /* x64 locators point back at themselves */
  u64 td=base+*(u32*)(col+12); if(!readable(td+16)) return 0; const char *nm=(const char*)(td+16);
  int k=0; for(;k<n-1 && readable((u64)nm+k) && nm[k]; k++) out[k]=nm[k]; out[k]=0; return k>0;
}
static void dump_words(const char *what, u64 a, int n){                   /* words of memory; those pointing into a DLL by name */
  if(!readable(a) || !readable(a+(u64)n*8-1)) return; xprintf("    %s %p:",what,(void*)a); char nm[64];
  for(int i=0;i<n;i++){ u64 v=((u64*)a)[i]; if(dll_addr_name(v,nm,sizeof nm)) xprintf(" +%x=%s",i*8,nm); else if(v) xprintf(" +%x=%p",i*8,(void*)v); }
  xprintf("\n");
}
static void report_objects(struct regs *r){                                /* registers that point at C++ objects, by class */
  static const char *const rn[]={"rcx","rdx","rbx","rsi","rdi","r8","r12","r13","r14","r15"};
  u64 rv[]={r->rcx,r->rdx,r->rbx,r->rsi,r->rdi,r->r8,r->r12,r->r13,r->r14,r->r15}; char nm[96]; int any=0;
  for(unsigned i=0;i<sizeof rv/sizeof *rv;i++) if(rtti_name(rv[i],nm,sizeof nm)){ if(!any) xprintf("    objects:"); any=1; xprintf(" %s=%s",rn[i],nm); }
  if(any) xprintf("\n");
  if(rtti_name(r->rcx,nm,sizeof nm)){                                     /* and the objects in the fields of the one rcx points at (usually 'this') */
    int f=0; for(u64 off=8; off<0x200; off+=8){ if(!readable(r->rcx+off)) break; u64 v=*(u64*)(r->rcx+off); char fn[96];
      if(rtti_name(v,fn,sizeof fn)){ if(!f) xprintf("    fields of rcx:"); f=1; xprintf(" +%x=%s",(u32)off,fn); } }
    if(f) xprintf("\n");
  }
}
/* ---- Windows exception dispatch (seh.c: vectored handlers, then the frames' handlers) ----
   A fault in a program's own code is turned into an EXCEPTION_RECORD + CONTEXT written on the faulting thread's stack, and the
   thread resumes in veh_dispatch, which dispatches it. "Continue execution" resumes from the
   (possibly changed) CONTEXT. If no handler takes it, the instruction runs again with dispatch off for that one fault, so the program
   ends with the usual crash report. The kernel is built with -mgeneral-regs-only, so the program's SSE registers are still intact here. */
extern int veh_count(int pid); extern int veh_call(void *ptrs); extern void ctx_restore(void *ctx) __attribute__((noreturn)); extern char kernel_text_end[];
static u64 *veh_skip[8];                                                  /* threads (by TEB) whose next fault skips dispatch */
static int veh_skip_take(void){ for(int i=0;i<8;i++) if(veh_skip[i] && veh_skip[i]==cur_teb){ veh_skip[i]=0; return 1; } return 0; }
static void veh_skip_set(void){ for(int i=0;i<8;i++) if(!veh_skip[i]){ veh_skip[i]=cur_teb; return; } veh_skip[0]=cur_teb; }
extern int seh_dispatch_fault(u64 *ptrs);
__attribute__((ms_abi, noreturn)) static void veh_dispatch(u64 *ptrs){
  if(!seh_dispatch_fault(ptrs)) veh_skip_set();                          /* vectored handlers, then the frames' handlers (seh.c); unhandled: fault again, this time for the crash report */
  ctx_restore((void *)ptrs[1]);
}
/* what Windows calls a CPU exception; returns the number of parameters in info */
static u32 fault_code(const struct regs *r, u64 cr2, u32 *code, u64 *info){
  u32 n=0;
  switch(r->vec){
    case 0: *code=0xC0000094; break;                                      /* integer divide by zero */
    case 3: *code=0x80000003; n=1; break;                                 /* breakpoint */
    case 4: *code=0xC0000095; break; case 5: *code=0xC000008C; break;
    case 6: *code=0xC000001D; break;                                      /* illegal instruction */
    case 14: *code=0xC0000005; n=2; info[0]= (r->err&16)? 8 : (r->err&2)? 1 : 0; info[1]=cr2; break;   /* access violation: read/write/execute + address */
    case 13: *code=0xC0000005; n=2; info[1]=~0ull; break;
    case 17: *code=0x80000002; break;                                     /* datatype misalignment */
    default: *code=0xC00002B4; break;                                     /* multiple floating point faults */
  }
  return n;
}
/* A fault in 32-bit code: the 32-bit EXCEPTION_RECORD and CONTEXT go on its stack, and it resumes in w32_dispatch(record, context) (wow32.c). */
static int veh_redirect32(struct regs *r, u64 cr2){
  extern char w32_dispatch[]; if(r->cs!=0x18 || IN_KERNEL(r->rip)) return 0;
  u64 top=(u32)r->rsp, here; __asm__ volatile("mov %%rsp,%0":"=r"(here)); if(here<top && top-here<8192) top=here-1024;       /* (as below) */
  u64 c=(top-64-716)&~15ull, rec=c-96, sp=rec-12; for(u64 p=sp&~0xFFFull; p<r->rsp; p+=4096){ vmem_grow_stack(p); if(!readable(p)) return 0; }
  memset((void*)rec,0,96+716); u32 *x=(u32*)c, *e=(u32*)rec; u64 info[2]={0,0}; u32 rip=(u32)(r->vec==3? r->rip-1 : r->rip);
  x[0]=0x1003F; __asm__ volatile("fnsave %0; fwait; frstor %0":"+m"(*(u8 (*)[108])(x+7)));       /* everything */
  { static u8 fx[512] __attribute__((aligned(16))); __asm__ volatile("fxsave %0":"=m"(fx)); memcpy(x+51,fx,512); }                              /* (fxsave wants an aligned address, which this place in the CONTEXT is not) */
  x[37]=x[38]=x[50]=0x10; x[36]=0x20; x[39]=(u32)r->rdi; x[40]=(u32)r->rsi; x[41]=(u32)r->rbx; x[42]=(u32)r->rdx; x[43]=(u32)r->rcx; x[44]=(u32)r->rax; x[45]=(u32)r->rbp; x[46]=rip; x[47]=0x18; x[48]=(u32)r->rflags; x[49]=(u32)r->rsp;
  e[4]=fault_code(r,cr2,&e[0],info); e[3]=rip; e[5]=(u32)info[0]; e[6]=(u32)info[1];
  u32 *s=(u32*)sp; s[0]=0; s[1]=(u32)rec; s[2]=(u32)c; r->rsp=sp; r->rip=(u64)w32_dispatch; r->rflags&=~0x500ull; return 1;
}
static int veh_redirect(struct regs *r, u64 cr2){
  static const u8 ok[32]={[0]=1,[3]=1,[4]=1,[5]=1,[6]=1,[13]=1,[14]=1,[16]=1,[17]=1,[19]=1};
  if(r->vec>=32 || !ok[r->vec] || cur==&procs[0] || !cur_teb) return 0;
  if(cur->img.is32) return veh_redirect32(r,cr2);
  if(IN_KERNEL(r->rip) || r->rip<0x10000) return 0;                            /* inside the kernel (a Windows API): not the program's fault to handle */
  if(veh_skip_take()) return 0;                                           /* (every program fault goes to dispatch: its frames may handle it) */
  /* Only page faults run on a stack of their own: for the others, this very function is running just below r->rsp, and has to write below
     itself (1 KB: what it calls). Its frames are gone when the thread resumes. */
  u64 top=r->rsp, here; __asm__ volatile("mov %%rsp,%0":"=r"(here)); if(here<top && top-here<8192) top=here-1024;
  u64 base=(top-128-(0x4d0+0x98+16+0x80))&~0xFull;                       /* CONTEXT, EXCEPTION_RECORD, EXCEPTION_POINTERS, call frame */
  u64 sp=base-0x30-8;                                                     /* where the thread goes on: as if called (a return slot and 32 bytes of home space above it), below all of these, as its frames grow down */
  for(u64 p=sp&~0xFFFull; p<r->rsp; p+=4096){ vmem_grow_stack(p); if(!readable(p)) return 0; }
  u8 *ctx=(u8 *)base; memset(ctx,0,0x4d0+0x98+16);
  u8 *rec=ctx+0x4d0; u64 *ptrs=(u64 *)(rec+0x98); ptrs[0]=(u64)rec; ptrs[1]=(u64)ctx;
  __asm__ volatile("fxsave64 %0" : "=m"(*(u8 (*)[512])(ctx+0x100)));
  u64 rip= r->vec==3? r->rip-1 : r->rip;                                  /* int3: report the breakpoint instruction itself, as Windows does */
  *(u32 *)(ctx+0x30)=0x10001F; *(u32 *)(ctx+0x34)=*(u32 *)(ctx+0x100+24);
  *(u16 *)(ctx+0x38)=(u16)r->cs; *(u16 *)(ctx+0x42)=(u16)r->ss; *(u32 *)(ctx+0x44)=(u32)r->rflags;
  u64 gp[16]={r->rax,r->rcx,r->rdx,r->rbx,r->rsp,r->rbp,r->rsi,r->rdi,r->r8,r->r9,r->r10,r->r11,r->r12,r->r13,r->r14,r->r15};
  memcpy(ctx+0x78,gp,sizeof gp); *(u64 *)(ctx+0xf8)=rip;
  u32 code; u64 info[2]={0,0}; u32 n=fault_code(r,cr2,&code,info);
  *(u32 *)rec=code; *(u64 *)(rec+0x10)=rip; *(u32 *)(rec+0x18)=n; memcpy(rec+0x20,info,sizeof info);
  *(u64 *)sp=0;
  r->rsp=sp; r->rip=(u64)veh_dispatch; r->rcx=(u64)ptrs; r->rflags&=~0x500ull;   /* (DF and TF off, as for any call) */
  return 1;
}

static void exception(struct regs *r, u64 cr2);
void exception_handler(struct regs *r){
  u64 cr2; __asm__ volatile("mov %%cr2,%0":"=r"(cr2));
  extern volatile int smp_stopped; if(smp_stopped && r->vec==2) for(;;) __asm__ volatile("cli; hlt");      /* smp_quiet() */
  int had=bkl_mine();
  if(!had){ if(r->rflags&0x200) __asm__ volatile("sti"); bkl_lock(); __asm__ volatile("cli"); }     /* (the clock must not stand still while this core waits) */
  exception(r,cr2);
  if(r->rip!=(u64)veh_dispatch) bkl_leave(had);                          /* (veh_dispatch is where the thread goes on, and it is kernel code) */
}
static void exception(struct regs *r, u64 cr2){
  static struct { u64 rip, cr2; u32 n; } again[MAXCPU]; int me=cpu_no();          /* a fault that is "repaired" and comes again for ever, with interrupts off: nothing else could notice it */
  if(r->vec==14 && IN_KERNEL(r->rip) && again[me].rip==r->rip && again[me].cr2==cr2){
    if(++again[me].n==10000 && !(r->rflags&0x200)){ u64 c; __asm__ volatile("mov %%cr3,%0":"=r"(c)); kernel_panic("the same page fault again and again: rip %p, address %p, page tables %p, of %s",(void*)r->rip,(void*)cr2,(void*)c,cur->name); } }
  else { again[me].rip=r->rip; again[me].cr2=cr2; again[me].n=0; }
  if(r->vec==14 && vmem_grow_stack(cr2)) return;                         /* a stack growing into its reservation: the page is there now, retry */
  if(r->vec==14 && (r->err&3)==3 && pe_cow_fault(cr2)) return;           /* a write to a shared image page: now a private copy, retry */
  if(r->vec==14 && (r->err&3)==3 && ncpu>1 && (vm_page_entry(cr2)&3)==3){ __asm__ volatile("invlpg (%0)"::"r"(cr2):"memory"); return; }     /* another core was faster */
  if(veh_redirect(r,cr2)) return;                                         /* the program's own exception handlers get a look first */
  xprintf("\n*** CPU exception %d (%s) err=%x rip=%p", (int)r->vec, r->vec<15?names[r->vec]:"?", (u32)r->err, r->rip);
  if(r->vec==14) xprintf(" cr2=%p", cr2);
  xprintf("\n    rax=%p rbx=%p rcx=%p rdx=%p rsp=%p\n", r->rax,r->rbx,r->rcx,r->rdx,r->rsp);
  if(cur!=&procs[0] && cur->img.is32){                                     /* 32-bit program: its last two Windows calls, and stack words that point into its image */
    extern u32 wow_ring[32], wow_pos; extern const char *wow_name(u32);
    xprintf("    last calls (newest first):"); for(int i=1;i<=4;i++) xprintf(" %s", wow_name(wow_ring[(wow_pos+32-i)&31]));
    xprintf("\n    base=%p stack:", cur->imagebase);
    u32 *sp=(u32*)(r->rsp&0xFFFFFFFFull); u64 base=cur->imagebase; int shown=0;
    for(int i=0;i<400 && shown<16;i++){ u32 v=sp[i]; if(v>base+0x1000 && v<base+0x600000){ xprintf(" +%x",v-(u32)base); shown++; } }
    xprintf("\n");
  } else
  if(cur!=&procs[0] && cur->imagebase){                                   /* poor man's backtrace: stack words that point into the program or one of its DLLs */
    char nm[64]; if(dll_addr_name(r->rip,nm,sizeof nm)) xprintf("    at %s%s\n",nm,cur_thr? " (in a thread)" : "");
    if(r->rip<0x10000 && readable(r->rsp)){                                /* a call through a NULL (or tiny) pointer: who made it */
      u64 ret=*(u64 *)r->rsp; char cn[64];
      if(dll_addr_name(ret,cn,sizeof cn)) xprintf("    called from %s (return address)\n",cn);
      else xprintf("    called from %p%s (return address)\n",(void *)ret, IN_KERNEL(ret)?" in the kernel" : "");
    }
    u64 top= cur_teb? cur_teb[1] : cur->img.stack_top+64; u64 *sp=(u64*)r->rsp; int shown=0; xprintf("    stack:");
    for(int i=0;i<2000 && shown<16 && (u64)(sp+i)<top;i++){ u64 v=sp[i]; if(dll_addr_name(v,nm,sizeof nm)){ xprintf(" %s",nm); shown++; } else if(IN_KERNEL(v)){ xprintf(" k%x",(u32)v); shown++; } }
    xprintf("\n");
    report_objects(r);
    if(r->vec==14 && cr2<0x1000){ dump_words("rcx ->",r->rcx,32); if(readable(r->rcx+0xd8)) dump_words("[rcx+d8] ->",*(u64*)(r->rcx+0xd8),8); }   /* a NULL-based fault: what 'this' holds */
    extern u64 api_ring[];
    if(api_ring[0]){                                                         /* apitrace.cfg: this process's newest calls (entry = pid<<56 | name) */
      u64 n=api_ring[0], pick[40]; int k=0; for(u64 i=n; i>0 && i+8192>n && k<40; i--){ u64 e=api_ring[1+((i-1)&8191)]; if((int)(e>>56)==cur->pid) pick[k++]=e&0x00FFFFFFFFFFFFFFull; }
      xprintf("    last API calls (newest last):"); while(k) xprintf(" %s",(const char*)pick[--k]); xprintf("\n");
    }
    if(r->vec==3){                                                          /* a deliberate crash: Firefox/Chromium-style programs leave the reason in a global */
      const char **why=dll_find_export(cur->pid,"gMozCrashReason");
      if(why && *why) xprintf("    crash reason: %s\n",*why);
    }
  }
  if(cur!=&procs[0]){ xprintf("    Application terminated.\n"); proc_terminate(r->vec==3? 0x80000003 : 0xC0000005); }
  /* the kernel's own context (the window manager, drivers ...): stop with the panic screen (src/rust/src/panic.rs) */
  static struct panic_regs pr; static char why[96];
  pr.rip=r->rip; pr.rsp=r->rsp; pr.rbp=r->rbp; pr.cr2=cr2; pr.err=r->err; pr.vec=r->vec; pr.has_gp=1; pr.has_fault=1;
  u64 gp[16]={r->rax,r->rcx,r->rdx,r->rbx,r->rsp,r->rbp,r->rsi,r->rdi,r->r8,r->r9,r->r10,r->r11,r->r12,r->r13,r->r14,r->r15}; memcpy(pr.gp,gp,sizeof gp);
  ksnprintf(why,sizeof why,"%s in the kernel", r->vec<15? names[r->vec] : "CPU exception");
  kernel_panic_regs(why,&pr);
}
