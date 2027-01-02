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
void *fat_open(int d, u64 base, u64 total, struct vnode *root){ (void)d; (void)base; (void)total; (void)root; return 0; }   /* (USB drives cannot be opened) */
void fat_close(void *v){ (void)v; } void fat_label(void *v, char *out, u64 max){ (void)v; (void)max; *out=0; }
int fat_list(void *v, const struct vnode *d, void *c, void (*each)(void*,const char*,int,u64,u64,const struct vnode*)){ (void)v; (void)d; (void)c; (void)each; return 0; }
int fat_read(void *v, const struct vnode *f, u64 pos, void *b, u64 n){ (void)v; (void)f; (void)pos; (void)b; (void)n; return -1; }
void *wfs_open(int d, u64 sectors){ (void)d; (void)sectors; return 0; } void wfs_close(void *v){ (void)v; } int wfs_scan(void *v){ (void)v; return 0; }
int wfs_list(void *v, const struct vnode *d, void *c, void (*each)(void*,const char*,int,u64,u64,const struct vnode*)){ (void)v; (void)d; (void)c; (void)each; return 0; }
int wfs_read(void *v, const struct vnode *f, u64 pos, void *b, u64 n){ (void)v; (void)f; (void)pos; (void)b; (void)n; return -1; }
/* (crypt32 reads no certificates; whether a server can be trusted is BearSSL's work and still is checked) */
int cert_read(const u8 *p, u32 n, void *out){ (void)p; (void)n; (void)out; return 0; }
int cert_ext(const u8 *p, u32 n, const void *exts, u32 i, void *out){ (void)p; (void)n; (void)exts; (void)i; (void)out; return 0; }
int cert_alt_name(const u8 *p, u32 n, u32 i, void *out){ (void)p; (void)n; (void)i; (void)out; return -1; }
int cert_attribute(const u8 *p, u32 n, u32 kind, void *out){ (void)p; (void)n; (void)kind; (void)out; return 0; }
u32 cert_oid_text(const u8 *p, u32 n, char *out, u32 max){ (void)p; (void)n; if(max) *out=0; return 0; }
void rust_test_panic(void){ kernel_panic_regs("test panic (no Rust in this build)",0); }
