#include <uacpi/uacpi.h>
#include <uacpi/tables.h>
#include <uacpi/acpi.h>
#include <uacpi/opregion.h>
#include <uacpi/notify.h>
#include <uacpi/resources.h>
#include <uacpi/utilities.h>
#include "kernel.h"
/* The battery. On PCs its state is only reachable through code in the firmware's ACPI tables (AML), which uACPI (third_party/uacpi)
   interprets; this file is what uACPI needs from the kernel, a driver for the embedded controller (the chip most laptops ask about
   their battery), and the polling. PCs whose tables mention no battery are left alone: nothing below starts and ACPI mode stays off.

   Everything runs in the System process's loop, one thing at a time, so the locks uACPI asks for have nothing to do. The ACPI
   interrupt stays off: what it would report (controller events, the power button) is polled. */

struct battery battery={0,-1,0,-1};

/* ---- what uACPI needs from the kernel ---- */
uacpi_status uacpi_kernel_get_rsdp(uacpi_phys_addr *out){ extern const u8 *find_rsdp(void); const u8 *r=find_rsdp(); if(!r) return UACPI_STATUS_NOT_FOUND; *out=(u64)r; return UACPI_STATUS_OK; }
void *uacpi_kernel_map(uacpi_phys_addr a, uacpi_size len){
  if(a<0x1000) return UACPI_MAP_FAILED;                                 /* (page 0 is unmapped: mm_guard_null) */
  if(a+len<=0x100000000ull && a+len>a) return (void*)mm_phys(a,len);    /* identity-mapped */
  static struct { u64 page; u8 *va; } hi[64]; static int nhi;           /* above 4 GB: each 2 MB is mapped once and stays (mm_map_dev cannot unmap) */
  u64 pg=a&~0x1FFFFFull; if(a+len>pg+0x200000 || a+len<a){ u8 *v=mm_map_dev(a,len,0); return v? v : UACPI_MAP_FAILED; }
  for(int i=0;i<nhi;i++) if(hi[i].page==pg) return hi[i].va+(a-pg);
  if(nhi==64) return UACPI_MAP_FAILED;
  u8 *v=mm_map_dev(pg,0x200000,0); if(!v) return UACPI_MAP_FAILED;
  hi[nhi].page=pg; hi[nhi++].va=v; return v+(a-pg);
}
void uacpi_kernel_unmap(void *p, uacpi_size len){ (void)p;(void)len; }
void uacpi_kernel_log(uacpi_log_level l, const uacpi_char *s){ if(l<=UACPI_LOG_INFO) kdbg("  [acpi%s] %s",l<=UACPI_LOG_WARN? "!" : "",s); }
void *uacpi_kernel_alloc(uacpi_size n){ return heap_alloc(n); }
void uacpi_kernel_free(void *p){ heap_free(p); }

static u32 pci_sel(u64 h, u64 off){ return 0x80000000u|(u32)(h&0xFFFF)<<8|((u32)off&0xFC); }
uacpi_status uacpi_kernel_pci_device_open(uacpi_pci_address a, uacpi_handle *out){
  if(a.segment) return UACPI_STATUS_UNIMPLEMENTED;
  *out=(void*)(0x10000ull|(u64)a.bus<<8|(u64)a.device<<3|a.function); return UACPI_STATUS_OK; }
void uacpi_kernel_pci_device_close(uacpi_handle h){ (void)h; }
static uacpi_status pci_get(uacpi_handle h, u64 off, int n, u32 *v){
  if(off+(u64)n>256) return UACPI_STATUS_UNIMPLEMENTED;                 /* (only the classic configuration space) */
  outl(0xCF8,pci_sel((u64)h,off)); u32 x=inl(0xCFC)>>(8*(off&3)); *v= n==4? x : x&((1u<<(8*n))-1); return UACPI_STATUS_OK; }
static uacpi_status pci_put(uacpi_handle h, u64 off, int n, u32 v){
  if(off+(u64)n>256) return UACPI_STATUS_UNIMPLEMENTED;
  u16 p=(u16)(0xCFC+(off&3)); outl(0xCF8,pci_sel((u64)h,off));
  if(n==1) outb(p,(u8)v); else if(n==2) __asm__ volatile("outw %0,%1"::"a"((u16)v),"Nd"(p)); else outl(p,v);
  return UACPI_STATUS_OK; }
uacpi_status uacpi_kernel_pci_read8(uacpi_handle h, uacpi_size o, uacpi_u8 *v){ u32 x=0; uacpi_status r=pci_get(h,o,1,&x); *v=(u8)x; return r; }
uacpi_status uacpi_kernel_pci_read16(uacpi_handle h, uacpi_size o, uacpi_u16 *v){ u32 x=0; uacpi_status r=pci_get(h,o,2,&x); *v=(u16)x; return r; }
uacpi_status uacpi_kernel_pci_read32(uacpi_handle h, uacpi_size o, uacpi_u32 *v){ u32 x=0; uacpi_status r=pci_get(h,o,4,&x); *v=x; return r; }
uacpi_status uacpi_kernel_pci_write8(uacpi_handle h, uacpi_size o, uacpi_u8 v){ return pci_put(h,o,1,v); }
uacpi_status uacpi_kernel_pci_write16(uacpi_handle h, uacpi_size o, uacpi_u16 v){ return pci_put(h,o,2,v); }
uacpi_status uacpi_kernel_pci_write32(uacpi_handle h, uacpi_size o, uacpi_u32 v){ return pci_put(h,o,4,v); }

uacpi_status uacpi_kernel_io_map(uacpi_io_addr b, uacpi_size n, uacpi_handle *out){ if(b+n>0x10000) return UACPI_STATUS_INVALID_ARGUMENT; *out=(void*)(b|0x100000); return UACPI_STATUS_OK; }
void uacpi_kernel_io_unmap(uacpi_handle h){ (void)h; }
#define PORT(h,o) ((u16)((u64)(h)+(o)))
uacpi_status uacpi_kernel_io_read8(uacpi_handle h, uacpi_size o, uacpi_u8 *v){ *v=inb(PORT(h,o)); return UACPI_STATUS_OK; }
uacpi_status uacpi_kernel_io_read16(uacpi_handle h, uacpi_size o, uacpi_u16 *v){ u16 x; __asm__ volatile("inw %1,%0":"=a"(x):"Nd"(PORT(h,o))); *v=x; return UACPI_STATUS_OK; }
uacpi_status uacpi_kernel_io_read32(uacpi_handle h, uacpi_size o, uacpi_u32 *v){ *v=inl(PORT(h,o)); return UACPI_STATUS_OK; }
uacpi_status uacpi_kernel_io_write8(uacpi_handle h, uacpi_size o, uacpi_u8 v){ outb(PORT(h,o),v); return UACPI_STATUS_OK; }
uacpi_status uacpi_kernel_io_write16(uacpi_handle h, uacpi_size o, uacpi_u16 v){ __asm__ volatile("outw %0,%1"::"a"(v),"Nd"(PORT(h,o))); return UACPI_STATUS_OK; }
uacpi_status uacpi_kernel_io_write32(uacpi_handle h, uacpi_size o, uacpi_u32 v){ outl(PORT(h,o),v); return UACPI_STATUS_OK; }

uacpi_u64 uacpi_kernel_get_nanoseconds_since_boot(void){ return (u64)ticks*1000000; }
void uacpi_kernel_stall(uacpi_u8 us){ for(int i=0;i<us;i++) inb(0x80); }                       /* (about 1 us each) */
void uacpi_kernel_sleep(uacpi_u64 ms){ if(ms>2000) ms=2000; u32 t=ticks; while((u32)(ticks-t)<=(u32)ms) idle_wait(); }   /* programs run meanwhile */
uacpi_handle uacpi_kernel_create_semaphore(uacpi_u32 n){ u32 *s=heap_alloc(4); if(s) *s=n; return s; }
void uacpi_kernel_free_semaphore(uacpi_handle h){ heap_free(h); }
uacpi_status uacpi_kernel_wait_for_semaphore(uacpi_handle h, uacpi_u16 ms){ (void)ms; u32 *s=h; if(!*s) return UACPI_STATUS_TIMEOUT; --*s; return UACPI_STATUS_OK; }   /* (nobody else could signal it) */
void uacpi_kernel_signal_semaphore(uacpi_handle h){ ++*(u32*)h; }
uacpi_thread_id uacpi_kernel_get_thread_id(void){ return (void*)1; }
uacpi_interrupt_state uacpi_kernel_disable_interrupts(void){ u64 f; __asm__ volatile("pushf; pop %0; cli":"=r"(f)); return f; }
void uacpi_kernel_restore_interrupts(uacpi_interrupt_state f){ if(f&0x200) __asm__ volatile("sti"); }
uacpi_handle uacpi_kernel_create_spinlock(void){ return (void*)1; }
void uacpi_kernel_free_spinlock(uacpi_handle h){ (void)h; }
uacpi_cpu_flags uacpi_kernel_lock_spinlock(uacpi_handle h){ (void)h; return uacpi_kernel_disable_interrupts(); }
void uacpi_kernel_unlock_spinlock(uacpi_handle h, uacpi_cpu_flags f){ (void)h; uacpi_kernel_restore_interrupts(f); }
uacpi_status uacpi_kernel_handle_firmware_request(uacpi_firmware_request *r){ if(r->type==UACPI_FIRMWARE_REQUEST_TYPE_FATAL) kdbg("  [acpi!] the firmware reports a fatal error: %x %x\n",r->fatal.type,r->fatal.code); return UACPI_STATUS_OK; }
uacpi_status uacpi_kernel_install_interrupt_handler(uacpi_u32 irq, uacpi_interrupt_handler f, uacpi_handle c, uacpi_handle *out){ (void)irq;(void)f;(void)c; *out=(void*)1; return UACPI_STATUS_OK; }   /* never unmasked: polled */
uacpi_status uacpi_kernel_uninstall_interrupt_handler(uacpi_interrupt_handler f, uacpi_handle h){ (void)f;(void)h; return UACPI_STATUS_OK; }
/* deferred work (Notify, for which nothing is registered here): done by acpi_service. A work item is queued at most once at a time */
struct work { uacpi_work_handler f; uacpi_handle c; struct work *next; };
static struct work *wfirst, **wlast=&wfirst;
uacpi_handle uacpi_kernel_create_work_item(void){ struct work *w=heap_alloc(sizeof *w); if(w) memset(w,0,sizeof *w); return w; }
void uacpi_kernel_free_work_item(uacpi_handle h){ heap_free(h); }
void uacpi_kernel_schedule_work(uacpi_work_type t, uacpi_handle h, uacpi_work_handler f, uacpi_handle c){ (void)t; struct work *w=h; w->f=f; w->c=c; w->next=0; *wlast=w; wlast=&w->next; }
uacpi_status uacpi_kernel_wait_for_work_completion(void){ while(wfirst){ struct work *w=wfirst; wfirst=w->next; if(!wfirst) wlast=&wfirst; w->f(w->c); } return UACPI_STATUS_OK; }

/* ---- the embedded controller (ACPI 6.5, chapter 12): two ports, one byte at a time ---- */
static uacpi_namespace_node *ec_node; static u16 ec_data, ec_cmd; static int ec_glk, ec_fails;
static int ec_wait(u8 mask, u8 want){                                   /* status bit 0: a byte to read, bit 1: still busy with the last one written */
  u32 t=ticks; do { if((inb(ec_cmd)&mask)==want) return 0; __asm__ volatile("pause"); } while((u32)(ticks-t)<50); return -1; }
static int ec_op(u8 cmd, int addr, int wr, u8 *v){
  if(ec_fails>=5) return -1;                                            /* it does not answer: do not hold up the desktop any more */
  int ok= !ec_wait(2,0) && (outb(ec_cmd,cmd),1) && (addr<0 || (!ec_wait(2,0) && (outb(ec_data,(u8)addr),1)))
       && (wr? !ec_wait(2,0) && (outb(ec_data,*v),1) && !ec_wait(2,0) : !ec_wait(1,1) && (*v=inb(ec_data),1));
  if(ok){ ec_fails=0; return 0; }
  if(++ec_fails==5) kdbg("  [acpi!] the embedded controller (ports %x, %x) does not answer (status %x)\n",ec_data,ec_cmd,inb(ec_cmd));
  return -1;
}
static uacpi_status ec_region(uacpi_region_op op, uacpi_handle p){
  if(op==UACPI_REGION_OP_ATTACH || op==UACPI_REGION_OP_DETACH) return UACPI_STATUS_OK;
  if(op!=UACPI_REGION_OP_READ && op!=UACPI_REGION_OP_WRITE) return UACPI_STATUS_INVALID_ARGUMENT;
  uacpi_region_rw_data *d=p; if(d->offset+d->byte_width>256 || d->byte_width>8) return UACPI_STATUS_INVALID_ARGUMENT;
  uacpi_u32 seq=0; if(ec_glk && uacpi_acquire_global_lock(0x100,&seq)!=UACPI_STATUS_OK) return UACPI_STATUS_HARDWARE_TIMEOUT;   /* the firmware uses it too */
  u64 v=0; int bad=0;
  for(int i=0;i<d->byte_width && !bad;i++){
    if(op==UACPI_REGION_OP_READ){ u8 b=0; bad=ec_op(0x80,(int)d->offset+i,0,&b); v|=(u64)b<<(8*i); }
    else { u8 b=(u8)(d->value>>(8*i)); bad=ec_op(0x81,(int)d->offset+i,1,&b); } }
  if(ec_glk) uacpi_release_global_lock(seq);
  if(op==UACPI_REGION_OP_READ) d->value=v;
  return bad? UACPI_STATUS_HARDWARE_TIMEOUT : UACPI_STATUS_OK;
}
static void ec_events(void){                                            /* "something happened" (charger plugged in, low battery...): its _Qxx method handles it */
  for(int i=0;i<8 && ec_node && ec_fails<5;i++){
    u8 st=inb(ec_cmd); if(st==0xFF || !(st&0x20)) return;
    u8 q=0; if(ec_op(0x84,-1,0,&q) || !q) return;
    char m[8]; ksnprintf(m,sizeof m,"_Q%02X",q); uacpi_status r=uacpi_execute_simple(ec_node,m);
    if(r!=UACPI_STATUS_OK && r!=UACPI_STATUS_NOT_FOUND) kdbg("  [acpi!] %s: %s\n",m,uacpi_status_to_string(r)); }
}
static uacpi_iteration_decision ec_port(void *u, uacpi_resource *r){    /* _CRS: the data port, then the command port */
  int *n=u; u16 p; if(r->type==UACPI_RESOURCE_TYPE_IO) p=r->io.minimum; else if(r->type==UACPI_RESOURCE_TYPE_FIXED_IO) p=r->fixed_io.address; else return UACPI_ITERATION_DECISION_CONTINUE;
  if(*n==0) ec_data=p; else if(*n==1) ec_cmd=p; ++*n; return UACPI_ITERATION_DECISION_CONTINUE;
}
static uacpi_iteration_decision ec_found(void *u, uacpi_namespace_node *n, uacpi_u32 depth){
  (void)u;(void)depth; int np=0; uacpi_resources *res;
  if(uacpi_get_current_resources(n,&res)==UACPI_STATUS_OK){ uacpi_for_each_resource(res,ec_port,&np); uacpi_free_resources(res); }
  if(np<2){ kdbg("  [acpi!] embedded controller without ports: 62 and 66 assumed\n"); ec_data=0x62; ec_cmd=0x66; }
  uacpi_u64 g=0; ec_glk= uacpi_eval_simple_integer(n,"_GLK",&g)==UACPI_STATUS_OK && g; ec_node=n;
  uacpi_status r=uacpi_install_address_space_handler(n,UACPI_ADDRESS_SPACE_EMBEDDED_CONTROLLER,ec_region,0);
  kdbg("  [acpi] embedded controller at ports %x, %x%s: %s\n",ec_data,ec_cmd,ec_glk? ", shared with the firmware" : "",uacpi_status_to_string(r));
  return UACPI_ITERATION_DECISION_BREAK;
}

/* ---- batteries (PNP0C0A) and the power supply (ACPI0003) ---- */
#define MAXBAT 4
static uacpi_namespace_node *bats[MAXBAT], *ac_node; static int nbat;
static uacpi_iteration_decision bat_found(void *u, uacpi_namespace_node *n, uacpi_u32 d){ (void)u;(void)d; if(nbat<MAXBAT) bats[nbat++]=n; return UACPI_ITERATION_DECISION_CONTINUE; }
static uacpi_iteration_decision ac_found(void *u, uacpi_namespace_node *n, uacpi_u32 d){ (void)u;(void)d; ac_node=n; return UACPI_ITERATION_DECISION_BREAK; }
static int pack(uacpi_namespace_node *n, const char *m, u32 *v, int max){       /* a method's package of numbers (other elements count as unknown); how many */
  uacpi_object *o=0; uacpi_status r=uacpi_eval_simple_package(n,m,&o);
  if(r!=UACPI_STATUS_OK){ static int said; if(r!=UACPI_STATUS_NOT_FOUND && said++<10) kdbg("  [acpi!] battery %s: %s\n",m,uacpi_status_to_string(r)); return -1; }
  uacpi_object_array a; int k=0;
  if(uacpi_object_get_package(o,&a)==UACPI_STATUS_OK) for(;k<max && (u64)k<a.count;k++){ uacpi_u64 x; v[k]=0xFFFFFFFF;
    if(uacpi_object_get_integer(a.objects[k],&x)==UACPI_STATUS_OK) v[k]=(u32)x;
    else if(uacpi_object_is_aml_namepath(a.objects[k])){               /* the name of a variable: a reference, not its value */
      uacpi_namespace_node *t; if(uacpi_object_resolve_as_aml_namepath(a.objects[k],n,&t)==UACPI_STATUS_OK && uacpi_eval_simple_integer(t,0,&x)==UACPI_STATUS_OK) v[k]=(u32)x; } }
  uacpi_object_unref(o); return k;
}
static void battery_poll(void){
  struct battery b={0,-1,0,-1}; u64 full=0, left=0; int discharging=0, failed=0;
  static u8 fails[MAXBAT];                                              /* a battery that fails 5 times in a row is not asked again */
  for(int i=0;i<nbat;i++){
    if(fails[i]>=5) continue;
    uacpi_u32 sta=0; u32 s[4], f[6]; int ok= uacpi_eval_sta(bats[i],&sta)==UACPI_STATUS_OK;
    if(ok && !(sta&0x10)) continue;                                     /* the slot is empty */
    if(!ok || pack(bats[i],"_BST",s,4)<3){ failed=1; if(++fails[i]==5) kdbg("  [acpi!] battery %d cannot be read: not tried again\n",i); continue; }
    fails[i]=0;
    u32 last=0xFFFFFFFF, design=0xFFFFFFFF;                             /* the newer _BIX, or _BIF: capacity when last full, and when new */
    if(pack(bats[i],"_BIX",f,4)==4){ design=f[2]; last=f[3]; } else if(pack(bats[i],"_BIF",f,3)==3){ design=f[1]; last=f[2]; }
    if(!last || last==0xFFFFFFFF) last=design;
    static u8 said; if(!((said>>i)&1)){ said|=(u8)(1u<<i); kdbg("  [acpi] battery %d: state %u, %u left of %u (%u when new)\n",i,s[0],s[2],last,design); }
    b.present=1; if(s[0]&1) discharging=1; if(s[0]&2) b.charging=1;
    if(last && last!=0xFFFFFFFF && s[2]!=0xFFFFFFFF){ full+=last; left+=s[2]; } }
  if(full){ u64 p=(left*100+full/2)/full; b.percent= p>100? 100 : (int)p; }
  uacpi_u64 on; if(ac_node && uacpi_eval_simple_integer(ac_node,"_PSR",&on)==UACPI_STATUS_OK) b.ac= on? 1 : 0; else if(b.present) b.ac=!discharging;
  static int bad_reads; if(failed && !b.present){ if(++bad_reads<3) return; } else bad_reads=0;    /* a passing failure: keep what was shown */
  battery=b;
}

/* ---- the screen's brightness, on laptops whose graphics chip backlight.c does not know: a display output with _BCL (the levels it
   has), _BCM (choose one) and _BQC (which one it is). The desktop only leaves its wish here: firmware code runs in acpi_service ---- */
static uacpi_namespace_node *lcd; static u32 lvl[64]; static int nlvl, lcd_now=-1; static volatile int lcd_want=-1;
static uacpi_iteration_decision lcd_found(void *u, uacpi_namespace_node *n, uacpi_u32 d){
  (void)u;(void)d; u32 v[66]; int k; if(memcmp(uacpi_namespace_node_name(n).text,"_BCL",4)) return UACPI_ITERATION_DECISION_CONTINUE;
  uacpi_namespace_node *p=uacpi_namespace_node_parent(n), *m; if(uacpi_namespace_node_find(p,"_BCM",&m)!=UACPI_STATUS_OK || (k=pack(p,"_BCL",v,66))<4) return UACPI_ITERATION_DECISION_CONTINUE;
  nlvl=0; for(int i=2;i<k;i++) if(v[i]<=100) lvl[nlvl++]=v[i];           /* (the first two: what the firmware likes on mains and on battery) */
  if(nlvl<2) return UACPI_ITERATION_DECISION_CONTINUE;
  uacpi_u64 q; lcd=p; lcd_now= uacpi_eval_simple_integer(p,"_BQC",&q)==UACPI_STATUS_OK && q<=100? (int)q : (int)v[1]<=100? (int)v[1] : 100;
  kdbg("  [acpi] screen brightness: %d levels, now %d\n",nlvl,lcd_now); return UACPI_ITERATION_DECISION_BREAK;
}
int acpi_backlight_get(void){ return !lcd? -1 : lcd_want>=0? lcd_want : lcd_now<1? 1 : lcd_now; }
void acpi_backlight_set(int p){ if(lcd) lcd_want=p; }
static void lcd_apply(void){
  int w=lcd_want; if(!lcd || w<0) return;
  u32 best=lvl[0]; for(int i=1;i<nlvl;i++){ int a=(int)lvl[i]-w, b=(int)best-w; if((a<0? -a : a)<(b<0? -b : b)) best=lvl[i]; }
  uacpi_object *o=uacpi_object_create_integer(best); if(o){ uacpi_object_array a={&o,1}; uacpi_status r=uacpi_execute(lcd,"_BCM",&a); uacpi_object_unref(o);
    static int said; if(said++<3) kdbg("  [acpi] screen brightness %u: %s\n",best,uacpi_status_to_string(r)); }
  lcd_now=w; if(lcd_want==w) lcd_want=-1;
}
static uacpi_status notified(uacpi_handle c, uacpi_namespace_node *n, uacpi_u64 v){          /* the firmware's news: brightness keys (0x86 brighter, 0x87 darker); the battery is polled anyway */
  (void)c; if(v==0x86 || v==0x87) tray_brightness_key(v==0x86? 1 : -1);
  static int said; if(said++<20) kdbg("  [acpi] %.4s reports %x\n",uacpi_namespace_node_name(n).text,(u32)v); return UACPI_STATUS_OK;
}

/* ---- start and polling ---- */
static int mentions_battery(void){                                      /* the ID PNP0C0A in the firmware's code, as a compressed ID or as text */
  static const char *const sigs[2]={ACPI_DSDT_SIGNATURE,ACPI_SSDT_SIGNATURE}; int hit=0;
  for(int k=0;k<2;k++){
    uacpi_table t; if(uacpi_table_find_by_signature(sigs[k],&t)!=UACPI_STATUS_OK) continue;
    do { const u8 *p=t.ptr; u32 n=t.hdr->length; for(u32 i=0;i+7<=n && !hit;i++) if((p[i]==0x41 && p[i+1]==0xD0 && p[i+2]==0x0C && p[i+3]==0x0A) || !memcmp(p+i,"PNP0C0A",7)) hit=1; }
    while(uacpi_table_find_next_with_same_signature(&t)==UACPI_STATUS_OK); }
  return hit;
}
static u16 pm1_sts;                                                     /* the power button's status register */
int acpi_power_button(void){ return pm1_sts!=0; }                       /* a press comes to us; without ACPI mode the PC cuts the power by itself */
static int acpi_start(void){
  static u8 early[4096] __attribute__((aligned(16)));
  uacpi_status r=uacpi_setup_early_table_access(early,sizeof early); if(r!=UACPI_STATUS_OK){ kdbg("  [acpi] no usable ACPI tables: %s\n",uacpi_status_to_string(r)); return -1; }
  if(!mentions_battery()){ kdbg("  [acpi] no battery in this PC\n"); return -1; }
  u32 t=ticks; const char *at="start"; r=uacpi_initialize(0);
  struct acpi_fadt *f; uacpi_bool reduced=1;                            /* ACPI mode is on now, so the power button no longer cuts the power by itself: acpi_service watches it */
  if(r==UACPI_STATUS_OK && uacpi_is_platform_reduced_hardware(&reduced)==UACPI_STATUS_OK && !reduced && uacpi_table_fadt(&f)==UACPI_STATUS_OK
     && f->x_pm1a_evt_blk.address_space_id==1 && !(f->flags&ACPI_PWR_BUTTON)) pm1_sts=(u16)f->x_pm1a_evt_blk.address;   /* (the flag: the button is a device, not here) */
  if(pm1_sts){ u16 en=(u16)(pm1_sts+f->pm1_evt_len/2), v;              /* forget old presses, then enable it: some chipsets only note a press when enabled */
    __asm__ volatile("outw %0,%1"::"a"((u16)0x100),"Nd"(pm1_sts)); __asm__ volatile("inw %1,%0":"=a"(v):"Nd"(en)); __asm__ volatile("outw %0,%1"::"a"((u16)(v|0x100)),"Nd"(en)); }
  if(r==UACPI_STATUS_OK){ at="load"; r=uacpi_namespace_load(); }
  if(r==UACPI_STATUS_OK){ uacpi_find_devices("PNP0C09",ec_found,0); at="initialize"; r=uacpi_namespace_initialize(); }
  if(r!=UACPI_STATUS_OK){ kdbg("  [acpi!] %s: %s: no battery display\n",at,uacpi_status_to_string(r)); return -1; }
  uacpi_find_devices("PNP0C0A",bat_found,0); uacpi_find_devices("ACPI0003",ac_found,0);
  uacpi_install_notify_handler(uacpi_namespace_root(),notified,0);
  if(backlight_get()<0) uacpi_namespace_for_each_child(uacpi_namespace_root(),lcd_found,0,UACPI_OBJECT_METHOD_BIT,UACPI_MAX_DEPTH_ANY,0);
  kdbg("  [acpi] ready in %u ms: %d battery slot(s)%s\n",(u32)(ticks-t),nbat,ac_node? ", power supply" : "");
  return nbat? 0 : -1;
}
void acpi_service(void){
  static int state; static u32 next, next_ev;                           /* state: 0 not started, 1 running, -1 nothing to do */
  if(state<0) return;
  if(state>0) lcd_apply();
  if((i32)(ticks-next_ev)<0) return;
  if(!state){ if(ticks<3000) return; state=-1; state= acpi_start()? -1 : 1; if(state<0 && !pm1_sts) return; state=1; next=ticks; }   /* once the desktop is up */
  next_ev=ticks+250;
  if(pm1_sts){ u16 s; __asm__ volatile("inw %1,%0":"=a"(s):"Nd"(pm1_sts)); if(s!=0xFFFF && (s&0x100)){ kdbg("  [acpi] power button\n"); __asm__ volatile("outw %0,%1"::"a"((u16)0x100),"Nd"(pm1_sts)); power_button(); } }
  ec_events(); uacpi_kernel_wait_for_work_completion();
  if(nbat && (i32)(ticks-next)>=0){ next=ticks+10000; battery_poll(); }
}
