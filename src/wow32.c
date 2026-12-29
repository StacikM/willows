/* The parts of 32-bit support that must be 32-bit code themselves: structured exception handling, setjmp and a few helpers of Microsoft's C
   runtime that take their arguments in registers. Built with -m32 and assembled into the 64-bit kernel (see the Makefile), so nothing here may
   call the rest of the kernel, except through the stubs in w32_calls[] (wow.c). Names that start with w32_ are what wow.c hands out.

   32-bit SEH is a list of frames on the stack that starts at fs:[0]: {previous frame, handler}. An exception walks it and calls each handler
   until one takes the exception; that one calls RtlUnwind, which walks the list again so that every frame left on the way can clean up. */
typedef unsigned int u32; typedef int i32; typedef unsigned short u16; typedef unsigned char u8;
struct rec { u32 code, flags; struct rec *next; u32 addr, n, info[15]; };                         /* EXCEPTION_RECORD */
struct ctx { u32 flags, dr[6]; u8 fsave[112]; u32 gs, fs, es, ds, edi, esi, ebx, edx, ecx, eax, ebp, eip, cs, eflags, esp, ss; u8 fx[512]; };   /* CONTEXT: 716 bytes */
struct frame { struct frame *prev; u32 (*handler)(struct rec *, void *frame, struct ctx *, void *disp); };
struct scope { i32 up; i32 (*filter)(void); void (*handler)(void); };
struct frame3 { struct frame f; struct scope *table; i32 level; };                                 /* what the compiler builds at ebp-16 */
#define END ((struct frame*)-1)
#define STD __attribute__((stdcall))
u32 w32_calls[2];                                                                                  /* stubs from wow.c: 0: the exception that nobody took; 1: the program's filter for those */
static inline struct frame *head(void){ struct frame *f; __asm__ volatile("movl %%fs:0,%0":"=r"(f)); return f; }
static inline void set_head(struct frame *f){ __asm__ volatile("movl %0,%%fs:0"::"r"(f)); }

/* call a filter or handler of the frame whose ebp is given: they use the variables of the function they are part of */
i32 w32_call_ebp(void *fn, void *ebp);
__asm__(".text\n.globl w32_call_ebp\nw32_call_ebp:\n push %ebp\n push %ebx\n push %esi\n push %edi\n mov 20(%esp),%eax\n mov 24(%esp),%ebp\n xor %ebx,%ebx\n xor %esi,%esi\n xor %edi,%edi\n call *%eax\n pop %edi\n pop %esi\n pop %ebx\n pop %ebp\n ret\n");

__attribute__((noreturn)) void w32_continue(struct ctx *c);                                         /* go on as the CONTEXT says */
__asm__(".globl w32_continue\nw32_continue:\n mov 4(%esp),%ecx\n mov 0xc4(%ecx),%edx\n sub $20,%edx\n"           /* below its stack pointer: ecx, eax, then what iret takes */
  " mov 0xac(%ecx),%eax\n mov %eax,(%edx)\n mov 0xb0(%ecx),%eax\n mov %eax,4(%edx)\n mov 0xb8(%ecx),%eax\n mov %eax,8(%edx)\n movl $0x18,12(%edx)\n mov 0xc0(%ecx),%eax\n mov %eax,16(%edx)\n"
  " mov 0x9c(%ecx),%edi\n mov 0xa0(%ecx),%esi\n mov 0xa4(%ecx),%ebx\n mov 0xb4(%ecx),%ebp\n pushl 0xa8(%ecx)\n mov %edx,%eax\n pop %edx\n mov %eax,%esp\n pop %ecx\n pop %eax\n iretl\n");

STD void w32_RtlUnwind(struct frame *to, void *ip, struct rec *r, u32 val){
  (void)ip; struct rec own; struct ctx c; if(!r){ r=&own; own.code=0xC0000027; own.flags=0; own.next=0; own.addr=0; own.n=0; }
  for(u32 i=0;i<sizeof c/4;i++) ((volatile u32*)&c)[i]=0;
  c.flags=0x10007; c.eax=val; r->flags|= to? 2 : 6;                                                /* EXCEPTION_UNWINDING, EXIT_UNWIND */
  for(struct frame *f=head(); f!=END && f!=to; ){ struct frame *d=f, *prev=f->prev; if(f->handler(r,f,&c,&d)==3) prev=d->prev; set_head(prev); f=prev; }      /* (3: collided with an unwind under way: go on behind it) */
  __asm__ volatile(""::"r"(val));
}
__asm__(".globl w32_RtlUnwind_entry\nw32_RtlUnwind_entry:\n push %ebx\n push %esi\n push %edi\n push %ebp\n mov 32(%esp),%ebp\n push 32(%esp)\n push 32(%esp)\n push 32(%esp)\n push 32(%esp)\n"
  " call w32_RtlUnwind@PLT\n mov %ebp,%eax\n pop %ebp\n pop %edi\n pop %esi\n pop %ebx\n ret $16\n");

/* an exception, from RaiseException or from the CPU (idt.c: the thread goes on here) */
__attribute__((noreturn)) void w32_dispatch(struct rec *r, struct ctx *c){
  struct { struct rec *r; struct ctx *c; } p={r,c}; i32 v=((STD i32 (*)(void *, u32))w32_calls[1])(&p,0);          /* the vectored handlers */
  if(v!=-1) for(struct frame *f=head(); f!=END && f; f=f->prev){
    u32 lo, hi; __asm__("movl %%fs:8,%0\n movl %%fs:4,%1":"=r"(lo),"=r"(hi)); if((u32)f<lo || (u32)f>=hi || ((u32)f&3)){ r->flags|=8; break; }         /* EXCEPTION_STACK_INVALID */
    struct frame *d=0; u32 a=f->handler(r,f,c,&d); if(a==0){ v=-1; break; } }
  if(v!=-1) v=((STD i32 (*)(void *, u32))w32_calls[1])(&p,1);                                      /* the filter for unhandled ones */
  if(v!=-1 || (r->flags&1)) ((STD void (*)(struct rec *, struct ctx *))w32_calls[0])(r,c);         /* nobody: the program ends */
  w32_continue(c);
}
/* RaiseException(code, flags, n, arguments): the CONTEXT is that of its caller */
STD __attribute__((noreturn)) void w32_raise(struct ctx *c, u32 code, u32 flags, u32 n, const u32 *a){
  struct rec r; r.code=code; r.flags=flags&1; r.next=0; r.addr=c->eip; if(n>15) n=15; r.n= a? n : 0; for(u32 i=0;i<r.n;i++) r.info[i]=a[i];
  w32_dispatch(&r,c);
}
__asm__(".globl w32_RaiseException\nw32_RaiseException:\n sub $716,%esp\n movl $0x10007,(%esp)\n mov %edi,0x9c(%esp)\n mov %esi,0xa0(%esp)\n mov %ebx,0xa4(%esp)\n mov %edx,0xa8(%esp)\n mov %ecx,0xac(%esp)\n mov %eax,0xb0(%esp)\n"
  " mov %ebp,0xb4(%esp)\n mov 716(%esp),%eax\n mov %eax,0xb8(%esp)\n movl $0x18,0xbc(%esp)\n pushf\n pop %eax\n mov %eax,0xc0(%esp)\n lea 736(%esp),%eax\n mov %eax,0xc4(%esp)\n movl $0x10,0xc8(%esp)\n fnstcw 0x1c(%esp)\n"
  " mov %esp,%eax\n pushl 732(%esp)\n pushl 732(%esp)\n pushl 732(%esp)\n pushl 732(%esp)\n push %eax\n call w32_raise@PLT\n");

/* ---- Microsoft C's __try, __except and __finally ---- */
static u32 unwinding(struct rec *r, void *f, struct ctx *c, void *d){ (void)f;(void)c; if(!(r->flags&6)) return 1; *(void**)d=f; return 3; }
void w32__global_unwind2(void *to);
__asm__(".globl w32__global_unwind2\nw32__global_unwind2:\n mov 4(%esp),%eax\n push $0\n push $0\n push $0\n push %eax\n call w32_RtlUnwind_entry\n ret\n");
void w32__local_unwind2(struct frame3 *f, i32 to){                                                  /* the __finally blocks from the present level up to `to` */
  struct frame guard={head(),unwinding}; set_head(&guard);
  while(f->level!=-1 && f->level!=to){ struct scope *s=&f->table[f->level]; f->level=s->up; if(!s->filter) w32_call_ebp((void*)s->handler,(u8*)f+16); }
  set_head(guard.prev);
}
u32 w32__except_handler3(struct rec *r, struct frame3 *f, struct ctx *c, void *disp){
  (void)disp; if(r->flags&6){ w32__local_unwind2(f,-1); return 1; }
  struct { struct rec *r; struct ctx *c; } p={r,c}; ((void**)f)[-1]=&p;                             /* GetExceptionInformation() */
  for(i32 l=f->level; l!=-1; l=f->table[l].up){ struct scope *s=&f->table[l]; if(!s->filter) continue;
    i32 v=w32_call_ebp((void*)s->filter,(u8*)f+16); if(v<0) return 0;
    if(v>0){ w32__global_unwind2(f); w32__local_unwind2(f,l); f->level=s->up; w32_call_ebp((void*)s->handler,(u8*)f+16); __builtin_unreachable(); } }       /* (the __except block restores its own stack pointer) */
  return 1;
}
/* the newer version: the table's address is scrambled with a cookie, four words come before it, and -2 is the outermost level */
u32 w32__except_handler4_common(u32 *cookie, void *check, struct rec *r, struct frame3 *f, struct ctx *c, void *disp){
  (void)check;(void)disp; struct scope *t=(struct scope*)(((u32)f->table^*cookie)+16);
  if(r->flags&6){ while(f->level!=-2){ struct scope *s=&t[f->level]; f->level=s->up; if(!s->filter) w32_call_ebp((void*)s->handler,(u8*)f+16); } return 1; }
  struct { struct rec *r; struct ctx *c; } p={r,c}; ((void**)f)[-1]=&p;
  for(i32 l=f->level; l!=-2; l=t[l].up){ struct scope *s=&t[l]; if(!s->filter) continue;
    i32 v=w32_call_ebp((void*)s->filter,(u8*)f+16); if(v<0) return 0;
    if(v>0){ w32__global_unwind2(f); while(f->level!=-2 && f->level!=l){ struct scope *q=&t[f->level]; f->level=q->up; if(!q->filter) w32_call_ebp((void*)q->handler,(u8*)f+16); }
      f->level=s->up; w32_call_ebp((void*)s->handler,(u8*)f+16); __builtin_unreachable(); } }
  return 1;
}

/* ---- setjmp: jmp_buf is ebp, ebx, edi, esi, esp, eip, the SEH frame, its level, a cookie, the unwind function, its data ---- */
__asm__(".globl w32__setjmp3\nw32__setjmp3:\n mov 4(%esp),%edx\n mov %ebp,(%edx)\n mov %ebx,4(%edx)\n mov %edi,8(%edx)\n mov %esi,12(%edx)\n mov %esp,16(%edx)\n mov (%esp),%eax\n mov %eax,20(%edx)\n"
  " movl $0x56433230,32(%edx)\n movl $0,36(%edx)\n mov %fs:0,%eax\n mov %eax,24(%edx)\n movl $-1,28(%edx)\n cmp $-1,%eax\n je 2f\n mov 8(%esp),%ecx\n test %ecx,%ecx\n jz 1f\n mov 12(%esp),%eax\n mov %eax,36(%edx)\n"
  " cmp $1,%ecx\n je 2f\n mov 16(%esp),%eax\n mov %eax,28(%edx)\n jmp 2f\n1: mov 12(%eax),%eax\n mov %eax,28(%edx)\n2: xor %eax,%eax\n ret\n");
__attribute__((noreturn)) void w32_jump(u32 *b, u32 v);
__asm__(".globl w32_jump\nw32_jump:\n mov 4(%esp),%edx\n mov 8(%esp),%eax\n mov (%edx),%ebp\n mov 4(%edx),%ebx\n mov 8(%edx),%edi\n mov 12(%edx),%esi\n mov 16(%edx),%esp\n add $4,%esp\n jmp *20(%edx)\n");
void w32_longjmp(u32 *b, u32 v){
  struct frame *f=(struct frame*)b[6]; if(f!=head()) w32__global_unwind2(f);
  if(f!=END){ if(b[9]) ((void (*)(u32*))b[9])(b); else if((i32)b[7]>=-1 && f->handler==(void*)w32__except_handler3) w32__local_unwind2((struct frame3*)f,(i32)b[7]); }
  w32_jump(b,v? v : 1);
}

/* ---- arithmetic that the compiler leaves to the runtime: st0 to a 64-bit integer (rounded towards 0); functions with arguments in st0 and st1 ---- */
__asm__(".globl w32__ftol\nw32__ftol:\n sub $12,%esp\n fnstcw (%esp)\n movzwl (%esp),%eax\n or $0xc00,%eax\n mov %eax,4(%esp)\n fldcw 4(%esp)\n fistpll 4(%esp)\n fldcw (%esp)\n mov 4(%esp),%eax\n mov 8(%esp),%edx\n add $12,%esp\n ret\n"
  ".globl w32__CIsin\nw32__CIsin: fsin\n ret\n.globl w32__CIcos\nw32__CIcos: fcos\n ret\n.globl w32__CItan\nw32__CItan: fptan\n fstp %st(0)\n ret\n.globl w32__CIsqrt\nw32__CIsqrt: fsqrt\n ret\n"
  ".globl w32__CIatan\nw32__CIatan: fld1\n fpatan\n ret\n.globl w32__CIatan2\nw32__CIatan2: fpatan\n ret\n.globl w32__CIlog\nw32__CIlog: fldln2\n fxch\n fyl2x\n ret\n.globl w32__CIlog10\nw32__CIlog10: fldlg2\n fxch\n fyl2x\n ret\n"
  ".globl w32__CIacos\nw32__CIacos: fld %st(0)\n fmul %st(0),%st\n fchs\n fld1\n faddp\n fsqrt\n fxch\n fpatan\n ret\n.globl w32__CIasin\nw32__CIasin: fld %st(0)\n fmul %st(0),%st\n fchs\n fld1\n faddp\n fsqrt\n fpatan\n ret\n"
  ".globl w32__CIfmod\nw32__CIfmod: fxch\n1: fprem\n fnstsw %ax\n sahf\n jp 1b\n fstp %st(1)\n ret\n"
  ".globl w32__CIexp\nw32__CIexp: fldl2e\n fmulp\n2: fld %st(0)\n frndint\n fxch\n fsub %st(1),%st\n f2xm1\n fld1\n faddp\n fscale\n fstp %st(1)\n ret\n"          /* 2 to the power of st0 */
  ".globl w32__CIpow\nw32__CIpow:\n fxch\n ftst\n fnstsw %ax\n sahf\n je 5f\n jb 4f\n fyl2x\n jmp 2b\n"                       /* st1 to the power of st0 */
  "4: fxch\n fld %st(0)\n frndint\n fcomp %st(1)\n fnstsw %ax\n sahf\n jne 6f\n push %ecx\n push %edx\n sub $8,%esp\n fld %st(0)\n fistpll (%esp)\n mov (%esp),%ecx\n add $8,%esp\n fxch\n fchs\n fyl2x\n"       /* a negative base: whole exponents only */
  " push %ecx\n call 2b\n pop %ecx\n test $1,%cl\n jz 7f\n fchs\n7: pop %edx\n pop %ecx\n ret\n"
  "5: fstp %st(0)\n ftst\n fnstsw %ax\n sahf\n fstp %st(0)\n je 8f\n fldz\n ret\n8: fld1\n ret\n"                                /* 0 to the power of something */
  "6: fstp %st(0)\n fstp %st(0)\n fldz\n fldz\n fdivp\n ret\n");
/* 64-bit integers: (a, b) on the stack, removed by the function; shifts take edx:eax and cl */
STD unsigned long long w32_mul64(unsigned long long a, unsigned long long b){ return (unsigned long long)(u32)a*(u32)b + ((unsigned long long)((u32)(a>>32)*(u32)b+(u32)a*(u32)(b>>32))<<32); }
static unsigned long long div64(unsigned long long a, unsigned long long b, unsigned long long *rem){
  unsigned long long q=0, r=0; if(!b) __asm__ volatile("xor %%eax,%%eax\n xor %%edx,%%edx\n div %%eax":::"eax","edx");             /* (the exception the program expects) */
  for(int i=63;i>=0;i--){ r=(r<<1)|((a>>i)&1); if(r>=b){ r-=b; q|=1ull<<i; } } *rem=r; return q;
}
#define ABS(v) ((v)<0? -(unsigned long long)(v) : (unsigned long long)(v))
STD unsigned long long w32_udiv64(unsigned long long a, unsigned long long b){ unsigned long long r; return div64(a,b,&r); }
STD unsigned long long w32_urem64(unsigned long long a, unsigned long long b){ unsigned long long r; div64(a,b,&r); return r; }
STD long long w32_div64(long long a, long long b){ unsigned long long r, q=div64(ABS(a),ABS(b),&r); return (a<0)!=(b<0)? -(long long)q : (long long)q; }
STD long long w32_rem64(long long a, long long b){ unsigned long long r; div64(ABS(a),ABS(b),&r); return a<0? -(long long)r : (long long)r; }
__asm__(".globl w32_shl64\nw32_shl64: test $0x40,%cl\n jnz 1f\n test $0x20,%cl\n jnz 2f\n shld %cl,%eax,%edx\n shl %cl,%eax\n ret\n2: mov %eax,%edx\n xor %eax,%eax\n shl %cl,%edx\n ret\n1: xor %eax,%eax\n xor %edx,%edx\n ret\n"
  ".globl w32_ushr64\nw32_ushr64: test $0x40,%cl\n jnz 1b\n test $0x20,%cl\n jnz 2f\n shrd %cl,%edx,%eax\n shr %cl,%edx\n ret\n2: mov %edx,%eax\n xor %edx,%edx\n shr %cl,%eax\n ret\n"
  ".globl w32_shr64\nw32_shr64: test $0x40,%cl\n jnz 1f\n test $0x20,%cl\n jnz 2f\n shrd %cl,%edx,%eax\n sar %cl,%edx\n ret\n2: mov %edx,%eax\n sar $31,%edx\n sar %cl,%eax\n ret\n1: sar $31,%edx\n mov %edx,%eax\n ret\n"
  /* room on the stack, eax bytes, touching every page so that the stack grows */
  ".globl w32_chkstk\nw32_chkstk: push %ecx\n lea 8(%esp),%ecx\n1: cmp $4096,%eax\n jb 2f\n sub $4096,%ecx\n testl %eax,(%ecx)\n sub $4096,%eax\n jmp 1b\n2: sub %eax,%ecx\n testl %eax,(%ecx)\n mov %esp,%eax\n mov %ecx,%esp\n mov (%eax),%ecx\n mov 4(%eax),%eax\n push %eax\n ret\n");
