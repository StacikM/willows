#pragma once
/* The kernel's shared header, for C and for C++ (the .cpp files in src/, see src/cxxrt.cpp). In C++ everything here has C linkage, and the
   tag "export" (a C++ keyword) is renamed: the C files keep their export tables unchanged. */
#ifdef __cplusplus
#define export export_t_
extern "C" {
#endif
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
struct font;
typedef signed int i32; typedef signed long long i64; typedef u64 uptr; typedef signed short i16; typedef signed char i8;
#ifndef NULL                                   /* (files that include the compiler's stddef.h first already have it) */
#ifdef __cplusplus
#define NULL nullptr
#else
#define NULL ((void*)0)
#endif
#endif
#define WINAPI __attribute__((ms_abi))       /* Win64 calling convention: rcx rdx r8 r9 + shadow space */
typedef __builtin_ms_va_list margs;

struct regs { u64 r15,r14,r13,r12,r11,r10,r9,r8,rbp,rdi,rsi,rdx,rcx,rbx,rax, vec,err, rip,cs,rflags,rsp,ss; };
struct mb_module { u32 start, end, cmdline, pad; };
struct mb_info { u32 flags, mem_lower, mem_upper, boot_dev, cmdline, mods_count, mods_addr;
  u32 syms[4], mmap_len, mmap_addr, drives_len, drives_addr, config, loader_name, apm,
      vbe_ctrl, vbe_mode_info; u16 vbe_mode, vbe_seg, vbe_off, vbe_len;
  u32 fb_addr_lo, fb_addr_hi, fb_pitch, fb_w, fb_h; u8 fb_bpp, fb_type; } __attribute__((packed));
/* bootinfo.c: Multiboot 1 and 2 (UEFI) boot information, copied and converted to the Multiboot 1 layout */
struct mb_info *boot_info(u32 magic, u32 addr); void boot_heap_range(const struct mb_info *m, u64 kend, u64 *lo, u64 *hi);
const u8 *boot_rsdp(void); extern int boot_uefi; extern u8 boot_fb_red_pos;
void lapic_virtual_wire(void);                                   /* idt.c */
void *mm_map_dev(u64 phys, u64 len, int wc);                     /* mm.c: device memory (PCI BARs, a framebuffer) above or below 4 GB */

static inline void outb(u16 p, u8 v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline void outl(u16 p, u32 v){ __asm__ volatile("outl %0,%1"::"a"(v),"Nd"(p)); }
static inline u32 inl(u16 p){ u32 v; __asm__ volatile("inl %1,%0":"=a"(v):"Nd"(p)); return v; }
static inline u8 inb(u16 p){ u8 v; __asm__ volatile("inb %1,%0":"=a"(v):"Nd"(p)); return v; }

/* console.c  (printf family is ms_abi so Windows-style varargs can be forwarded) */
void console_init(void); void kputc(char c); void kputs(const char *s);
/* a program's own console output (WriteFile to stdout, printf...): a GUI-subsystem program has no console, as on Windows, so unless
   its output is captured (terminal) or piped, it goes to the serial log only and does not open the Console window */
extern int prog_out_silent;
#define PROG_OUT(stmt) do{ prog_out_silent = cur && cur!=&procs[0] && cur->img.gui; stmt; prog_out_silent=0; }while(0)
void WINAPI kprintf(const char *fmt, ...); void WINAPI kdbg(const char *fmt, ...);   /* kdbg: serial log only */ void WINAPI kvprintf(const char *fmt, margs ap);
int WINAPI kvsnprintf(char *buf, u32 n, const char *fmt, margs ap); int WINAPI ksnprintf(char *buf, u32 n, const char *fmt, ...);
u32 klog_read(char *buf, u32 n);                                  /* the kernel log kept in memory (dmesg) */ void klog_service(void); void klog_write(void); void hda_log_state(void); extern volatile int klog_save; void usb_log_state(void);
/* acpi.c: the battery, read through the firmware's ACPI code */
struct battery { int present, percent, charging, ac; };           /* percent: -1 unknown; ac: 1 on mains power, 0 not, -1 unknown */
extern struct battery battery; void acpi_service(void); int acpi_power_button(void);           /* acpi_service: called by the main loop */
/* backlight.c: the brightness of a laptop's screen, 1..100, or -1: cannot be changed here. The acpi_ ones: through the firmware (acpi.c) */
void backlight_init(void); int backlight_get(void); void backlight_set(int p); int acpi_backlight_get(void); void acpi_backlight_set(int p);
void tray_brightness_key(int dir);                                /* wm.c: a brightness key was pressed (some only report it through ACPI) */
/* splash.c: the boot screen */
extern int splash_on; void splash_start(void); void splash_step(const char *text, int pct); void willow_logo(int x,int y,int s,u32 c1,u32 c2);
/* gfx.c: linear framebuffer (0xRRGGBB colours) */
int gfx_init(struct mb_info *mbi); extern int gfx_ok; extern u32 gfx_w, gfx_h;
void gfx_pixel(int x,int y,u32 rgb); void gfx_rect(int x,int y,int w,int h,u32 rgb);
void gfx_char(int x,int y,char c,u32 fg,u32 bg,int opaque); void gfx_text(int x,int y,const char*s,int n,u32 fg,u32 bg,int opaque);
void gfx_blit(int x,int y,int w,int h,const u32 *src); void gfx_scroll_up(int px,u32 bg); u32 gfx_get(int x,int y);
int gfx_offscreen_begin(void); void gfx_present(void);
void gfx_cursor_enable(int x,int y); void gfx_cursor_shape(int kind); void gfx_cursor_size(int s); void gfx_canvas(u32 *px,int w,int h); void gfx_canvas_end(void); u64 gfx_limit(int x,int y); void gfx_unlimit(u64 was);
void ui_text_to(const struct font *f,u32 *dst,int stride,int dw,int dh,int x,int y,const char *s,int n,u32 fg); void gfx_blit_stride(int x,int y,int w,int h,const u32 *src,int stride); void gfx_blit_alpha(int x,int y,int w,int h,const u32 *src,int stride); void gfx_cursor_move(int x,int y); void gfx_cursor_show(int on);
/* text (font.c / gfx.c): proportional, anti-aliased when fontdata.c exists; y is the top of the line box */
struct font;
const struct font *font_find(int style, int px);
int ui_width(const struct font *f, const char *s, int n); int ui_lineh(const struct font *f); int ui_ascent(const struct font *f);
void ui_text(const struct font *f, int x, int y, const char *s, int n, u32 fg);
void gfx_rect_alpha(int x,int y,int w,int h,u32 rgb,int alpha); void gfx_round_rect(int x,int y,int w,int h,int r,u32 rgb);
void gfx_round_rect_alpha(int x,int y,int w,int h,int r,u32 rgb,int alpha); void gfx_shadow(int x,int y,int w,int h,int r,int spread,int maxa,int dy);
void gfx_glass(int x,int y,int w,int h,int r,const u32 *bg,int bgstride,u32 tint,int tint_alpha);
void gfx_gradient(int x,int y,int w,int h,u32 top,u32 bottom,int horizontal);
void gfx_line_aa(int x0,int y0,int x1,int y1,int thick16,u32 c); int gfx_corner_cov(int r,int i,int j);
u32 gfx_blend(u32 d,u32 s,int a); u32 gfx_raw_get(int x,int y); void gfx_raw_put(int x,int y,u32 c);
/* the settings the Settings app changes (settings.c) */
int wm_setting(const char *k, int v); u32 wm_accent(void); int mouse_setting(const char *k, int v); int kb_setting(const char *k, int v); int power_setting(const char *k, int v);
void settings_service(void); void settings_flush(void); void power_button(void); extern int clock_adjust;     /* rtc.c: minutes */
extern int tp_speed, tp_reverse, tp_tap;                          /* touchpad.c: percent; scrolling the other way round; a tap clicks */
/* mouse.c */
void mouse_rel(int dx, int dy, int buttons, int wheel);           /* a mouse's own counts: the pointer speed and swapped buttons apply. mouse_motion: pixels */
extern u32 kb_rep_delay, kb_rep_every;                            /* how held keys repeat, in ms (usb.c does it for USB keyboards) */
int mouse_init(void); int mouse_has_wheel(void); extern volatile int mouse_x, mouse_y, mouse_buttons, mouse_wheel, mouse_fine; void mouse_scroll(int d); void mouse_motion(int dx, int dy, int buttons, int wheel); extern volatile int mouse_clip_on; extern int mouse_clip[4];
void mouse_motion(int dx, int dy, int buttons, int wheel); void mouse_absolute(int ax, int ay, int buttons, int wheel); void mouse_attach_usb(void);
/* touchpad.c: Synaptics and Elan touchpads on the PS/2 port; mouse.c lends it the port */
int tp_init(void); void tp_byte(u8 v); void tp_tick(void); void tp_typed(void); void tp_log_state(void); const char *tp_name(void);
void ps2_aux_write(u8 b); int ps2_aux_read(void);
/* keyboard.c */
void keyboard_init(void); int kb_getc(void); int kb_poll(void); int kb_vk(int vk); void keyboard_scancode(u8 sc); int ps2_present(void); void ps2_tick(void); void ps2_log_state(void); void mouse_byte(u8 b);
/* hda.c: the sound card; audio.c: the mixer (timer interrupt); winmm.c: waveOut, PlaySound, Beep */
void hda_init(void); int hda_present(void); u32 hda_ring_bytes(void); u8 *hda_ring(void); u32 hda_position(void);
void audio_tick(void); int audio_open(int rate, int ch, int bits, int flt, u64 cap); u64 audio_write(int k, const void *data, u64 n);
int audio_clip(int k, const void *data, u64 n, int loop); u64 audio_played(int k); u64 audio_queued(int k); u64 audio_space(int k);
void audio_pause(int k, int p); void audio_volume(int k, u32 l, u32 r); void audio_flush(int k); void audio_close(int k);
extern volatile int audio_master, audio_muted;                    /* the volume of everything, 0..100 */
void audio_proc_exit(int pid); void winmm_proc_exit(int pid);
/* usb.c: xHCI USB controllers - keyboards, mice and hubs, and USB storage as the saved-files disk */
void usb_init(void); void usb_poll(void); void usb_service(void); int usb_disks(void); int usb_disk_ok(int d); u32 usb_disk_plug(int d);
void usb_disk_drain(void); void usb_write_pump(void); u32 usb_write_queued(void); int usb_write_failed(int ix); int usb_settled(int ix); int usb_disk_read(int d, u32 lba, u32 n, void *buf); int usb_disk_write(int d, u32 lba, u32 n, const void *buf); u64 usb_disk_sectors(int d); const char *usb_disk_name(int d);
void ci_push(int vk, int ch, int down); void ci_key(int vk, int ch); int ci_count(void); int ci_pop(int *vk, int *ch, int *down, int *st, int remove); void ci_flush(void);   /* console input events */
extern volatile u32 panic_key;         /* when Ctrl+Alt+Shift+F12 was pressed; 0: it was not (proc.c) */
int kb_event(int *vk, int *ch); void kb_flush(void);   /* key-down events: virtual-key code + translated char */
int wm_key_state(int vk); extern u8 kb_event_mods; extern int kb_event_sc, kb_event_latin;
void wm_dirty(void); extern int kb_nlayouts; int kb_layout_at(int i); void kb_set_layouts(const char *v); void kb_set_latin(int k); void kb_set_russian(int on); void kb_switch(void); int kb_current(void); int kb_key_of(int lay, int code); int kb_vk_of(int lay, int sc); int kb_char_of(int lay, int sc, int sh, int ag, int cl);
int kb_event2(int *vk, int *ch, int *up);             /* key-downs and releases (the window manager: WM_KEYUP) */
int kb_readline(char *buf,int max);
/* string.c */
void *memcpy(void*, const void*, unsigned long); void *memset(void*, int, unsigned long);
void *memmove(void*, const void*, unsigned long); int memcmp(const void*, const void*, unsigned long);
unsigned long strlen(const char*); int strcmp(const char*, const char*); int stricmp(const char*, const char*);
u32 u8next(const char **s); int u8put(char *o, u32 c);                   /* UTF-8, the kernel's text: take a character, put one */
int u16to8(const u16 *w, char *a, int n); int u16nto8(const u16 *w, int wn, char *a, int n); int u8to16(const char *a, u16 *w, int n); int u8len16(const char *a);
u32 ch_lower(u32 c); u32 ch_upper(u32 c); int u8cut(const char *s, int n); int u8back(const char *s, int i); int u8fwd(const char *s, int i);
extern int ui_lang; const char *tr(const char *s); void lang_set(const char *v); const char *lang_day(int wd); const char *lang_month(int m);      /* lang.c: the system's language */
int cp_is_utf8(u32 cp); u32 cp_char(u32 cp, u8 b); int cp_byte(u32 cp, u32 c);
/* mm.c / vm.c */
void mm_init(u64 heap_start, u64 heap_end); void mm_guard_null(void); void *kmalloc(u64 size, u64 align);
void ***env_list(int wide, int again); void env_lists_changed(void);     /* win32x.c: the environment as the C runtime's _environ / _wenviron */
void *heap_alloc(u64 n); void *heap_alloc_kernel(u64 n); void *heap_alloc_prog(u64 n); void *heap_alloc_for(int pid, u64 n); void *heap_alloc_for64(int pid, u64 n); void heap_free_process(int pid); void heap_free(void *p); u64 heap_size(void *p); void *heap_realloc(void *p, u64 n);
int vm_map(u64 virt, u64 phys, u64 len);       /* 2MB-granular mapping above 4GB */
/* idt.c */
void idt_init(void); void timer_init(void); extern volatile u32 ticks;
/* smp.c: the CPU cores. cpus[0] is the one that booted. Each has its own GDT (the TSS's busy bit, a 32-bit program's FS) and interrupt stacks */
#define MAXCPU 16
struct cpu { struct proc *cur; struct thread *thr; u64 *teb;               /* what runs on it: cur, cur_thr and cur_teb while it has the kernel's lock (gate_enter in boot.S knows these offsets) */
  int n; u32 apic; volatile int online; u8 *stack; u64 tsc0; u64 gdt[8]; u32 tss[26]; } __attribute__((aligned(256)));
extern struct cpu cpus[MAXCPU]; extern int ncpu, ncpu_found; void smp_init(const struct mb_info *m); void idt_init_cpu(struct cpu *c); const u8 *acpi_find_table(const char *name);
/* The kernel's lock (docs/INTERNALS.md, "CPU cores"). smp_on: several cores, or cores.cfg asks for the gates; otherwise all of this does nothing.
   A program's own code never runs with the lock: every call from the kernel into a program goes through PROG(function, call) (PROGV: a
   call without a result). What `call` needs from the kernel's data must be in local variables. */
extern int smp_on; int cpu_no(void); int bkl_mine(void); void bkl_lock(void); void bkl_unlock(void); int bkl_enter(void); void bkl_leave(int was);
int prog_out(u64 fn); void prog_in(int was); void *gate_for(void *fn, const char *name); void gate_table(void **t, u64 n); void bkl_sync_cur(void); void smp_check(void);
/* several cores (smp.c, proc.c). bkl_work: whoever gives the lock back looks first whether a sleeping core has something to do now, or whether page
   tables changed (tlb_dirty: a mapping was removed or replaced, and the other cores may still remember it). */
extern volatile int bkl_work, tlb_dirty, tick_sweep; void smp_kick(int cpu); void smp_poll(void); void smp_quiet(void);
#define TLB_CHANGED() do{ if(ncpu>1){ tlb_dirty=1; bkl_work=1; } }while(0)
struct sched { int slot;                                                    /* the thread on this core: a slot of schedule(), or -1: none, the core sleeps */
  volatile int idle, late; int in_ring;                                    /* late: its thread should have been switched, but was in the kernel */ volatile u32 slice_t0; u32 ring_t; u64 idle_rsp; };
extern struct sched scs[MAXCPU]; int sched_work(void); void sched_new(int slot); int sched_idle_cpu(void); void sched_stop(int pid, int slot); int sched_running(int slot); void sched_idle_loop(void) __attribute__((noreturn));
void dev_tick(void); int preempts(u64 rip, u64 cs); void smp_tick(void);
void *caller_of(void *ret, u64 cfa);
#define CALLER() caller_of(__builtin_return_address(0),(u64)__builtin_dwarf_cfa())     /* where the program called this function from, looking through a gate */
#define PROG(fn,call)({ int out_=prog_out((u64)(fn)); __auto_type res_=(call); prog_in(out_); res_; })
#define PROGV(fn,call) do{ int out_=prog_out((u64)(fn)); (call); prog_in(out_); }while(0)
/* pe.c / win32.c */
struct pe_image { u64 base, entry, stack_top, stack_lo, tls_start, tls_end, tls_index, tls_callbacks; u32 tls_zero, exp_rva, exp_size, size; u8 is32, gui; };   /* size: SizeOfImage */   /* is32: a 32-bit (PE32) program, run in compatibility mode; gui: Windows subsystem (no console) */
int pe_load(const void *file, u64 size, struct pe_image *out); int pe_load_ex(const void *file, u64 size, struct pe_image *out, int dll); void pe_unload(u64 base); extern int pe_owner;
/* dll.c: real DLL loading (LoadLibrary / static imports of DLLs found in the file system) */
void *dll_import(const char *dll, const char *fn, int owner); void dll_init_owner(int owner); void dll_exit(int owner); void dll_cleanup(int owner);
u64 dll_module_at(u64 a); void *dll_find_export(int owner, const char *name);u64 win32_fake_module(const char *name); const char *win32_fake_name(u64 h); u64 win32_fake_at(u64 a); void pe_register_mapping(u64 base, u64 span); void *pe_trace_wrap(const char *dll, const char *fn, void *target, int soft); void *pe_for_prog(const char *fn, void *target, int soft); void pe_proc_exit(int pid); int pe_find_mapping(u64 a, u64 *base, u64 *span);
void dll_tls_fill(int owner, u64 *arr); void dll_thread_notify(int owner, u32 reason); int dll_addr_name(u64 a, char *out, int max);
u64 dll_loadlib(const char *name); u64 dll_modhandle(const char *name); void *dll_getproc(u64 h, const char *name, int *real); int dll_freelib(u64 h); const char *dll_modpath(u64 h);
int win32_dll_is_builtin(const char *name);
void *win32_resolve(const char *dll, const char *name);

/* proc.c: cooperative multitasking. Processes switch only when they wait (GetMessage, Sleep, keyboard input). */
#define MAXPROC 64                                              /* LibreWolf alone has a process for every site that is open, and 5 or 6 more (process handles are 0x8000+pid, menus start at 0x8100) */
struct msg { u64 hwnd; u32 msg; u64 wp; i64 lp; u32 tid; u8 mods; };     /* tid: the thread whose message loop receives it (Windows queues are per thread); mods: Shift, Ctrl, Alt (1, 2, 4) when it was sent */
#define MSGQ 256
#define FS_PATH 257                                             /* a path below C:\ (as fs_canon gives it) and its NUL: 256 characters, so that "C:\..." is at most Windows' MAX_PATH (260) */
struct proc {
  int used, pid; char name[32];
  int launch;                                                     /* which start from the desktop it belongs to (launch.inc), inherited by the programs it starts; 0: none */
  u64 rsp; struct pe_image img;                                   /* saved kernel rsp, loaded image */
  u64 *teb, *peb; u64 imagebase; char cmdline[2048]; u16 cmdline_w[2048]; char argbuf[2048]; char *argvp[65]; int argc; char cwd[FS_PATH];   /* command line: 2047 characters, 64 arguments */
  u8 main_suspended;                                            /* CreateProcess with CREATE_SUSPENDED: the main thread waits for ResumeThread */
  u8 tls_used[64], fls_used[128]; u64 fls_slots[128];
  struct msg q[MSGQ]; u32 qh, qt; int quit, quit_code; u8 input_mods, input_seen;      /* GetKeyState: the mods of the key or mouse message read last */
  char *cap; u32 cap_w, cap_r; u8 cap_on;                         /* console output captured for the parent (terminal) instead of the Console window */
  int term;                                                      /* 0 or the process whose terminal output this one's joins: the one that started it, or that one's (cap) */
  u64 out_h, in_h, err_h; u8 std_own;                             /* what stands in for stdout, stdin, stderr: a pipe, a file or H_NUL; 0 the console (CreateProcess). std_own: bits 1, 2, 4,
                                                                     those with a reference of this process's, closed when it exits */
  u64 std_set[3];                                                 /* SetStdHandle: stdin, stdout, stderr, 0 not changed */
  u64 inh[64]; int ninh;                                          /* handles inherited from the parent (its own references, closed when it exits) */
  char exe[FS_PATH];                                            /* canonical path of the program file (GetModuleFileName), empty for built-in apps */
  u16 con_w, con_h;                                             /* size of its terminal in characters, inherited; 0: 80 x 25 */
  u8 con_in;                                                     /* the program reads console input (so the terminal keeps it attached and forwards keys) */
  u64 cr3;                                                       /* its own page tables (mm_space_new), 0: the common ones */
  u8 *teb32, *peb32;                                            /* 32-bit programs: the main thread's 32-bit TEB (FS base) and the 32-bit PEB */
  u8 main_done;                                                 /* the main thread called ExitThread while other threads run on */
  u8 exiting, crashed;                                          /* proc_exit has started; the program crashed (no DllMain detach) */
  int killer;                                                   /* it is ending: only this slot (+1) of its threads may still run; -1: none */
  u64 fls_cb[128];                                              /* FlsAlloc callbacks */
};
/* thread.c: extra threads of a process (the main thread is the proc itself). Same cooperative scheduling as processes. */
#define MAXTHR 2560                                             /* Firefox: 30 threads in each of its processes, over 100 in the first */
extern int thr_top;                                             /* threads[thr_top] and later are free: what schedule() need not look at */
struct thread { int used, pid; u64 rsp; u64 *teb; u8 *stack; u32 tid; u8 done, suspended, zombie; u32 code; u64 fn, arg; struct apcq { u64 fn[8], arg[8]; int n; } apc; char name[32]; };   /* name: SetThreadDescription */
extern struct thread threads[MAXTHR]; extern struct thread *cur_thr; extern u64 *cur_teb;   /* cur_thr: 0 while a main thread runs; cur_teb: TEB of the running thread */
void thread_kill_all(int pid); int kobj_close(u64 h); int kobj_addref(u64 h); int kobj_addref_for(u64 h, int pid); int kobj_close_for(u64 h, int pid); void kobj_proc_exit(int pid); int kobj_is_handle(u64 h); int kobj_signaled(u64 h); u32 thread_cur_tid(void);
int thread_runnable(int i); void thread_free_zombies(void); u64 thread_main_handle(int pid);/* proc.c: something that can end another thread's wait happened (an event set, WakeByAddress, a message posted...): that thread gets
   the CPU soon instead of after the running thread's time slice */
extern volatile int wake_pending;
#define SCHED_WAKE() (wake_pending=1, bkl_work=1)
extern volatile int debug_dump_request; void debug_dump(void); void thread_note_wait(const char *what, u64 arg, u64 ra); void thread_end_wait(void);   /* Ctrl+F12: every process and thread, what it waits for, and its stack, to the serial log */
/* vmem.c: VirtualAlloc & co. */
void vmem_cleanup(int pid); int vmem_owns(u64 a); void *vmem_alloc(u64 n); void *vmem_alloc_stack(u64 n); int vmem_grow_stack(u64 addr); void vmem_release(void *p); void *vmem_kbig_alloc(u64 n); void vmem_kbig_free(void *p, u64 n); int vmem_is_kbig(const void *p); u64 vmem_kbig_bytes(void);u64 vmem_committed(void); u64 vmem_reserved(void); u64 vmem_free_pages(void);
void win32_set_last_error(u32 e); u32 win32_get_last_error(void); u64 *win32_cur_teb(void);
/* wow.c: 32-bit (PE32) programs in compatibility mode */
int pe32_load(const void *file, u64 size, struct pe_image *out, int isdll); void wow_init_proc(struct proc *p, const struct pe_image *img); void wow_load_fs(struct proc *p);
void wow_main(struct proc *p); u32 wow_import(const char *dll, const char *name, int pid); const char *win32_ordinal(const char *dll, const char *name); u64 pe_soft_unimpl(const char *what);
void wow_tls_callbacks(u64 list, u64 base, u32 reason); int wow_dll_main(u64 entry, u64 base, u32 reason, u32 reserved); void wow_tls_sync(u64 *teb); u8 *wow_teb(struct proc *p, u8 *t, u32 tid, u64 top, u64 lo);
struct di_method { const char *name, *sig; void *fn; }; extern const struct di_method di_methods[11]; int di_is_class(const u8 *clsid);      /* DirectInput's object (win32y.c) */
extern int pe_bits32;                                              /* the process that DLLs are being loaded for is a 32-bit one: they must be too */
extern int heap_low;                                               /* heap_alloc: memory for a 32-bit program that is being started */
/* ipc.c: anonymous and named pipes, file mappings (shared memory) */
struct ramfile; struct export;
int pipe_is_handle(u64 h); int pipe_flush(u64 h); int pipe_read(u64 h, void *buf, u32 n, u32 *got); int pipe_write(u64 h, const void *buf, u32 n, u32 *wrote); void pipe_close(u64 h); void pipe_addref(u64 h);
void pipe_addref_for(u64 h, int pid); void pipe_close_for(u64 h, int pid);   /* references held by a given process (released when it exits) */
int pipe_is_path(const char *name); void pipe_proc_exit(int pid); u64 pipe_open_client(const char *name);
int map_is_handle(u64 h); void map_close(u64 h); void map_addref(u64 h);
int fs_set_eof(u64 h); struct ramfile *fs_handle_file(u64 h); int fs_file_write_at(struct ramfile *f, u64 pos, const void *d, u64 n);
extern struct proc procs[MAXPROC]; extern struct proc *cur;
void app_register(const char *name, const void *data, u64 size, int demo); int app_count(void); const char *app_name(int i); int app_is_demo(int i);
int proc_spawn(const char *name);                 /* start a registered .exe; returns pid or -1 */
int proc_spawn_cmd(const char *name, const char *cmdline); int proc_spawn_cwd(const char *name, const char *cmdline, const char *cwd);
int proc_spawn_data(const char *name, const void *data, u64 size, const char *cmdline, const char *cwd);
void proc_set_next_exe(const char *canon);      /* path of the file the next proc_spawn_data runs (GetModuleFileName, DLL search in the program's folder) */
int shell_open(const char *path);          /* open a file or folder with the right program (double-click behaviour) */   /* name may omit .exe; cmdline is what GetCommandLine returns */
extern int proc_last_exit[MAXPROC]; void proc_hold(int pid, int first); void proc_let_go(int pid); int proc_held(int pid);      /* process handles */
#define USD_ADDR 0x7FFE0000ull                                       /* KUSER_SHARED_DATA */
/* Addresses for 32-bit programs (mm.c). WIN: where programs without relocations want to be (0x400000, 0x1000000 ...); every process that needs it
   sees its own memory there (mm_space_new), so many can run at once. The kernel starts at WIN_HI (linker.ld). A32: their heaps, stacks and DLLs,
   at different addresses in every process like everything else, so that the kernel can use a pointer whichever process runs. */
#define WIN_LO 0x400000ull
#define WIN_HI 0x2000000ull
#define A32_LO 0x60000000ull
#define A32_HI 0x7FE00000ull
void mm_tables_changed(void); u64 mm_space_new(int pid); void mm_space_free(int pid); int mm_space_map(int pid, u64 va, u64 n); u64 mm_space_use(u64 cr3); int mm_space_has(u64 a);
int mm_plain(u64 a, u64 n); void *vmem_alloc32(u64 n); void *vmem_alloc_stack32(u64 n);
void mm_shared_page(void *page); const void *mm_phys(u64 a, u64 len); void usd_init(void); void usd_tick(void); u32 cpu_mhz(void); void cpu_vendor(char *out); const u8 *boot_smbios(u32 *len);
u64 mm_free(void); u64 mm_total(void);
void mm_high_init(u64 phys, u64 len); u64 mm_high_page(void); u64 mm_v2p(u64 v); u64 mm_p2v(u64 p); u64 mm_high_total(void);   /* RAM above 4 GB */
u64 mm_chunk_alloc(void); void mm_chunk_free(u64 phys); u64 vm_unmap2m(u64 virt);                /* 2 MB chunks for program images */
int vm_map_page(u64 virt, u64 phys); int vm_map_page_ro(u64 virt, u64 phys); u64 vm_page_entry(u64 virt); u64 vm_unmap_page(u64 virt);
int pe_cow_fault(u64 addr);                                                                         /* a write to a shared image page */ u64 vmem_page_alloc(void); void vmem_page_free_phys(u64 phys);   /* 4 KB image pages */
void proc_exit(int code) __attribute__((noreturn)); void proc_terminate(int code) __attribute__((noreturn));void proc_kill(int pid);
extern const char *volatile disk_doing; void stall_check(void);
extern char kernel_text_start[], kernel_text_end[]; void kernel_alive(void);
#define IN_KERNEL(a) ((u64)(a)>=(u64)kernel_text_start && (u64)(a)<(u64)kernel_text_end)      /* kernel code? (32-bit programs are below it) */
 void freeze_watch(int on); void schedule(void); void idle_wait(void); int procs_alive(void);
void win32_init_proc(struct proc *p, const struct pe_image *img, const char *name);
void win32_set_context(struct proc *p); void win32_run_tls_callbacks(struct proc *p);
/* power.c */
void power_off(void) __attribute__((noreturn)); void power_restart(void) __attribute__((noreturn));
/* wm.c desktop */
void wm_desktop_start(void); void wm_service(void); void wm_cleanup(int pid); int wm_desktop_on(void);
void wm_console_dirty(void);
/* GDI surfaces: a process that calls GetDC gets a window with a backing bitmap */
u64 wm_get_dc(u64 hwnd);
void wm_gdi_rect(u64 dc,int x,int y,int w,int h,u32 rgb); void wm_gdi_pixel(u64 dc,int x,int y,u32 rgb);
void wm_gdi_text(u64 dc,const struct font *f,int x,int y,const char *s,int n,u32 fg,u32 bg,int opaque); int wm_proc_focused(void); int wm_proc_windows(int pid); int wm_screen_h(void); int wm_screen_w(void); void wm_cursor_pos(int *x,int *y);
/* console window buffer (console.c) */
#define CON_COLS 80
#define CON_ROWS 25
void WINAPI knote(const char *f, ...); extern int con_notes;   /* console.c: programs starting and ending */
extern u16 con_buf[CON_ROWS][CON_COLS]; extern int con_cx, con_cy, con_on, con_quiet;   /* con_quiet: kernel log, don't pop up the window */
void console_desktop(int on);
extern volatile int kb_desktop; void kb_inject(u32 c);
/* exported Win32 functions: tables live in win32.c, wm.c, fs.c */
struct export { const char *dll, *name; void *fn; };
extern const struct export wm_exports[], fs_exports[]; extern const unsigned wm_nexports, fs_nexports;
/* fs.c: flat RAM filesystem (files come from GRUB modules; fopen/fwrite can create and modify) */
struct vnode { u32 first, flags; u64 valid; u32 at, n; };                 /* where a file on a USB drive is (src/rust/src/fat.rs: CNode) */
#define VNODE_READONLY 4                                                  /* in flags: the file is marked as read-only there */
struct ramfile { char name[FS_PATH]; u8 *data; u64 size, cap; int used; u8 persist, dirty, isdir, boot, heapd, part, pshift, pin, moving, listed, refused; u32 disk, used_t, dirty_t; u64 parts; u64 mtime; u32 vol; struct vnode node; };
/* vol: not 0 for what is on a USB drive, which is called "D:/...": the drive's number (vol.c). listed: a folder there whose contents are in the table (fs.c).
   There, dirty means that the drive does not have the contents yet, moving that they are being written, refused that they could not be; dirty_t: since when */
int fs_winpath(const char *canon, char *out, int max);                    /* "Desktop/a.txt" -> "C:\Desktop\a.txt", "D:/a" -> "D:\a"; returns the length */
void fs_mount(const char *drive, u32 vol, const struct vnode *root); int fs_unmount(u32 vol);      /* how many files were not saved yet */
int fs_vol_save(int all); int fs_vol_unsaved(u32 vol);                    /* changed files go to their USB drives: a little of it, or all. Is there anything left for this one? */
/* vol.c: USB drives, one letter for each partition that can be read. vol_drive: 0 when that letter is not there */
struct vol_drive { u32 id; int disk; u32 plug; u8 wfs, closing; void *v; u64 bytes; u32 changed; char name[4], label[40]; };      /* changed: when something was last written (0: everything is on the drive for good) */
/* Writing: 0, or a Windows error code. above: the folder "dir" is in (0: dir is the drive itself). See fat.rs for what the vnodes are */
int vol_writable(u32 id); u64 vol_free(u32 id); u64 vol_max(u32 id); int vol_settled(u32 id); void vol_flush(void); void vol_trouble(u32 id, const char *file, u32 err);
u32 vol_create(u32 id, const struct vnode *above, struct vnode *dir, const char *name, int folder, u64 time, struct vnode *out);
u32 vol_remove(u32 id, const struct vnode *dir, const struct vnode *f, int folder);
u32 vol_rename(u32 id, const struct vnode *from, struct vnode *f, const struct vnode *above, struct vnode *to, const char *name);
void *vol_store(u32 id, u64 size, u32 *err); u32 vol_fill(u32 id, void *s, u64 pos, const void *buf, u64 n); u32 vol_finish(u32 id, void *s, const struct vnode *dir, struct vnode *f, u64 time); void vol_abort(u32 id, void *s);
void vol_service(void); const struct vol_drive *vol_drive(int letter); int vol_read(u32 id, const struct vnode *f, u64 pos, void *buf, u64 n);
int vol_list(u32 id, const struct vnode *dir, void *ctx, void (*each)(void *ctx, const char *name, int dir, u64 size, u64 filetime, const struct vnode *node));
/* fat.rs: FAT12/16/32 and exFAT. fat_open: 0 if there is none; fat_list: 1 ok, 0 not read to the end; fat_read: 0 ok, -1 */
void *fat_open(int disk, u64 base, u64 total, struct vnode *root); void fat_close(void *v); void fat_label(void *v, char *out, u64 max); int fat_read(void *v, const struct vnode *f, u64 pos, void *buf, u64 n);
int fat_list(void *v, const struct vnode *dir, void *ctx, void (*each)(void *ctx, const char *name, int dir, u64 size, u64 filetime, const struct vnode *node));
/* fatwrite.rs, the same with errors as above. fat_scan: looks for free room, 1 = there is more to look at; fat_quiet: nothing more to write for now */
int fat_scan(void *v); int fat_writable(const void *v); u64 fat_free(const void *v); u64 fat_max(const void *v); int fat_quiet(void *v);
u32 fat_create(void *v, const struct vnode *above, struct vnode *dir, const char *name, int folder, u64 time, struct vnode *out); u32 fat_remove(void *v, const struct vnode *dir, const struct vnode *f, int folder);
u32 fat_rename(void *v, const struct vnode *from, struct vnode *f, const struct vnode *above, struct vnode *to, const char *name);
void *fat_store(void *v, u64 size, u32 *err); u32 fat_fill(void *v, const void *s, u64 pos, const void *buf, u64 n); u32 fat_finish(void *v, void *s, const struct vnode *dir, struct vnode *f, u64 time); void fat_abort(void *v, void *s);
/* wfs.rs: the saved files of another copy of Willows; the root folder is the vnode with 0. wfs_scan: looks at one more record, 0 = that was all */
void *wfs_open(int disk, u64 sectors); int wfs_scan(void *v); void wfs_close(void *v); int wfs_read(void *v, const struct vnode *f, u64 pos, void *buf, u64 n);
int wfs_list(void *v, const struct vnode *dir, void *ctx, void (*each)(void *ctx, const char *name, int dir, u64 size, u64 filetime, const struct vnode *node));
void tray_note_usb(const char *text); void tray_note(const char *text);                                        /* a short message above the dock */
u32 *png_file(const char *path, int *w, int *h); u32 *png_mem(const u8 *p, u32 n, int *w, int *h);       /* png.c: icons */
/* shell.rs: shortcuts (.lnk) and the icons in programs and .ico files. struct lnk is a shortcut as it is in the file (keep it like Lnk there).
   lnk_read: 1 ok; lnk_write: the size, 0 does not fit; icon_in_file: a picture inside data (index as ExtractIcon counts, want: its size
   in pixels), 0 none; icon_group_best: the RT_ICON for an RT_GROUP_ICON; icon_decode: 0xAARRGGBB, returns width | height<<16, 0 for PNGs */
struct lnk { u16 target[260], args[1040], dir[260], icon[260], note[260]; i32 icon_index; u32 show, hotkey; };
int lnk_read(const u8 *data, u64 n, struct lnk *out); u64 lnk_write(const struct lnk *l, u8 *out, u64 cap);
const u8 *icon_in_file(const u8 *data, u64 n, i32 index, u32 want, u32 *size); u32 icon_count(const u8 *data, u64 n);
u32 icon_group_best(const u8 *data, u64 n, u32 want); u32 icon_decode(const u8 *data, u64 n, u32 *out, u32 cap);
/* shell.c: a shortcut file as the desktop, the Start menu and the dock use it. icon: the file its icon comes from (never empty) */
struct link { char file[FS_PATH+4], name[128], target[FS_PATH+4], args[512], dir[FS_PATH+4], icon[FS_PATH+4]; int icon_index; };
int shell_link(const char *path, struct link *l); int shell_link_write(const char *path, const struct link *l); int shell_is_link(const char *name);
int shell_run(const char *target, const char *args, const char *dir); const void *app_data(const char *name, u64 *size);
#define DIR_PROGRAMS "C:\\AppData\\Roaming\\Microsoft\\Windows\\Start Menu\\Programs"
#define DIR_PROGRAMS_ALL "C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs"
#define DIR_PINS "C:\\AppData\\Roaming\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar"
/* wm.c for shellapi.cpp (ITaskbarList) and the shell: 0 when hwnd is not a window */
int wm_tab(u64 hwnd, int show); int wm_progress(u64 hwnd, int state, u64 done, u64 total); int wm_overlay(u64 hwnd, u64 icon); int wm_activate(u64 hwnd);
int wm_to_desktop(const char *path); void wm_start_menu(void);             /* a shortcut to it on the desktop, and a message that says so; opens the Start menu */
int wm_open(const char *path); void wm_starts_service(void);              /* open a program, shortcut, file or folder; a program's icon bounces in the dock until its window is there (launch.inc) */
int fs_peek(struct ramfile *f, u64 pos, void *buf, u64 n);               /* 0, or -1 */
int fs_load_some(struct ramfile *f, u32 ms);                            /* fs.c */
int wm_pin(const char *path, int on);                                  /* a program or shortcut stays in the dock (on=0: no longer) */
/* data is 0 while the contents are only on the disk (sector "disk", fs.c): never use it without fs_load, or fs_data for a pointer that is kept */
int fs_load(struct ramfile *f); u8 *fs_data(struct ramfile *f); void fs_prepare(struct ramfile *f, int whole); void fs_hprepare(u64 h, int whole); const void *fs_owner(const void *data); void fs_proc_exit(int pid);   /* part, pshift, parts: which pieces of the copy on the disk are out of date (fs.c) */   /* mtime: FILETIME of the last change (0 = unchanged since boot) */
u64 fs_mtime(const struct ramfile *f);           /* the time programs see as the file's creation/access/write time */   /* heapd: data came from heap_alloc (can be freed/replaced) */   /* name = full path below C:\ */
void fs_init(void); void fs_add(const char *name, const void *data, u64 size); extern int fs_gen;
void fs_canon(const char *in, char *out, int max); void fs_canon_root(const char *in, char *out, int max); const char *fs_leaf(const struct ramfile *f);
struct ramfile *fs_create(const char *path); int fs_mkdir(const char *path); int fs_remove(const char *path); int fs_remove_tree(const char *path);
int fs_rename(const char *from, const char *to); int fs_isdir(const char *path); int fs_list(const char *dir, struct ramfile **out, int max);
int fs_chdir(const char *path); const char *fs_cwd(void);
int fs_count(void); struct ramfile *fs_get(int i); struct ramfile *fs_find(const char *path);
/* fs.c persistence: modified files are saved in a data area of the boot disk (LBA 122880, 1 GB) */
#define DATA_LBA 122880
#define DATA_SECTORS 2097152
/* ata.c: IDE drives, one command at a time, for ahci.c (ide_poll: 1 done, 0 not yet, -1 failed) */
#define IDE_MAX 12
struct ide_info { char name[44], serial[24]; u64 sectors; u32 max; int ssd; };                          /* max: sectors per command */
int ide_init(void); const struct ide_info *ide_get(int n); void ide_start(int n, u8 op, u64 lba, u32 cnt, void *buf); int ide_poll(int n, u32 ms); int ide_reset(int n); u32 ide_state(int n);
void ata_text(char *out, const u16 *w, int nw);
/* ahci.c: SATA drives, and the IDE ones of ata.c */
extern int disk_unusable; void ahci_init(void); void ahci_pump(void); void ahci_drain(void); void ahci_off(void); int ahci_disks(void); int ahci_ok(int i); u64 ahci_sectors(int i); const char *ahci_name(int i); const char *ahci_serial(int i);
u32 ahci_queued(int i); int ahci_failed(int i); int ahci_read(int i, u32 lba, u32 n, void *buf); int ahci_write(int i, u32 lba, u32 n, const void *buf);
#define OFN_FOLDER 0x444C4F46u                                 /* in OPENFILENAMEA's reserved field (byte 144): a folder is asked for (boxes.inc) */
/* disk.c: IDE, SATA and USB disks under one numbering */
int disk_exists(int d); int disk_next(int d); int disk_is_usb(int d); int disk_read(int d, u32 lba, u32 n, void *b); int disk_write(int d, u32 lba, u32 n, const void *b); u64 disk_sectors(int d);
const char *disk_name(int d); const char *disk_serial(int d); u32 disk_queued(int d); int disk_busy(int d); int disk_ready(int d); int ahci_busy(int i); int ahci_ready(int i); int usb_write_busy(void); int usb_read_ready(void); int disk_write_failed(int d); void disk_pump(void); void disk_drain(void);
/* screen.c: the screen's size, chosen in Settings, set by GRUB at the next start; desktop.c: a question with two buttons */
void screen_start(const char *cmdline); int screen_query(int next); int screen_choose(int size);
void desktop_ask(const char *title, const char *text, const char *yes, const char *no, void (*cb)(int yes));
/* update.c: updates from the internet. struct update_info is the same in apps/update.h */
struct update_head { u32 raw, packed; u64 built; u8 sum[32]; char version[64]; const char *notes, *names; };
struct update_info { u64 built; u32 packed, raw; char version[64], notes[2000]; };
int update_head(const u8 *h, u64 n, struct update_head *o); void update_sum(const u8 *p, u64 n); int update_sum_is(const u8 *want); int update_keep(const char *names); void update_kept(void);
int fs_keep_boot(const char *names, int (*listed)(const char *names, const char *n));      /* fs.c: files of the system partition that are not listed become saved files; how many were not on the disk yet */
#define DISK_INFO_LBA 2046
struct disk_info { u32 id; u64 built; char version[64]; }; int disk_info(int d, struct disk_info *o);
int fs_load_disk(const char *cmdline); int fs_persistence(void); int fs_disk(void); int fs_willows_disk(int d, const char **why); u32 fs_disk_end(void); void fs_hold(int on); int fs_held(void);
void install_finish(int pid); extern const struct export update_exports[]; extern const unsigned update_nexports;
extern const struct export install_exports[]; extern const unsigned install_nexports;   /* install.c: installing on a drive, updating */
#define H_NUL 0x13                                             /* the NUL device: takes everything, has nothing (the console's handles are 3, 7 and 11) */
#define H_CONOUT 0x17                                          /* CONOUT$, CONIN$: the console itself, whatever stands in for the standard handles */
#define H_CONIN 0x1B
u64 std_target(u64 h); void con_reads(void); void fs_haddref(u64 h);   /* win32.c: the pipe or file that stands in for a console handle (else h itself); the program wants keys */
int fs_is_file(void *fp); int fs_is_handle(u64 h);
int fs_hread(u64 h, void *buf, u32 n, u32 *got); int fs_hwrite(u64 h, const void *buf, u32 n, u32 *wrote); int fs_hclose(u64 h); void fs_hseek(u64 h, u64 pos);
/* wm.c */
int wm_active(void);

/* nic.c: the network card (e1000.c: Intel PRO/1000, rtl8168.c: Realtek gigabit). nic_link: Mbit/s, 0 with no cable */
int nic_link(void); const char *nic_name(void); void nic_log_state(void);
int nic_init(u8 mac[6]); int nic_send(const void *frame, u32 len); const u8 *nic_rx(u32 *len); void nic_rx_done(void);
void nic_address(u8 mac[6]);                      /* of the card in use: the cable's when one is plugged in, else the Wi-Fi's */
/* wifi.c: Qualcomm QCA9377. wifi_scan: networks found, strongest first, or -1 (wifi_error says why).
   wifi_link: Mbit/s once connected and the keys are in place, else 0; wifi_send, wifi_rx: Ethernet frames, never wait.
   akm (how to log in): 1 password (WPA2), 2 company account, 4 WPA3, 8 password with SHA-256, 0x80 other; ciphers: 1 TKIP, 2 AES (CCMP), 0x80 other;
   caps 0x10: encrypted. Filled in by wifi_parse_bss (src/rust/src/wifi.rs: the same layout) from a beacon. */
#define WIFI_MAXBSS 64
struct wifi_bss { u8 bssid[6], ssid_len, channel, ssid[32]; u16 caps, interval; u8 akm, pairwise, group, mfp, wpa1, ht, vht, pad; i32 signal; };
int wifi_parse_bss(const u8 *frame, u32 len, struct wifi_bss *out);
int wifi_scan(struct wifi_bss *out, int max); const char *wifi_error(void); void wifi_poll(void); void wifi_off(void);
int wifi_link(void); int wifi_send(const void *frame, u32 len); const u8 *wifi_rx(u32 *len); void wifi_rx_done(void); void wifi_mac(u8 out[6]); void wifi_boot(void);
/* the desktop's Wi-Fi list: wifi_ui_ask starts one of these in the background, busy says which is going on, seq changes with everything */
enum { WIFI_SCAN=1, WIFI_JOIN, WIFI_LEAVE, WIFI_FORGET };
#define WIFI_UI_MAX 32
struct wifi_ui { int busy, pid, n; u32 since, seq; char err[160]; u8 linked[32], known[32], linked_len, known_len; struct { u8 name[32], len, locked, usable; i32 signal; } net[WIFI_UI_MAX]; };
extern struct wifi_ui wifi_ui; int wifi_status(u8 name[32], int *chan, int *signal); int wifi_present(void); void wifi_ui_ask(int kind, const u8 *name, int n, const char *pass); void wifi_ui_poll(void);
/* the WPA2 key exchange: messages read by src/rust/src/wifi.rs (the same layouts), arithmetic in wpa.c */
struct wpa_key { u16 info, data_off, data_len, total; u8 replay[8], nonce[32], mic[16]; };
struct wpa_data { u8 gtk[32], gtk_len, gtk_idx, have_rsn, akm, pairwise, group, mfp, pad; };
int wpa_parse_key(const u8 *msg, u32 len, struct wpa_key *out); void wpa_parse_data(const u8 *data, u32 len, struct wpa_data *out);
int wpa_pmk(const char *pass, const u8 *ssid, u32 sn, u8 pmk[32]); void wpa_ptk(const u8 pmk[32], const u8 aa[6], const u8 sa[6], const u8 an[32], const u8 sn[32], u8 ptk[48]);
void wpa_mic(const u8 *kck, const u8 *msg, u32 n, u32 mic_off, u8 mic[16]); int wpa_unwrap(const u8 *kek, const u8 *in, u32 n, u8 *out);
extern const struct export wifi_exports[]; extern const unsigned wifi_nexports;
/* net.c: Ethernet/ARP/IPv4/ICMP/UDP/DHCP/DNS/TCP. IPv4 addresses here are host-order numbers (a<<24|b<<16|c<<8|d). */
int net_init(void); void net_poll(void); int net_up(void); u32 net_ip(void); void net_ip_str(u32 ip, char *out); void net_info(u32 *mask, u32 *gw, u32 *dns, u8 *mac);
int tcp_connect(u32 ip, u16 port); int tcp_listen(u16 port); int tcp_accept(int lis, int nb, u32 *ip, u16 *port);
int tcp_write(int s, const void *d, u32 n); int tcp_read(int s, void *d, u32 n, int nb); void tcp_close(int s);
int tcp_state(int s); int tcp_avail(int s); int tcp_pending(int s); int tcp_rst(int s); int tcp_writable(int s);
int tcp_connect_start(u32 ip, u16 port); int tcp_connect_failed(int s); int tcp_connected(int s); int tcp_write_nb(int s, const void *d, u32 n, int nb); u16 tcp_local_port(int s); u16 tcp_free_port(void);
int udp_open(u16 port); int udp_sendto(int s, u32 ip, u16 port, const void *d, u32 n);
int udp_recvfrom(int s, void *d, u32 n, u32 *ip, u16 *port, int nb); void udp_close(int s); int udp_avail(int s);
int dns_resolve(const char *name, u32 *ip); int net_ping(u32 ip, u32 timeout_ms);
void *pe_make_stub(const char *dll, const char *name); extern const struct export crt2_exports[], math_exports[], nt2_exports[], hw_exports[]; extern const unsigned crt2_nexports, math_nexports, nt2_nexports, hw_nexports; const char *hw_gpu_name(void); extern const struct export settings_exports[], reg_exports[], y_exports[], ipc_exports[], nt_exports[], con_exports[]; extern const unsigned settings_nexports, reg_nexports, y_nexports, ipc_nexports, nt_nexports, con_nexports; void settings_load(void); void settings_set(const char *k,const char *v); const char *settings_get(const char *k); void wm_post_msg(u64 hwnd,u32 msg,u64 wp,i64 lp); void ws_async_poll(void); void *pe_make_soft_stub(const char *name);
extern const struct export x_exports[]; extern const unsigned x_nexports;
extern const struct export thread_exports[], vmem_exports[], math2_exports[], ucrt_exports[], sec_exports[], dwrite_exports[]; extern const unsigned thread_nexports, vmem_nexports, math2_nexports, ucrt_nexports, sec_nexports, dwrite_nexports;
extern const struct export seh_exports[]; extern const unsigned seh_nexports;   /* seh.c: exceptions and unwinding */
/* panic.c + src/rust/src/panic.rs: stop the kernel with a report on the serial log and a panic screen. kernel_panic is printf-style. */
struct panic_regs { u64 rip, rsp, rbp; u64 gp[16]; u64 cr2, err, vec; u32 has_gp, has_fault; };   /* gp: rax rcx rdx rbx rsp rbp rsi rdi r8-r15 */
void WINAPI kernel_panic(const char *fmt, ...) __attribute__((noreturn));
void kernel_panic_regs(const char *reason, const struct panic_regs *r) __attribute__((noreturn));
void gfx_panic_mode(void); extern const struct export panic_exports[]; extern const unsigned panic_nexports;
void seh_proc_exit(int pid);
void ucrt_proc_reset(int pid); void thread_proc_reset(int pid); void com_proc_reset(int pid);   /* per-process tables, cleared when a slot gets a new process */
int ws_event_poll(u64 h); int kobj_net_event(u64 h);           /* WSAEventSelect: winsock.c and thread.c */
extern const struct export net_exports[];extern const unsigned net_nexports;

/* rtc.c */
u64 rtc_unix(void); u64 time_now(void); void unix_to_civil(u64 t,int *y,int *mo,int *d,int *h,int *mi,int *s,int *wd);
/* tls.c: HTTPS support (BearSSL) */
int tls_open(const char *host, int sock);               /* handshake over an established TCP socket; returns a handle or -1 */
int tls_write(int h, const void *d, u32 n); int tls_read(int h, void *d, u32 n); void tls_close(int h);
void random_bytes(void *buf, u32 n); extern const char *tls_last_error;
/* inet.c: WinINet / URLMon / BCrypt export table; fs.c helpers for downloads */
extern const struct export inet_exports[]; extern const unsigned inet_nexports;
struct ramfile *fs_open_write(const char *name); int fs_append(struct ramfile *f, const void *d, u64 n); void fs_commit(struct ramfile *f);
/* desktop.c: icons, selection, context menus on the desktop */
/* desktop_menu: the same menu for the dock and the Start menu, opening upwards where there is no room; cb gets the act of the line chosen (lab 0: a separator) */
void desktop_menu(int x, int y, const char *const *lab, const int *act, int n, void (*cb)(int));
void desktop_draw(void); void desktop_ctx_draw(int over_dock); int desktop_ctx_click(int mx,int my); int desktop_ctx_open(void);
void desktop_hover(int mx,int my); void desktop_click(int mx,int my); void desktop_rclick(int mx,int my);
void desktop_defocus(void); int desktop_has_focus(void); int desktop_key(int vk,int ch);
void fs_flush(void); void fs_service(void);   /* fs_service: deferred save, called by the main loop */
void reg_service(void); void reg_flush(void);  /* registry.cpp: saving the registry (main loop; shutdown) */
#ifdef __cplusplus
}
#undef export
typedef export_t_ kexport;                     /* C++ files define export tables as kexport (struct export in C) */
#endif
