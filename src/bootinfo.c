#include "kernel.h"
/* What the boot loader hands over. GRUB passes Multiboot 1 on BIOS PCs (and QEMU -kernel) and Multiboot 2 on UEFI PCs; both are copied
   into kernel memory first and the rest of the kernel reads one layout (Multiboot 1's). Copying matters on UEFI: GRUB puts its
   structures, the memory map and the module names anywhere in RAM, often inside the range that becomes the kernel heap, which
   would overwrite them before they are read. Multiboot 2 also carries the ACPI root pointer (power.c), which UEFI firmware does
   not put where BIOS-era code looks for it. */
static struct mb_info bi;
static struct mb_module bmods[256];
static u8 bmmap[512*24];
static char bstr[32768]; static u32 bstr_n;
static u8 rsdp_copy[64]; static int rsdp_ok;
const u8 *boot_rsdp(void){ return rsdp_ok? rsdp_copy : 0; }
int boot_uefi;                                                           /* booted by GRUB's Multiboot 2 loader (on UEFI or BIOS) */
u8 boot_fb_red_pos=16;

static u32 keep_str(const char *s){                                      /* a copy of a string the loader passed (its 32-bit address) */
  if(!s) return 0; u32 n=0; while(s[n] && n<1023) n++;
  if(bstr_n+n+1>sizeof bstr) return 0;
  char *d=bstr+bstr_n; memcpy(d,s,n); d[n]=0; bstr_n+=n+1; return (u32)(u64)d;
}
static void add_mmap(u64 base, u64 len, u32 type){
  if(bi.mmap_len+24>sizeof bmmap) return;
  u8 *e=bmmap+bi.mmap_len; *(u32*)e=20; *(u64*)(e+4)=base; *(u64*)(e+12)=len; *(u32*)(e+20)=type; bi.mmap_len+=24;
}

struct mb_info *boot_info(u32 magic, u32 addr){
  if(magic==0x2BADB002){
    const struct mb_info *m=(const struct mb_info*)(u64)addr; bi=*m;
    if(m->flags&4) bi.cmdline=keep_str((const char*)(u64)m->cmdline);
    if(m->flags&8){ u32 n=m->mods_count>256? 256 : m->mods_count; const struct mb_module *mm=(const struct mb_module*)(u64)m->mods_addr;
      for(u32 i=0;i<n;i++){ bmods[i]=mm[i]; bmods[i].cmdline=keep_str((const char*)(u64)mm[i].cmdline); }
      bi.mods_count=n; bi.mods_addr=(u32)(u64)bmods; }
    if(m->flags&0x40){ bi.mmap_len=0;
      for(u32 off=0; off+24<=m->mmap_len; ){ const u8 *e=(const u8*)(u64)(m->mmap_addr+off); add_mmap(*(const u64*)(e+4),*(const u64*)(e+12),*(const u32*)(e+20)); off+=*(const u32*)e+4; }
      bi.mmap_addr=(u32)(u64)bmmap; }
    return &bi;
  }
  if(magic!=0x36D76289) return 0;
  boot_uefi=1; memset(&bi,0,sizeof bi);
  const u8 *p=(const u8*)(u64)addr; u32 total=*(const u32*)p; int have_new_rsdp=0;
  for(u32 off=8; off+8<=total; ){
    const u8 *t=p+off; u32 type=*(const u32*)t, size=*(const u32*)(t+4);
    if(type==0 || size<8) break;
    switch(type){
      case 1: bi.cmdline=keep_str((const char*)(t+8)); bi.flags|=4; break;
      case 3: if(bi.mods_count<256){ struct mb_module *md=&bmods[bi.mods_count++]; md->start=*(const u32*)(t+8); md->end=*(const u32*)(t+12); md->cmdline=keep_str((const char*)(t+16)); }
              bi.mods_addr=(u32)(u64)bmods; bi.flags|=8; break;
      case 4: bi.mem_lower=*(const u32*)(t+8); bi.mem_upper=*(const u32*)(t+12); bi.flags|=1; break;
      case 6: { u32 es=*(const u32*)(t+8); if(es<24) break;
                for(u32 o=16; o+es<=size; o+=es) add_mmap(*(const u64*)(t+o),*(const u64*)(t+o+8),*(const u32*)(t+o+16));
                bi.mmap_addr=(u32)(u64)bmmap; bi.flags|=0x40; break; }
      case 8: { u64 a=*(const u64*)(t+8); bi.fb_addr_lo=(u32)a; bi.fb_addr_hi=(u32)(a>>32);
                bi.fb_pitch=*(const u32*)(t+16); bi.fb_w=*(const u32*)(t+20); bi.fb_h=*(const u32*)(t+24); bi.fb_bpp=t[28]; bi.fb_type=t[29];
                if(bi.fb_type==1 && size>=32+6) boot_fb_red_pos=t[32];
                bi.flags|=1u<<12; break; }
      case 14: case 15: if(type==15 || !have_new_rsdp){ u32 n=size-8>sizeof rsdp_copy? sizeof rsdp_copy : size-8; memcpy(rsdp_copy,t+8,n); rsdp_ok=1; if(type==15) have_new_rsdp=1; } break;
    }
    off+=(size+7)&~7u;
  }
  return &bi;
}

/* The kernel heap: the largest piece of usable RAM below 3 GB that holds neither the kernel nor a module (the modules are copied
   into the heap afterwards). On BIOS PCs that is everything above the modules, as before; UEFI firmware leaves holes in low memory
   (its own runtime code and data, ACPI tables) and GRUB loads the modules wherever there is room. */
void boot_heap_range(const struct mb_info *m, u64 kend, u64 *lo, u64 *hi){
  const struct mb_module *mods=(const struct mb_module*)(u64)m->mods_addr; u32 nm=(m->flags&8)? m->mods_count : 0;
  u64 top=kend; for(u32 i=0;i<nm;i++) if(mods[i].end>top) top=mods[i].end;
  if(!(m->flags&0x40)){                                                       /* no memory map: what Multiboot 1 always gives */
    *lo=(top+0xFFFFF)&~0xFFFFFull; if(*lo<0x1000000) *lo=0x1000000;
    *hi=0x100000+(u64)m->mem_upper*1024; if(*hi>0xC0000000ull) *hi=0xC0000000ull; return;
  }
  u64 blo=0, bhi=0;
  for(u32 off=0; off+24<=m->mmap_len; off+=24){
    const u8 *e=(const u8*)(u64)(m->mmap_addr+off); if(*(const u32*)(e+20)!=1) continue;
    u64 rs=*(const u64*)(e+4), re=rs+*(const u64*)(e+12);
    if(rs<0x1000000) rs=0x1000000; if(re>0xC0000000ull) re=0xC0000000ull;
    rs=(rs+0xFFF)&~0xFFFull; re&=~0xFFFull; if(re<=rs) continue;
    /* cut out the kernel and the modules: the pieces start at the region's start or right after one of them */
    for(int k=-1;k<(int)nm+1;k++){
      u64 s= k<0? rs : k==(int)nm? kend : mods[k].end; s=(s+0xFFF)&~0xFFFull;
      if(s<rs || s>=re) continue;
      int inside= s<kend && s+1>0x100000;                                     /* in the kernel (loaded at 1 MB) */
      for(u32 j=0;j<nm;j++) if(s>=mods[j].start && s<mods[j].end) inside=1;
      if(inside) continue;
      u64 e2=re; if(0x100000>=s && 0x100000<e2) e2=0x100000;
      for(u32 j=0;j<nm;j++) if(mods[j].start>=s && mods[j].start<e2) e2=mods[j].start&~0xFFFull;
      if(e2>s && e2-s>bhi-blo){ blo=s; bhi=e2; }
    }
  }
  if(bhi-blo<0x4000000){ kdbg("  [boot!] no big usable RAM range below 3 GB in the memory map; using the area above the modules\n");
    *lo=(top+0xFFFFF)&~0xFFFFFull; if(*lo<0x1000000) *lo=0x1000000; *hi=0x100000+(u64)m->mem_upper*1024; if(*hi>0xC0000000ull) *hi=0xC0000000ull; return; }
  *lo=(blo+0xFFFFF)&~0xFFFFFull; *hi=bhi&~0xFFFull;
}
