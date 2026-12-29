#include "kernel.h"
/* Icons that are pictures: C:\System\Icons\<name>.png. Decoded by the browser's PNG reader (apps/web/image.h), on the kernel heap. */
typedef u64 size_t;
static void *zalloc(u64 n){ void *p=heap_alloc(n); if(p) memset(p,0,n); return p; }
#define malloc(n) heap_alloc(n)
#define calloc(n,m) zalloc((u64)(n)*(m))
#define realloc(p,n) heap_realloc(p,n)
#define free(p) heap_free(p)
#define IMAGE_PNG_ONLY
#pragma GCC diagnostic ignored "-Wsign-compare"
#include "../apps/web/image.h"

/* the picture as 0xAARRGGBB, top row first (heap_free gives it back), or 0 */
u32 *png_mem(const u8 *p, u32 n, int *w, int *h){                          /* (large icons in programs are PNGs) */
  wimg *im= n>8 && n<=16u<<20? png_decode(p,(int)n) : 0; if(!im) return 0;
  u32 *px=im->px; *w=im->w; *h=im->h; heap_free(im); return px;
}
u32 *png_file(const char *path, int *w, int *h){
  struct ramfile *f=fs_find(path); if(!f || f->isdir || f->size>4u<<20 || !fs_load(f)){ kdbg("  [png!] %s: not there\n",path); return 0; }
  wimg *im=png_decode(f->data,(int)f->size); if(!im){ kdbg("  [png!] %s: not a PNG that can be read\n",path); return 0; }
  u32 *px=im->px; *w=im->w; *h=im->h; heap_free(im); return px;
}
