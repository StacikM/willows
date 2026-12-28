#include "kernel.h"
#include "font.h"
/* The boot screen: the logo, what is happening, and a progress bar, from the first moment the kernel can draw until the desktop does.
   The boot messages it hides are in the kernel log (dmesg). Drawn straight to the framebuffer: there is no window manager yet. */
#define BG_TOP 0x0B1226
#define BG_BOT 0x16264A
#define BAR_W 280
int splash_on;                                                          /* console.c: the boot messages go to the log only */
static int bx, by, ty, shown_pct; static char shown_text[64]; static u32 t0;
void splash_start(void){
  if(!gfx_ok) return;
  gfx_cursor_show(0); splash_on=1; shown_pct=-1; t0=ticks;              /* (no mouse pointer until the desktop) */
  int w=(int)gfx_w, h=(int)gfx_h, ls=h/5, cy=h*2/5;
  gfx_gradient(0,0,w,h,BG_TOP,BG_BOT,0);
  willow_logo((w-ls)/2,cy-ls*3/4,ls,0x5EEAD4,0x4ADE80);
  const struct font *f=font_find(FS_BOLD,26); if(f) ui_text(f,(w-ui_width(f,"Willows",7))/2,cy+ls/4+22,"Willows",7,0xF9FAFB);
  bx=(w-BAR_W)/2; by=cy+ls/4+84; ty=by+22;
  gfx_round_rect(bx,by,BAR_W,6,3,0x2A3A5F);
}
/* pct: 0 to 100 of the whole boot; text: what is happening now */
void splash_step(const char *text, int pct){
  if(!splash_on) return;
  if(pct!=shown_pct){ shown_pct=pct; int n=BAR_W*pct/100; if(n>=6) gfx_round_rect(bx,by,n,6,3,0x4ADE80); }
  if(!strcmp(text,shown_text)) return;
  int k=0, same=0; for(;text[k] && k<63;k++){ if(k==same && shown_text[k]==text[k]) same++; shown_text[k]=text[k]; } shown_text[k]=0;
  if(same<12) kdbg("  [boot] %u ms: %s\n",ticks-t0,shown_text);         /* (not every number of a counter) */
  const struct font *f=font_find(FS_REGULAR,16); if(!f) return;
  int lh=ui_lineh(f), h=(int)gfx_h;                                      /* the background again under the old text, in the gradient's colours at that height */
  u32 a=BG_TOP, b=BG_BOT, c[2]; for(int i=0;i<2;i++){ int y=ty+i*lh; c[i]=0; for(int s=0;s<24;s+=8){ int p=(int)((a>>s)&255), q=(int)((b>>s)&255); c[i]|=(u32)(p+(q-p)*y/h)<<s; } }
  gfx_gradient(0,ty,(int)gfx_w,lh,c[0],c[1],0);
  ui_text(f,((int)gfx_w-ui_width(f,shown_text,k))/2,ty,shown_text,k,0xA5B4CB);
}
