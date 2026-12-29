/* GRUB (Multiboot 1) enters in 32-bit protected mode. We build identity page tables for 4GB,
   switch to long mode, enable SSE (Windows x64 code uses it everywhere) and call kmain in 64-bit. */
.set MB_MAGIC, 0x1BADB002
.set MB_FLAGS, 0x00000007          /* page-align modules, memory info, video mode */

.section .multiboot
.align 4
.long MB_MAGIC, MB_FLAGS, -(MB_MAGIC + MB_FLAGS)
.long 0, 0, 0, 0, 0
.long 0, 1280, 720, 32
/* Multiboot 2, which GRUB uses on UEFI PCs (grub.cfg says multiboot2): the same requests, and GRUB also passes the ACPI root
   pointer (UEFI firmware does not put it where BIOS code finds it) and a memory map. The entry is the same: kmain converts the
   information to the Multiboot 1 layout. tools/patchres.py patches both video requests. */
.align 8
mb2_hdr:
.long 0xE85250D6, 0, mb2_end - mb2_hdr, -(0xE85250D6 + (mb2_end - mb2_hdr))
.align 8
.short 5, 0                          /* framebuffer: 1280x720x32 preferred (optional: without one, the text console) */
.long 20, 1280, 720, 32
.align 8
.short 6, 0                          /* modules page-aligned */
.long 8
.align 8
.short 0, 0                          /* end */
.long 8
mb2_end:

.section .text
.code32
.global _start
_start:
    cli
    cld
    mov %eax, mb_magic
    mov %ebx, mb_info
    mov $stack_top, %esp

    mov $pdpt, %eax
    or  $3, %eax
    mov %eax, pml4                      /* pml4[0] -> pdpt */
    xor %ecx, %ecx
1:  mov %ecx, %eax
    shl $12, %eax
    add $pds, %eax
    or  $3, %eax
    mov %eax, pdpt(,%ecx,8)             /* pdpt[i] -> pd i (i = 0..3) */
    inc %ecx
    cmp $4, %ecx
    jne 1b
    xor %ecx, %ecx
2:  mov %ecx, %eax
    shl $21, %eax
    or  $0x83, %eax                     /* present, writable, 2MB page */
    mov %eax, pds(,%ecx,8)
    inc %ecx
    cmp $2048, %ecx
    jne 2b

    mov $1536, %ecx                     /* 3GB..4GB holds device memory (framebuffer, NIC): uncached */
3:  orl $0x18, pds(,%ecx,8)
    inc %ecx
    cmp $2048, %ecx
    jne 3b

    mov $pml4, %eax
    mov %eax, %cr3
    mov %cr4, %eax
    or  $0x20, %eax                     /* PAE */
    mov %eax, %cr4
    mov $0xC0000080, %ecx
    rdmsr
    or  $0x100, %eax                    /* EFER.LME */
    wrmsr
    mov %cr0, %eax
    or  $0x80000000, %eax               /* paging on -> long mode (compat) */
    mov %eax, %cr0
    lgdt gdt64_desc
    ljmp $0x08, $long_mode

.code64
long_mode:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss
    xor %ax, %ax
    mov %ax, %fs
    mov %ax, %gs
    lea stack_top(%rip), %rsp
    mov %cr0, %rax
    and $-5, %rax                       /* clear EM */
    or  $2, %rax                        /* set MP */
    mov %rax, %cr0
    mov %cr4, %rax
    or  $0x600, %rax                    /* OSFXSR | OSXMMEXCPT */
    and $~0x40000, %rax                 /* no OSXSAVE: thread switches save only the SSE state (fxsave), so programs must not see
                                           AVX; UEFI firmware may have left it on, and AVX registers would leak between threads */
    mov %rax, %cr4
    fninit
    mov mb_magic(%rip), %edi
    mov mb_info(%rip), %esi
    call kmain
1:  cli
    hlt
    jmp 1b

/* Where the other CPU cores start (smp.c): in 16-bit real mode, at offset 0 of a page below 1 MB that this code was copied to. It cannot use
   its link-time addresses until it is in the kernel, so it finds itself through CS and patches its two far jumps. */
.global ap_boot, ap_boot_end, ap_boot_args
.align 16
.code16
ap_boot:
    cli
    cld
    mov %cs, %ax
    mov %ax, %ds
    xor %ebx, %ebx
    mov %ax, %bx
    shl $4, %ebx                        /* ebx = the page's address */
    lea (ap_gdt - ap_boot)(%ebx), %eax
    mov %eax, ap_gdt_desc - ap_boot + 2
    lea (ap_32 - ap_boot)(%ebx), %eax
    mov %eax, ap_far32 - ap_boot
    lea (ap_64 - ap_boot)(%ebx), %eax
    mov %eax, ap_far64 - ap_boot
    lgdtl ap_gdt_desc - ap_boot
    mov %cr0, %eax
    and $0x9FFFFFFF, %eax               /* caches on: INIT leaves them off */
    or  $1, %eax
    mov %eax, %cr0
    ljmpl *(ap_far32 - ap_boot)
.code32
ap_32:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss
    mov (ap_boot_args - ap_boot + 24)(%ebx), %eax
    mov %eax, %cr3
    mov $0x20, %eax                     /* PAE */
    mov %eax, %cr4
    mov $0xC0000080, %ecx
    rdmsr
    or  $0x100, %eax                    /* EFER.LME */
    wrmsr
    mov %cr0, %eax
    or  $0x80000000, %eax
    mov %eax, %cr0
    ljmpl *(ap_far64 - ap_boot)(%ebx)
.code64
ap_64:
    mov %ebx, %ebx
    mov (ap_boot_args - ap_boot)(%rbx), %rsp
    mov (ap_boot_args - ap_boot + 8)(%rbx), %rax
    mov (ap_boot_args - ap_boot + 16)(%rbx), %rdi
    xor %ecx, %ecx
    mov %cx, %fs
    mov %cx, %gs
    call *%rax
1:  cli
    hlt
    jmp 1b
.align 8
ap_gdt:
    .quad 0
    .quad 0x00AF9A000000FFFF           /* 0x08 64-bit code, 0x10 data, 0x18 32-bit code: as gdt64 */
    .quad 0x00CF92000000FFFF
    .quad 0x00CF9A000000FFFF
ap_gdt_desc:
    .word ap_gdt_desc - ap_gdt - 1
    .long 0
.align 8
ap_far32:
    .long 0
    .word 0x18
.align 8
ap_far64:
    .long 0
    .word 0x08
.align 8
ap_boot_args:
    .quad 0, 0, 0, 0                   /* stack, entry, cpu, cr3 (struct ap_args) */
ap_boot_end:

/* void ctx_switch(u64 *save_rsp, u64 new_rsp): cooperative context switch (callee-saved registers on the stack) */
.global ctx_switch
ctx_switch:
    push %rbp
    push %rbx
    push %r12
    push %r13
    push %r14
    push %r15
    sub $160, %rsp                      /* xmm6-xmm15 are callee-saved in the Win64 ABI */
    movdqu %xmm6, 0(%rsp)
    movdqu %xmm7, 16(%rsp)
    movdqu %xmm8, 32(%rsp)
    movdqu %xmm9, 48(%rsp)
    movdqu %xmm10, 64(%rsp)
    movdqu %xmm11, 80(%rsp)
    movdqu %xmm12, 96(%rsp)
    movdqu %xmm13, 112(%rsp)
    movdqu %xmm14, 128(%rsp)
    movdqu %xmm15, 144(%rsp)
    mov %rsp, (%rdi)
    mov %rsi, %rsp
    movdqu 0(%rsp), %xmm6
    movdqu 16(%rsp), %xmm7
    movdqu 32(%rsp), %xmm8
    movdqu 48(%rsp), %xmm9
    movdqu 64(%rsp), %xmm10
    movdqu 80(%rsp), %xmm11
    movdqu 96(%rsp), %xmm12
    movdqu 112(%rsp), %xmm13
    movdqu 128(%rsp), %xmm14
    movdqu 144(%rsp), %xmm15
    add $160, %rsp
    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %rbx
    pop %rbp
    ret

/* first activation of a new thread (thread.c): same as proc_start */
.global thread_start
thread_start:
    sti
    and $-16, %rsp
    call thread_main
1:  hlt
    jmp 1b

/* first activation of a new process: the initial stack "returns" here */
.global proc_start
proc_start:
    sti
    and $-16, %rsp
    call proc_main
1:  hlt
    jmp 1b

/* ---- exceptions ---- */
.macro ISR_NOERR n
isr\n: pushq $0
    pushq $\n
    jmp isr_common
.endm
.macro ISR_ERR n
isr\n: pushq $\n
    jmp isr_common
.endm
ISR_NOERR 0
ISR_NOERR 1
ISR_NOERR 2
ISR_NOERR 3
ISR_NOERR 4
ISR_NOERR 5
ISR_NOERR 6
ISR_NOERR 7
ISR_ERR   8
ISR_NOERR 9
ISR_ERR   10
ISR_ERR   11
ISR_ERR   12
ISR_ERR   13
ISR_ERR   14
ISR_NOERR 15
ISR_NOERR 16
ISR_ERR   17
ISR_NOERR 18
ISR_NOERR 19
ISR_NOERR 20
ISR_NOERR 21
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_NOERR 29
ISR_NOERR 30
ISR_NOERR 31

isr_common:
    push %rax
    push %rbx
    push %rcx
    push %rdx
    push %rsi
    push %rdi
    push %rbp
    push %r8
    push %r9
    push %r10
    push %r11
    push %r12
    push %r13
    push %r14
    push %r15
    mov %rsp, %rdi
    cld
    call exception_handler
    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %r11
    pop %r10
    pop %r9
    pop %r8
    pop %rbp
    pop %rdi
    pop %rsi
    pop %rdx
    pop %rcx
    pop %rbx
    pop %rax
    add $16, %rsp
    iretq

/* ---- ctx_restore(CONTEXT *ctx): resume a thread exactly as a Windows CONTEXT (x64 layout) describes it - all general registers,
   rflags, rsp, rip and the SSE state. Used when a vectored exception handler answers "continue execution". Never returns. ---- */
.global ctx_resume                      /* (ctx_restore in smp.c gives the kernel's lock back first) */
ctx_resume:
    fxrstor64 0x100(%rdi)
    movzwq 0x42(%rdi), %rax
    push %rax                    /* ss */
    pushq 0x98(%rdi)             /* rsp */
    movl 0x44(%rdi), %eax
    push %rax                    /* rflags */
    movzwq 0x38(%rdi), %rax
    push %rax                    /* cs */
    pushq 0xf8(%rdi)             /* rip */
    mov 0x78(%rdi), %rax
    mov 0x80(%rdi), %rcx
    mov 0x88(%rdi), %rdx
    mov 0x90(%rdi), %rbx
    mov 0xa0(%rdi), %rbp
    mov 0xa8(%rdi), %rsi
    mov 0xb8(%rdi), %r8
    mov 0xc0(%rdi), %r9
    mov 0xc8(%rdi), %r10
    mov 0xd0(%rdi), %r11
    mov 0xd8(%rdi), %r12
    mov 0xe0(%rdi), %r13
    mov 0xe8(%rdi), %r14
    mov 0xf0(%rdi), %r15
    mov 0xb0(%rdi), %rdi
    iretq

/* ---- Windows exception entry points (src/seh.c). Each one records its CALLER's registers in a CONTEXT, exactly as they are at
   the call (rip = the return address, rsp = the stack pointer after returning), and passes it to the C side, which resumes the
   program through ctx_restore when it is done; they never return. Arguments arrive in the Win64 registers rcx rdx r8 r9. ---- */
.macro SEH_CAPTURE ctx, framesz                 /* \ctx: register holding the CONTEXT; the caller's return address is at \framesz(%rsp) */
    mov %rbx, 0x90(\ctx)
    mov %rbp, 0xa0(\ctx)
    mov %rsi, 0xa8(\ctx)
    mov %rdi, 0xb0(\ctx)
    mov %rcx, 0x80(\ctx)
    mov %rdx, 0x88(\ctx)
    mov %r8,  0xb8(\ctx)
    mov %r9,  0xc0(\ctx)
    mov %r10, 0xc8(\ctx)
    mov %r11, 0xd0(\ctx)
    mov %r12, 0xd8(\ctx)
    mov %r13, 0xe0(\ctx)
    mov %r14, 0xe8(\ctx)
    mov %r15, 0xf0(\ctx)
    movq $0, 0x78(\ctx)
    lea \framesz+8(%rsp), %r10
    mov %r10, 0x98(\ctx)                       /* Rsp */
    mov \framesz(%rsp), %r10
    mov %r10, 0xf8(\ctx)                       /* Rip */
    pushfq
    pop %r10
    mov %r10d, 0x44(\ctx)                      /* EFlags */
    mov %cs, %r10w
    mov %r10w, 0x38(\ctx)
    mov %ss, %r10w
    mov %r10w, 0x42(\ctx)
    movl $0x10001f, 0x30(\ctx)                 /* CONTEXT_FULL | segments | floating point | debug */
    fxsave64 0x100(\ctx)
    stmxcsr 0x34(\ctx)
.endm
.global seh_RtlCaptureContext                  /* RtlCaptureContext(CONTEXT *rcx) - returns */
seh_RtlCaptureContext:
    mov %rax, 0x78(%rcx)
    SEH_CAPTURE %rcx, 0
    mov 0x78(%rcx), %rax
    mov 0xc8(%rcx), %r10
    ret
/* each entry: 0x508 bytes of frame keep rsp 16-byte aligned; the CONTEXT sits at rsp+0x30 */
.global seh_RaiseException                     /* RaiseException(code, flags, nargs, args) */
seh_RaiseException:
    sub $0x508, %rsp
    lea 0x30(%rsp), %rax
    SEH_CAPTURE %rax, 0x508
    mov %rax, %r10
    mov %rcx, %rdi
    mov %rdx, %rsi
    mov %r8, %rdx
    mov %r9, %rcx
    mov %r10, %r8
    call seh_raise_c                           /* (code, flags, nargs, args, ctx) - does not return */
    ud2
.global seh_RtlRaiseException                  /* RtlRaiseException(EXCEPTION_RECORD *) */
seh_RtlRaiseException:
    sub $0x508, %rsp
    lea 0x30(%rsp), %rax
    SEH_CAPTURE %rax, 0x508
    mov %rcx, %rdi
    mov %rax, %rsi
    call seh_raise_rec_c
    ud2
.global seh_RtlUnwindEx                        /* RtlUnwindEx(frame, ip, record, retval, context, history) */
.global seh_RtlUnwind                          /* RtlUnwind(frame, ip, record, retval) */
seh_RtlUnwindEx:
seh_RtlUnwind:
    sub $0x508, %rsp
    lea 0x30(%rsp), %rax
    SEH_CAPTURE %rax, 0x508
    mov %rax, %r10
    mov %rcx, %rdi
    mov %rdx, %rsi
    mov %r8, %rdx
    mov %r9, %rcx
    mov %r10, %r8
    call seh_unwind_c                          /* (frame, ip, record, retval, ctx) - does not return */
    ud2

/* ---- Gates: programs' calls into the kernel when several CPU cores run (smp.c) ----
   A gate (gate_for) is "mov r11, function; jmp gate_enter". gate_enter takes the kernel's lock, calls the function and gives the lock back.
   The function needs its stack arguments where a call puts them, so they are copied: up to 16 arguments in all, and for printf and its kind
   (gate_enter_va) 64 more words, but nothing above the top of the stack. All registers that may carry arguments (rcx rdx r8 r9, xmm0-3) stay as they are;
   rax, r10, xmm4 and xmm5 are free. Code here is kernel code to the timer: it is never preempted, so the thread stays on its core.
   A thread that already has the lock goes straight on: that is the kernel calling one of its own functions through a pointer of a program's, or a
   call into a program that PROG() was forgotten for (gate_odd: smp.c reports it). */
.macro GATE_LOCK
    mov $0x38, %eax
    lsl %eax, %eax                      /* this core's number */
    cmp %eax, bkl_owner(%rip)
    je  gate_inside
    push %rbp
    mov %rsp, %rbp
    mov %eax, %r10d
    mov $1, %eax
    lock xadd %eax, bkl_next(%rip)      /* a number, as at the baker's: the cores get the lock in the order they came */
    cmp %eax, bkl_serving(%rip)
    je  3f
    lock incq bkl_waits(%rip)
2:  pause
    cmp %eax, bkl_serving(%rip)
    jne 2b
3:  mov %r10d, bkl_owner(%rip)
    shl $8, %r10d                      /* struct cpu: 256 bytes, aligned; cur, thr, teb come first */
    lea cpus(%r10), %r10
    mov (%r10), %rax
    mov %rax, cur(%rip)
    mov 8(%r10), %rax
    mov %rax, cur_thr(%rip)
    mov 16(%r10), %rax
    mov %rax, cur_teb(%rip)
.endm
.global gate_enter, gate_enter_va, gate_leave, gate_leave_va      /* (caller_of in smp.c knows both frames' sizes) */
.align 16
gate_enter:
    GATE_LOCK
    sub $128, %rsp                      /* 32 bytes of home space, 12 words */
    movups 48(%rbp), %xmm4
    movups 64(%rbp), %xmm5
    movups %xmm4, 32(%rsp)
    movups %xmm5, 48(%rsp)
    movups 80(%rbp), %xmm4
    movups 96(%rbp), %xmm5
    movups %xmm4, 64(%rsp)
    movups %xmm5, 80(%rsp)
    movups 112(%rbp), %xmm4
    movups 128(%rbp), %xmm5
    movups %xmm4, 96(%rsp)
    movups %xmm5, 112(%rsp)
    call *%r11
gate_leave:                             /* the results (rax, xmm0) stay */
    cmpl $0, bkl_work(%rip)
    jne 1f
    movl $-1, bkl_owner(%rip)
    incl bkl_serving(%rip)              /* (only the core that has the lock writes this) */
    leave
    ret
1:  mov %rax, (%rsp)                    /* the room for arguments is free now; rsi and rdi are the caller's */
    mov %rsi, 8(%rsp)
    mov %rdi, 16(%rsp)
    movups %xmm0, 32(%rsp)
    call gate_work                      /* gives the lock back, perhaps after letting other threads run */
    movups 32(%rsp), %xmm0
    mov (%rsp), %rax
    mov 8(%rsp), %rsi
    mov 16(%rsp), %rdi
    leave
    ret
.align 16
gate_enter_va:
    GATE_LOCK
    sub $560, %rsp                      /* home space, 64 words, r11 */
    mov %r11, 552(%rsp)
    mov %gs:8, %r11                     /* StackBase */
    lea 48(%rbp), %r10
    sub %r10, %r11
    shr $3, %r11
    cmp $64, %r11
    jbe 1f
    mov $64, %r11d
1:  test %r11, %r11
    jz  3f
2:  mov 40(%rbp,%r11,8), %rax
    mov %rax, 24(%rsp,%r11,8)
    dec %r11
    jnz 2b
3:  mov 552(%rsp), %r11
    call *%r11
gate_leave_va:
    jmp gate_leave
gate_inside:
    mov (%rsp), %rax
    cmp $kernel_text_end, %rax
    jb  1f
    mov %rax, gate_odd(%rip)
1:  jmp *%r11

/* ---- IRQs: save caller-saved registers, call C handler, EOI ----
   They all arrive on a stack of their own (IST2, idt.c), with interrupts off for as long as they are on it. */
.macro IRQ name, handler, slave
.global \name
\name:
    push %rax
    push %rcx
    push %rdx
    push %rsi
    push %rdi
    push %r8
    push %r9
    push %r10
    push %r11
    cld
    call \handler
    mov $0x20, %al
.if \slave
    out %al, $0xA0
.endif
    out %al, $0x20
    pop %r11
    pop %r10
    pop %r9
    pop %r8
    pop %rdi
    pop %rsi
    pop %rdx
    pop %rcx
    pop %rax
    iretq
.endm
/* The timer: as the IRQ stubs above, plus preemption. When it interrupts a program's own code (not the kernel's) after the
   thread's time slice, timer_preempt switches to another thread (schedule); this thread continues here later. The interrupted
   code may have anything live, so the whole FPU/SSE state is kept too (fxsave), on this thread's own stack.
   The switch cannot happen on the interrupt stack (the next tick starts at its top again), so the saved registers move to the
   thread's stack first. If a page of that is not there yet, an ordinary page fault brings it, after the end-of-interrupt. */
.global ipi_stub
ipi_stub:                               /* another core wants something (smp.c): the same without the timer's work */
    push %rax
    push %rcx
    push %rdx
    push %rsi
    push %rdi
    push %r8
    push %r9
    push %r10
    push %r11
    push %rbp
    mov %rsp, %rbp
    and $-16, %rsp
    cld
    mov 80(%rbp), %rdi
    mov 88(%rbp), %rsi
    call ipi_irq
    jmp 3f
.global irq0_stub
irq0_stub:
    push %rax
    push %rcx
    push %rdx
    push %rsi
    push %rdi
    push %r8
    push %r9
    push %r10
    push %r11
    push %rbp
    mov %rsp, %rbp
    and $-16, %rsp
    cld
    call timer_tick
    mov $0x20, %al
    out %al, $0x20                      /* EOI first: the next thread must get timer interrupts */
    mov 80(%rbp), %rdi
    mov 88(%rbp), %rsi
    call timer_wants                    /* (kernel code uses no SSE: nothing to save for these two) */
3:  test %eax, %eax
    jz 1f
    mov 104(%rbp), %rdi                 /* interrupted rsp: the ten registers and the CPU's five words go below it */
    and $-16, %rdi
    sub $120, %rdi
    mov %rbp, %rsi
    mov %rdi, %rbp
    mov $15, %ecx
    rep movsq
    mov %rbp, %rsp
    and $-16, %rsp
    sub $512, %rsp
    fxsave64 (%rsp)
    mov 80(%rbp), %rdi                  /* interrupted rip */
    mov 88(%rbp), %rsi                  /* interrupted cs */
    mov %rbp, %rdx                      /* the saved registers, for the freeze detector */
    call timer_preempt
    cli                                 /* resumed (or not switched): finish with interrupts off until iretq */
    fxrstor64 (%rsp)
1:  mov %rbp, %rsp
    pop %rbp
    pop %r11
    pop %r10
    pop %r9
    pop %r8
    pop %rdi
    pop %rsi
    pop %rdx
    pop %rcx
    pop %rax
    iretq
IRQ irq1_stub, ps2_irq_any, 0
IRQ irq12_stub, ps2_irq_any, 1
/* spurious IRQ 7 and the local APIC's spurious vector: no end-of-interrupt; spurious IRQ 15: only the first 8259 saw a request */
.global irq_spurious_stub, irq_spurious15_stub
irq_spurious_stub:
    iretq
irq_spurious15_stub:
    push %rax
    mov $0x20, %al
    out %al, $0x20
    pop %rax
    iretq

/* ---------------------------------------------------------------------------------------------------------------
   32-bit (WOW64-style) support. A 32-bit Windows program runs in compatibility mode (CS=0x18) on its own stack below 4 GB.
   Its imports point at small stubs ("push <index>; jmp wow_common32"). wow_common32 jumps into 64-bit code, wow_thunk64 turns the
   32-bit stdcall arguments into a Win64 call of the real implementation (wow_table[index]), then returns to 32-bit mode and pops the
   arguments (stdcall). wow_enter starts the program; when its entry function returns, wow_ret32 brings control back.
   --------------------------------------------------------------------------------------------------------------- */
.section .text
.code32
.global wow_common32
wow_common32:
    ljmp $0x08, $wow_thunk64
.global wow_ret32
wow_ret32:                          /* the program's entry returned: [esp] = pointer to the saved-rsp slot, eax = exit value */
    movl (%esp), %ecx
    ljmp $0x08, $wow_back64
.code64
wow_thunk64:                        /* stack: [esp] = table index (4 bytes), then the 32-bit return address, then the arguments */
    mov %esp, %esp                  /* zero-extend the 32-bit stack pointer */
    movl (%rsp), %eax
    add $4, %rsp
    mov wow_pos(%rip), %ecx         /* remember the last 32 calls in a ring (shown when the program crashes or hangs) */
    lea wow_ring(%rip), %r10
    mov %eax, (%r10,%rcx,4)
    inc %ecx
    and $31, %ecx
    mov %ecx, wow_pos(%rip)
    shl $4, %rax
    lea wow_table(%rip), %r11
    add %rax, %r11
    push %r12
    push %r13
    lea 16(%rsp), %r12              /* r12 -> the 32-bit return address, arguments follow */
    movl 8(%r11), %r13d             /* number of 32-bit argument slots */
    mov (%r11), %r10                /* the Win64 function */
    sub $128, %rsp
    and $-16, %rsp
    mov %rsi, 96(%rsp)
    mov %rdi, 104(%rsp)
    mov %r10, 112(%rsp)
    call bkl_enter                  /* (this is the 32-bit programs' gate) */
    mov 96(%rsp), %rsi
    mov 104(%rsp), %rdi
    mov 112(%rsp), %r10
    movl 4(%r12), %ecx              /* first four arguments in registers, the rest on the stack (zero-extended) */
    movl 8(%r12), %edx
    movl 12(%r12), %r8d
    movl 16(%r12), %r9d
    movl 20(%r12), %eax
    mov %rax, 32(%rsp)
    movl 24(%r12), %eax
    mov %rax, 40(%rsp)
    movl 28(%r12), %eax
    mov %rax, 48(%rsp)
    movl 32(%r12), %eax
    mov %rax, 56(%rsp)
    movl 36(%r12), %eax
    mov %rax, 64(%rsp)
    movl 40(%r12), %eax
    mov %rax, 72(%rsp)
    movl 44(%r12), %eax
    mov %rax, 80(%rsp)
    movl 48(%r12), %eax
    mov %rax, 88(%rsp)
    call *%r10
    mov %rax, (%rsp)
    mov %rsi, 96(%rsp)              /* esi/edi belong to the 32-bit program, but win32_set_context (System V) is free to clobber them */
    mov %rdi, 104(%rsp)
    mov cur(%rip), %rdi             /* the call may have switched processes: reload this process's GS and FS */
    call win32_set_context
    xor %edi, %edi
    call bkl_leave
    mov 96(%rsp), %rsi
    mov 104(%rsp), %rdi
    mov (%rsp), %rax
    movl (%r12), %ecx               /* 32-bit return address */
    lea 4(%r12,%r13,4), %rdx        /* esp after the callee pops its arguments (stdcall) */
    mov -8(%r12), %r10              /* saved r12 */
    mov -16(%r12), %r11             /* saved r13 */
    lea -16(%rdx), %rsp             /* free stack below the final esp: build the far-return frame there */
    mov %rcx, (%rsp)
    movq $0x18, 8(%rsp)
    mov %r10, %r12
    mov %r11, %r13
    lretq                           /* back to 32-bit mode, eax = result */
.comm wow_ring, 128, 8
.comm wow_pos, 4, 4
.global wow_enter
wow_enter:                          /* void wow_enter(u64 entry32, u64 esp32, u64 *save_slot): returns the program's eax */
    push %rbx
    push %rbp
    push %r12
    push %r13
    push %r14
    push %r15
    mov %rsp, (%rdx)
    mov %esi, %esi
    lea -8(%rsi), %rsi              /* 32-bit stack: [esp] = wow_ret32, [esp+4] = the save slot */
    movl $wow_ret32, (%rsi)
    mov %edx, 4(%rsi)
    mov $0x20, %ax
    mov %ax, %fs                    /* FS base = this program's TEB */
    mov %rsi, %rsp
    sub $16, %rsp
    mov %rdi, (%rsp)
    movq $0x18, 8(%rsp)
    xor %eax, %eax
    lretq
wow_back64:                         /* entered from wow_ret32 in 64-bit mode: rcx = save slot, eax = result */
    mov %ecx, %ecx
    mov %eax, %eax
    mov (%rcx), %rsp
    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %rbp
    pop %rbx
    ret

.section .rodata
.global isr_table
.align 8
isr_table:
.irp n,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    .quad isr\n
.endr

.section .data
.align 8
.global gdt64
gdt64:
    .quad 0
    .quad 0x00AF9A000000FFFF           /* 0x08 64-bit code */
    .quad 0x00CF92000000FFFF           /* 0x10 data */
    .quad 0x00CF9A000000FFFF           /* 0x18 32-bit code (compatibility mode: 32-bit Windows programs) */
    .quad 0x00CF92000000FFFF           /* 0x20 data whose base is the running 32-bit program's TEB (loaded into FS) */
.global gdt64_tss
gdt64_tss:
    .quad 0, 0                         /* 0x28 the TSS (16-byte system descriptor, filled in by idt.c): page faults run on their own stack */
    .quad 0x0040920000000000           /* 0x38 a segment nobody loads: its limit is the CPU core's number, which LSL reads (cpu_no in smp.c; Linux has the same trick) */
gdt64_desc:
    .word gdt64_desc - gdt64 - 1
    .long gdt64

.section .bss
.align 4096
.global pml4, pdpt
pml4: .skip 4096
pdpt: .skip 4096
pds:  .skip 16384
.align 16
mb_magic:  .skip 4
mb_info:   .skip 4
.skip 65536
stack_top:
