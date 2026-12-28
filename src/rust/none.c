#include "../kernel.h"
/* Linked instead of the Rust library when this machine has no Rust toolchain for x86_64-unknown-none (see the Makefile):
   the kernel then has no Rust code, the boot log says so, and panics get this plain text report instead of the panic screen. */
int rust_selftest(void){ return -1; }
void kernel_panic_regs(const char *reason, const struct panic_regs *r){
  __asm__ volatile("cli");
  kprintf("\n*** Willows stopped: %s\n    rip %p rsp %p\n    (built without Rust: no panic screen)\n", reason? reason : "kernel panic", r? (void *)r->rip : 0, r? (void *)r->rsp : 0);
  for(;;) __asm__ volatile("cli; hlt");
}
int wifi_parse_bss(const u8 *frame, u32 len, struct wifi_bss *out){ (void)frame; (void)len; (void)out; return 0; }   /* (Wi-Fi finds no networks) */
int wpa_parse_key(const u8 *msg, u32 len, struct wpa_key *out){ (void)msg; (void)len; (void)out; return 0; }
void wpa_parse_data(const u8 *data, u32 len, struct wpa_data *out){ (void)data; (void)len; memset(out,0,sizeof *out); }
int parts_read(const u8 *head, u64 len, u64 total, void *out, u64 max){ (void)head; (void)len; (void)total; (void)out; (void)max; return -1; }   /* (the installer cannot say what is on a drive) */
void parts_name(const u8 *b, u64 len, char *out, u64 max){ (void)b; (void)len; ksnprintf(out,(u32)max,"unknown"); }
void rust_test_panic(void){ kernel_panic_regs("test panic (no Rust in this build)",0); }
