#include "kernel.h"
extern u64 pdpt[];
static u64 hcur, limit;
#define hlimit_ limit
/* Two parts of the low 4 GB do not show the RAM (or whatever is there) with the same number: WIN and A32 (kernel.h). The kernel reaches what is
   behind them at address+ALIAS. The RAM behind A32 goes to the page pool (x_...). */
#define ALIAS 0xB00000000ull                                       /* 44 GB: above the images (IMG_HI in pe.c) */
#define LOW_ALIAS 0x4000000ull                                     /* 0 to 64 MB, */
#define A32_ALO (A32_LO-0x200000)                                  /* and A32 with 2 MB more on both sides: tables may stick out, and KUSER_SHARED_DATA is just above */
#define A32_AHI 0x80200000ull
static u64 x_lo, x_len, x_cur; static int aliased;
int vm_map(u64 virt, u64 phys, u64 len);
void mm_init(u64 s, u64 e){
  hcur=s; limit=e;
  if(vm_map(ALIAS,0,LOW_ALIAS) || vm_map(ALIAS+A32_ALO,A32_ALO,A32_AHI-A32_ALO)) return;
  for(u64 a=A32_LO;a<A32_HI;a+=0x200000) ((u64*)(pdpt[a>>30]&~0xFFFull))[(a>>21)&511]=0;
  u64 cr3; __asm__ volatile("mov %%cr3,%0; mov %0,%%cr3":"=r"(cr3)::"memory"); aliased=1;
  u64 lo= s>A32_LO? s : A32_LO, hi= e<A32_HI? e : A32_HI; if(hi>lo){ x_lo=(lo+4095)&~4095ull; x_len=(hi&~4095ull)-x_lo; }
}
/* Bump allocator, zeroed. No free yet. */
void *kmalloc(u64 size, u64 align){
  if(align<16) align=16;
  u64 p=(hcur+align-1)&~(align-1);
  if(p<A32_HI && p+size>A32_LO) p=(A32_HI+align-1)&~(align-1);
  if(p<USD_ADDR+4096 && p+size>USD_ADDR) p=(USD_ADDR+4096+align-1)&~(align-1);     /* (this address belongs to KUSER_SHARED_DATA: mm_shared_page) */
  if(p+size>limit || p+size<p) return NULL;
  hcur=p+size; memset((void*)p,0,size); return (void*)p;
}
/* Map [virt,virt+len) -> [phys,..) with 2MB pages. The low 4GB stays identity-mapped (boot.S);
   this is for images that want a high ImageBase such as 0x140000000. */
static void space_sync(void);
int vm_map(u64 virt, u64 phys, u64 len){
  if((virt|phys)&0x1FFFFF || virt<0x100000000ull || (virt+len)>>39) return -1;
  for(u64 off=0; off<len; off+=0x200000){
    u64 v=virt+off; unsigned i3=(v>>30)&511, i2=(v>>21)&511;
    if(!(pdpt[i3]&1)){ u64 *pd=kmalloc(4096,4096); if(!pd) return -1; pdpt[i3]=(u64)pd|3; space_sync(); }
    ((u64*)(pdpt[i3]&~0xFFFull))[i2]=(phys+off)|0x83;
  }
  u64 cr3; __asm__ volatile("mov %%cr3,%0; mov %0,%%cr3":"=r"(cr3)::"memory"); TLB_CHANGED();   /* flush TLB */
  return 0;
}
/* RAM above 4 GB (multiboot memory map): mapped at a kernel window [HWIN, HWIN+len) with 2 MB pages. Programs' VirtualAlloc pages
   come from here first (vmem.c), so the low heap stays for the kernel, DLL images and DMA. Page tables hold physical addresses:
   mm_v2p / mm_p2v translate for pages in the window. */
#define HWIN 0xC00000000ull                                      /* 48 GB: above the 2 MB image mappings, below VirtualAlloc's 64 GB */
#define HWIN_MAX (16ull<<30)
static u64 hi_phys, hi_len, hi_cur;
void mm_high_init(u64 phys, u64 len){
  u64 b=(phys+0x1FFFFF)&~0x1FFFFFull, e=(phys+len)&~0x1FFFFFull; if(e<=b || hi_len) return;
  if(e-b>HWIN_MAX) e=b+HWIN_MAX;
  if(vm_map(HWIN,b,e-b)) return;
  hi_phys=b; hi_len=e-b; hi_cur=0;
}
static u64 hi_top;                                                 /* 2 MB chunks are taken from the top of the high RAM, 4 KB pages from the bottom */
int mm_in_window(u64 a){ return (hi_len && a>=HWIN && a<HWIN+hi_len) || (x_len && a>=ALIAS+x_lo && a<ALIAS+x_lo+x_len); }
u64 mm_high_page(void){
  u64 v; if(hi_cur+4096<=hi_len-hi_top){ v=HWIN+hi_cur; hi_cur+=4096; } else if(x_cur+4096<=x_len){ v=ALIAS+x_lo+x_cur; x_cur+=4096; } else return 0;
  memset((void*)v,0,4096); return v; }
/* 2 MB chunks for program images (physical addresses, mapped with vm_map): reused after a process exits */
static u64 chunk_free_[1024]; static int nchunk_free;
u64 mm_chunk_alloc(void){
  if(nchunk_free) return chunk_free_[--nchunk_free];
  if(hi_len && hi_len>=hi_top+0x200000+hi_cur){ hi_top+=0x200000; return hi_phys+hi_len-hi_top; }
  void *p=kmalloc(0x200000,0x200000); return (u64)p;              /* low memory: identity-mapped, physical = virtual */
}
void mm_chunk_free(u64 phys){ if(nchunk_free<1024) chunk_free_[nchunk_free++]=phys; }
u64 mm_v2p(u64 v){ return (v>=HWIN && v<HWIN+hi_len)? v-HWIN+hi_phys : (v>=ALIAS+x_lo && v<ALIAS+x_lo+x_len)? v-ALIAS : v; }
u64 mm_p2v(u64 p){ return (p>=hi_phys && p<hi_phys+hi_len)? p-hi_phys+HWIN : (p>=x_lo && p<x_lo+x_len)? p+ALIAS : p; }
u64 mm_high_total(void){ return hi_len; }
u64 mm_high_free(void){ return hi_len-hi_top-hi_cur+(u64)nchunk_free*0x200000+x_len-x_cur; }
/* ---- page tables of their own, for processes with a program in WIN ----
   Everything is shared but WIN: the top level, the first 512 GB's table and the first GB's are copies, kept the same by space_sync. */
static struct { u64 *pml4, *pdpt, *pd; u8 on; } sp[64]; extern u64 pml4[];
static void space_copy(int i){
  for(int k=1;k<512;k++){ sp[i].pml4[k]=pml4[k]; sp[i].pdpt[k]=pdpt[k]; }
  u64 *pd=(u64*)(pdpt[0]&~0xFFFull); for(unsigned k=0;k<512;k++) if(k<(WIN_LO>>21) || k>=(WIN_HI>>21)) sp[i].pd[k]=pd[k];
}
static void space_sync(void){ for(int i=1;i<64;i++) if(sp[i].on) space_copy(i); }      /* the common tables have a new part */
void mm_tables_changed(void){ space_sync(); }
u64 mm_space_new(int pid){                                          /* for cr3; 0: no memory */
  if(pid<=0 || pid>=64) return 0; mm_space_free(pid);
  if(!sp[pid].pml4){ u64 *t=kmalloc(3*4096,4096); if(!t) return 0; sp[pid].pml4=t; sp[pid].pdpt=t+512; sp[pid].pd=t+1024; }      /* (they stay with the number) */
  memset(sp[pid].pd,0,4096); space_copy(pid); sp[pid].pml4[0]=(u64)sp[pid].pdpt|3; sp[pid].pdpt[0]=(u64)sp[pid].pd|3; sp[pid].on=1;
  return (u64)sp[pid].pml4;
}
int mm_space_map(int pid, u64 va, u64 n){                           /* zeroed pages at va in WIN */
  if(va&4095 || va<WIN_LO || va+n>WIN_HI || va+n<va || !sp[pid].on) return -1;
  for(u64 a=va;a<va+n;a+=4096){ u64 *e=&sp[pid].pd[a>>21];
    if(!(*e&1)){ u64 t=vmem_page_alloc(); if(!t) return -1; *e=mm_v2p(t)|3; }
    u64 *pt=(u64*)mm_p2v(*e&0x000FFFFFFFFFF000ull); if(pt[(a>>12)&511]&1) return -1;
    u64 p=vmem_page_alloc(); if(!p) return -1; pt[(a>>12)&511]=mm_v2p(p)|3; }
  return 0;
}
int mm_space_has(u64 a){                                            /* is there memory at a (in WIN) in the page tables now in use? */
  u64 c; __asm__ volatile("mov %%cr3,%0":"=r"(c)); for(int i=1;i<64;i++) if(sp[i].on && (u64)sp[i].pml4==c){
    u64 e=sp[i].pd[a>>21]; return (e&1) && (((u64*)mm_p2v(e&0x000FFFFFFFFFF000ull))[(a>>12)&511]&1); }
  return 0;
}
void mm_space_free(int pid){                                       /* (no core uses it any more) */
  if(pid<=0 || pid>=64 || !sp[pid].on) return; sp[pid].on=0;
  for(unsigned k=WIN_LO>>21;k<(WIN_HI>>21);k++){ u64 e=sp[pid].pd[k]; if(!(e&1)) continue; u64 *pt=(u64*)mm_p2v(e&0x000FFFFFFFFFF000ull);
    for(int j=0;j<512;j++) if(pt[j]&1) vmem_page_free_phys(pt[j]&0x000FFFFFFFFFF000ull);
    sp[pid].pd[k]=0; vmem_page_free_phys(e&0x000FFFFFFFFFF000ull); }
}
u64 mm_space_use(u64 cr3){                                          /* 0: the common ones. Returns the one before */
  if(!cr3) cr3=(u64)pml4;
  u64 was; __asm__ volatile("mov %%cr3,%0":"=r"(was)); if(was!=cr3) __asm__ volatile("mov %0,%%cr3"::"r"(cr3):"memory"); return was;
}
/* 4 KB mappings in the image area (4 GB .. 512 GB): programs' and DLLs' images, page by page, so that they take their memory
   from the same pool as everything else (vmem.c) and only as much as they need */
static u64 *pt_for(u64 virt, int create){
  unsigned i3=(virt>>30)&511, i2=(virt>>21)&511;
  if(!(pdpt[i3]&1)){ if(!create) return 0; u64 *pd=kmalloc(4096,4096); if(!pd) return 0; pdpt[i3]=(u64)pd|3; space_sync(); }
  u64 *pd=(u64*)(pdpt[i3]&~0xFFFull);
  if(!(pd[i2]&1) || (pd[i2]&0x80)){ if(!create) return 0; u64 *pt=kmalloc(4096,4096); if(!pt) return 0; pd[i2]=(u64)pt|3; }   /* (a stale 2 MB entry is replaced) */
  return (u64*)(pd[i2]&~0xFFFull);
}
int vm_map_page(u64 virt, u64 phys){
  if(virt<0x100000000ull || (virt>>39)) return -1;
  u64 *pt=pt_for(virt,1); if(!pt) return -1;
  if(pt[(virt>>12)&511]&1) TLB_CHANGED();                            /* (another page was there, e.g. the shared one) */
  pt[(virt>>12)&511]=phys|3; __asm__ volatile("invlpg (%0)"::"r"(virt):"memory"); return 0;
}
int vm_map_page_ro(u64 virt, u64 phys){                             /* read-only (shared image pages: a write faults and gets its own copy) */
  if(virt<0x100000000ull || (virt>>39)) return -1;
  u64 *pt=pt_for(virt,1); if(!pt) return -1;
  if(pt[(virt>>12)&511]&1) TLB_CHANGED();
  pt[(virt>>12)&511]=phys|1; __asm__ volatile("invlpg (%0)"::"r"(virt):"memory"); return 0;
}
u64 vm_page_entry(u64 virt){                                        /* the page-table entry for virt in the image area (0 if none) */
  if(virt<0x100000000ull || (virt>>39)) return 0;
  u64 *pt=pt_for(virt,0); return pt? pt[(virt>>12)&511] : 0;
}
u64 vm_unmap_page(u64 virt){                                        /* the physical page that was there (0 if none) */
  if(virt<0x100000000ull || (virt>>39)) return 0;
  u64 *pt=pt_for(virt,0); if(!pt) return 0; u64 e=pt[(virt>>12)&511]; if(!(e&1)) return 0;
  pt[(virt>>12)&511]=0; __asm__ volatile("invlpg (%0)"::"r"(virt):"memory"); TLB_CHANGED(); return e&0x000FFFFFFFFFF000ull;
}
/* the physical 2 MB page behind a vm_map'ed virtual address (0 if none), and removing it */
u64 vm_unmap2m(u64 virt){
  unsigned i3=(virt>>30)&511, i2=(virt>>21)&511; if(virt<0x100000000ull || (virt>>39) || !(pdpt[i3]&1)) return 0;
  u64 *pd=(u64*)(pdpt[i3]&~0xFFFull); u64 e=pd[i2]; if(!(e&1) || !(e&0x80)) return 0;
  pd[i2]=0; __asm__ volatile("invlpg (%0)"::"r"(virt):"memory"); TLB_CHANGED(); return e&0x000FFFFFFFE00000ull;
}
static u64 heap_free_bytes;                                         /* capacity sitting in the heap's free lists (kept by heap_alloc/heap_free) */
u64 mm_free(void){                                                  /* what can still be handed out: untouched RAM plus freed memory waiting for reuse */
  return (hlimit_>hcur? hlimit_-hcur-(hcur<A32_LO? x_len : 0) : 0)+mm_high_free()+heap_free_bytes+vmem_free_pages()*4096;
}
u64 mm_total(void){ return hlimit_+hi_len; }

/* General heap with free(): power-of-two size classes up to 256 KB, 4 KB-granular blocks above that (reused when they fit within 2x).
   Header (16 bytes before the payload): [0]=capacity, [1]=requested size. Memory is always returned zeroed. */
#define HCLASSES 24
static void *hfree_[HCLASSES]; static void *hbig_;                 /* free lists: hbig_ holds big blocks linked through their first payload word */
/* big blocks by caller (the Ctrl+F12 dump: who holds the memory); the caller is kept in the block's header page */
static struct { void *who; i64 bytes; u32 n; } kwho[32];
static void kbig_note(u8 *k, void *who, i64 d){
  if(d>0) *(void**)k=who;
  for(int i=0;i<32;i++) if(kwho[i].who==who){ kwho[i].bytes+=d; kwho[i].n+= d>0? 1 : -1; return; }
  if(d>0) for(int i=0;i<32;i++) if(!kwho[i].who || !kwho[i].n){ kwho[i].who=who; kwho[i].bytes=d; kwho[i].n=1; return; }
}
static int hclass(u64 n){ int c=5; while(((u64)1<<c)<n) c++; return c; }
/* While a 32-bit program runs, everything comes from A32: it may be for the program, whose pointers have 32 bits. Same blocks, lists of their own. */
int heap_low; static void *hfree32[HCLASSES]; static u8 *a32_at; static u64 a32_left;
static void *heap32(u64 n, u64 cap, int cl){
  if(cl<0){ u64 *h=vmem_alloc32(cap+4096); if(!h) return 0; h+=510; h[0]=cap; h[1]=n; return h+2; }      /* (header at the end of the first page) */
  void *b=hfree32[cl]; if(b) hfree32[cl]=*(void**)b;
  else { if(a32_left<cap+16){ a32_at=vmem_alloc32(1u<<20); a32_left= a32_at? 1u<<20 : 0; if(!a32_at) return 0; }
    u64 *h=(u64*)a32_at; a32_at+=cap+16; a32_left-=cap+16; h[0]=cap; b=h+2; }
  ((u64*)b)[-1]=n; memset(b,0,n); return b;
}
static void heap32_free(void *p, u64 cap){ if(cap>(256u<<10)) vmem_release((u8*)p-4096); else { int cl=hclass(cap); *(void**)p=hfree32[cl]; hfree32[cl]=p; } }
int mm_plain(u64 a, u64 n){ return a+n<0x100000000ull && a+n>=a && !(a<WIN_HI && a+n>WIN_LO) && !(a<A32_HI && a+n>A32_LO); }      /* is the address the physical one? (for DMA) */
static inline __attribute__((always_inline)) void *heap_get(u64 n, int low){
  if(!n) n=1;
  u64 cap; int cl=-1;
  if(n<=(256u<<10)){ cl=hclass(n); cap=(u64)1<<cl; }
  else cap=(n+4095)&~4095ull;
  if(low) return heap32(n,cap,cl);
  void *blk=NULL;
  if(cl>=0){ if(hfree_[cl]){ blk=hfree_[cl]; hfree_[cl]=*(void**)blk; heap_free_bytes-=cap; } }
  else { u8 *k=vmem_kbig_alloc(cap+4096);                            /* pool pages (vmem.c): header in the first page, zeroed already */
    if(k){ u64 *h=(u64*)(k+4096)-2; h[0]=cap; h[1]=n; kbig_note(k,__builtin_return_address(0),(i64)cap); return k+4096; }
    void **pp=&hbig_; while(*pp){ u64 c=((u64*)*pp)[-2]; if(c>=cap && c<=cap*2){ blk=*pp; *pp=*(void**)blk; cap=c; heap_free_bytes-=c; break; } pp=(void**)*pp; } }
  if(!blk){ u64 *h=kmalloc(cap+16,16);
    if(!h && hi_len){ u64 need=(cap+16+4095)&~4095ull; if(hi_cur+need<=hi_len-hi_top){ h=(u64*)(HWIN+hi_cur); hi_cur+=need; } }   /* low heap full: RAM above 4 GB */
    if(!h) return NULL; h[0]=cap; blk=h+2; }
  ((u64*)blk)[-1]=n; memset(blk,0,n); return blk;
}
void *heap_alloc(u64 n){ extern struct proc *cur; return heap_get(n,(cur && cur->teb32) || heap_low); }
/* What programs never get a pointer to, such as what is in files: not from A32 even while a 32-bit program runs. The files an installer
   writes would fill it (Git's: 440 MB). */
void *heap_alloc_kernel(u64 n){ return heap_get(n,0); }
/* Program allocations (HeapAlloc, malloc, LocalAlloc, CoTaskMemAlloc ...): the same heap, but each block is on its process's list
   and freed when the process ends - a program that exits (or crashes) without freeing must not keep the memory. Layout: an ordinary
   block holding [prev][next][PROG tag | pid][size], then the program's bytes; the tag sits where heap_free/heap_size/heap_realloc
   look for a block's capacity and size, so they recognise program blocks whoever frees them. */
#define PROG_TAG 0x50524F4700000000ull                               /* "PROG" in the high half: no real capacity is that big */
static u64 *plist[64];                                              /* per process (index = pid) */
static int is_prog(void *p){ return (((u64*)p)[-2]&0xFFFFFFFF00000000ull)==PROG_TAG; }
void *heap_alloc_prog(u64 n){ extern struct proc *cur; void *p=heap_alloc_for(cur? cur->pid : 0,n);
  if(!p) kdbg("  [heap!] %u bytes for pid %d: out of memory\n",(u32)n,cur? cur->pid : 0); return p; }
void *heap_alloc_for(int pid, u64 n);
void *heap_alloc_for64(int pid, u64 n){ u8 *p=heap_alloc_for(pid,n+64); return p? (void*)(((u64)p+63)&~63ull) : 0; }   /* 64-byte aligned (TLS blocks); freed only with the process */
void *heap_alloc_for(int pid, u64 n){                               /* owned by process pid (0: the kernel's, never freed automatically) */
  if(pid<=0 || pid>=64) return heap_alloc(n);
  u64 *b=heap_alloc(n+32); if(!b) return NULL;
  b[0]=0; b[1]=(u64)plist[pid]; if(plist[pid]) plist[pid][0]=(u64)b; plist[pid]=b;
  b[2]=PROG_TAG|(u64)pid; b[3]=n; return b+4;
}
static void prog_unlink(u64 *b){
  int pid=(int)(b[2]&0xFFFFFFFF); u64 *pv=(u64*)b[0], *nx=(u64*)b[1];
  if(pv) pv[1]=(u64)nx; else if(pid>0 && pid<64 && plist[pid]==b) plist[pid]=nx;
  if(nx) nx[0]=(u64)pv;
}
void heap_free_process(int pid){                                    /* a process ended: everything it allocated and did not free */
  if(pid<=0 || pid>=64) return;
  while(plist[pid]){ u64 *b=plist[pid]; plist[pid]=(u64*)b[1]; b[2]=0; heap_free(b); }
}
void heap_free(void *p){
  if(!p) return;
  if(is_prog(p)){ u64 *b=(u64*)p-4; prog_unlink(b); b[2]=0; heap_free(b); return; }
  u64 cap=((u64*)p)[-2];
  if(!cap){                                                         /* a program's block that is free already (see above): putting it on a list would hand out its middle later */
    extern struct proc *cur; static u32 said; if(said++<20) kdbg("  [heap!] %s freed %p twice (from %p)\n",cur? cur->name : "the kernel",p,__builtin_return_address(0)); return; }
  if((u64)p>=A32_LO && (u64)p<A32_HI){ heap32_free(p,cap); return; }
  if(vmem_is_kbig(p)){ u8 *k=(u8*)p-4096; kbig_note(k,*(void**)k,-(i64)cap); vmem_kbig_free(k,cap+4096); return; }
  heap_free_bytes+=cap;
  if(cap<=(256u<<10)){ int cl=hclass(cap); *(void**)p=hfree_[cl]; hfree_[cl]=p; }
  else { *(void**)p=hbig_; hbig_=p; }
}
u64 heap_size(void *p){ return p? ((u64*)p)[-1] : 0; }
void *heap_realloc(void *p, u64 n){
  if(!p) return heap_alloc(n);
  if(is_prog(p)){                                                    /* a program block stays one (same owner) */
    u64 *b=(u64*)p-4, old=b[3]; u64 cap=((u64*)b)[-2]-32;
    if(n<=cap){ if(n>old) memset((u8*)p+old,0,n-old); b[3]=n; return p; }
    int pid=(int)(b[2]&0xFFFFFFFF); extern struct proc *cur; struct proc *sv=cur; extern struct proc procs[]; cur=&procs[pid];
    void *q=heap_alloc_prog(n); cur=sv; if(!q) return NULL; memcpy(q,p,old<n?old:n); heap_free(p); return q;
  }
  u64 cap=((u64*)p)[-2], old=((u64*)p)[-1];
  if(n<=cap){ if(n>old) memset((u8*)p+old,0,n-old); ((u64*)p)[-1]=n; return p; }
  void *q=heap_alloc(n); if(!q) return NULL; memcpy(q,p,old<n?old:n); heap_free(p); return q;
}

/* Device memory: PCI registers (the USB controller's) and the framebuffer. Below 4 GB it is the identity map, with the 2 MB pages
   that cover it made uncached (registers) or write-combining (video memory): the 3-4 GB range already is uncached, but on PCs with
   less RAM, devices also sit lower, where the map is write-back. Above 4 GB (64-bit PCI BARs; a graphics card's framebuffer when
   the firmware maps it high, as with "Above 4G decoding" / resizable BAR) it is mapped into a window in the top half of the address
   space, which programs never use. The tables are static because the framebuffer is mapped before the kernel heap exists. */
extern u64 pml4[];
#define DEVWIN 0xFFFFFF0000000000ull                                   /* pml4[510]: 4 GB of device mappings */
static u64 devpdpt[512] __attribute__((aligned(4096))), devpd[4][512] __attribute__((aligned(4096))); static u64 dev_next;
void *mm_map_dev(u64 phys, u64 len, int wc){
  if(!len) return 0;
  u32 lo, hi; __asm__ volatile("rdmsr":"=a"(lo),"=d"(hi):"c"(0x277));
  lo=(lo&~0xFF00u)|0x0100u; __asm__ volatile("wrmsr"::"a"(lo),"d"(hi),"c"(0x277));           /* PAT entry 1 (PWT only): write-combining */
  u64 fl= wc? 0x08 : 0x18, b=phys&~0x1FFFFFull, e=(phys+len+0x1FFFFF)&~0x1FFFFFull; void *r;
  if(e<=0x100000000ull && !(b<A32_HI && e>A32_LO)){                       /* (A32 shows something else: a device there is mapped like the ones above 4 GB) */
    for(u64 a=b; a<e; a+=0x200000){ unsigned i3=(a>>30)&511, i2=(a>>21)&511; u64 pd=pdpt[i3]; if(!(pd&1)) continue;
      u64 *pe=&((u64*)(pd&~0xFFFull))[i2]; if(*pe&0x80) *pe=(*pe&~0x18ull)|fl; }                   /* (the first 2 MB are small pages: RAM) */
    r=(void*)phys;
  } else {
    if(dev_next+(e-b)>(4ull<<30)) return 0;
    if(!(pml4[510]&1)){ for(int i=0;i<4;i++) devpdpt[i]=(u64)devpd[i]|3; pml4[510]=(u64)devpdpt|3; }
    for(u64 a=b, o=dev_next; a<e; a+=0x200000, o+=0x200000) devpd[o>>30][(o>>21)&511]=a|0x83|fl;
    r=(void*)(DEVWIN+dev_next+(phys-b)); dev_next+=e-b;
  }
  space_sync(); u64 cr3; __asm__ volatile("mov %%cr3,%0; mov %0,%%cr3":"=r"(cr3)::"memory"); TLB_CHANGED();
  return r;
}

/* Unmap the first 4 KB so that NULL pointer reads, writes and calls fault (and are reported) instead of silently using the BIOS data
   there. The first 2 MB page becomes 512 small pages. The one value the kernel needs from that page (the EBDA segment, for ACPI) is kept. */
u16 bda_ebda_seg;
void mm_guard_null(void){
  bda_ebda_seg=*(volatile u16*)0x40E;
  u64 *pd=(u64*)(pdpt[0]&~0xFFFull); u64 *pt=kmalloc(4096,4096); if(!pt) return;
  for(int i=0;i<512;i++) pt[i]=((u64)i<<12)|3;
  pt[0]=0;
  pd[0]=(u64)pt|3;
  u64 cr3; __asm__ volatile("mov %%cr3,%0; mov %0,%%cr3":"=r"(cr3)::"memory");
}

/* Windows has a page at 0x7FFE0000 in every process that tells the time, the version and the PC's memory (KUSER_SHARED_DATA). Programs
   read it directly, without calling anything, so that address must show our page (nt.c fills it in), read-only. What the PC has at that
   physical address - RAM, which kmalloc leaves out, or on a PC with 2 GB often the ACPI tables - is reached through mm_phys. */
void mm_shared_page(void *page){
  unsigned i3=(USD_ADDR>>30)&511, i2=(USD_ADDR>>21)&511; u64 *pd=(u64*)(pdpt[i3]&~0xFFFull);
  if(!(pd[i2]&0x80) || !aliased) return;
  u64 *pt=kmalloc(4096,4096); if(!pt) return;
  u64 e=pd[i2], fl=e&0x1F, b=e&0x000FFFFFFFE00000ull; for(int i=0;i<512;i++) pt[i]=(b+((u64)i<<12))|fl;
  pt[(USD_ADDR>>12)&511]=(u64)page|1; pd[i2]=(u64)pt|3;
  u64 cr3; __asm__ volatile("mov %%cr3,%0; mov %0,%%cr3":"=r"(cr3)::"memory");
}
const void *mm_phys(u64 a, u64 len){                                 /* firmware tables below 4 GB, by their physical address */
  if(aliased && ((a<WIN_HI && a+len>WIN_LO) || (a>=A32_ALO && a<USD_ADDR+4096 && a+len>A32_LO))) return (const void*)(ALIAS+a);
  return (const void*)a;
}

/* Ctrl+F12: where the RAM is (MB): the low bump heap's high-water mark, what heap_free() holds in its free lists, high RAM */
void mm_report(void){
  u64 fl=0; for(int c=0;c<HCLASSES;c++) for(void *p=hfree_[c];p;p=*(void**)p) fl+=(u64)1<<c;
  u64 big=0; for(void *p=hbig_;p;p=*(void**)p) big+=((u64*)p)[-2];
  kdbg("  RAM: low heap used up to %u MB of %u (free lists hold %u MB + %u MB big blocks); above 4 GB: %u MB pages, %u MB image chunks in use, %u MB chunks free, %u MB untouched\n",
       (u32)(hcur>>20),(u32)(limit>>20),(u32)(fl>>20),(u32)(big>>20),(u32)(hi_cur>>20),(u32)(hi_top>>20)-(u32)((u64)nchunk_free*2),(u32)nchunk_free*2,(u32)((hi_len-hi_top-hi_cur)>>20));
  kdbg("  RAM: big heap blocks %u MB (paged), page pool holds %u MB free\n",(u32)(vmem_kbig_bytes()>>20),(u32)(vmem_free_pages()>>8));
  for(int pid=1;pid<64;pid++) if(plist[pid]){                        /* program heaps (HeapAlloc, malloc ...): what each process holds, and in blocks of which size */
    u64 tot=0, big=0; u32 n=0, nbig=0, hist[8]={0}; for(u64 *b=plist[pid];b;b=(u64*)b[1]){ tot+=b[3]; n++; if(b[3]>(256u<<10)){ big+=b[3]; nbig++; int c=0; while(c<7 && (b[3]>>(19+c))) c++; hist[c]++; } }
    kdbg("  heap of pid %d: %u MB in %u blocks; %u MB in %u blocks over 256 KB (<512K %u, <1M %u, <2M %u, <4M %u, <8M %u, <16M %u, <32M %u, more %u)\n",
         pid,(u32)(tot>>20),n,(u32)(big>>20),nbig,hist[0],hist[1],hist[2],hist[3],hist[4],hist[5],hist[6],hist[7]);
  }
  for(int i=0;i<32;i++) if(kwho[i].n && kwho[i].bytes>=(4<<20)) kdbg("  big blocks from k%x: %u MB in %u blocks\n",(u32)(u64)kwho[i].who,(u32)(kwho[i].bytes>>20),kwho[i].n);
  { extern void ipc_report(void); ipc_report(); extern void pe_patch_report(void); pe_patch_report(); }
  { u64 t=0, tc=0, tmp=0; int n=0; struct ramfile *top[3]={0};                 /* the RAM file system: file contents live in the heap too */
    for(int i=0;i<fs_count();i++){ struct ramfile *f=fs_get(i); if(!f || !f->used || f->isdir || !f->data) continue; n++; t+=f->size; if(f->heapd) tc+=f->cap;
      if(!memcmp(f->name,"Temp/",5)) tmp+=f->size;
      for(int k=0;k<3;k++) if(!top[k] || f->size>top[k]->size){ for(int j=2;j>k;j--) top[j]=top[j-1]; top[k]=f; break; } }
    kdbg("  files: %d in memory hold %u MB (%u MB heap capacity; %u MB in C:\\Temp); largest:",n,(u32)(t>>20),(u32)(tc>>20),(u32)(tmp>>20));
    for(int k=0;k<3;k++) if(top[k]) kdbg(" %s (%u MB)",top[k]->name,(u32)(top[k]->size>>20));
    kdbg("\n"); }
}
