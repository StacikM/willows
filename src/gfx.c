#include "kernel.h"
#include "font.h"
extern const unsigned char font8x16[128][16];
int gfx_ok; u32 gfx_w, gfx_h;
/* Drawing goes to a canvas (fb): the screen itself (scr), the frame being composed (bb), or a picture in memory (gfx_canvas) */
static u8 *fb, *scr, *bb; static u32 pitch, spitch, can_w, can_h;
/* front: what is on the screen, without the mouse pointer. Video memory is very slow to read, and a frame usually changes little of it:
   gfx_present compares with this copy and writes only what is new. front_ok: 0 after something was drawn straight onto the screen */
static u8 *front; static int front_ok;

/* ---- software mouse cursor ----
   With a front copy (the desktop) the pointer is mixed in whenever something is written to the screen, so it is never missing, and it moves
   while a frame is being composed. Before that it saves the pixels under it and hides itself while anything draws over it. */
static inline u32 blend(u32 d, u32 sc, int a);
#define CW 26
#define CH 32
#define CMAX 3                                    /* the largest size */
static int cur_en, cur_vis, cur_on=1, cur_x, cur_y, busy, cur_kind, cur_shown, cur_size=1; static volatile int mx, my, cur_lock;
#define CSW (CW*cur_size)
#define CSH (CH*cur_size)
#define HOT_X ((cur_kind? 8 : 1)*cur_size)
#define HOT_Y cur_size
static u32 under[CW*CH*CMAX*CMAX];
static u32 curbmp[2][CW*CH*CMAX*CMAX];            /* ARGB: vector cursors rendered once with 4x4 supersampling */
static int cursors_ready;                         /* the size they were made for */

/* shapes are defined in 1/8 pixel units */
static int in_rr(int x,int y,int rx,int ry,int rw,int rh,int rr){            /* rounded rect, all in 1/8 px */
  int cx=rx+rw/2, cy=ry+rh/2, dx=x>cx? x-cx : cx-x, dy=y>cy? y-cy : cy-y; dx-=rw/2-rr; dy-=rh/2-rr; if(dx<0) dx=0; if(dy<0) dy=0; return dx*dx+dy*dy<=rr*rr;
}
static int in_shape(int kind,int x,int y){
  if(kind==0){                                                               /* arrow: even-odd polygon */
    static const int P[7][2]={{8,8},{8,160},{42,128},{64,172},{85,163},{63,112},{108,112}};
    int in=0; for(int i=0,j=6;i<7;j=i++){ int xi=P[i][0],yi=P[i][1],xj=P[j][0],yj=P[j][1];
      if((yi>y)!=(yj>y) && x < (xj-xi)*(y-yi)/(yj-yi)+xi) in=!in; }
    return in;
  }
  return in_rr(x,y,48,8,28,90,14) || in_rr(x,y,24,72,104,80,24) || in_rr(x,y,75,64,26,52,13) || in_rr(x,y,99,72,26,52,13) || in_rr(x,y,121,84,24,42,12) || in_rr(x,y,22,92,40,48,18);   /* pointing hand */
}
static int shape_cov(int kind,int ox,int oy,int px,int py,int dilate){      /* coverage 0..16 of pixel (px,py) of the shape shifted by (ox,oy) 1/8px */
  int n=0;
  for(int a=0;a<4;a++) for(int b=0;b<4;b++){
    int sx=(px*8+a*2+1)/cur_size-ox, sy=(py*8+b*2+1)/cur_size-oy, hit=0;
    if(!dilate) hit=in_shape(kind,sx,sy);
    else for(int d=0; d<8 && !hit; d++){ static const int D[8][2]={{8,0},{-8,0},{0,8},{0,-8},{6,6},{-6,6},{6,-6},{-6,-6}}; hit=in_shape(kind,sx+D[d][0],sy+D[d][1]); }
    n+=hit;
  }
  return n;
}
static void over(u32 *p,u32 c,int a){                                        /* composite colour c with alpha a over ARGB *p */
  int da=*p>>24; if(!a) return; int ra=a+da*(255-a)/255; if(!ra) return;
  u32 dr=(*p>>16)&255, dg=(*p>>8)&255, db=*p&255, sr=(c>>16)&255, sg=(c>>8)&255, sb=c&255;
  u32 r=(sr*a+dr*da*(255-a)/255)/ra, g=(sg*a+dg*da*(255-a)/255)/ra, b=(sb*a+db*da*(255-a)/255)/ra;
  *p=((u32)ra<<24)|(r<<16)|(g<<8)|b;
}
static void make_cursors(void){
  if(cursors_ready==cur_size) return;
  for(int k=0;k<2;k++) for(int j=0;j<CSH;j++) for(int i=0;i<CSW;i++){
    u32 *p=&curbmp[k][j*CSW+i]; *p=0;
    over(p,0x000000,shape_cov(k,12,20,i,j,1)*70/16);                         /* soft shadow */
    over(p,0x000000,shape_cov(k,0,0,i,j,1)*255/16);                          /* outline */
    over(p,0xFFFFFF,shape_cov(k,0,0,i,j,0)*255/16);                          /* fill */
  }
  cursors_ready=cur_size;
}
static void rawput(int x,int y,u32 c){ if((u32)x<can_w && (u32)y<can_h) *(u32*)(fb+(u64)y*pitch+(u64)x*4)=c; }
static u32  rawget(int x,int y){ return ((u32)x<can_w && (u32)y<can_h)? *(u32*)(fb+(u64)y*pitch+(u64)x*4) : 0; }
/* front copy: write a part of it to the screen, with the pointer where it is over it */
static void put_rows(int x0,int y0,int x1,int y1){
  if(x0<0) x0=0; if(y0<0) y0=0; if(x1>(int)gfx_w) x1=gfx_w; if(y1>(int)gfx_h) y1=gfx_h; if(x0>=x1) return;
  for(int y=y0;y<y1;y++){
    const u32 *s=(const u32*)(front+(u64)y*spitch); u32 *d=(u32*)(scr+(u64)y*spitch); int cy=y-cur_y;
    if(!cur_vis || cy<0 || cy>=CSH || x1<=cur_x || x0>=cur_x+CSW){ memcpy(d+x0,s+x0,(u64)(x1-x0)*4); continue; }
    const u32 *b=curbmp[cur_shown]+cy*CSW;
    for(int x=x0;x<x1;x++){ u32 c=s[x]; int cx=x-cur_x; if(cx>=0 && cx<CSW){ int a=b[cx]>>24; if(a) c= a==255? b[cx]&0xFFFFFF : blend(c,b[cx]&0xFFFFFF,a); } d[x]=c; }
  }
}
static int cur_stale(void){ int want=cur_en&&cur_on; return want!=cur_vis || (want && (cur_x!=mx-HOT_X || cur_y!=my-HOT_Y || cur_shown!=cur_kind)); }
static void cur_apply(void){                                          /* bring the pointer on the screen up to date; also from the mouse's interrupt */
  while(cur_stale()){
    if(cur_lock) return;                                              /* (that interrupt came during an update, which looks again when it is done) */
    cur_lock=1; int was=cur_vis, ox=cur_x, oy=cur_y;
    cur_vis=cur_en&&cur_on; cur_shown=cur_kind; cur_x=mx-HOT_X; cur_y=my-HOT_Y; int nx=cur_x, ny=cur_y;
    if(was && cur_vis && nx<ox+CSW && ox<nx+CSW && ny<oy+CSH && oy<ny+CSH)      /* both places in one go: nothing flickers */
      put_rows(nx<ox? nx : ox,ny<oy? ny : oy,(nx>ox? nx : ox)+CSW,(ny>oy? ny : oy)+CSH);
    else { if(was) put_rows(ox,oy,ox+CSW,oy+CSH); if(cur_vis) put_rows(nx,ny,nx+CSW,ny+CSH); }
    __asm__ volatile("":::"memory"); cur_lock=0;
  }
}
static void cur_hide(void){
  if(!cur_vis || fb!=scr) return;
  for(int j=0;j<CSH;j++) for(int i=0;i<CSW;i++) rawput(cur_x+i,cur_y+j,under[j*CSW+i]);
  cur_vis=0;
}
static void cur_show(void){
  if(!cur_en||!cur_on||cur_vis||fb!=scr) return;
  cur_x=mx-HOT_X; cur_y=my-HOT_Y; cur_shown=cur_kind;
  for(int j=0;j<CSH;j++) for(int i=0;i<CSW;i++) under[j*CSW+i]=rawget(cur_x+i,cur_y+j);
  const u32 *bmp=curbmp[cur_kind];
  for(int j=0;j<CSH;j++) for(int i=0;i<CSW;i++){
    u32 c=bmp[j*CSW+i]; int a=c>>24; if(!a) continue;
    rawput(cur_x+i,cur_y+j, a==255? (c&0xFFFFFF) : blend(under[j*CSW+i],c&0xFFFFFF,a));
  }
  cur_vis=1;
}
static void front_leave(void){                                        /* something draws straight onto the screen: the pointer goes back to the old way */
  int on=cur_on; cur_on=0; cur_lock=0; cur_apply(); cur_on=on; front_ok=0;
}
static void begin(int x,int y,int w,int h){
  busy++; if(fb!=scr) return;
  if(front_ok) front_leave();
  if(cur_vis && x<cur_x+CSW && x+w>cur_x && y<cur_y+CSH && y+h>cur_y) cur_hide();
}
static void end(void){
  if(--busy==0 && cur_en && fb==scr){ if(cur_vis && (cur_x!=mx-HOT_X||cur_y!=my-HOT_Y)) cur_hide(); cur_show(); }
}
static void cur_redraw(void){ if(front_ok) cur_apply(); else if(cur_en && !busy){ cur_hide(); cur_show(); } }
void gfx_cursor_shape(int kind){                                      /* 0 arrow, 1 hand */
  kind= kind==1? 1 : 0; if(kind==cur_kind) return;
  cur_kind=kind; cur_redraw();
}
void gfx_cursor_size(int s){                                          /* 1 to CMAX times the normal size */
  if(s<1) s=1; if(s>CMAX) s=CMAX; if(s==cur_size) return;
  int en=cur_en; cur_en=0; if(front_ok) cur_apply(); else cur_hide();
  cur_size=s; if(en){ make_cursors(); cur_en=1; cur_redraw(); }
}
void gfx_cursor_enable(int x,int y){ if(!gfx_ok) return; make_cursors(); mx=x; my=y; cur_en=1; cur_redraw(); }
void gfx_cursor_move(int x,int y){ mx=x; my=y; if(cur_en) cur_redraw(); }
void gfx_cursor_show(int on){ cur_on=on; if(front_ok) cur_apply(); else if(!on) cur_hide(); else if(!busy) cur_show(); }

int gfx_init(struct mb_info *m){
  if(!(m->flags&(1<<12)) || m->fb_type!=1 || m->fb_bpp!=32) return 0;
  u64 a=m->fb_addr_lo|((u64)m->fb_addr_hi<<32);                          /* above 4 GB on some PCs with UEFI (a graphics card's big BAR) */
  scr=mm_map_dev(a,(u64)m->fb_pitch*m->fb_h,1); if(!scr) return 0;        /* video memory: write-combining */
  fb=scr; pitch=spitch=m->fb_pitch; can_w=gfx_w=m->fb_w; can_h=gfx_h=m->fb_h; gfx_ok=1;
  return 1;
}
/* Draw into a picture in memory instead (0xRRGGBB, w pixels per row) until gfx_canvas_end */
static struct { u8 *fb; u32 pitch, w, h; } can_prev;
void gfx_canvas(u32 *px,int w,int h){ busy++; can_prev.fb=fb; can_prev.pitch=pitch; can_prev.w=can_w; can_prev.h=can_h; fb=(u8*)px; pitch=(u32)w*4; can_w=(u32)w; can_h=(u32)h; }
void gfx_canvas_end(void){ fb=can_prev.fb; pitch=can_prev.pitch; can_w=can_prev.w; can_h=can_prev.h; busy--; }
/* Nothing is drawn right of x or below y until gfx_unlimit with what this gives back (a window's controls, some of which reach past its edge) */
u64 gfx_limit(int x,int y){ u64 was=(u64)can_h<<32|can_w; if(x<0) x=0; if(y<0) y=0; if((u32)x<can_w) can_w=(u32)x; if((u32)y<can_h) can_h=(u32)y; return was; }
void gfx_unlimit(u64 was){ can_w=(u32)was; can_h=(u32)(was>>32); }
/* from here on, the size of what is drawn on */
#define gfx_w can_w
#define gfx_h can_h
void gfx_pixel(int x,int y,u32 c){ begin(x,y,1,1); rawput(x,y,c); end(); }
u32 gfx_get(int x,int y){
  if(!front_ok && fb==scr && cur_vis && x>=cur_x && x<cur_x+CSW && y>=cur_y && y<cur_y+CSH) return under[(y-cur_y)*CSW+(x-cur_x)];
  return rawget(x,y);
}
void gfx_rect(int x,int y,int w,int h,u32 c){
  if(x<0){ w+=x; x=0; } if(y<0){ h+=y; y=0; }
  if(x+w>(int)gfx_w) w=gfx_w-x; if(y+h>(int)gfx_h) h=gfx_h-y;
  if(w<=0||h<=0) return;
  begin(x,y,w,h);
  for(int j=0;j<h;j++){ u32 *p=(u32*)(fb+(u64)(y+j)*pitch)+x; for(int i=0;i<w;i++) p[i]=c; }
  end();
}
static void glyph(int x,int y,char ch,u32 fg,u32 bg,int opaque){
  const unsigned char *g=font8x16[(u8)ch&0x7F];
  for(int j=0;j<16;j++) for(int i=0;i<8;i++){
    if(g[j]&(0x80>>i)) rawput(x+i,y+j,fg); else if(opaque) rawput(x+i,y+j,bg);
  }
}
void gfx_char(int x,int y,char ch,u32 fg,u32 bg,int opaque){ begin(x,y,8,16); glyph(x,y,ch,fg,bg,opaque); end(); }
void gfx_text(int x,int y,const char *s,int n,u32 fg,u32 bg,int opaque){
  int len=0; while(len<n&&s[len]) len++;
  begin(x,y,len*8,16); for(int i=0;i<len;i++) glyph(x+i*8,y,s[i],fg,bg,opaque); end();
}
void gfx_scroll_up(int px,u32 bg){
  begin(0,0,gfx_w,gfx_h);
  memmove(fb,fb+(u64)px*pitch,(u64)(gfx_h-px)*pitch);
  for(u32 j=gfx_h-px;j<gfx_h;j++){ u32 *p=(u32*)(fb+(u64)j*pitch); for(u32 i=0;i<gfx_w;i++) p[i]=bg; }
  end();
}

/* a kernel panic draws straight onto the visible screen: leave any half-drawn off-screen frame and stop drawing the mouse cursor */
#undef gfx_w
#undef gfx_h
void gfx_panic_mode(void){
  if(!scr) return;
  fb=scr; pitch=spitch; can_w=gfx_w; can_h=gfx_h; cur_en=0; busy=0;
  if(front_ok) front_leave();
}
/* Draw a whole frame off-screen, then bring what is new in it onto the display in one go (no flicker). */
int gfx_offscreen_begin(void){
  if(!bb) bb=kmalloc((u64)spitch*gfx_h,4096);
  if(bb && !front) front=kmalloc((u64)spitch*gfx_h,4096);
  if(!bb || !front) return 0;
  if(!front_ok) cur_hide();
  busy++; fb=bb; return 1;
}
void gfx_present(void){
  if(!bb||fb!=bb) return;
  cur_lock=1;                                                            /* the mouse's interrupt only notes where the pointer is now */
  int n=(int)(gfx_w+1)/2;                                                  /* in pairs of pixels (a row is at least that long) */
  for(u32 y=0;y<gfx_h;y++){
    const u64 *a=(const u64*)(bb+(u64)y*spitch); u64 *b=(u64*)(front+(u64)y*spitch); int l=0, r=n;
    if(front_ok){ while(l<n && a[l]==b[l]) l++; if(l==n) continue; while(a[r-1]==b[r-1]) r--; }
    memcpy(b+l,a+l,(u64)(r-l)*8); put_rows(l*2,(int)y,r*2,(int)y+1);
  }
  fb=scr; front_ok=1; busy--; __asm__ volatile("":::"memory"); cur_lock=0;
  cur_apply();
}
#define gfx_w can_w
#define gfx_h can_h

void gfx_blit(int x,int y,int w,int h,const u32 *src){
  begin(x,y,w,h);
  for(int j=0;j<h;j++){ int yy=y+j; if(yy<0||yy>=(int)gfx_h) continue;
    int x0=x<0?0:x, x1=x+w>(int)gfx_w?(int)gfx_w:x+w; if(x1>x0) memcpy(fb+(u64)yy*pitch+(u64)x0*4,src+(u64)j*w+(x0-x),(u64)(x1-x0)*4); }
  end();
}

/* ---- text ---- */
int text_sharp=1;
static int utf8(const char *s, int n, u32 *cp){                    /* decode one code point; returns bytes used */
  u8 c=(u8)s[0];
  if(c<0x80){ *cp=c; return 1; }
  if((c&0xE0)==0xC0 && n>=2){ *cp=((c&0x1F)<<6)|(s[1]&0x3F); return 2; }
  if((c&0xF0)==0xE0 && n>=3){ *cp=((c&0x0F)<<12)|((s[1]&0x3F)<<6)|(s[2]&0x3F); return 3; }
  if((c&0xF8)==0xF0 && n>=4){ *cp=0xFFFD; return 4; }
  *cp=c; return 1;                                                    /* Latin-1 byte or stray byte */
}
static const struct fglyph *glyph_of(const struct font *f, u32 cp){
  int lo=0, hi=f->nglyph-1;
  while(lo<=hi){ int mid=(lo+hi)/2; u32 c=f->g[mid].cp; if(c==cp) return &f->g[mid]; if(c<cp) lo=mid+1; else hi=mid-1; }
  if(cp!='?') return glyph_of(f,'?');
  return NULL;
}
int ui_lineh(const struct font *f){ return f->lineh; }
int ui_ascent(const struct font *f){ return f->ascent; }
int ui_width(const struct font *f, const char *s, int n){
  if(f->nglyph==0){ int w=0; for(int i=0;i<n&&s[i];i++){ u32 cp; i+=utf8(s+i,n-i,&cp)-1; w+=8*f->scale; } return w+(f->bold? 1:0); }
  int x16=0;
  for(int i=0;i<n&&s[i];){ u32 cp; i+=utf8(s+i,n-i,&cp); const struct fglyph *g=glyph_of(f,cp); if(g) x16+=g->adv16; }
  return (x16+8)>>4;
}
static inline u32 blend(u32 d, u32 sc, int a){                      /* a: 0..255 */
  u32 dr=(d>>16)&255, dg=(d>>8)&255, db=d&255, sr=(sc>>16)&255, sg=(sc>>8)&255, sb=sc&255;
  return (((sr*a+dr*(255-a))/255)<<16)|(((sg*a+dg*(255-a))/255)<<8)|((sb*a+db*(255-a))/255);
}
void ui_text_to(const struct font *f, u32 *dst, int stride, int dw, int dh, int x, int y, const char *s, int n, u32 fg){
  if(f->nglyph==0){                                                   /* scaled 8x16 bitmap font */
    int sc=f->scale, pen=x;
    for(int i=0;i<n&&s[i];){
      u32 cp; i+=utf8(s+i,n-i,&cp); if(cp>127||cp<32) cp= cp==0xA0? ' ' : '?';
      const unsigned char *g=font8x16[cp];
      for(int pass=0; pass<=f->bold; pass++)
        for(int j=0;j<16;j++) for(int b=0;b<8;b++) if(g[j]&(0x80>>b))
          for(int dy=0;dy<sc;dy++) for(int dx=0;dx<sc;dx++){
            int px=pen+b*sc+dx+pass, py=y+j*sc+dy+(sc==1?1:0);
            if((u32)px<(u32)dw && (u32)py<(u32)dh) dst[(u64)py*stride+px]=fg;
          }
      pen+=8*sc;
    }
    return;
  }
  /* Sharp: each colour stripe of a pixel gets its own coverage, and a letter can start at any stripe, which triples the resolution across.
     The coverage is spread over the neighbouring stripes (FreeType's default filter), or the edges would look coloured. Soft: whole
     pixels only, all three colours alike. */
  int x16=x*16, sharp=text_sharp; u8 row[3+255+6];
  for(int i=0;i<n&&s[i];){
    u32 cp; i+=utf8(s+i,n-i,&cp); const struct fglyph *g=glyph_of(f,cp); if(!g) continue;
    int s3= (sharp? (x16*3+8)>>4 : ((x16+8)>>4)*3)+g->xoff, w=g->w, gy=y+f->ascent+g->yoff; x16+=g->adv16; if(!w) continue;
    int p0=s3-2, p1=s3+w+1; p0= p0>=0? p0/3 : -((2-p0)/3); p1= p1>=0? p1/3 : -1;                  /* the pixels it touches */
    if(p0<0) p0=0; if(p1>=dw) p1=dw-1; if(p0>p1) continue;
    for(int j=0;j<g->h;j++){
      int py=gy+j; if((u32)py>=(u32)dh) continue;
      const u8 *b=f->bits+g->off; u32 at=(u32)j*(u32)w; memset(row,0,3); for(int k=0;k<w;k++,at++) row[3+k]=(u8)(((b[at>>1]>>((at&1)*4))&15)*17); memset(row+3+w,0,6);
      u32 *d=&dst[(u64)py*stride+p0];
      for(int p=p0;p<=p1;p++,d++){
        int a[3];
        #define AT(q) (((u32)((q)+3)<(u32)(w+6))? row[(q)+3] : 0)
        if(sharp) for(int c=0;c<3;c++){ int q=p*3+c-s3; a[c]=font_ink[(8*(AT(q-2)+AT(q+2))+77*(AT(q-1)+AT(q+1))+86*AT(q))>>8]; }
        else { int q=p*3-s3; a[0]=a[1]=a[2]=font_ink[(AT(q)+AT(q+1)+AT(q+2))/3]; }
        #undef AT
        if(!(a[0]|a[1]|a[2])) continue;
        if((a[0]&a[1]&a[2])==255){ *d=fg; continue; }
        u32 o=*d; int r=(o>>16)&255, gr=(o>>8)&255, bl=o&255;
        *d=((u32)((((fg>>16)&255)*a[0]+r*(255-a[0]))/255)<<16)|((u32)((((fg>>8)&255)*a[1]+gr*(255-a[1]))/255)<<8)|(u32)(((fg&255)*a[2]+bl*(255-a[2]))/255);
      }
    }
  }
}
void ui_text(const struct font *f, int x, int y, const char *s, int n, u32 fg){
  int w=ui_width(f,s,n); if(w<=0) return;
  begin(x,y,w+2,f->lineh+2);
  ui_text_to(f,(u32*)fb,pitch/4,gfx_w,gfx_h,x,y,s,n,fg);
  end();
}

/* ---- shapes ---- */
void gfx_rect_alpha(int x,int y,int w,int h,u32 c,int a){
  if(x<0){ w+=x; x=0; } if(y<0){ h+=y; y=0; } if(x+w>(int)gfx_w) w=gfx_w-x; if(y+h>(int)gfx_h) h=gfx_h-y; if(w<=0||h<=0) return;
  begin(x,y,w,h);
  for(int j=0;j<h;j++){ u32 *p=(u32*)(fb+(u64)(y+j)*pitch)+x; for(int i=0;i<w;i++) p[i]=blend(p[i],c,a); }
  end();
}
void gfx_gradient(int x,int y,int w,int h,u32 c0,u32 c1,int horiz){
  if(w<=0||h<=0) return;
  int steps=horiz? w : h;
  for(int k=0;k<steps;k++){
    int r=(int)((c0>>16)&255)+((int)((c1>>16)&255)-(int)((c0>>16)&255))*k/(steps>1?steps-1:1);
    int g=(int)((c0>>8)&255)+((int)((c1>>8)&255)-(int)((c0>>8)&255))*k/(steps>1?steps-1:1);
    int b=(int)(c0&255)+((int)(c1&255)-(int)(c0&255))*k/(steps>1?steps-1:1);
    u32 c=((u32)r<<16)|((u32)g<<8)|(u32)b;
    if(horiz) gfx_rect(x+k,y,1,h,c); else gfx_rect(x,y+k,w,1,c);
  }
}
static int isqrt(int v){ int r=0; while((r+1)*(r+1)<=v) r++; return r; }
static int isqrt64(u64 v){ u64 r=0, b=1ull<<62; while(b>v) b>>=2; while(b){ if(v>=r+b){ v-=r+b; r=(r>>1)+b; } else r>>=1; b>>=2; } return (int)r; }
/* coverage (0..255) of pixel (i,j) of an r x r corner block (centre at (r,r)) by the circle of radius r: 4x4 supersampling */
static int corner_cov(int r, int i, int j){
  int n=0, R=r*8;
  for(int a=0;a<4;a++) for(int b=0;b<4;b++){ int px=i*8+a*2+1, py=j*8+b*2+1, dx=R-px, dy=R-py; if(dx*dx+dy*dy<=R*R) n++; }
  return n*255/16;
}
void gfx_round_rect(int x,int y,int w,int h,int r,u32 c){
  if(w<=0||h<=0) return;
  if(r*2>h) r=h/2; if(r*2>w) r=w/2;
  if(r<=0){ gfx_rect(x,y,w,h,c); return; }
  gfx_rect(x,y+r,w,h-2*r,c); gfx_rect(x+r,y,w-2*r,r,c); gfx_rect(x+r,y+h-r,w-2*r,r,c);
  begin(x,y,w,h);
  for(int j=0;j<r;j++) for(int i=0;i<r;i++){
    int a=corner_cov(r,i,j); if(!a) continue;
    int px[4]={x+i, x+w-1-i, x+i, x+w-1-i}, py[4]={y+j, y+j, y+h-1-j, y+h-1-j};
    for(int k=0;k<4;k++) if((u32)px[k]<gfx_w && (u32)py[k]<gfx_h){ u32 *d=(u32*)(fb+(u64)py[k]*pitch)+px[k]; *d= a==255? c : blend(*d,c,a); }
  }
  end();
}
/* shape coverage of pixel (px,py) in a w x h rounded rectangle of radius r (255 inside, 0 outside, partial on the corner edges) */
static int rr_cov(int px,int py,int w,int h,int r){
  int i= px<r? px : px>=w-r? w-1-px : -1, j= py<r? py : py>=h-r? h-1-py : -1;
  return (i<0||j<0)? 255 : corner_cov(r,i,j);
}
void gfx_round_rect_alpha(int x,int y,int w,int h,int r,u32 c,int a){            /* translucent rounded rectangle */
  if(w<=0||h<=0||a<=0) return; if(r*2>h) r=h/2; if(r*2>w) r=w/2;
  begin(x,y,w,h);
  for(int j=0;j<h;j++){ int yy=y+j; if((u32)yy>=gfx_h) continue; u32 *d=(u32*)(fb+(u64)yy*pitch);
    for(int i=0;i<w;i++){ int xx=x+i; if((u32)xx>=gfx_w) continue; int cv=rr_cov(i,j,w,h,r); if(!cv) continue; d[xx]=blend(d[xx],c,a*cv/255); } }
  end();
}
/* Frosted glass: the matching part of a blurred copy of the screen background (bg, full-screen, stride bgs), tinted, inside a
   rounded rectangle with smooth corners. The desktop's panels (dock, Start menu) use it over a blurred wallpaper. */
void gfx_glass(int x,int y,int w,int h,int r,const u32 *bg,int bgs,u32 tint,int ta){
  if(w<=0||h<=0) return; if(r*2>h) r=h/2; if(r*2>w) r=w/2;
  begin(x,y,w,h);
  for(int j=0;j<h;j++){ int yy=y+j; if((u32)yy>=gfx_h) continue; u32 *d=(u32*)(fb+(u64)yy*pitch); const u32 *s=bg+(u64)yy*bgs;
    for(int i=0;i<w;i++){ int xx=x+i; if((u32)xx>=gfx_w) continue; int cv=rr_cov(i,j,w,h,r); if(!cv) continue;
      u32 g=blend(s[xx],tint,ta); d[xx]= cv==255? g : blend(d[xx],g,cv); } }
  end();
}
/* A soft drop shadow around a rounded rectangle: alpha falls off smoothly (quadratically) over `spread` pixels outside the shape,
   shifted down by `dy`. Only the band around the shape is touched (the window covers the rest). */
void gfx_shadow(int x,int y,int w,int h,int r,int spread,int maxa,int dy){
  if(w<=0||h<=0||spread<=0) return; if(spread>48) spread=48; if(r*2>h) r=h/2; if(r*2>w) r=w/2; if(r>16) r=16;
  static u8 sqt[64*64*2+1]; static int sqt_ok;                                   /* isqrt for every squared distance that can occur */
  if(!sqt_ok){ sqt_ok=1; for(int v=0,s=0;v<=64*64*2;v++){ while((s+1)*(s+1)<=v) s++; sqt[v]=(u8)s; } }
  static u8 lut[48*48*2+1]; static int lut_s=-1, lut_a=-1; int lmax=2*spread*spread;
  if(lut_s!=spread || lut_a!=maxa){ lut_s=spread; lut_a=maxa;                     /* alpha by squared distance */
    for(int d2=0;d2<=lmax;d2++){ int d=isqrt(d2*16)/4; int t= d>=spread? 0 : (spread-d); lut[d2]=(u8)(maxa*t*t/(spread*spread)); } }
  int wy=y; y+=dy; int X0=x-spread, Y0=y-spread, X1=x+w+spread, Y1=y+h+spread;   /* the shadow's shape is the window's, moved down by dy */
  int ix0=x+r, iy0=y+r, ix1=x+w-1-r, iy1=y+h-1-r;                               /* the inner rectangle the rounded shape is grown from */
  begin(X0,Y0,X1-X0,Y1-Y0);
  for(int yy=Y0;yy<Y1;yy++){ if((u32)yy>=gfx_h) continue; u32 *d=(u32*)(fb+(u64)yy*pitch);
    int dyy= yy<iy0? iy0-yy : yy>iy1? yy-iy1 : 0;
    int covered= yy>=wy+r && yy<wy+h-r;                                          /* rows where the window itself hides the middle */
    for(int xx=X0;xx<X1;xx++){
      if(covered && xx>=x && xx<x+w){ xx=x+w-1; continue; }                     /* (skip what the window covers) */
      if((u32)xx>=gfx_w) continue;
      int dxx= xx<ix0? ix0-xx : xx>ix1? xx-ix1 : 0; int d2=dxx*dxx+dyy*dyy;      /* distance to the inner rectangle; within r: inside the shape */
      int a;
      if(d2<=r*r) a=maxa;                                                        /* under the shape (the strip below the window): full shadow */
      else { if(d2>64*64*2) continue; int e=sqt[d2]-r; int e2=e*e; if(e2>lmax) continue; a=lut[e2]; }
      if(a) d[xx]=blend(d[xx],0,a);
    }
  }
  end();
}
/* coverage of the rounded-rect shape at corner pixel offsets, for rounding an already-drawn window */
int gfx_corner_cov(int r,int i,int j){ return corner_cov(r,i,j); }
u32 gfx_blend(u32 d,u32 s,int a){ return blend(d,s,a); }
u32 gfx_raw_get(int x,int y){ return rawget(x,y); }
void gfx_raw_put(int x,int y,u32 c){ begin(x,y,1,1); rawput(x,y,c); end(); }
/* anti-aliased line segment; thick16 = thickness in 1/16 pixel */
void gfx_line_aa(int x0,int y0,int x1,int y1,int thick16,u32 c){
  int m=thick16/32+2, minx=(x0<x1?x0:x1)-m, maxx=(x0>x1?x0:x1)+m, miny=(y0<y1?y0:y1)-m, maxy=(y0>y1?y0:y1)+m;
  i64 ax=x0*16+8, ay=y0*16+8, bx=x1*16+8, by=y1*16+8, vx=bx-ax, vy=by-ay, len2=vx*vx+vy*vy; if(!len2) len2=1;
  begin(minx,miny,maxx-minx+1,maxy-miny+1);
  for(int y=miny;y<=maxy;y++) for(int x=minx;x<=maxx;x++){
    i64 px=x*16+8, py=y*16+8, t=((px-ax)*vx+(py-ay)*vy)*256/len2; if(t<0) t=0; if(t>256) t=256;
    i64 cx=ax+vx*t/256, cy=ay+vy*t/256, dx=px-cx, dy=py-cy; int d=isqrt64((u64)(dx*dx+dy*dy));
    int cov=(thick16/2 - d + 8)*255/16; if(cov<=0) continue; if(cov>255) cov=255;
    if((u32)x>=gfx_w||(u32)y>=gfx_h) continue; u32 *dd=(u32*)(fb+(u64)y*pitch)+x; *dd=blend(*dd,c,cov);
  }
  end();
}

/* like gfx_blit_stride, but the source's top byte is its alpha (premultiplied colour, as Windows' 32-bit DIBs): see-through
   corners and shadows of popup windows (menus) show what is behind them */
void gfx_blit_alpha(int x,int y,int w,int h,const u32 *src,int stride){
  begin(x,y,w,h);
  for(int j=0;j<h;j++){ int yy=y+j; if(yy<0||yy>=(int)gfx_h) continue; u32 *d=(u32*)(fb+(u64)yy*pitch); const u32 *s=src+(u64)j*stride;
    for(int i=0;i<w;i++){ int xx=x+i; if(xx<0||xx>=(int)gfx_w) continue; u32 p=s[i], a=p>>24;
      if(a==255){ d[xx]=p&0xFFFFFF; continue; } if(!a) continue;
      u32 q=d[xx], ia=255-a;
      u32 r=((p>>16)&255)+(((q>>16)&255)*ia)/255, g=((p>>8)&255)+(((q>>8)&255)*ia)/255, b=(p&255)+((q&255)*ia)/255;
      d[xx]=((r>255?255:r)<<16)|((g>255?255:g)<<8)|(b>255?255:b); } }
  end();
}
void gfx_blit_stride(int x,int y,int w,int h,const u32 *src,int stride){
  begin(x,y,w,h);
  for(int j=0;j<h;j++){ int yy=y+j; if(yy<0||yy>=(int)gfx_h) continue;
    int x0=x<0?0:x, x1=x+w>(int)gfx_w?(int)gfx_w:x+w; if(x1>x0) memcpy(fb+(u64)yy*pitch+(u64)x0*4,src+(u64)j*stride+(x0-x),(u64)(x1-x0)*4); }
  end();
}
