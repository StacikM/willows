#include "kernel.h"
/* Restart and power-off. Power-off parses just enough ACPI (RSDP -> RSDT -> FADT -> DSDT "_S5_") to enter sleep state S5;
   emulator-specific ports are tried as fallbacks. */
static inline void outw(u16 p, u16 v){ __asm__ volatile("outw %0,%1"::"a"(v),"Nd"(p)); }
static inline u16 inw(u16 p){ u16 v; __asm__ volatile("inw %1,%0":"=a"(v):"Nd"(p)); return v; }
static int sig(const void *a, const char *s, int n){ const char *p=a; for(int i=0;i<n;i++) if(p[i]!=s[i]) return 0; return 1; }
static int csum(const u8 *p, u32 n){ u8 s=0; while(n--) s+=*p++; return s==0; }

const u8 *find_rsdp(void){                                                          /* (also used by acpi.c) */
  const u8 *b=boot_rsdp(); if(b && sig(b,"RSD PTR ",8)) return b;                  /* UEFI: GRUB passes it (Multiboot 2, bootinfo.c) */
  extern u16 bda_ebda_seg; const u8 *e=(const u8*)(u64)(bda_ebda_seg<<4);           /* saved at boot: page 0 is unmapped (mm_guard_null) */
  if(!boot_uefi) for(const u8 *p=e; e && p<e+1024; p+=16) if(sig(p,"RSD PTR ",8) && csum(p,20)) return p;
  for(const u8 *p=(const u8*)0xE0000; p<(const u8*)0x100000; p+=16) if(sig(p,"RSD PTR ",8) && csum(p,20)) return p;
  return NULL;
}
static const u8 *tbl(u64 a){ return a && a<0x100000000ull? mm_phys(a,0x10000) : 0; }     /* tables above 4 GB are not mapped (none seen in practice) */
/* a table by its signature, from the XSDT (64-bit entries, ACPI 2.0 and later: what current PCs fill in) or the RSDT */
const u8 *acpi_find_table(const char *name){
  const u8 *r=find_rsdp(); if(!r) return NULL;
  const u8 *x= r[15]>=2? tbl(*(const u64*)(r+24)) : 0;
  if(x && sig(x,"XSDT",4)){ u32 n=(*(const u32*)(x+4)-36)/8;
    for(u32 i=0;i<n;i++){ const u8 *t=tbl(*(const u64*)(x+36+i*8)); if(t && sig(t,name,4)) return t; } }
  const u8 *rsdt=tbl(*(const u32*)(r+16)); if(!rsdt || !sig(rsdt,"RSDT",4)) return NULL;
  u32 n=(*(const u32*)(rsdt+4)-36)/4;
  for(u32 i=0;i<n;i++){ const u8 *t=tbl(((const u32*)(rsdt+36))[i]); if(t && sig(t,name,4)) return t; }
  return NULL;
}
static const u8 *find_fadt(void){ return acpi_find_table("FACP"); }
static u32 fadt_port(const u8 *t, int off32, int offx){                             /* a PM1 block: the 32-bit field, or the 64-bit one (I/O space) */
  u32 p=*(const u32*)(t+off32); u32 len=*(const u32*)(t+4);
  if(!p && len>=(u32)offx+12 && t[offx]==1) p=(u32)*(const u64*)(t+offx+4);
  return p;
}
static void acpi_off(void){
  const u8 *t=find_fadt(); if(!t){ kdbg("  [power!] no ACPI FADT (root pointer %p)\n",find_rsdp()); return; }
  {
    u32 flen=*(const u32*)(t+4);
    u64 dsdt=*(const u32*)(t+40); if(!dsdt && flen>=148) dsdt=*(const u64*)(t+140);
    u32 pm1a=fadt_port(t,64,172), pm1b=fadt_port(t,68,184), smi=*(const u32*)(t+48); u8 en=t[52];
    if(!pm1a) return;
    if(!(inw(pm1a)&1) && smi && en){ outb(smi,en); for(int k=0;k<3000000 && !(inw(pm1a)&1);k++); }   /* enable ACPI mode */
    const u8 *d=tbl(dsdt); if(!d || !sig(d,"DSDT",4)) return;
    u32 len=*(u32*)(d+4);
    for(const u8 *p=d+36; p<d+len-8; p++){
      if(!sig(p,"_S5_",4)) continue;
      if(!(p[-1]==0x08 || (p[-2]==0x08 && p[-1]=='\\')) || p[4]!=0x12) continue;
      const u8 *q=p+5; q+=((*q&0xC0)>>6)+2;
      if(*q==0x0A) q++; u16 a=*q<<10; q++;
      if(*q==0x0A) q++; u16 b=*q<<10;
      kdbg("  [power] ACPI S5: PM1a %x <- %x\n",pm1a,a|(1<<13));
      outw(pm1a,a|(1<<13)); if(pm1b) outw(pm1b,b|(1<<13));
      return;
    }
    return;
  }
}
/* The shutting-down screen: the desktop dims and a card says what is happening, drawn straight to the screen (the window manager no
   longer runs). Saving can take a few seconds on a big disk, which is why it is shown before the save and not after. */
#include "font.h"
static int card_x, card_y, card_w, card_h;
static void card_line(const struct font *f, int y, const char *s, u32 c){
  if(f) s=tr(s); int n=(int)strlen(s), w=f? ui_width(f,s,n) : n*8;
  gfx_rect(card_x+12,y,card_w-24,f? ui_lineh(f) : 16,0x1F2937);
  if(f) ui_text(f,card_x+(card_w-w)/2,y,s,n,c); else gfx_text(card_x+(card_w-w)/2,y,s,n,c,0,0);
}
static void shutdown_screen(const char *title, const char *step){
  if(!gfx_ok) return;
  static int shown; const struct font *big=font_find(FS_BOLD,26), *small=font_find(FS_REGULAR,16);
  card_w=420; card_h=170; card_x=((int)gfx_w-card_w)/2; card_y=((int)gfx_h-card_h)/2;
  if(!shown){ shown=1; gfx_panic_mode();                                          /* draw on the real screen; no mouse pointer */
    gfx_rect_alpha(0,0,(int)gfx_w,(int)gfx_h,0x000000,180);
    gfx_round_rect(card_x,card_y,card_w,card_h,14,0x1F2937);
    gfx_round_rect(card_x+card_w/2-28,card_y+26,56,4,2,0x3B82F6);               /* the accent bar of the desktop */
  }
  card_line(big,card_y+52,title,0xF9FAFB);
  card_line(small,card_y+100,step,0x9CA3AF);
}
void power_off(void){
  freeze_watch(0); shutdown_screen("Shutting down","Saving your files and settings..."); install_finish(-1);
  fs_hold(0); klog_write(); settings_flush(); reg_flush(); fs_flush(); vol_flush(); disk_drain();   /* changes not saved yet (saving is deferred up to 2 s), and what is still on its way to the disk */
  shutdown_screen("Shutting down","Turning off...");
  ahci_off();                                                                    /* (hard disks park; needs the clock, so before cli) */
  smp_quiet(); __asm__ volatile("cli"); wifi_off();
  acpi_off();
  outw(0x604,0x2000); outw(0xB004,0x2000); outw(0x4004,0x3400);     /* QEMU / Bochs / VirtualBox */
  if(gfx_ok) shutdown_screen("Goodbye","It is now safe to turn off your computer.");   /* still running: no ACPI power-off here */
  kputs("\nSystem halted. It is now safe to turn off your computer.\n");
  for(;;) __asm__ volatile("hlt");
}
void power_restart(void){
  freeze_watch(0); shutdown_screen("Restarting","Saving your files and settings..."); install_finish(-1);
  fs_hold(0); klog_write(); settings_flush(); reg_flush(); fs_flush(); vol_flush(); disk_drain();
  shutdown_screen("Restarting","See you in a moment...");
  smp_quiet(); __asm__ volatile("cli"); wifi_off();                               /* (its chip must not write into the next system's memory) */
  const u8 *t=find_fadt();                                           /* the ACPI reset register (what Windows uses) */
  if(t && *(const u32*)(t+4)>=129 && (*(const u32*)(t+112)&(1u<<10))){
    u8 space=t[116], val=t[128]; u64 a=*(const u64*)(t+120);
    if(space==1 && a<0x10000) outb((u16)a,val);
    else if(space==0 && a && a<0x100000000ull) *(volatile u8*)(u64)mm_phys(a,1)=val;
    for(volatile int i=0;i<1000000;i++);
  }
  outb(0xCF9,0x02); outb(0xCF9,0x06);                                /* the chipset's reset control register (every PC since the 2000s) */
  for(volatile int i=0;i<1000000;i++);
  if(ps2_present()){
    for(int i=0;i<100000 && (inb(0x64)&2);i++);
    outb(0x64,0xFE);                                                 /* pulse CPU reset via the keyboard controller */
    for(volatile int i=0;i<1000000;i++);
  }
  struct { u16 l; u64 b; } __attribute__((packed)) z={0,0};          /* fallback: triple fault */
  __asm__ volatile("lidt %0; int3"::"m"(z));
  for(;;) __asm__ volatile("hlt");
}
