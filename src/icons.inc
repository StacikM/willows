/* Icons (part of wm.c): the icons programs carry in their resources, load from files or build themselves (HICON), and the ones Willows
   shows for programs in the dock, the title bars, the Start menu and on the desktop. The files are read by src/rust/src/shell.rs. */
#define IC_BASE 0x70000ull                                                 /* handles; clear of the windows (0x10000), kernel objects, mappings and pipes */
#define MAXICON 2048
struct icon {
  u8 used, shared, sys; int owner, w, h; u32 *px;                            /* px: 0xAARRGGBB, colours not multiplied by alpha (as Windows' icons); sys: one of Windows' own */
  u64 mod, name; int want;                                                 /* a shared icon (LoadIcon) is loaded once: what it was asked by */
  u32 *small[2]; int sn[2];                                                /* ready to draw at the last two sizes asked for (premultiplied) */
};
static struct icon icons[MAXICON];
static struct icon *icon_get(u64 h){ if(h<IC_BASE || ((h-IC_BASE)&3)) return 0; u64 i=(h-IC_BASE)>>2; return i<MAXICON && icons[i].used? &icons[i] : 0; }
static void icon_drop(struct icon *c){ heap_free(c->px); heap_free(c->small[0]); heap_free(c->small[1]); memset(c,0,sizeof *c); }
static u64 icon_new(u32 *px,int w,int h){                                    /* takes over px */
  if(px) for(int i=0;i<MAXICON;i++) if(!icons[i].used){ struct icon *c=&icons[i]; memset(c,0,sizeof *c); c->used=1; c->owner=cur->pid; c->w=w; c->h=h; c->px=px; return IC_BASE+(u64)i*4; }
  heap_free(px); win32_set_last_error(8); return 0;
}
static void icon_cleanup(int pid){ for(int i=0;i<MAXICON;i++) if(icons[i].used && icons[i].owner==pid && !icons[i].sys) icon_drop(&icons[i]); }

/* another size: every new dot is the average of what it covers. straight: the result keeps full colours, else multiplied by alpha for gfx_blit_alpha */
static void icon_scale(const u32 *s,int sw,int sh,u32 *d,int dw,int dh,int straight){
  for(int y=0;y<dh;y++){ i64 y0=(i64)y*sh*256/dh, y1=(i64)(y+1)*sh*256/dh; if(y1<=y0) y1=y0+1;
    for(int x=0;x<dw;x++){ i64 x0=(i64)x*sw*256/dw, x1=(i64)(x+1)*sw*256/dw; if(x1<=x0) x1=x0+1;
      u64 a=0, r=0, g=0, b=0, all=(u64)(x1-x0)*(u64)(y1-y0);
      for(i64 j=y0>>8;j<=(y1-1)>>8;j++){ i64 hy=(y1<(j+1)*256? y1 : (j+1)*256)-(y0>j*256? y0 : j*256);
        for(i64 i=x0>>8;i<=(x1-1)>>8;i++){ u64 wt=(u64)(hy*((x1<(i+1)*256? x1 : (i+1)*256)-(x0>i*256? x0 : i*256))); u32 p=s[j*sw+i]; u64 pa=(p>>24)*wt;
          a+=pa; r+=((p>>16)&255)*pa; g+=((p>>8)&255)*pa; b+=(p&255)*pa; } }
      u64 by= straight? (a? a : 1) : all*255; u32 al=(u32)((a+all/2)/all);
      d[y*dw+x]=al<<24|(u32)((r+by/2)/by)<<16|(u32)((g+by/2)/by)<<8|(u32)((b+by/2)/by); } }
}
static u32 *icon_pixels(const u8 *p,u32 n,int *w,int *h){                     /* an RT_ICON: a PNG or a bitmap */
  if(n>8 && !memcmp(p,"\x89PNG",4)){ u32 *px=png_mem(p,n,w,h); if(px && (*w>1024 || *h>1024)){ heap_free(px); return 0; } return px; }
  u32 *px=heap_alloc(256*256*4); if(!px) return 0; u32 r=icon_decode(p,n,px,256*256); if(!r){ heap_free(px); return 0; } *w=(int)(r&0xFFFF); *h=(int)(r>>16); return px;
}
static u64 icon_from_bits(const u8 *p,u32 n,int cx,int cy){                   /* cx, cy: the size wanted, 0 = as it is */
  int w=0,h=0; u32 *px= p? icon_pixels(p,n,&w,&h) : 0; if(!px) return 0; if(cx<=0) cx=w; if(cy<=0) cy=h; if(cx>1024) cx=1024; if(cy>1024) cy=1024;
  u32 *q=heap_alloc((u64)cx*cy*4); if(q){ if(cx==w && cy==h) memcpy(q,px,(u64)w*h*4); else icon_scale(px,w,h,q,cx,cy,1); }
  heap_free(px); return icon_new(q,cx,cy);
}
static const u32 *icon_at(struct icon *c,int sz){                            /* ready to draw */
  for(int k=0;k<2;k++) if(c->small[k] && c->sn[k]==sz) return c->small[k];
  u32 *q=heap_alloc((u64)sz*sz*4); if(!q) return 0; icon_scale(c->px,c->w,c->h,q,sz,sz,0);
  heap_free(c->small[1]); c->small[1]=c->small[0]; c->sn[1]=c->sn[0]; c->small[0]=q; c->sn[0]=sz; return q;
}
static const u32 *icon_ready(u64 h,int sz){ struct icon *c=icon_get(h); return c? icon_at(c,sz) : 0; }

/* the picture of a STATIC control (STM_SETIMAGE): an icon or a bitmap */
static void static_image(struct wnd *w,int x,int y){
  struct gobj *o=go_get(w->extra[0]); if(o && o->type==GT_BITMAP && o->pix){ if(o->dib) dib_sync(o); gfx_blit_stride(x,y,o->w<w->w? o->w : w->w,o->h<w->h? o->h : w->h,o->pix,o->w); return; }
  int s=w->w<w->h? w->w : w->h; const u32 *px= s>0? icon_ready(w->extra[0],s) : 0; if(px) gfx_blit_alpha(x,y,s,s,px,s);
}
static void static_fit(struct wnd *w){                                       /* the control takes the size of its bitmap, unless it asks for the opposite (SS_REALSIZECONTROL, SS_CENTERIMAGE) */
  struct gobj *o=go_get(w->extra[0]); if(o && o->type==GT_BITMAP && !(w->style&0x240) && (w->style&0x1F)==0xE){ w->w=o->w; w->h=o->h; }
}

/* ---- the icons of files ---- */
/* A huge program (PhotoCraft has 450 MB) is not read for its icon, only its resources are: a small program file is made of its headers and that
   one section, put right behind them. The last one is kept; good until the next call. */
static int big_exe(struct ramfile *f,const u8 **p,u64 *n){
  static struct { char name[FS_PATH]; u64 size, time; u8 *b; u64 n; } k; static u8 h[4096]; u64 time=fs_mtime(f);
  if(k.b && k.size==f->size && k.time==time && !strcmp(k.name,f->name)){ *p=k.b; *n=k.n; return 1; }
  if(fs_peek(f,0,h,sizeof h) || h[0]!='M' || h[1]!='Z') return 0;
  u32 pe=*(const u32*)(h+0x3C); if(pe>2048 || memcmp(h+pe,"PE\0\0",4)) return 0;
  u32 cnt=*(const u16*)(h+pe+6), sec=pe+24+*(const u16*)(h+pe+20), dir=pe+24+(*(const u16*)(h+pe+24)==0x20B? 112 : 96)+16; if(dir+8>sizeof h) return 0;
  u32 rva=*(const u32*)(h+dir); if(!rva) return 0;
  for(u32 i=0;i<cnt && sec+40<=sizeof h;i++,sec+=40){ u32 va=*(const u32*)(h+sec+12), raw=*(const u32*)(h+sec+16), at=*(const u32*)(h+sec+20);
    if(rva<va || rva-va>=raw) continue;
    u8 *b= raw<=16u<<20? heap_alloc(sizeof h+(u64)raw) : 0; if(!b) return 0;
    if(fs_peek(f,at,b+sizeof h,raw)){ heap_free(b); return 0; }
    *(u32*)(h+sec+20)=sizeof h; memcpy(b,h,sizeof h);
    heap_free(k.b); cpy(k.name,f->name,sizeof k.name); k.size=f->size; k.time=time; *p=k.b=b; *n=k.n=sizeof h+(u64)raw; return 1; }
  return 0;
}
static int file_bytes(const char *path,const u8 **p,u64 *n){                 /* a program's file, or a built-in program by its name */
  struct ramfile *f=fs_find(path);
  if(f && !f->isdir){ if(!f->data && f->size>16u<<20) return big_exe(f,p,n); if(!fs_load(f) || !f->data) return 0; *p=f->data; *n=f->size; return 1; }
  const char *l=path; for(const char *q=path;*q;q++) if(*q=='/'||*q=='\\') l=q+1; *p=app_data(l,n); return *p!=0;
}
static const u32 *file_icon(const char *path,int index,int sz){              /* ready to draw, 0: it has none */
  static struct { char path[FS_PATH+4]; int index, sz, gen; u64 size, time; u32 *px; } keep[96]; static int next;
  if(!path || !path[0]) return 0; int slot=-1; struct ramfile *f=0; u64 size=0, time=0; int looked=0;
  for(int i=0;i<96;i++) if(keep[i].sz==sz && keep[i].index==index && !stricmp(keep[i].path,path)){
    if(keep[i].gen==fs_gen) return keep[i].px;
    f=fs_find(path); if(f){ size=f->size; time=f->mtime; } looked=1;
    if(size==keep[i].size && time==keep[i].time){ keep[i].gen=fs_gen; return keep[i].px; }
    slot=i; break; }
  if(!looked && (f=fs_find(path))){ size=f->size; time=f->mtime; }
  const u8 *p; u64 n; u32 bn=0; u32 *px=0;
  if(file_bytes(path,&p,&n)){ const u8 *b=icon_in_file(p,n,index,(u32)sz,&bn); if(!b && index) b=icon_in_file(p,n,0,(u32)sz,&bn);
    int w,h; u32 *s= b? icon_pixels(b,bn,&w,&h) : 0; if(s && (px=heap_alloc((u64)sz*sz*4))) icon_scale(s,w,h,px,sz,sz,0); heap_free(s); }
  if(slot<0){ slot=next; next=(next+1)%96; } heap_free(keep[slot].px); cpy(keep[slot].path,path,sizeof keep[slot].path);
  keep[slot].index=index; keep[slot].sz=sz; keep[slot].gen=fs_gen; keep[slot].size=size; keep[slot].time=time; keep[slot].px=px; return px;
}
/* the program's own icon for a window: what it set (WM_SETICON), its class's; 0: then the program file's is shown */
static const u32 *window_icon(struct wnd *w,int sz){
  u64 h[3]={ sz>20? w->icon_b : w->icon_s, sz>20? w->icon_s : w->icon_b, 0 };
  for(int i=0;i<MAXCLS;i++) if(classes[i].used && classes[i].owner==(int)w->owner && !stricmp(classes[i].name,w->cls)){ h[2]=classes[i].icon; break; }
  for(int k=0;k<3;k++){ struct icon *c=icon_get(h[k]); if(c && !c->sys) return icon_at(c,sz); }       /* (Windows' plain "program" icon says nothing: the file's own is better) */
  return 0;
}

/* ---- Windows' own icons (LoadIcon(0, IDI_...)), drawn ---- */
static void sys_draw(int s,int h,const char *k,u32 c1,u32 c2,int v){          /* 0 program, 1 stop, 2 question, 3 warning, 4 information, 6 shield */
  (void)h;(void)k;(void)c1;(void)c2;
  #define S(n) ((n)*s/32)
  if(v==0 || v==5){ gfx_round_rect(S(2),S(4),S(28),S(24),S(4),0x64748B); gfx_round_rect(S(3),S(5),S(26),S(22),S(3),0xF1F5F9); gfx_round_rect(S(3),S(5),S(26),S(6),S(3),0x3B82F6); gfx_rect(S(3),S(9),S(26),S(2),0x3B82F6); return; }
  if(v==3) for(int i=0;i<S(26);i++) gfx_rect(S(16)-i*S(15)/S(26),S(3)+i,2*i*S(15)/S(26)+1,1,0xF5B301);
  else if(v==6){ gfx_round_rect(S(5),S(3),S(22),S(16),S(3),0x2563EB); for(int i=0;i<S(14);i++) gfx_rect(S(5)+i*S(11)/S(14),S(15)+i,S(22)-2*i*S(11)/S(14),1,0x2563EB); gfx_line_aa(S(11),S(14),S(15),S(18),S(48),0xFFFFFF); gfx_line_aa(S(15),S(18),S(21),S(10),S(48),0xFFFFFF); return; }
  else gfx_round_rect(S(2),S(2),S(28),S(28),S(14),v==1? 0xDC2626 : 0x2563EB);
  u32 c= v==3? 0x1F2937 : 0xFFFFFF; int cx=S(16);
  if(v==1){ gfx_line_aa(S(11),S(11),S(21),S(21),S(56),c); gfx_line_aa(S(21),S(11),S(11),S(21),S(56),c); }
  else if(v==3){ gfx_round_rect(cx-S(3)/2,S(11),S(3),S(9),S(1),c); gfx_round_rect(cx-S(3)/2,S(22),S(3),S(3),S(3)/2,c); }
  else if(v==4){ gfx_round_rect(cx-S(3)/2,S(8),S(3),S(3),S(3)/2,c); gfx_round_rect(cx-S(3)/2,S(13),S(3),S(11),S(1),c); }
  else { arc(cx,S(12),S(5),-1024,1500,S(48),c); gfx_line_aa(S(19),S(16),cx,S(20),S(48),c); gfx_round_rect(cx-S(3)/2,S(23),S(3),S(3),S(3)/2,c); }
  #undef S
}
static u64 icon_from_ready(const u32 *p,int sz){                             /* one Willows drew: back to full colours */
  u32 *q= p? heap_alloc((u64)sz*sz*4) : 0; if(!q) return 0;
  for(int i=0;i<sz*sz;i++){ u32 a=p[i]>>24, o=a<<24; if(a) for(int s=0;s<24;s+=8){ u32 v=((p[i]>>s)&255)*255/a; o|=(v>255? 255 : v)<<s; } q[i]=o; }
  return icon_new(q,sz,sz);
}
static u64 sys_icon(u64 id,int sz){
  static const u8 map[8]={0,1,2,3,4,5,6,0}; if(id<32512 || id>32518) return 0; int v=map[id-32512]; if(sz<=0) sz=32; if(sz>256) sz=256;
  for(int i=0;i<MAXICON;i++) if(icons[i].used && icons[i].sys && icons[i].name==id && icons[i].want==sz) return IC_BASE+(u64)i*4;
  u64 h=icon_from_ready(smooth_px(sz,sz,"",0,0,v,sys_draw),sz); struct icon *c=icon_get(h); if(c){ c->sys=c->shared=1; c->owner=0; c->name=id; c->want=sz; } return h;
}

/* ---- loading ---- */
static u64 icon_from_module(u64 mod,u64 name,int cx,int cy,int shared){
  if(shared && name<0x10000) for(int i=0;i<MAXICON;i++) if(icons[i].used && icons[i].shared && !icons[i].sys && icons[i].owner==cur->pid && icons[i].mod==mod && icons[i].name==name && icons[i].want==cx) return IC_BASE+(u64)i*4;
  u32 gn, n; const u8 *g=res_find(mod,name,14,&gn); u32 id= g? icon_group_best(g,gn,(u32)(cx>0? cx : 32)) : 0; const u8 *p= id? res_find(mod,id,3,&n) : 0;
  u64 h=icon_from_bits(p,n,cx,cy); struct icon *c=icon_get(h);
  if(c && shared){ c->shared=1; c->mod=mod; c->name= name<0x10000? name : 0; c->want=cx; }
  if(!h) win32_set_last_error(1814); return h;                              /* ERROR_RESOURCE_NAME_NOT_FOUND */
}
static u64 load_icon(u64 mod,u64 name){
  if(!mod) return sys_icon(name,32);
  u64 h=icon_from_module(mod,name,32,32,1); return h || mod==cur->imagebase? h : sys_icon(32512,32);     /* (Windows' own DLLs have icons that ours lack) */
}
static u64 WINAPI w_LoadIconA(u64 inst,const char *name){ u16 b[96]; return load_icon(inst,name_arg_a(name,b,96)); }
static u64 WINAPI w_LoadIconW(u64 inst,const u16 *name){ return load_icon(inst,(u64)name); }
/* a bitmap from its BITMAPINFOHEADER, colour table and dots (bits: 0 = right behind them) */
static u64 bitmap_from(const u8 *b,u64 n,const u8 *bits,int section){
  if(n<40) return 0; u32 hdr=*(const u32*)b, comp=*(const u32*)(b+16), used=*(const u32*)(b+32); int w=*(const i32*)(b+4), h=*(const i32*)(b+8), bpp=*(const u16*)(b+14), up=h>0; if(h<0) h=-h;
  if(hdr<40 || hdr>n || w<=0 || h<=0 || w>16384 || h>16384 || (comp && comp!=3) || (bpp!=1 && bpp!=4 && bpp!=8 && bpp!=16 && bpp!=24 && bpp!=32)) return 0;
  u32 ncol= bpp<=8? (used && used<=256? used : 1u<<bpp) : 0; const u8 *end=b+n; const u32 *col=(const u32*)(b+hdr); if((u64)hdr+ncol*4>n) return 0;
  if(!bits) bits=b+hdr+ncol*4+(comp==3 && hdr==40? 12 : 0); u64 st=((u64)w*(u32)bpp+31)/32*4; if(bits<b || bits>end || st*(u64)h>(u64)(end-bits)) return 0;
  int g565= bpp==16 && comp==3 && n>=48 && *(const u32*)(b+44)==0x7E0;                    /* (the green mask) */
  if(section && (bpp==24 || bpp==32)){ void *raw; u64 hb=dib_new(w,h,bpp,!up,&raw); if(hb){ memcpy(raw,bits,st*(u64)h); dib_sync(go_get(hb)); } return hb; }
  u64 hb=w_CreateBitmap(w,h,1,32,0); struct gobj *o=go_get(hb); if(!o) return 0;
  for(int y=0;y<h;y++){ const u8 *r=bits+st*(u64)(up? h-1-y : y); u32 *d=o->pix+(u64)y*w;
    for(int x=0;x<w;x++) switch(bpp){
      case 32: d[x]=((const u32*)r)[x]; break;
      case 24: d[x]=(u32)r[x*3+2]<<16|(u32)r[x*3+1]<<8|r[x*3]; break;
      case 16: { u16 v=((const u16*)r)[x]; u32 rr= g565? v>>11 : (v>>10)&31, gg= g565? (v>>5)&63 : ((v>>5)&31)<<1, bb=v&31; d[x]=(rr*255/31)<<16|(gg*255/63)<<8|bb*255/31; break; }
      default: { u32 v=(r[x*bpp/8]>>(8-bpp-(x*bpp)%8))&((1u<<bpp)-1); d[x]= v<ncol? col[v]&0xFFFFFF : 0; } } }
  return hb;
}
static u64 bitmap_sized(u64 hb,int cx,int cy,int section){                   /* LoadImage with a size: the picture is scaled to it (0: as it is) */
  struct gobj *o=go_get(hb); if(!o || (cx<=0 && cy<=0)) return hb; if(cx<=0) cx=o->w; if(cy<=0) cy=o->h; if((cx==o->w && cy==o->h) || cx>4096 || cy>4096) return hb;
  u64 nb; if(section){ void *raw; nb=dib_new(cx,cy,32,1,&raw); } else nb=w_CreateBitmap(cx,cy,1,32,0);
  struct gobj *q=go_get(nb); o=go_get(hb); if(!q || !o || !q->pix || !o->pix) return hb;
  if(o->dib) dib_sync(o); int n=o->w*o->h; for(int i=0;i<n;i++) o->pix[i]|=0xFF000000u;                       /* (icon_scale weighs the colours by their opacity) */
  u32 *to=q->pix; icon_scale(o->pix,o->w,o->h,to,cx,cy,1); for(int i=0;i<cx*cy;i++) to[i]&=0xFFFFFF;
  w_DeleteObject(hb); return nb;
}
static u64 load_image(u64 inst,u64 name,const char *file,u32 type,int cx,int cy,u32 fl){
  if((fl&0x40) && type && !cx) cx=32; if((fl&0x40) && type && !cy) cy=32;      /* LR_DEFAULTSIZE */
  if(fl&0x10){                                                               /* LR_LOADFROMFILE */
    struct ramfile *f= file? fs_find(file) : 0; if(!f || f->isdir || !fs_load(f)){ win32_set_last_error(2); return 0; }
    if(type==1){ u32 n=0; const u8 *p=icon_in_file(f->data,f->size,0,(u32)(cx>0? cx : 32),&n); return icon_from_bits(p,n,cx,cy); }
    if(type==0 && f->size>54 && f->data[0]=='B' && f->data[1]=='M'){ u32 off=*(const u32*)(f->data+10); return off<f->size? bitmap_sized(bitmap_from(f->data+14,f->size-14,f->data+off,(fl&0x2000)!=0),cx,cy,(fl&0x2000)!=0) : 0; }
    return type==2? 32512 : 0; }
  if(type==1) return inst? icon_from_module(inst,name,cx,cy,(fl&0x8000)!=0) : sys_icon(name,cx);
  if(type==2) return !inst && name<0x10000? name : 32512;                     /* cursors: only Willows' own */
  u32 n; const u8 *p=res_find(inst? inst : cur->imagebase,name,2,&n); u64 h= p? bitmap_from(p,n,0,(fl&0x2000)!=0) : 0; if(!h) win32_set_last_error(1814); return bitmap_sized(h,cx,cy,(fl&0x2000)!=0);
}
static u64 WINAPI w_LoadImageA(u64 inst,const char *name,u32 type,i32 cx,i32 cy,u32 fl){ u16 b[96]; return load_image(inst,fl&0x10? 0 : name_arg_a(name,b,96),name,type,cx,cy,fl); }
static u64 WINAPI w_LoadImageW(u64 inst,const u16 *name,u32 type,i32 cx,i32 cy,u32 fl){ char t[300]; if((fl&0x10) && (u64)name>=0x10000) wd_to_a(name,t,sizeof t); else t[0]=0; return load_image(inst,(u64)name,t,type,cx,cy,fl); }
static u64 WINAPI w_LoadBitmapA(u64 inst,const char *name){ return w_LoadImageA(inst,name,0,0,0,0); }
static u64 WINAPI w_LoadBitmapW(u64 inst,const u16 *name){ return w_LoadImageW(inst,name,0,0,0,0); }
static i32 WINAPI w_LookupIconIdFromDirectoryEx(const u8 *g,i32 icon,i32 cx,i32 cy,u32 fl){ (void)icon;(void)cy;(void)fl; return g? (i32)icon_group_best(g,6+14u**(const u16*)(g+4),(u32)(cx>0? cx : 32)) : 0; }
static i32 WINAPI w_LookupIconIdFromDirectory(const u8 *g,i32 icon){ return w_LookupIconIdFromDirectoryEx(g,icon,0,0,0); }
static u64 WINAPI w_CreateIconFromResourceEx(const u8 *p,u32 n,i32 icon,u32 ver,i32 cx,i32 cy,u32 fl){ (void)ver; if(!icon) return 32512; if((fl&0x40) && !cx) cx=cy=32; return icon_from_bits(p,n,cx,cy); }
static u64 WINAPI w_CreateIconFromResource(const u8 *p,u32 n,i32 icon,u32 ver){ return w_CreateIconFromResourceEx(p,n,icon,ver,0,0,0x40); }
/* built by the program: from a mask (white = see-through) and colours */
static u64 WINAPI w_CreateIconIndirect(const u8 *ii){
  struct gobj *m=go_get(*(const u64*)(ii+16)), *c=go_get(*(const u64*)(ii+24)), *s= c? c : m; if(!s || s->type!=GT_BITMAP || !s->pix || (m && (m->type!=GT_BITMAP || !m->pix))) return 0;
  if(m) dib_sync(m); if(c) dib_sync(c); int w=s->w, h= c? s->h : s->h/2, alpha=0; if(w<=0 || h<=0 || w>1024 || h>1024) return 0; u32 *q=heap_alloc((u64)w*h*4); if(!q) return 0;
  if(c) for(int i=0;i<w*h;i++) if(c->pix[i]>>24) alpha=1;
  for(int y=0;y<h;y++) for(int x=0;x<w;x++){ int clear= m && x<m->w && y<m->h && (m->pix[y*m->w+x]&0xFFFFFF)!=0;
    u32 p= c? c->pix[y*w+x] : m->pix[(y+h)*w+x]&0xFFFFFF; q[y*w+x]= c && alpha? p : clear? 0 : p|0xFF000000u; }                       /* (without colours: a black and white icon, the picture is below the mask) */
  return *(const i32*)ii? icon_new(q,w,h) : (heap_free(q),32512);
}
static u64 WINAPI w_CreateIcon(u64 inst,i32 w,i32 h,u8 planes,u8 bpp,const u8 *and_,const u8 *xor_){
  (void)inst; if(w<=0 || h<=0 || w>1024 || h>1024) return 0; u64 m=w_CreateBitmap(w,h,1,1,and_), c=w_CreateBitmap(w,h,planes,bpp,xor_); struct { i32 icon; u32 x, y, pad; u64 m, c; } ii={1,0,0,0,m,c};
  u64 r= m && c? w_CreateIconIndirect((const u8*)&ii) : 0; w_DeleteObject(m); w_DeleteObject(c); return r;
}
static u64 icon_copy(u64 h,int cx,int cy){ struct icon *c=icon_get(h); if(!c) return h>=32512 && h<33000? h : 0; if(cx<=0) cx=c->w; if(cy<=0) cy=c->h; if(cx>1024 || cy>1024) return 0;
  u32 *q=heap_alloc((u64)cx*cy*4); if(q) icon_scale(c->px,c->w,c->h,q,cx,cy,1); return icon_new(q,cx,cy); }
static u64 WINAPI w_CopyIcon(u64 h){ return icon_copy(h,0,0); }
static u64 WINAPI w_DuplicateIcon(u64 inst,u64 h){ (void)inst; return icon_copy(h,0,0); }
static u64 WINAPI w_CopyImage(u64 h,u32 type,i32 cx,i32 cy,u32 fl){
  if(type) { u64 r=icon_copy(h,cx,cy); if(r && (fl&8)){ struct icon *c=icon_get(h); if(c && !c->shared) icon_drop(c); } return r; }          /* LR_COPYDELETEORG */
  struct gobj *o=go_get(h); if(!o || o->type!=GT_BITMAP || !o->pix) return 0; dib_sync(o); int w=o->w, hh=o->h; if(cx<=0) cx=w; if(cy<=0) cy=hh;
  u64 r=0; struct gobj *n; if((fl&0x2000) || o->dib){ void *raw; r=dib_new(cx,cy,32,1,&raw); } else r=w_CreateBitmap(cx,cy,1,32,0);
  if((n=go_get(r))) for(int y=0;y<cy;y++) for(int x=0;x<cx;x++) n->pix[(u64)y*cx+x]=o->pix[(u64)(y*hh/cy)*w+x*w/cx];
  if(r && (fl&8)) w_DeleteObject(h); return r;
}
static i32 WINAPI w_DestroyIcon(u64 h){ struct icon *c=icon_get(h); if(!c) return h>=32512 && h<33000; if(!c->shared) icon_drop(c); return 1; }
static i32 WINAPI w_GetIconInfo(u64 h,u8 *ii){                              /* fIcon, hot spot, mask, colours: two bitmaps the program deletes */
  struct icon *c=icon_get(h); if(!c || !ii){ win32_set_last_error(1402); return 0; } u64 m=w_CreateBitmap(c->w,c->h,1,32,0); void *raw; u64 col=dib_new(c->w,c->h,32,1,&raw);
  if(!m || !col){ w_DeleteObject(m); w_DeleteObject(col); return 0; } memcpy(raw,c->px,(u64)c->w*c->h*4); struct gobj *o=go_get(m); for(int i=0;i<c->w*c->h;i++) o->pix[i]= c->px[i]>>24? 0 : 0xFFFFFF;
  *(u32*)ii=1; *(u32*)(ii+4)=(u32)c->w/2; *(u32*)(ii+8)=(u32)c->h/2; *(u64*)(ii+16)=m; *(u64*)(ii+24)=col; return 1;
}
static i32 WINAPI w_DrawIconEx(u64 dc,i32 x,i32 y,u64 icon,i32 cx,i32 cy,u32 step,u64 br,u32 fl){
  (void)step;(void)br; struct icon *c=icon_get(icon); struct wnd *d=dc_target(dc); if(!c || !d || !d->pix) return 0;
  if(cx<=0) cx= fl&8? 32 : c->w; if(cy<=0) cy= fl&8? 32 : c->h; if(cx>1024 || cy>1024) return 0;
  const u32 *s; u32 *tmp=0; if(cx==cy) s=icon_at(c,cx); else { s=tmp=heap_alloc((u64)cx*cy*4); if(tmp) icon_scale(c->px,c->w,c->h,tmp,cx,cy,0); } if(!s) return 0;
  int cl[4], hc=dc_clip(dc,cl);
  for(int j=0;j<cy;j++){ int yy=y+j; if(yy<0 || yy>=d->ph || (hc && (yy<cl[1] || yy>=cl[3]))) continue;
    for(int i=0;i<cx;i++){ int xx=x+i; if(xx<0 || xx>=d->pw || (hc && (xx<cl[0] || xx>=cl[2]))) continue;
      u32 p=s[j*cx+i], a=p>>24, ia=255-a; if(!a) continue; u32 *q=&d->pix[(u64)yy*d->stride+xx], o=*q, r=0;
      for(int k=0;k<32;k+=8){ u32 v=((p>>k)&255)+(((o>>k)&255)*ia+127)/255; r|=(v>255? 255 : v)<<k; } *q=r; } }
  heap_free(tmp); dirty=1; return 1;
}
static i32 WINAPI w_DrawIcon(u64 dc,i32 x,i32 y,u64 icon){ return w_DrawIconEx(dc,x,y,icon,0,0,0,0,3); }

/* ---- icons of files, for programs (shell32) ---- */
static u64 icon_of_file(const char *path,int index,int sz){
  const u8 *p; u64 n; u32 bn=0; if(!file_bytes(path,&p,&n)) return 0; const u8 *b=icon_in_file(p,n,index,(u32)sz,&bn); return b? icon_from_bits(b,bn,sz,sz) : 0;
}
static u64 icon_for(const char *path,int isdir,int sz){                       /* what Willows shows for a file: never none */
  const char *e=path; for(const char *q=path;*q;q++) if(*q=='.') e=q; int exe=!stricmp(e,".exe"); u64 h= !isdir && (exe || !stricmp(e,".ico"))? icon_of_file(path,0,sz) : 0;
  char k[32]; app_key(path,k,32); return h? h : exe? sys_icon(32512,sz) : icon_from_ready(smooth_px(sz,sz,isdir? "files" : "notes",0,0,0,icon_draw),sz);
}
static u32 WINAPI w_ExtractIconExA(const char *file,i32 index,u64 *big,u64 *small,u32 n){
  const u8 *p; u64 sz; if(!file || !file_bytes(file,&p,&sz)) return index==-1? 0 : 0xFFFFFFFFu; if(index==-1 || (!big && !small)) return icon_count(p,sz);
  u32 got=0; for(u32 i=0;i<n;i++){ int at= index<0? index : index+(int)i; u64 b= big? icon_of_file(file,at,32) : 0, s= small? icon_of_file(file,at,16) : 0; if(big) big[i]=b; if(small) small[i]=s; got+=(b!=0)+(s!=0); if(index<0) break; }
  return got;
}
static u32 WINAPI w_ExtractIconExW(const u16 *file,i32 index,u64 *big,u64 *small,u32 n){ char t[300]; if(!file) return 0; wd_to_a(file,t,sizeof t); return w_ExtractIconExA(t,index,big,small,n); }
static u64 WINAPI w_ExtractIconA(u64 inst,const char *file,i32 index){ (void)inst; const u8 *p; u64 n; if(!file || !file_bytes(file,&p,&n)) return 0; return index==-1? icon_count(p,n) : icon_count(p,n)? icon_of_file(file,index,32) : 1; }
static u64 WINAPI w_ExtractIconW(u64 inst,const u16 *file,i32 index){ char t[300]; if(!file) return 0; wd_to_a(file,t,sizeof t); return w_ExtractIconA(inst,t,index); }
static u64 WINAPI w_ExtractAssociatedIconA(u64 inst,char *file,u16 *index){ (void)inst; u64 h=icon_of_file(file,index? *index : 0,32); return h? h : icon_for(file,fs_isdir(file),32); }
static u64 WINAPI w_ExtractAssociatedIconW(u64 inst,u16 *file,u16 *index){ char t[300]; wd_to_a(file,t,sizeof t); return w_ExtractAssociatedIconA(inst,t,index); }
static u32 WINAPI w_PrivateExtractIconsW(const u16 *file,i32 index,i32 cx,i32 cy,u64 *out,u32 *ids,u32 n,u32 fl){
  (void)cy;(void)fl; char t[300]; wd_to_a(file,t,sizeof t); const u8 *p; u64 sz; if(!file_bytes(t,&p,&sz)) return 0xFFFFFFFFu; if(!out) return icon_count(p,sz);
  u32 got=0; for(u32 i=0;i<n;i++){ out[i]=icon_of_file(t,index<0? index : index+(int)i,(cx&0xFFFF)? cx&0xFFFF : 32); if(ids) ids[i]=i+1; if(out[i]) got++; if(index<0) break; } return got;
}
/* SHFILEINFO: hIcon 0, iIcon 8, dwAttributes 12, szDisplayName[260] 16, szTypeName[80] */
static u64 file_info(const char *path,u32 attr,u8 *fi,u32 fl,int wide){
  int cs= wide? 2 : 1, given=(fl&0x10)!=0; struct ramfile *f= given? 0 : fs_find(path); int dir= given? (attr&0x10)!=0 : fs_isdir(path); { const u8 *p; u64 n; if(!given && !f && !dir && !file_bytes(path,&p,&n)) return 0; }
  if(fl&0x2000){ const u8 *p; u64 n; if(!file_bytes(path,&p,&n) || n<0x40 || p[0]!='M' || p[1]!='Z') return 0; u32 pe=*(const u32*)(p+0x3C); if((u64)pe+0x60>n) return 0; return *(const u16*)(p+pe+0x5C)==3? 0x4550 : 0x04004550; }     /* SHGFI_EXETYPE: "PE", with a version for programs with windows */
  if(!fi) return 1; int sz= fl&1? 16 : 32; const char *l=path; for(const char *q=path;*q;q++) if((*q=='/'||*q=='\\') && q[1]) l=q+1;
  if(fl&0x100) *(u64*)fi=icon_for(path,dir,sz); *(i32*)(fi+8)=0; if(fl&0x800) *(u32*)(fi+12)= dir? 0x20000000u : 0x40000000u;                 /* SFGAO_FOLDER / FILESYSTEM */
  char type[80]; const char *e=0; for(const char *q=l;*q;q++) if(*q=='.') e=q+1; char up[16]; int k=0; for(;e && e[k] && k<15;k++) up[k]=e[k]>='a'&&e[k]<='z'? e[k]-32 : e[k]; up[k]=0;
  ksnprintf(type,sizeof type, dir? "File folder" : !stricmp(up,"EXE")? "Application" : up[0]? "%s File" : "File",up);
  for(int part=0;part<2;part++){ if(!(fl&(part? 0x400 : 0x200))) continue; const char *s= part? type : l; u8 *d=fi+16+(part? 260*cs : 0); int max= part? 80 : 260, i=0;
    if(wide) u8to16(s,(u16*)d,max); else { for(;s[i] && i<max-1;i++) d[i]=(u8)s[i]; d[i]=0; } }
  return 1;
}
static u64 WINAPI w_SHGetFileInfoA(const char *path,u32 attr,u8 *fi,u32 n,u32 fl){ (void)n; return fl&8 || !path? 0 : file_info(path,attr,fi,fl,0); }      /* (item id lists: there are none here) */
static u64 WINAPI w_SHGetFileInfoW(const u16 *path,u32 attr,u8 *fi,u32 n,u32 fl){ (void)n; char t[300]; if((fl&8) || !path) return 0; wd_to_a(path,t,sizeof t); return file_info(t,attr,fi,fl,1); }
static long WINAPI w_SHGetStockIconInfo(u32 id,u32 fl,u8 *sii){               /* cbSize 0, hIcon 8, two indices 16, a path 24 */
  if(!sii) return (long)0x80070057; int sz= fl&1? 16 : 32; *(i32*)(sii+16)=*(i32*)(sii+20)=0; *(u16*)(sii+24)=0;
  if(fl&0x100) *(u64*)(sii+8)= id==78? sys_icon(32515,sz) : id==79? sys_icon(32516,sz) : id==80? sys_icon(32513,sz) : id==77? sys_icon(32518,sz) : id==23? sys_icon(32514,sz) : id==2? sys_icon(32512,sz) : icon_for("",id==3 || id==4,sz); return 0;
}

/* ---- the icons of windows and classes ---- */
static u64 set_icon(struct wnd *w,u64 which,u64 h){ u64 *p= which==1? &w->icon_b : &w->icon_s, old=*p; *p=h; dirty=1; return old; }
static u64 *cls_field(u64 h,i32 i){ struct wnd *w=get(h); if(w) for(int k=0;k<MAXCLS;k++) if(classes[k].used && classes[k].owner==(int)w->owner && !stricmp(classes[k].name,w->cls)) switch(i){
    case -14: case -34: return &classes[k].icon; case -12: return &classes[k].cursor; case -10: return &classes[k].bg64; case -24: return &classes[k].proc; case -16: return &classes[k].inst; } return 0; }
static u64 WINAPI w_GetClassLongPtrA(u64 h,i32 i){
  struct wnd *w=get(h); if(!w){ win32_set_last_error(1400); return 0; }
  for(int k=0;k<MAXCLS;k++) if(classes[k].used && classes[k].owner==(int)w->owner && !stricmp(classes[k].name,w->cls)){ if(i==-26) return classes[k].style; if(i==-18) return (u64)classes[k].wndextra; if(i==-20) return (u64)classes[k].clsextra; if(i==-32) return 0xC000+(u64)k; }
  u64 *p=cls_field(h,i); return p? *p : 0;
}
static u64 WINAPI w_SetClassLongPtrA(u64 h,i32 i,u64 v){ u64 *p=cls_field(h,i); if(!p) return 0; u64 old=*p; *p=v; dirty=1; return old; }
static u32 WINAPI w_GetClassLongA(u64 h,i32 i){ return (u32)w_GetClassLongPtrA(h,i); }

#define SH(n) {"shell32", #n, w_##n}
#define ICON_EXPORTS \
  U(LoadIconA), U(LoadIconW), U(LoadImageA), U(LoadImageW), U(LoadBitmapA), U(LoadBitmapW), U(LookupIconIdFromDirectory), U(LookupIconIdFromDirectoryEx), U(CreateIconFromResource), \
  U(CreateIconFromResourceEx), U(CreateIconIndirect), U(CreateIcon), U(CopyIcon), U(CopyImage), U(DestroyIcon), U(GetIconInfo), U(DrawIcon), U(DrawIconEx), U(PrivateExtractIconsW), \
  U(GetClassLongPtrA), {"user32","GetClassLongPtrW",w_GetClassLongPtrA}, U(SetClassLongPtrA), {"user32","SetClassLongPtrW",w_SetClassLongPtrA}, U(GetClassLongA), {"user32","GetClassLongW",w_GetClassLongA}, \
  SH(DuplicateIcon), SH(ExtractIconExA), SH(ExtractIconExW), SH(ExtractIconA), SH(ExtractIconW), SH(ExtractAssociatedIconA), SH(ExtractAssociatedIconW), SH(SHGetFileInfoA), SH(SHGetFileInfoW), SH(SHGetStockIconInfo),
