#include "hid.h"
/* The descriptor comes from the device, so nothing in it is trusted: every length is checked, and a report shorter than its
   description only gives the fields it really contains. Item format: HID 1.11, section 6.2.2. */

#define MAXBITS (1024*8)                                               /* longest report accepted */
struct glob { u32 page, size, count, id; i32 lmin, lmax; u32 ulmax; };
struct range { u32 lo, hi; };

static void add(struct hid *h, int kind, const struct glob *g, u32 bit, u16 usage, u16 count, int abs){
  struct hid_field *p= h->n? &h->f[h->n-1] : 0;
  if(p && (kind==HF_KEYBITS || kind==HF_BTN) && p->kind==kind && p->id==g->id && p->size==g->size && p->bit+(u32)p->count*p->size==bit && p->usage+p->count==usage){ p->count++; return; }
  if(h->n==HID_FIELDS) return;
  p=&h->f[h->n++]; p->kind=(u8)kind; p->id=(u8)g->id; p->size=(u8)g->size; p->abs=(u8)abs; p->count=count; p->usage=usage; p->bit=bit;
  p->lmin=g->lmin; p->lmax=(g->lmin>=0 && g->lmax<g->lmin)? (i32)g->ulmax : g->lmax;    /* a maximum of 255 is often written as the byte FF (-1) */
  if(kind==HF_KEYBITS || kind==HF_KEYLIST) h->keys=1; else h->mouse=1;
  if(kind==HF_X && abs) h->abs=1;
}
int hid_parse(const u8 *d, u32 n, struct hid *h){
  static u32 bits[256];                                                /* the length so far of each input report */
  struct glob g, stack[4]; int sp=0; struct range us[32]; int nus=0, lost=0; u32 umin=0, app=0; int depth=0, appdepth=0;
  memset(h,0,sizeof *h); memset(bits,0,sizeof bits); memset(&g,0,sizeof g);
  for(u32 o=0;o<n;){
    u32 b=d[o++];
    if(b==0xFE){ if(o>=n) break; o+=2+(u32)d[o]; continue; }           /* long item: none are defined */
    u32 len=b&3; if(len==3) len=4; if(len>n-o) return h->n=0;
    u32 v=0; for(u32 i=0;i<len;i++) v|=(u32)d[o+i]<<(8*i); o+=len;
    i32 s= len==1? (signed char)v : len==2? (short)v : (i32)v;
    switch(b&0xFC){
      /* global items: stay in force */
      case 0x04: g.page=v&0xFFFF; break;
      case 0x14: g.lmin=s; break;
      case 0x24: g.lmax=s; g.ulmax=v; break;
      case 0x74: g.size=v; break;
      case 0x94: g.count=v; break;
      case 0x84: if(!v || v>255) return h->n=0; g.id=v; h->ids=1; break;
      case 0xA4: if(sp==4) return h->n=0; stack[sp++]=g; break;
      case 0xB4: if(!sp) return h->n=0; g=stack[--sp]; break;
      /* local items: for the next main item */
      case 0x08: { u32 u= len==4? v : g.page<<16|v; if(nus<32){ us[nus].lo=us[nus].hi=u; nus++; } else lost=1; break; }
      case 0x18: umin= len==4? v : g.page<<16|v; break;
      case 0x28: { u32 u= len==4? v : g.page<<16|v; if(u>=umin && nus<32){ us[nus].lo=umin; us[nus].hi=u; nus++; } else lost=1; break; }
      /* main items */
      case 0xA0: depth++; if(v==1){ app= nus? us[0].lo : 0; appdepth=depth; } goto local_end;       /* an application collection says what the device is */
      case 0xC0: if(depth==appdepth) app=0; if(depth) depth--; goto local_end;
      case 0x80: {
        if(g.size>32 || g.count>MAXBITS || bits[g.id]+(u64)g.size*g.count>MAXBITS) return h->n=0;
        u32 bit=bits[g.id]; bits[g.id]+=g.size*g.count;
        if((v&1) || !g.size) goto local_end;                          /* constant: padding */
        int rel=(v>>2)&1, pointer= app==0x10001 || app==0x10002;       /* (a touchpad's finger positions are in a digitizer collection: not for us) */
        if(!(v&2)){                                                    /* an array: each element is the number of a key held */
          if(nus && us[0].lo>>16==7 && g.size<=16 && g.count) add(h,HF_KEYLIST,&g,bit,(u16)us[0].lo,(u16)g.count,0);
          goto local_end;
        }
        int k=0; u32 u= nus? us[0].lo : 0;
        for(u32 i=0;i<g.count && k<nus;i++){
          u32 at=bit+i*g.size, pg=u>>16, id=u&0xFFFF;
          if(pg==7 && id<256) add(h,HF_KEYBITS,&g,at,(u16)id,1,0);
          else if(pointer && pg==9 && id>=1 && id<=32) add(h,HF_BTN,&g,at,(u16)id,1,0);
          else if(pointer && u==0x10030) add(h,HF_X,&g,at,0,1,!rel);
          else if(pointer && u==0x10031) add(h,HF_Y,&g,at,0,1,!rel);
          else if(pointer && u==0x10038 && rel) add(h,HF_WHEEL,&g,at,0,1,0);
          if(u<us[k].hi) u++; else if(k+1<nus) u=us[++k].lo; else if(lost) break;   /* (the last usage repeats) */
          else if(us[k].lo!=us[k].hi || pg==7 || pg==9) break;
        }
      } goto local_end;
      case 0x90: case 0xB0: goto local_end;                            /* output and feature reports: not used */
      local_end: nus=0; lost=0; umin=0; break;
      default: break;
    }
  }
  for(int i=0;i<256;i++){ u32 l=(bits[i]+7)/8; if(l && l+(h->ids? 1 : 0)>h->maxlen) h->maxlen=l+(h->ids? 1 : 0); }
  return h->n;
}

static u32 get(const u8 *r, u32 bit, u32 size){                         /* size <= 32 */
  u64 v=0; u32 first=bit/8, last=(bit+size-1)/8;
  for(u32 i=first;i<=last;i++) v|=(u64)r[i]<<(8*(i-first));
  v>>=bit&7; return size==32? (u32)v : (u32)v&((1u<<size)-1);
}
static i32 value(const struct hid_field *f, u32 v){ return f->lmin<0 && f->size<32 && (v>>(f->size-1))&1? (i32)(v|~0u<<f->size) : (i32)v; }
int hid_decode(const struct hid *h, const u8 *r, u32 n, struct hid_event *ev){
  memset(ev,0,sizeof *ev);
  if(h->ids){ if(!n) return 0; ev->id=*r++; n--; }
  for(int i=0;i<h->n;i++){
    const struct hid_field *f=&h->f[i]; if(f->id!=ev->id) continue;
    if(f->kind==HF_KEYBITS || f->kind==HF_KEYLIST){
      if(f->bit+(u32)f->count*f->size>n*8) continue;
      if(!ev->has_keys) ev->has_keys=1;
      for(u32 k=0;k<f->count;k++){
        u32 v=get(r,f->bit+k*f->size,f->size), u;
        if(f->kind==HF_KEYBITS){ if(!v) continue; u=f->usage+k; }
        else { i32 x=value(f,v); if(x<f->lmin || x>f->lmax) continue; u=f->usage+(u32)(x-f->lmin); if(u==1) ev->has_keys=-1; if(u<4) continue; }
        if(u<256) ev->keys[u>>3]|=(u8)(1u<<(u&7));
      }
    } else if(f->kind==HF_BTN){
      if(f->bit+(u32)f->count*f->size>n*8) continue;
      ev->has_btn=1; for(u32 k=0;k<f->count;k++) if(get(r,f->bit+k*f->size,f->size)) ev->btn|=1u<<(f->usage+k-1);
    } else {
      if(f->bit+f->size>n*8) continue;
      i32 v=value(f,get(r,f->bit,f->size));
      if(f->abs){ i64 span=(i64)f->lmax-f->lmin; if(span<=0 || v<f->lmin || v>f->lmax) continue;       /* out of range: "no position" */
        v=(i32)(((i64)v-f->lmin)*65535/span); ev->abs|= f->kind==HF_X? 1 : 2; }
      ev->has_move=1; if(f->kind==HF_X) ev->x=v; else if(f->kind==HF_Y) ev->y=v; else ev->wheel=v;
    }
  }
  return ev->has_keys || ev->has_btn || ev->has_move;
}

/* The boot protocol's reports, described the same way (HID 1.11, appendix B): for boot devices whose own descriptor is unusable */
const u8 hid_boot_kbd[]={ 0x05,1, 0x09,6, 0xA1,1, 0x05,7, 0x19,0xE0, 0x29,0xE7, 0x15,0, 0x25,1, 0x75,1, 0x95,8, 0x81,2, 0x95,1, 0x75,8, 0x81,1,
  0x95,6, 0x75,8, 0x15,0, 0x26,0xFF,0, 0x19,0, 0x29,0xFF, 0x81,0, 0xC0 };
const u8 hid_boot_mouse[]={ 0x05,1, 0x09,2, 0xA1,1, 0x05,9, 0x19,1, 0x29,3, 0x15,0, 0x25,1, 0x95,3, 0x75,1, 0x81,2, 0x95,1, 0x75,5, 0x81,1,
  0x05,1, 0x09,0x30, 0x09,0x31, 0x09,0x38, 0x15,0x81, 0x25,0x7F, 0x75,8, 0x95,3, 0x81,6, 0xC0 };
const u32 hid_boot_kbd_len=sizeof hid_boot_kbd, hid_boot_mouse_len=sizeof hid_boot_mouse;
