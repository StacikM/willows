#include "kernel.h"
/* 32-bit (PE32) programs, in the manner of Windows' WOW64 (docs/INTERNALS.md, "32-bit programs").
   - Each import gets a stub in low memory, "push <entry>; jmp wow_common32" (boot.S), which switches the CPU to 64-bit mode and calls
     wow_dispatch: it widens the arguments as the function's signature says (wowsig.h, written by tools/dev/mkwow.py from the headers), converts
     structures that differ, and calls the same Win64 function that 64-bit programs use.
   - A function of the program that Windows calls (window procedures, compare functions, threads) is a pointer to 32-bit code. Wherever such a
     pointer comes in, the kernel gets a small 64-bit stub in its place (cb_stub), which leads to wow_callback: that one converts the other way.
   - What the signature cannot express is written by hand below (own[]); code that must be 32-bit itself is in wow32.c.
   All the memory a 32-bit program sees lies below 2 GB (mm.c), the kernel's own data too: every pointer survives the trip through 32 bits. */
#include "wowsig.h"
#define R(dll,name) win32_resolve(dll,name)
extern u64 gdt64[];
extern char wow_common32[], wow_cb64[]; static char *wow_cb64_at=wow_cb64;
u64 wow_call64(u64 fn, const u64 *slots, u64 n, u64 *fp);              /* boot.S: a Win64 call with n arguments; *fp: xmm0 afterwards */
u64 wow_call32(u32 fn, const u32 *args, u32 n);                         /* boot.S: a call of 32-bit code (stdcall or cdecl); edx:eax */
void gate_work(void);

/* ---- functions the program can call ---- */
enum { Kv, KI, KN, KL, KF, KD, KP, KS, Ks, KC, KE, KW, KV, KX, Kf, KA };   /* parameter kinds, see KINDS in mkwow.py */
#define MAXENT 4096
static struct ent { u64 fn; const u8 *sig; const char *name; u32 stub; u8 scan, msg, soft, warned; } ents[MAXENT]; static u32 nent;   /* sig: as in wow_pool */
u32 wow_ring[32], wow_pos;                                              /* the last calls, for crash reports */
const char *wow_name(u32 i){ return i<nent? ents[i].name : "?"; }

/* ---- functions of the program that the kernel can call ---- */
#define MAXCB 8192
static struct cb { u32 fn; u8 type; } cbs[MAXCB]; static u32 ncb; static u16 cbhash[4096]; static u16 cbnext[MAXCB]; static u8 *cbcode;
static u64 cb_stub(u32 fn, int type){
  if(fn<0x10000 || fn>=0xFFFF0000u) return (u64)(i64)(i32)fn;                     /* no function (NULL, SIG_IGN, a built-in window procedure ...) */
  u32 h=(fn*2654435761u>>20); for(u32 i=cbhash[h];i;i=cbnext[i]) if(cbs[i].fn==fn && cbs[i].type==type) return (u64)(cbcode+16*i);
  if(!cbcode){ cbcode=kmalloc(16*MAXCB,4096); if(!cbcode) return 0; ncb=1; }
  if(ncb>=MAXCB){ kdbg("  [wow!] too many callback functions\n"); return 0; }
  u32 i=ncb++; cbs[i].fn=fn; cbs[i].type=(u8)type; cbnext[i]=cbhash[h]; cbhash[h]=(u16)i;
  u8 *p=cbcode+16*i; p[0]=0x41; p[1]=0xBB; *(u32*)(p+2)=i;                        /* mov r11d, i */
  p[6]=0xFF; p[7]=0x24; p[8]=0x25; *(u32*)(p+9)=(u32)(u64)&wow_cb64_at;            /* jmp [wow_cb64_at] */
  return (u64)p;
}
static int is_cb(u64 a){ return cbcode && a>=(u64)cbcode && a<(u64)cbcode+16*MAXCB; }
#define CB_WNDPROC 1                                                               /* its number in wow_cbs (checked in wow_init_proc) */
static u32 new_stub(u64 fn, const u8 *sig, const char *name){
  if(nent>=MAXENT){ kdbg("  [wow!] too many functions\n"); return 0; }
  u8 *p=kmalloc(16,16); if(!p) return 0; struct ent *e=&ents[nent]; e->fn=fn; e->sig=sig; e->name=name; e->stub=(u32)(u64)p;
  p[0]=0x68; *(u32*)(p+1)=nent; p[5]=0xE9; *(i32*)(p+6)=(i32)((i64)(u64)wow_common32-((i64)(u64)p+10));      /* push nent; jmp wow_common32 */
  nent++; return e->stub;
}
/* a window procedure on its way to the program: its own function again, or a stub for one of the kernel's */
static u32 fn_to32(u64 f){
  if(is_cb(f)) return cbs[(f-(u64)cbcode)/16].fn;
  if(f<0x10000 || (i64)f<0) return (u32)f;
  for(u32 i=0;i<nent;i++) if(ents[i].fn==f && !strcmp(ents[i].name,"window procedure")) return ents[i].stub;
  static const u8 sig[]={0,KN,4,KN,KI,KN,KN}; u32 s=new_stub(f,sig,"window procedure"); if(s) ents[nent-1].msg=1; return s;
}

/* ---- structures: field lists from wowsig.h ---- */
#define FIELDS(id) const struct wow_field *f=wow_fields+wow_structs[id].first, *fe=f+wow_structs[id].n
#define WIDE(p) ((u64)(i64)*(const i32*)(p))
static u32 size32(int id, const u8 *a){ FIELDS(id); u32 n=wow_structs[id].s32; if(f<fe && f->kind==3){ u32 v=*(const u32*)(a+f->o32); if(v>=4 && v<n) n=v; } return n; }     /* (an older, shorter version) */
static u32 size64(int id, u32 n){ u32 r=wow_structs[id].s64; if(n<wow_structs[id].s32){ FIELDS(id); for(;f<fe;f++) if(f->kind==0? f->o32+f->n>n : f->o32>=n){ u32 o= f->kind==0 && f->o32<n? f->o64+(n-f->o32) : f->o64; if(o<r) r=o; } } return r; }
static void to64(int id, const u8 *a, u8 *b){
  u32 n=size32(id,a); FIELDS(id);
  for(;f<fe;f++){ if(f->o32>=n) continue;
    if(f->kind==0) memcpy(b+f->o64,a+f->o32,f->o32+f->n<=n? f->n : n-f->o32);
    else if(f->kind==1) for(u32 i=0;i<f->n && f->o32+4*i<n;i++) *(u64*)(b+f->o64+8*i)=WIDE(a+f->o32+4*i);
    else if(f->kind==2) *(u64*)(b+f->o64)=cb_stub(*(const u32*)(a+f->o32),f->n);
    else { u32 v=*(const u32*)(a+f->o32); *(u32*)(b+f->o64)= v>=4 && v<=wow_structs[id].s32? size64(id,v) : v; } }
}
/* back: what the kernel changed (was: how it was before; NULL: everything). The program's copy may be read-only or in use by another thread. */
static void to32(int id, const u8 *b, const u8 *was, u8 *a, u32 n){
  FIELDS(id);
  for(;f<fe;f++){ if(f->o32>=n) continue; const u8 *p=b+f->o64, *q= was? was+f->o64 : 0;
    if(f->kind==0){ u32 k= f->o32+f->n<=n? f->n : n-f->o32; if(!q || memcmp(p,q,k)) memcpy(a+f->o32,p,k); }
    else if(f->kind==1){ for(u32 i=0;i<f->n && f->o32+4*i<n;i++) if(!q || *(const u64*)(p+8*i)!=*(const u64*)(q+8*i)) *(u32*)(a+f->o32+4*i)=(u32)*(const u64*)(p+8*i); }
    else if(f->kind==2){ if(!q || *(const u64*)p!=*(const u64*)q) *(u32*)(a+f->o32)=fn_to32(*(const u64*)p); }
    else if(!q) *(u32*)(a+f->o32)=n; }
}
/* the program changed its copy (a), which was `was`, of the kernel's structure b */
static void back64(int id, const u8 *a, const u8 *was, u8 *b){
  FIELDS(id);
  for(;f<fe;f++){ const u8 *p=a+f->o32, *q=was+f->o32;
    if(f->kind==0){ if(memcmp(p,q,f->n)) memcpy(b+f->o64,p,f->n); }
    else if(f->kind==1) for(u32 i=0;i<f->n;i++) if(*(const u32*)(p+4*i)!=*(const u32*)(q+4*i)) *(u64*)(b+f->o64+8*i)=WIDE(p+4*i); }
}
/* window messages whose lParam points to a structure that differs */
static int msg_struct(u32 m, u64 wp, u64 lp){
  if(lp<0x10000 || (i64)lp<0) return -1;
  switch(m){ case 0x01: case 0x81: return WS_tagCREATESTRUCTW; case 0x46: case 0x47: return WS_tagWINDOWPOS; case 0x83: return wp? WS_tagNCCALCSIZE_PARAMS : -1;
    case 0x2B: return WS_tagDRAWITEMSTRUCT; case 0x2C: return WS_tagMEASUREITEMSTRUCT; case 0x2D: return WS_tagDELETEITEMSTRUCT; case 0x39: return WS_tagCOMPAREITEMSTRUCT;
    case 0x4A: return WS_tagCOPYDATASTRUCT; case 0x4E: return WS_tagNMHDR; }
  return -1;
}

/* ---- OVERLAPPED: the kernel may write into it long after the call, so it gets a longer copy that lives as long as the operation ---- */
#define MAXOV 512
static struct { int pid; u32 p; } ovs[MAXOV]; static u64 ov64[MAXOV][4]; static int ov_top;
static u64 ov_in(u32 p){
  if(p<0x10000) return p; int fr=-1, i;
  for(i=0;i<ov_top;i++) if(ovs[i].p==p && ovs[i].pid==cur->pid) break; else if(!ovs[i].p && fr<0) fr=i;
  if(i==ov_top){ if(fr>=0) i=fr; else if(ov_top<MAXOV) ov_top++; else { kdbg("  [wow!] too many overlapped operations\n"); return 0; } ovs[i].pid=cur->pid; ovs[i].p=p; ov64[i][0]=0; }
  u32 *a=(u32*)(u64)p; if(ov64[i][0]!=0x103){ ov64[i][0]=a[0]; ov64[i][1]=a[1]; } *(u32*)&ov64[i][2]=a[2]; ((u32*)&ov64[i][2])[1]=a[3]; ov64[i][3]=(u64)(i64)(i32)a[4];
  return (u64)ov64[i];
}
static u32 ov_out(u64 a){ return a>=(u64)ov64 && a<(u64)ov64+sizeof ov64? ovs[(a-(u64)ov64)/32].p : (u32)a; }
static void ov_sync(void){                                                /* finished ones: tell the program, forget the copy */
  for(int i=0;i<ov_top;i++) if(ovs[i].p && ovs[i].pid==cur->pid){ u32 *a=(u32*)(u64)ovs[i].p; if(a[0]!=(u32)ov64[i][0]) a[0]=(u32)ov64[i][0]; if(a[1]!=(u32)ov64[i][1]) a[1]=(u32)ov64[i][1]; if(ov64[i][0]!=0x103) ovs[i].p=0; }
  while(ov_top && !ovs[ov_top-1].p) ov_top--;
}

/* ---- the arguments that a printf or scanf format asks for ---- */
static int fmt_args(u64 fmt, int wide, const u32 *a, u64 *out, int max, int scan, int *used){
  int n=0; const u32 *a0=a; if(fmt<0x10000) return 0;
  #define CH(i) (wide? ((const u16*)fmt)[i] : ((const u8*)fmt)[i])
  for(u32 i=0; CH(i) && n<max-2; i++){
    if(CH(i)!='%') continue; i++; if(CH(i)=='%') continue; int big=0, skip=0;
    for(;;i++){ u32 c=CH(i);
      if(c=='*'){ if(scan) skip=1; else out[n++]=*a++; }
      else if(!(c=='-'||c=='+'||c==' '||c=='#'||c=='.'||(c>='0'&&c<='9'))) break; }
    for(;;i++){ u32 c=CH(i);
      if(c=='l'){ if(CH(i+1)=='l'){ big=1; i++; } } else if(c=='j') big=1;
      else if(c=='I'){ if(CH(i+1)=='6' && CH(i+2)=='4'){ big=1; i+=2; } else if(CH(i+1)=='3' && CH(i+2)=='2') i+=2; else big=2; }
      else if(c=='z'||c=='t') big=2; else if(c!='h' && c!='w' && c!='L') break; }
    u32 c=CH(i); if(!c) break;
    if(scan){ if(c=='['){ i++; if(CH(i)=='^') i++; if(CH(i)==']') i++; while(CH(i) && CH(i)!=']') i++; if(!CH(i)) i--; } if(!skip) out[n++]=(u64)*a++; continue; }
    switch(c){
      case 'e': case 'E': case 'f': case 'F': case 'g': case 'G': case 'a': case 'A': out[n++]=a[0]|(u64)a[1]<<32; a+=2; break;
      case 'd': case 'i': if(big==1){ out[n++]=a[0]|(u64)a[1]<<32; a+=2; } else out[n++]=(u64)(i64)(i32)*a++; break;
      case 'u': case 'o': case 'x': case 'X': case 'b': case 'B': if(big==1){ out[n++]=a[0]|(u64)a[1]<<32; a+=2; } else out[n++]=*a++; break;
      default: out[n++]=*a++; }                                        /* characters, strings, %p, %n */
  }
  #undef CH
  if(used) *used=(int)(a-a0); return n;
}

/* ---- 32-bit code calls the kernel (from boot.S, on the program's stack): f[0] the entry, f[1] the return address, then the arguments ---- */
struct wow_res { u64 val, fp; u32 fpkind, esp, eip, pad; };                 /* fpkind: 1 a float, 2 a double comes back (boot.S puts it in st0) */
struct fix { u8 kind, id; u32 n; u64 a; void *t, *was; };
static struct wdata *wdata_of(int pid); static u64 file_to64(u32 f);
void wow_dispatch(u32 *f, struct wow_res *r){
  bkl_enter();                                                          /* (this is the 32-bit programs' gate) */
  struct ent *e=&ents[f[0]]; wow_ring[wow_pos]=f[0]; wow_pos=(wow_pos+1)&31;
  const u8 *s=e->sig; int cdecl_=s[0], rk=s[1], cnt=s[2]; s+=3; const u32 *a=f+2; u64 slot[104]; int n=0, nf=0, ov=0, prevloc=0; struct fix fx[16];
  if(e->soft){ win32_set_last_error(120); r->val=pe_soft_unimpl(e->name); a+=cnt; }        /* a function Willows lacks: said once in the log, then it fails */
  else {
    for(int i=0;i<cnt;i++){ int k=*s++, id= k==KS||k==Ks||k==KC? *s++ : 0, loc=0; u64 v;
      switch(k){
        case KI: case KF: slot[n++]=*a++; break;
        case KN: slot[n++]=WIDE(a); a++; break;
        case KL: case KD: slot[n++]=a[0]|(u64)a[1]<<32; a+=2; break;
        case KP: v=*a++; if(v>=0x10000 && nf<16){ u64 *t=__builtin_alloca(16); t[0]=t[1]=WIDE(v); fx[nf++]=(struct fix){KP,0,0,v,t,t+1}; v=(u64)t; } slot[n++]=v; break;
        case KS: case Ks: v=*a++; loc= id==WS_localeinfo_struct;
          if(id==WS_OVERLAPPED){ v=ov_in((u32)v); ov=1; }
          else if(v>=0x10000 && v<0xFFFF0000u && nf<16){ u32 sz=(wow_structs[id].s64+15u)&~15u; u8 *t=__builtin_alloca(2*sz); memset(t,0,sz); to64(id,(u8*)v,t);
            if(k==KS){ memcpy(t+sz,t,sz); fx[nf++]=(struct fix){KS,(u8)id,size32(id,(u8*)v),v,t,t+sz}; } v=(u64)t; }
          slot[n++]=v; break;
        case KC: slot[n++]=cb_stub(*a++,id); break;
        case KE: case KW: n+=fmt_args(n? slot[n-1] : 0,k==KW,a,slot+n,100-n,e->scan,0); break;
        case KV: case KX: { u64 *t=__builtin_alloca(8*72); int q= n>1 && prevloc? n-2 : n-1; v=*a++; if(v>=0x10000 && q>=0) fmt_args(slot[q],k==KX,(u32*)v,t,72,e->scan,0); slot[n++]=(u64)t; break; }
        case Kf: slot[n++]=file_to64(*a++); break;
        case KA: { u32 c= n? (u32)slot[n-1] : 0; v=*a++; if(v>=0x10000 && c<=4096){ u64 *t=__builtin_alloca(8*c+8); for(u32 j=0;j<c;j++) t[j]=WIDE(v+4*j); v=(u64)t; } slot[n++]=v; break; }
      }
      prevloc=loc;
    }
    if(e->msg){ int m=e->msg, id=msg_struct((u32)slot[m],slot[m+1],slot[m+2]);              /* the message's lParam (e->msg: which argument is the message) */
      if(id>=0){ u32 sz=wow_structs[id].s64+16; u8 *t=__builtin_alloca(3*sz+64), *p=(u8*)slot[m+2]; memset(t,0,sz); to64(id,p,t);
        if(id==WS_tagNCCALCSIZE_PARAMS && *(u64*)(t+48)>=0x10000){ u8 *w=t+2*sz; memset(w,0,40); to64(WS_tagWINDOWPOS,(u8*)*(u64*)(t+48),w); *(u64*)(t+48)=(u64)w; }
        memcpy(t+sz,t,sz); fx[nf++]=(struct fix){KS,(u8)id,wow_structs[id].s32,(u64)p,t,t+sz}; slot[m+2]=(u64)t; } }
    u64 v=wow_call64(e->fn,slot,(u64)n,&r->fp);
    for(int i=0;i<nf;i++) if(fx[i].kind==KP){ u64 *t=fx[i].t; if(t[0]!=t[1]) *(u32*)fx[i].a=(u32)t[0]; } else to32(fx[i].id,fx[i].t,fx[i].was,(u8*)fx[i].a,fx[i].n);
    if(ov || ov_top) ov_sync();
    if(rk==KN){ if(is_cb(v)) v=fn_to32(v);
      else if((i64)v!=(i64)(i32)v && v>>32 && !e->warned){ e->warned=1; kdbg("  [wow!] %s gives a 32-bit program %p, which it cannot reach\n",e->name,(void*)v); } }
    r->val=v; }
  r->fpkind= rk==KF? 1 : rk==KD? 2 : 0; if(rk!=KL) r->val&=0xFFFFFFFFull;
  r->esp=(u32)(u64)(cdecl_? f+2 : a); r->eip=f[1];
  if(cur->teb32 && cur_teb && cur_teb[0]>=0x10000 && (cur_teb[0]>>32)==0) *(u32*)(cur_teb[0]+0x34)=win32_get_last_error();
  win32_set_context(cur);                                                /* the call may have switched processes: this one's GS, FS and page tables */
  if(bkl_work) gate_work(); else bkl_unlock();
}

/* ---- the kernel calls a function of the program: a[] its Win64 arguments (from boot.S, still on the program's stack, without the lock) ---- */
u64 wow_callback(u32 idx, u64 *a){
  const struct cb *c=&cbs[idx]; const u8 *s=wow_pool+wow_cbs[c->type]; int rk=s[1], cnt=s[2]; s+=3; u32 w[32]; int n=0, nf=0; struct fix fx[8];
  int id0= c->type==CB_WNDPROC? msg_struct((u32)a[1],a[2],a[3]) : -1;
  for(int i=0;i<cnt;i++){ int k=*s++, id= k==KS||k==Ks||k==KC? *s++ : 0; u64 v=a[i]; if(i==3 && id0>=0){ k=KS; id=id0; }
    switch(k){
      case KL: w[n++]=(u32)v; w[n++]=(u32)(v>>32); break;
      case KP: if(v>=0x10000){ u32 *t=__builtin_alloca(8); t[0]=t[1]=(u32)*(u64*)v; fx[nf++]=(struct fix){KP,0,0,v,t,t+1}; v=(u64)t; } w[n++]=(u32)v; break;
      case KS: case Ks: if(id==WS_OVERLAPPED){ w[n++]=ov_out(v); break; }
        if(v>=0x10000 && (i64)v>0){ u32 sz=(wow_structs[id].s32+15u)&~15u; u8 *t=__builtin_alloca(2*sz+48); to32(id,(u8*)v,0,t,wow_structs[id].s32);
          if(id==WS_tagNCCALCSIZE_PARAMS && *(u32*)(t+48)>=0x10000){ u8 *q=t+2*sz; to32(WS_tagWINDOWPOS,(u8*)*(u64*)(v+48),0,q,wow_structs[WS_tagWINDOWPOS].s32); *(u32*)(t+48)=(u32)(u64)q; }
          memcpy(t+sz,t,sz); fx[nf++]=(struct fix){KS,(u8)id,0,v,t,t+sz}; v=(u64)t; }
        w[n++]=(u32)v; break;
      case KC: w[n++]=fn_to32(v); break;
      default: w[n++]=(u32)v; }
  }
  u64 r=wow_call32(c->fn,w,(u32)n);
  for(int i=0;i<nf;i++) if(fx[i].kind==KP){ u32 *t=fx[i].t; if(t[0]!=t[1]) *(u64*)fx[i].a=(u64)(i64)(i32)t[0]; } else back64(fx[i].id,fx[i].t,fx[i].was,(u8*)fx[i].a);
  return rk==KL? r : (u64)(i64)(i32)r;
}
static u32 call32(u32 fn, u32 a, u32 b, u32 c, u32 n){ u32 w[3]={a,b,c}; return (u32)PROG(~0ull,wow_call32(fn,w,n)); }
#define CALL32(fn) call32(fn,0,0,0,0)

/* ================= the program's view of the C runtime's variables ================= */
struct wdata { u32 acmdln, wcmdln, adjust_fdiv, fmode, commode, argc, argv, wargv, environ_, wenviron, initenv, winitenv, pgmptr, wpgmptr, osver, winver, winmajor, winminor;
  u32 iob[3*8], lconv[24], host[3], hostp[16]; u8 hostb[256]; };
static struct wdata *wds[MAXPROC];
static struct wdata *wdata_of(int pid){ if(pid<0 || pid>=MAXPROC) pid=0; if(!wds[pid]) wds[pid]=vmem_alloc32(sizeof(struct wdata)); if(!wds[pid]) kernel_panic("no memory for a 32-bit program"); return wds[pid]; }
#define WD wdata_of(cur->pid)
#define P32(p) ((u32)(u64)(p))
static u32 data_import(const char *name, int pid){
  struct wdata *d=wdata_of(pid);
  #define D(n,f) if(!strcmp(name,n)) return P32(&d->f);
  D("_acmdln",acmdln) D("_wcmdln",wcmdln) D("_adjust_fdiv",adjust_fdiv) D("_fmode",fmode) D("_commode",commode) D("__argc",argc) D("__argv",argv) D("__wargv",wargv)
  D("_environ",environ_) D("_wenviron",wenviron) D("__initenv",initenv) D("__winitenv",winitenv) D("_iob",iob) D("_pgmptr",pgmptr) D("_wpgmptr",wpgmptr)
  D("_osver",osver) D("_winver",winver) D("_winmajor",winmajor) D("_winminor",winminor)
  #undef D
  return 0;
}
static u64 file_to64(u32 f){                                               /* stdin, stdout and stderr are elements of an array of 32-byte FILEs in a 32-bit program */
  u32 b=P32(WD->iob); if(f>=b && f<b+96) return ((u64 (WINAPI*)(u32))R("msvcrt","__acrt_iob_func"))((f-b)/32);
  return (u64)(i64)(i32)f;
}
static u32 list32(u64 *v){ u32 n=0; if(v) while(v[n]) n++; u32 *l=heap_alloc_prog(4*n+4); if(!l) return 0; for(u32 i=0;i<n;i++) l[i]=(u32)v[i]; l[n]=0; return P32(l); }
static void args_ready(void){                                              /* argc, argv, the environment: lists of 32-bit pointers, made on first use */
  struct wdata *d=WD; if(d->argv) return;
  d->argc=(u32)cur->argc; d->argv=list32((u64*)cur->argvp); int c=0; u64 *v=0, *en=0; ((int (WINAPI*)(int*,u64**,u64**,int,void*))R("msvcrt","__wgetmainargs"))(&c,&v,&en,0,0);
  d->wargv=list32(v); d->wenviron=d->winitenv=list32(en); d->environ_=d->initenv=list32(*(u64**)((u64 (WINAPI*)(void))R("msvcrt","__p__environ"))());
}
static u32 WINAPI o___getmainargs(u32 *c, u32 *v, u32 *e){ args_ready(); *c=WD->argc; *v=WD->argv; if(e) *e=WD->environ_; return 0; }
static u32 WINAPI o___wgetmainargs(u32 *c, u32 *v, u32 *e){ args_ready(); *c=WD->argc; *v=WD->wargv; if(e) *e=WD->wenviron; return 0; }
#define PV(n,f) static u32 WINAPI o_##n(void){ args_ready(); return P32(&WD->f); }
PV(__p___argc,argc) PV(__p___argv,argv) PV(__p___wargv,wargv) PV(__p__environ,environ_) PV(__p__wenviron,wenviron) PV(__p__acmdln,acmdln) PV(__p__wcmdln,wcmdln) PV(__p__fmode,fmode) PV(__p__commode,commode) PV(__p___initenv,initenv)
static u32 WINAPI o_narrow_env(void){ args_ready(); return WD->environ_; }
static u32 WINAPI o_wide_env(void){ args_ready(); return WD->wenviron; }
static u32 WINAPI o___iob_func(void){ return P32(WD->iob); }
static u32 WINAPI o___acrt_iob_func(u32 i){ return P32(WD->iob+8*(i%3)); }
static u32 WINAPI o__initterm(u32 *b, u32 *e){ for(;b<e;b++) if(*b) CALL32(*b); return 0; }
static u32 WINAPI o__initterm_e(u32 *b, u32 *e){ for(;b<e;b++) if(*b){ u32 r=CALL32(*b); if(r) return r; } return 0; }
/* tables of functions for the end (_onexit_t): three pointers, first, last, end */
static u32 WINAPI o__initialize_onexit_table(u32 *t){ if(!t) return ~0u; t[0]=t[1]=t[2]=0; return 0; }
static u32 WINAPI o__register_onexit_function(u32 *t, u32 fn){
  if(t[1]==t[2]){ u32 n=(t[1]-t[0])/4, m= n? 2*n : 32; void *p= t[0]? heap_realloc((void*)(u64)t[0],4*m) : heap_alloc_prog(4*m); if(!p) return ~0u; t[0]=P32(p); t[1]=t[0]+4*n; t[2]=t[0]+4*m; }
  *(u32*)(u64)t[1]=fn; t[1]+=4; return 0;
}
static u32 WINAPI o__execute_onexit_table(u32 *t){ while(t[1]>t[0]){ t[1]-=4; u32 f=*(u32*)(u64)t[1]; if(f) CALL32(f); } if(t[0]) heap_free((void*)(u64)t[0]); t[0]=t[1]=t[2]=0; return 0; }
static u32 WINAPI o___dllonexit(u32 fn, u32 *b, u32 *e){ u32 n=(*e-*b)/4; void *p= *b? heap_realloc((void*)(u64)*b,4*n+4) : heap_alloc_prog(4); if(!p) return 0; *b=P32(p); ((u32*)p)[n]=fn; *e=*b+4*n+4; return fn; }
static u32 WINAPI o_zero(void){ return 0; }
/* the old runtime's time_t has 32 bits */
static i32 WINAPI o_time(i32 *t){ i64 v=((i64 (WINAPI*)(i64*))R("msvcrt","_time64"))(0); if(t) *t=(i32)v; return (i32)v; }
static u64 with_time(const char *fn, const i32 *t){ if(!t) return 0; i64 v=*t; return ((u64 (WINAPI*)(i64*))R("msvcrt",fn))(&v); }
static u64 WINAPI o_localtime(const i32 *t){ return with_time("_localtime64",t); }
static u64 WINAPI o_gmtime(const i32 *t){ return with_time("_gmtime64",t); }
static u64 WINAPI o_ctime(const i32 *t){ return with_time("_ctime64",t); }
static i32 WINAPI o_mktime(void *tm){ return (i32)((i64 (WINAPI*)(void*))R("msvcrt","_mktime64"))(tm); }
static u32 stat32(u32 r, const u8 *s, u8 *o){                              /* struct _stat64 -> struct _stat: 32-bit size and times */
  if(r) return r; memset(o,0,36); memcpy(o,s,20); *(u32*)(o+20)=(u32)*(u64*)(s+24); for(int i=0;i<3;i++) *(u32*)(o+24+4*i)=(u32)*(u64*)(s+32+8*i); return 0;
}
static u32 WINAPI o__stat(const char *p, u8 *o){ u8 s[64]; return stat32(((u32 (WINAPI*)(const void*,void*))R("msvcrt","_stat64"))(p,s),s,o); }
static u32 WINAPI o__wstat(const u16 *p, u8 *o){ u8 s[64]; return stat32(((u32 (WINAPI*)(const void*,void*))R("msvcrt","_wstat64"))(p,s),s,o); }
static u32 WINAPI o__fstat(u32 h, u8 *o){ u8 s[64]; return stat32(((u32 (WINAPI*)(u32,void*))R("msvcrt","_fstat64"))(h,s),s,o); }
static u32 WINAPI o_localeconv(void){                                       /* ten strings, then bytes */
  u64 *l=((u64 *(WINAPI*)(void))R("msvcrt","localeconv"))(); u32 *d=WD->lconv; for(int i=0;i<10;i++) d[i]=(u32)l[i]; memcpy(d+10,l+10,8); return P32(d);
}

/* ================= locks: the 32-bit structures are shorter, so these are the program's own (the same rules as in thread.c) ================= */
struct cs32 { u32 dbg; i32 lock, rec; u32 owner, sem, spin; };
static int expired32(u32 t0, u32 ms){ return ms!=0xFFFFFFFFu && ticks-t0>=ms; }
static void wait_while(const char *what, volatile u32 *w, u32 mask){ thread_note_wait(what,(u64)w,0); while(*w&mask) idle_wait(); thread_end_wait(); }
static u32 WINAPI o_cs_init(struct cs32 *c, u32 spin){ memset(c,0,sizeof *c); c->lock=-1; c->spin=spin&0xFFFFFF; return 1; }
static u32 WINAPI o_cs_init0(struct cs32 *c){ o_cs_init(c,0); return 0; }
static u32 WINAPI o_cs_enter(struct cs32 *c){
  u32 me=thread_cur_tid(); if(c->rec>0 && c->owner==me){ c->rec++; return 0; }
  if(c->rec>0) wait_while("EnterCriticalSection",(volatile u32*)&c->rec,~0u);
  c->owner=me; c->rec=1; c->lock=0; return 0;
}
static u32 WINAPI o_cs_leave(struct cs32 *c){ if(c->rec>0 && --c->rec==0){ c->owner=0; c->lock=-1; SCHED_WAKE(); } return 0; }
static u32 WINAPI o_cs_try(struct cs32 *c){ u32 me=thread_cur_tid(); if(c->rec>0 && c->owner!=me) return 0; if(c->rec>0) c->rec++; else { c->owner=me; c->rec=1; c->lock=0; } return 1; }
static u32 WINAPI o_cs_spin(struct cs32 *c, u32 n){ u32 o=c->spin; c->spin=n; return o; }
static u32 WINAPI o_word0(u32 *p){ *p=0; return 0; }                            /* InitializeSRWLock, InitializeConditionVariable, InitOnceInitialize */
static u32 WINAPI o_srw_x(volatile u32 *l){ if(*l) wait_while("AcquireSRWLockExclusive",l,~0u); *l=1; return 0; }
static u32 WINAPI o_srw_xr(volatile u32 *l){ *l=0; SCHED_WAKE(); return 0; }
static u32 WINAPI o_srw_s(volatile u32 *l){ if(*l&1) wait_while("AcquireSRWLockShared",l,1); *l+=2; return 0; }
static u32 WINAPI o_srw_sr(volatile u32 *l){ if(*l>=2) *l-=2; SCHED_WAKE(); return 0; }
static u32 WINAPI o_srw_tx(volatile u32 *l){ if(*l) return 0; *l=1; return 1; }
static u32 WINAPI o_srw_ts(volatile u32 *l){ if(*l&1) return 0; *l+=2; return 1; }
static u32 WINAPI o_cv_wake(volatile u32 *c){ *c+=2; SCHED_WAKE(); return 0; }
static int cv_wait32(volatile u32 *c, u32 gen, u32 ms){ thread_note_wait("SleepConditionVariable",(u64)c,0); int ok=1; for(u32 t0=ticks; *c==gen; ){ if(expired32(t0,ms)){ ok=0; break; } idle_wait(); } thread_end_wait(); return ok; }
static u32 WINAPI o_cv_cs(volatile u32 *c, struct cs32 *cs, u32 ms){
  u32 gen=*c; i32 rec=cs->rec; cs->rec=0; cs->owner=0; cs->lock=-1; SCHED_WAKE(); int ok=cv_wait32(c,gen,ms); o_cs_enter(cs); cs->rec=rec;
  if(!ok) win32_set_last_error(1460); return (u32)ok;
}
static u32 WINAPI o_cv_srw(volatile u32 *c, volatile u32 *l, u32 ms, u32 fl){
  u32 gen=*c; if(fl&1) o_srw_sr(l); else o_srw_xr(l); int ok=cv_wait32(c,gen,ms); if(fl&1) o_srw_s(l); else o_srw_x(l);
  if(!ok) win32_set_last_error(1460); return (u32)ok;
}
static u32 WINAPI o_once_begin(volatile u32 *o, u32 fl, u32 *pending, u32 *ctx){
  if(!(fl&2)) while(*o==1) idle_wait();
  if(*o&2){ *pending=0; if(ctx) *ctx=*o&~3u; return 1; }
  *pending=1; if(!(fl&2)) *o=1; return 1;
}
static u32 WINAPI o_once_done(volatile u32 *o, u32 fl, u32 ctx){ *o= fl&4? 0 : (ctx&~3u)|2; SCHED_WAKE(); return 1; }
static u32 WINAPI o_once(volatile u32 *o, u32 fn, u32 param, u32 *ctx){
  u32 pend; o_once_begin(o,0,&pend,ctx); if(!pend) return 1; u32 c[2]={0,0};
  if(!fn || !call32(fn,P32(o),param,P32(c),3)){ *o=0; SCHED_WAKE(); return 0; }
  o_once_done(o,0,c[0]); if(ctx) *ctx=c[0]; return 1;
}
static u32 WINAPI o_slist_init(u32 *h){ h[0]=h[1]=0; return 0; }                /* SLIST_HEADER: the first entry, the depth */
static u32 WINAPI o_slist_push(u32 *h, u32 *e){ u32 o=h[0]; *e=o; h[0]=P32(e); h[1]++; return o; }
static u32 WINAPI o_slist_pop(u32 *h){ u32 e=h[0]; if(e){ h[0]=*(u32*)(u64)e; h[1]--; } return e; }
static u32 WINAPI o_slist_flush(u32 *h){ u32 e=h[0]; h[0]=h[1]=0; return e; }
static u32 WINAPI o_slist_depth(u32 *h){ return h[1]&0xFFFF; }

/* ================= kernel32 and others whose signature does not tell the whole story ================= */
static u32 import(const char *dll, const char *name, int pid, int need);
static u32 WINAPI o_GetProcAddress(u64 h, u64 name){
  char ord[12]; const char *n=(const char*)name; if(name<0x10000){ ksnprintf(ord,sizeof ord,"#%u",(u32)name); n=ord; }
  int real; u64 f=(u64)dll_getproc(h,(const char*)name,&real); if(real){ if(!f) win32_set_last_error(127); return (u32)f; }        /* a DLL that was loaded from a file, or the program */
  const char *dll=win32_fake_name(h); u32 r=import(dll? dll : "kernel32",n,cur->pid,0); if(!r) win32_set_last_error(127); return r;
}
static u32 WINAPI o_GetSystemInfo(u32 *s){
  extern int ncpu; (void)ncpu; memset(s,0,36); s[1]=4096; s[2]=0x10000; s[3]=0x7FFEFFFF; s[4]=1; s[5]=1; s[6]=586; s[7]=0x10000; *(u16*)(s+8)=6; return 0;       /* one processor: 32-bit programs all run on the first core */
}
static u32 WINAPI o_GetNativeSystemInfo(u32 *s){ o_GetSystemInfo(s); *(u16*)s=9; return 0; }
static u32 WINAPI o_GlobalMemoryStatus(u32 *m){
  #define CAP(v) ((v)>0x7FFFFFFFull? 0x7FFFFFFFu : (u32)(v))
  u64 t=mm_total(), f=mm_free(); m[0]=32; m[1]= t? (u32)(100-f*100/t) : 0; m[2]=CAP(t); m[3]=CAP(f); m[4]=CAP(2*t); m[5]=CAP(t+f); m[6]=0x7FFE0000; m[7]=0x7F000000; return 0;
}
static u32 WINAPI o_IsWow64Process(u64 h, u32 *o){ int p= h>=0x8000 && h<0x8000+MAXPROC? (int)(h-0x8000) : cur->pid; if(o) *o=procs[p].used && procs[p].img.is32; return 1; }
static u32 WINAPI o_IsWow64Process2(u64 h, u16 *p, u16 *m){ u32 w; o_IsWow64Process(h,&w); if(p) *p= w? 0x14C : 0; if(m) *m=0x8664; return 1; }
static u32 WINAPI o_VirtualQuery(u64 a, u8 *o, u32 n){
  u8 b[48]; memset(b,0,48); u64 r=((u64 (WINAPI*)(u64,void*,u64))R("kernel32","VirtualQuery"))(a,b,48); if(!r || n<28) return 0; to32(WS_MEMORY_BASIC_INFORMATION,b,0,o,28); return 28;
}
static u32 WINAPI o_VirtualQueryEx(u64 h, u64 a, u8 *o, u32 n){ (void)h; return o_VirtualQuery(a,o,n); }
static u32 format_message(const char *fn, u32 fl, u64 src, u32 id, u32 lang, u64 buf, u32 n, u32 args){
  u64 a[32], p; memset(a,0,sizeof a); if(args){ const u32 *w=(const u32*)(u64)args; if(!(fl&0x2000)) w=(const u32*)(u64)*w;
    u32 top=(u32)cur_teb[1]; for(int i=0;i<32 && P32(w+i)!=top;i++) a[i]=WIDE(w+i); }      /* a list of 32-bit words, its length unknown (not beyond the stack) */
  p=(u64)a; u64 out=0; u32 r=((u32 (WINAPI*)(u32,u64,u32,u32,void*,u32,void*))R("kernel32",fn))(fl,src,id,lang,fl&0x100? (void*)&out : (void*)buf,n, args? (fl&0x2000? (void*)a : (void*)&p) : 0);
  if(fl&0x100) *(u32*)buf=(u32)out; return r;                                 /* FORMAT_MESSAGE_ALLOCATE_BUFFER: buf is where the pointer goes */
}
static u32 WINAPI o_FormatMessageA(u32 fl, u64 src, u32 id, u32 lang, u64 buf, u32 n, u32 args){ return format_message("FormatMessageA",fl,src,id,lang,buf,n,args); }
static u32 WINAPI o_FormatMessageW(u32 fl, u64 src, u32 id, u32 lang, u64 buf, u32 n, u32 args){ return format_message("FormatMessageW",fl,src,id,lang,buf,n,args); }
static u32 WINAPI o_PostQueuedCompletionStatus(u64 p, u32 n, u32 key, u32 ov){ return ((u32 (WINAPI*)(u64,u32,u64,u64))R("kernel32","PostQueuedCompletionStatus"))(p,n,key,ov); }     /* (any number will do as the OVERLAPPED) */
static u32 WINAPI o_GetQueuedCompletionStatus(u64 p, u32 *n, u32 *key, u32 *ov, u32 ms){
  u64 k=0, o=0; u32 r=((u32 (WINAPI*)(u64,u32*,u64*,u64*,u32))R("kernel32","GetQueuedCompletionStatus"))(p,n,&k,&o,ms); *key=(u32)k; *ov=ov_out(o); return r;
}
static u32 WINAPI o_GetQueuedCompletionStatusEx(u64 p, u32 *e, u32 max, u32 *got, u32 ms, u32 al){
  u64 t[4*16]; memset(t,0,sizeof t); if(max>16) max=16; u32 r=((u32 (WINAPI*)(u64,void*,u32,u32*,u32,u32))R("kernel32","GetQueuedCompletionStatusEx"))(p,t,max,got,ms,al);
  if(r) for(u32 i=0;i<*got;i++){ e[4*i]=(u32)t[4*i]; e[4*i+1]=ov_out(t[4*i+1]); e[4*i+2]=(u32)t[4*i+2]; e[4*i+3]=(u32)t[4*i+3]; } return r;
}
static u32 WINAPI o_GetTokenInformation(u64 tok, u32 cls, u32 *o, u32 n, u32 *need){
  typedef u32 (WINAPI *gti)(u64,u32,void*,u32,u32*); gti f=(gti)R("advapi32","GetTokenInformation"); u32 dummy; if(!need) need=&dummy;
  if(cls!=1 && cls!=2 && cls!=4 && cls!=5 && cls!=25) return f(tok,cls,o,n,need);
  u64 t[128]; memset(t,0,sizeof t); if(!f(tok,cls,t,sizeof t,need)) return 0;       /* SID_AND_ATTRIBUTES (user, integrity level), a list of them (groups), a lone SID (owner, primary group) */
  int cnt= cls==2? (int)*(u32*)t : 1, st= cls==4||cls==5? 1 : 2; u64 *e= cls==2? t+1 : t; u32 at=(cls==2? 4 : 0)+4u*(u32)(st*cnt), sz=at;
  if(cnt>60) cnt=60; for(int i=0;i<cnt;i++) if(e[st*i]) sz+=8+4*(u32)((u8*)e[st*i])[1];
  *need=sz; if(n<sz || !o){ win32_set_last_error(122); return 0; } if(cls==2) *o++=(u32)cnt; u8 *q=(u8*)(cls==2? o-1 : o)+at;
  for(int i=0;i<cnt;i++){ u8 *sid=(u8*)e[st*i]; if(st==2) o[2*i+1]=(u32)e[2*i+1]; if(!sid){ o[st*i]=0; continue; } u32 l=8+4*(u32)sid[1]; memcpy(q,sid,l); o[st*i]=P32(q); q+=l; }
  return 1;
}
static u32 WINAPI o_NtQueryInformationProcess(u64 h, u32 cls, u32 *o, u32 n, u32 *len){
  typedef u32 (WINAPI *q)(u64,u32,void*,u32,u32*); q f=(q)R("ntdll","NtQueryInformationProcess");
  if(cls==0){ u64 t[6]; if(n!=24) return 0xC0000004; u32 r=f(h,0,t,48,0); if(!r) for(int i=0;i<6;i++) o[i]=(u32)t[i]; if(!r && cur->teb32) o[1]=*(u32*)(cur->teb32+0x30); if(len) *len=24; return r; }
  if(cls==26 || cls==7){ if(n!=4) return 0xC0000004; *o= cls==26; if(len) *len=4; return 0; }     /* ProcessWow64Information, ProcessDebugPort */
  return f(h,cls,o,n,len);
}
/* user32, gdi32 */
static u64 longs(const char *fn, u64 h, i32 i, i64 v, int set){ return set? ((u64 (WINAPI*)(u64,i32,i64))R("user32",fn))(h,i,v) : ((u64 (WINAPI*)(u64,i32))R("user32",fn))(h,i); }
int wm_is_dialog(u64 h);                                                 /* DWLP_DLGPROC: 4 for a 32-bit program, 8 for the kernel */
static u32 WINAPI o_GetWindowLongA(u64 h, i32 i){ if(i==4 && wm_is_dialog(h)) return fn_to32(longs("GetWindowLongPtrA",h,8,0,0)); return i==-4? fn_to32(longs("GetWindowLongPtrA",h,i,0,0)) : (u32)longs("GetWindowLongA",h,i,0,0); }
static u32 WINAPI o_SetWindowLongA(u64 h, i32 i, i32 v){ if(i==4 && wm_is_dialog(h)) return fn_to32(longs("SetWindowLongPtrA",h,8,(i64)cb_stub((u32)v,CB_WNDPROC),1)); return i==-4? fn_to32(longs("SetWindowLongPtrA",h,i,(i64)cb_stub((u32)v,CB_WNDPROC),1)) : (u32)longs(i<0? "SetWindowLongPtrA" : "SetWindowLongA",h,i,v,1); }
static u32 WINAPI o_GetClassLongA(u64 h, i32 i){ u64 v=longs("GetClassLongPtrA",h,i,0,0); return i==-24? fn_to32(v) : (u32)v; }
static u32 WINAPI o_SetClassLongA(u64 h, i32 i, i32 v){ u64 o=longs("SetClassLongPtrA",h,i,i==-24? (i64)cb_stub((u32)v,CB_WNDPROC) : v,1); return i==-24? fn_to32(o) : (u32)o; }
static i32 get_object(const char *fn, u64 h, i32 n, u8 *o){
  typedef i32 (WINAPI *go)(u64,i32,void*); go f=(go)R("gdi32",fn); u32 type=((u32 (WINAPI*)(u64))R("gdi32","GetObjectType"))(h); u8 t[112];
  if(type!=7 && type!=2) return f(h,n,o);
  memset(t,0,sizeof t); i32 r=f(h,type==2? 16 : 104,t); if(r<=0) return r;
  if(type==2){ if(!o) return 12; if(n<12) return 0; memcpy(o,t,8); *(u32*)(o+8)=*(u32*)(t+8); return 12; }                       /* LOGBRUSH */
  if(!o) return 24; if(n<24) return 0; memcpy(o,t,20); *(u32*)(o+20)=*(u32*)(t+24); if(n<84 || r<104) return 24;               /* BITMAP */
  memcpy(o+24,t+32,52); *(u32*)(o+76)=(u32)*(u64*)(t+88); *(u32*)(o+80)=*(u32*)(t+96); return 84;                               /* DIBSECTION */
}
static i32 WINAPI o_GetObjectA(u64 h, i32 n, u8 *o){ return get_object("GetObjectA",h,n,o); }
static i32 WINAPI o_GetObjectW(u64 h, i32 n, u8 *o){ return get_object("GetObjectW",h,n,o); }
/* COM objects are tables of 64-bit functions: until those can be converted, 32-bit programs are told that nothing is there */
static u32 WINAPI o_no_class(void){ return 0x80040154; }                       /* REGDB_E_CLASSNOTREG */
/* ... except DirectInput, whose object is simple: its functions with 32-bit entries. The two that give back a pointer are written again here */
static const u8 *sig_from(const char *t);
static u32 WINAPI o_di_query(u32 o, const u8 *iid, u32 *out){ void *x=0; if(!out) return 0x80004003; u32 r=(u32)((long (WINAPI*)(void*,const u8*,void**))di_methods[0].fn)(&x,iid,&x); *out= r? 0 : o; return r; }
static u32 WINAPI o_di_device(u32 o, u32 guid, u32 *out){ (void)o;(void)guid; if(out) *out=0; return 0x80040154; }
static u32 di_object(const u8 *iid, u32 *out){
  static u32 vt[11], obj; if(!obj){ for(int i=0;i<11;i++) vt[i]=new_stub((u64)(i==0? (void*)o_di_query : i==3? (void*)o_di_device : di_methods[i].fn),sig_from(di_methods[i].sig),di_methods[i].name); obj=P32(vt); }
  return o_di_query(P32(&obj),iid,out);
}
static u32 WINAPI o_CoCreateInstance(const u8 *clsid, u32 outer, u32 ctx, const u8 *iid, u32 *out){ (void)outer;(void)ctx; if(!out) return 0x80004003; *out=0; return di_is_class(clsid)? di_object(iid,out) : 0x80040154; }
static u32 WINAPI o_DirectInput8Create(u32 inst, u32 ver, const u8 *iid, u32 *out, u32 outer){ (void)inst;(void)ver;(void)outer; return di_object(iid,out); }
static u32 WINAPI o_no_interface(void){ return 0x80004001; }                   /* E_NOTIMPL */
static u32 WINAPI o_no_support(void){ win32_set_last_error(50); return 50; }   /* ERROR_NOT_SUPPORTED, as a result */
static u32 WINAPI o_no_support0(void){ win32_set_last_error(50); return 0; }
/* ws2_32: lists of structures with pointers */
static u32 ai32(u64 *a, int wide){                                            /* struct addrinfo: 48 -> 32 bytes, each with its address and name behind it */
  u32 first=0, *prev=&first;
  for(;a;a=(u64*)a[5]){ u32 *s=(u32*)a, al=(u32)a[2], nl=0; const u8 *nm=(const u8*)a[3]; if(nm){ if(wide){ while(((const u16*)nm)[nl]) nl++; nl=2*nl+2; } else nl=(u32)strlen((const char*)nm)+1; }
    u32 *d=heap_alloc_prog(32+128+nl); if(!d) break; d[0]=s[0]; d[1]=s[1]; d[2]=s[2]; d[3]=s[3]; if(al>128) al=128; d[4]=al; d[5]=d[7]=0;
    d[6]=P32(d+8); if(a[4]) memcpy(d+8,(void*)a[4],al); if(nm){ memcpy((u8*)d+160,nm,nl); d[5]=P32(d)+160; } *prev=P32(d); prev=d+7; }
  return first;
}
static u32 addr_info(const char *fn, const char *fr, u64 node, u64 svc, const u32 *hint, u32 *out, int wide){
  u64 h[6]={0,0,0,0,0,0}, *res=0; if(hint) memcpy(h,hint,16); u32 r=((u32 (WINAPI*)(u64,u64,void*,u64**))R("ws2_32",fn))(node,svc,hint? h : 0,&res); *out=0;
  if(!r){ *out=ai32(res,wide); ((void (WINAPI*)(u64*))R("ws2_32",fr))(res); if(!*out) r=8; } return r;
}
static u32 WINAPI o_getaddrinfo(u64 n, u64 s, const u32 *h, u32 *o){ return addr_info("getaddrinfo","freeaddrinfo",n,s,h,o,0); }
static u32 WINAPI o_GetAddrInfoW(u64 n, u64 s, const u32 *h, u32 *o){ return addr_info("GetAddrInfoW","FreeAddrInfoW",n,s,h,o,1); }
static u32 WINAPI o_freeaddrinfo(u32 *a){ while(a){ u32 n=a[7]; heap_free(a); a=(u32*)(u64)n; } return 0; }
static u32 hostent32(u64 *h){                                                 /* struct hostent: name, aliases, family and length, addresses */
  if(!h) return 0; struct wdata *d=WD; u32 l=((u16*)(h+2))[1]; u64 *ad=(u64*)h[3]; int n=0; for(;ad && ad[n] && n<14 && (u32)(n+1)*l<=sizeof d->hostb;n++){ memcpy(d->hostb+n*l,(void*)ad[n],l); d->hostp[n]=P32(d->hostb+n*l); }
  d->hostp[n]=0; d->hostp[15]=0; u32 *o=heap_alloc_prog(16); if(!o) return 0; o[0]=(u32)h[0]; o[1]=P32(&d->hostp[15]); o[2]=*(u32*)(h+2); o[3]=P32(d->hostp); return P32(o);
}
static u32 WINAPI o_gethostbyname(const char *n){ return hostent32(((u64 *(WINAPI*)(const char*))R("ws2_32","gethostbyname"))(n)); }

/* what replaces the function of that name; signature as in mkwow.py's EXTRA */
/* an exception that no frame of the program took: the report, then its end */
static u32 WINAPI o_unhandled(const u32 *r, const u32 *c){
  extern int dll_addr_name(u64 a, char *out, int max); char at[80]; if(!dll_addr_name(r[3],at,sizeof at)) ksnprintf(at,sizeof at,"%x",r[3]);
  kdbg("\n*** %s: unhandled exception %x at %s",cur->name,r[0],at); if(r[0]==0xC0000005) kdbg(" (%s %x)",r[5]? r[5]==8? "running" : "writing" : "reading",r[6]);
  kdbg("\n    eax=%x ebx=%x ecx=%x edx=%x esi=%x edi=%x ebp=%x esp=%x\n    last calls (newest first):",c[44],c[41],c[43],c[42],c[40],c[39],c[45],c[49]);
  for(u32 i=1;i<=6;i++) kdbg(" %s",wow_name(wow_ring[(wow_pos+32-i)&31])); kdbg("\n    stack:");
  u32 top=(u32)cur_teb[1]; int shown=0; for(u32 p=c[49]&~3u; p>=0x10000 && p+4<=top && shown<16; p+=4) if(dll_addr_name(*(u32*)(u64)p,at,sizeof at)){ kdbg(" %s",at); shown++; }
  kdbg("\n"); kprintf("\n%s stopped working: exception %x\n",cur->name,r[0]); cur->crashed=1; proc_exit((int)r[0]);
}
/* the program's own handlers for the whole process. first: AddVectoredExceptionHandler's; otherwise the filter for what no frame took. -1: go on */
static u32 veh32[MAXPROC][16], filter32[MAXPROC];
static u32 WINAPI o_filters(u32 *p, u32 last){
  if(last) return filter32[cur->pid]? call32(filter32[cur->pid],P32(p),0,0,1) : 0;
  for(int i=0;i<16;i++) if(veh32[cur->pid][i] && call32(veh32[cur->pid][i],P32(p),0,0,1)==~0u) return ~0u;
  return 0;
}
static u32 WINAPI o_AddVectoredExceptionHandler(u32 first, u32 fn){
  u32 *v=veh32[cur->pid]; int n=0; while(n<16 && v[n]) n++; if(n==16) return 0;
  if(first){ for(int i=n;i>0;i--) v[i]=v[i-1]; n=0; } v[n]=fn; return fn;
}
static u32 WINAPI o_RemoveVectoredExceptionHandler(u32 fn){ u32 *v=veh32[cur->pid]; for(int i=0;i<16;i++) if(v[i]==fn){ for(;i<15;i++) v[i]=v[i+1]; v[15]=0; return 1; } return 0; }
static u32 WINAPI o_SetUnhandledExceptionFilter(u32 fn){ u32 o=filter32[cur->pid]; filter32[cur->pid]=fn; return o; }
extern char w32__except_handler3[], w32__except_handler4_common[], w32__setjmp3[], w32_longjmp[], w32__ftol[], w32__global_unwind2[], w32__local_unwind2[], w32_RaiseException[], w32_RtlUnwind_entry[], w32_mul64[], w32_udiv64[], w32_urem64[],
  w32_div64[], w32_rem64[], w32_shl64[], w32_shr64[], w32_ushr64[], w32_chkstk[], w32__CIsin[], w32__CIcos[], w32__CItan[], w32__CIasin[], w32__CIacos[], w32__CIatan[], w32__CIatan2[], w32__CIsqrt[], w32__CIlog[], w32__CIlog10[], w32__CIexp[],
  w32__CIfmod[], w32__CIpow[]; extern u32 w32_calls[2];
static const struct { const char *name, *sig; void *fn; } own[]={
  #define O(n,sig) {#n,sig,(void*)o_##n}
  O(__getmainargs,"cINNNIN"), O(__wgetmainargs,"cINNNIN"), O(__p___argc,"cN"), O(__p___argv,"cN"), O(__p___wargv,"cN"), O(__p__environ,"cN"), O(__p__wenviron,"cN"), O(__p__acmdln,"cN"), O(__p__wcmdln,"cN"),
  O(__p__fmode,"cN"), O(__p__commode,"cN"), O(__p___initenv,"cN"), {"_get_initial_narrow_environment","cN",(void*)o_narrow_env}, {"_get_initial_wide_environment","cN",(void*)o_wide_env},
  O(__iob_func,"cN"), O(__acrt_iob_func,"cNI"), O(_initterm,"cINN"), O(_initterm_e,"cINN"), O(_initialize_onexit_table,"cIN"), O(_register_onexit_function,"cINI"), O(_execute_onexit_table,"cIN"),
  O(__dllonexit,"cIINN"), {"_XcptFilter","cIIN",(void*)o_zero}, {"_set_new_handler","cNI",(void*)o_zero}, {"_lock_locales","cv",(void*)o_zero}, {"_unlock_locales","cv",(void*)o_zero}, {"__lconv_init","cI",(void*)o_zero},
  O(time,"cIN"), {"_time32","cIN",(void*)o_time}, O(localtime,"cNN"), {"_localtime32","cNN",(void*)o_localtime}, O(gmtime,"cNN"), {"_gmtime32","cNN",(void*)o_gmtime}, O(ctime,"cNN"), {"_ctime32","cNN",(void*)o_ctime},
  O(mktime,"cIN"), {"_mktime32","cIN",(void*)o_mktime}, O(_stat,"cINN"), O(_wstat,"cINN"), O(_fstat,"cIIN"), {"_stat32","cINN",(void*)o__stat}, {"_wstat32","cINN",(void*)o__wstat}, {"_fstat32","cIIN",(void*)o__fstat}, O(localeconv,"cN"),
  {"InitializeCriticalSection","sIN",(void*)o_cs_init0}, {"InitializeCriticalSectionAndSpinCount","sINI",(void*)o_cs_init}, {"InitializeCriticalSectionEx","sINII",(void*)o_cs_init},
  {"EnterCriticalSection","sIN",(void*)o_cs_enter}, {"LeaveCriticalSection","sIN",(void*)o_cs_leave}, {"TryEnterCriticalSection","sIN",(void*)o_cs_try}, {"DeleteCriticalSection","sIN",(void*)o_zero}, {"SetCriticalSectionSpinCount","sINI",(void*)o_cs_spin},
  {"RtlInitializeCriticalSection","sIN",(void*)o_cs_init0}, {"RtlEnterCriticalSection","sIN",(void*)o_cs_enter}, {"RtlLeaveCriticalSection","sIN",(void*)o_cs_leave}, {"RtlTryEnterCriticalSection","sIN",(void*)o_cs_try}, {"RtlDeleteCriticalSection","sIN",(void*)o_zero},
  {"InitializeSRWLock","sIN",(void*)o_word0}, {"AcquireSRWLockExclusive","sIN",(void*)o_srw_x}, {"ReleaseSRWLockExclusive","sIN",(void*)o_srw_xr}, {"AcquireSRWLockShared","sIN",(void*)o_srw_s}, {"ReleaseSRWLockShared","sIN",(void*)o_srw_sr},
  {"TryAcquireSRWLockExclusive","sIN",(void*)o_srw_tx}, {"TryAcquireSRWLockShared","sIN",(void*)o_srw_ts}, {"InitializeConditionVariable","sIN",(void*)o_word0}, {"WakeConditionVariable","sIN",(void*)o_cv_wake}, {"WakeAllConditionVariable","sIN",(void*)o_cv_wake},
  {"SleepConditionVariableCS","sINNI",(void*)o_cv_cs}, {"SleepConditionVariableSRW","sINNII",(void*)o_cv_srw}, {"InitOnceInitialize","sIN",(void*)o_word0}, {"InitOnceBeginInitialize","sININN",(void*)o_once_begin},
  {"InitOnceComplete","sINII",(void*)o_once_done}, {"InitOnceExecuteOnce","sINIIN",(void*)o_once},
  {"InitializeSListHead","sIN",(void*)o_slist_init}, {"RtlInitializeSListHead","sIN",(void*)o_slist_init}, {"InterlockedPushEntrySList","sINN",(void*)o_slist_push}, {"InterlockedPopEntrySList","sIN",(void*)o_slist_pop},
  {"InterlockedFlushSList","sIN",(void*)o_slist_flush}, {"QueryDepthSList","sIN",(void*)o_slist_depth},
  O(GetProcAddress,"sINN"), O(GetSystemInfo,"sIN"), O(GetNativeSystemInfo,"sIN"), O(GlobalMemoryStatus,"sIN"), O(IsWow64Process,"sINN"), O(IsWow64Process2,"sINNN"), O(VirtualQuery,"sINNI"), O(VirtualQueryEx,"sINNNI"),
  O(FormatMessageA,"sIINIINII"), O(FormatMessageW,"sIINIINII"), O(PostQueuedCompletionStatus,"sINIII"), O(GetQueuedCompletionStatus,"sINNNNI"), O(GetQueuedCompletionStatusEx,"sINNINII"),
  O(GetTokenInformation,"sINININ"), O(NtQueryInformationProcess,"sINININ"), {"ZwQueryInformationProcess","sINININ",(void*)o_NtQueryInformationProcess},
  O(GetWindowLongA,"sINI"), {"GetWindowLongW","sINI",(void*)o_GetWindowLongA}, O(SetWindowLongA,"sINII"), {"SetWindowLongW","sINII",(void*)o_SetWindowLongA},
  O(GetClassLongA,"sINI"), {"GetClassLongW","sINI",(void*)o_GetClassLongA}, O(SetClassLongA,"sINII"), {"SetClassLongW","sINII",(void*)o_SetClassLongA}, O(GetObjectA,"sININ"), O(GetObjectW,"sININ"),
  O(CoCreateInstance,"sINNINN"), O(DirectInput8Create,"sINNNNN"),{"CoCreateInstanceEx","sINNININ",(void*)o_no_class}, {"CoGetClassObject","sINNINN",(void*)o_no_class}, {"DWriteCreateFactory","sIINN",(void*)o_no_interface}, {"SHGetDesktopFolder","sIN",(void*)o_no_interface},
  {"SHCreateItemFromParsingName","sINNNN",(void*)o_no_interface}, {"RoGetActivationFactory","sINNN",(void*)o_no_class}, {"RoActivateInstance","sINN",(void*)o_no_class}, {"SHGetMalloc","sIN",(void*)o_no_interface}, {"SHGetPropertyStoreForWindow","sINNN",(void*)o_no_interface},
  {"GetAdaptersAddresses","sIIINNN",(void*)o_no_support}, {"GetLogicalProcessorInformation","sINN",(void*)o_no_support0}, {"GetLogicalProcessorInformationEx","sIINN",(void*)o_no_support0},
  O(AddVectoredExceptionHandler,"sIII"), O(RemoveVectoredExceptionHandler,"sII"), O(SetUnhandledExceptionFilter,"sII"), {"UnhandledExceptionFilter","sIN",(void*)o_zero}, {"RtlUnhandled32","sINN",(void*)o_unhandled}, {"RtlFilters32","sINI",(void*)o_filters},
  O(getaddrinfo,"sINNNN"), O(GetAddrInfoW,"sINNNN"), O(freeaddrinfo,"sIN"), {"FreeAddrInfoW","sIN",(void*)o_freeaddrinfo}, O(gethostbyname,"sNN"),
};
/* 32-bit code (wow32.c), and other names for the same function */
static const struct { const char *name; char *at; } native[]={
  {"_except_handler3",w32__except_handler3}, {"_except_handler4_common",w32__except_handler4_common}, {"_setjmp3",w32__setjmp3}, {"longjmp",w32_longjmp}, {"_ftol",w32__ftol}, {"_ftol2",w32__ftol}, {"_ftol2_sse",w32__ftol},
  {"_global_unwind2",w32__global_unwind2}, {"_local_unwind2",w32__local_unwind2}, {"RaiseException",w32_RaiseException}, {"RtlUnwind",w32_RtlUnwind_entry},
  {"_allmul",w32_mul64}, {"_alldiv",w32_div64}, {"_allrem",w32_rem64}, {"_aulldiv",w32_udiv64}, {"_aullrem",w32_urem64}, {"_allshl",w32_shl64}, {"_allshr",w32_shr64}, {"_aullshr",w32_ushr64}, {"_chkstk",w32_chkstk}, {"_alloca_probe",w32_chkstk},
  {"_CIsin",w32__CIsin}, {"_CIcos",w32__CIcos}, {"_CItan",w32__CItan}, {"_CIasin",w32__CIasin}, {"_CIacos",w32__CIacos}, {"_CIatan",w32__CIatan}, {"_CIatan2",w32__CIatan2}, {"_CIsqrt",w32__CIsqrt}, {"_CIlog",w32__CIlog},
  {"_CIlog10",w32__CIlog10}, {"_CIexp",w32__CIexp}, {"_CIfmod",w32__CIfmod}, {"_CIpow",w32__CIpow} };
static const struct { const char *name, *is; } renamed[]={ {"??2@YAPAXI@Z","malloc"}, {"??_U@YAPAXI@Z","malloc"}, {"??3@YAXPAX@Z","free"}, {"??_V@YAXPAX@Z","free"}, {"??3@YAXPAXI@Z","free"}, {"??_V@YAXPAXI@Z","free"}, {"?terminate@@YAXXZ","terminate"}, {"_purecall","terminate"} };
/* functions with a window message among their arguments: which one it is */
static const struct { const char *name; u8 at; } msgs[]={ {"DefWindowProcA",1}, {"DefWindowProcW",1}, {"DefDlgProcA",1}, {"DefDlgProcW",1}, {"SendMessageA",1}, {"SendMessageW",1}, {"SendMessageTimeoutA",1}, {"SendMessageTimeoutW",1},
  {"CallWindowProcA",2}, {"CallWindowProcW",2}, {"SendDlgItemMessageA",2}, {"SendDlgItemMessageW",2} };

static const u8 *sig_of(const char *name){
  int lo=0, hi=(int)(sizeof wow_sigs/sizeof *wow_sigs)-1; while(lo<=hi){ int m=(lo+hi)/2, c=strcmp(wow_sigs[m].name,name); if(!c) return wow_pool+wow_sigs[m].sig; if(c<0) lo=m+1; else hi=m-1; } return 0;
}
static const u8 *sig_from(const char *t){                                      /* "sINN" -> the bytes of wow_pool */
  static const char kinds[]="vINLFDPSsCEWVXfA"; u32 n=(u32)strlen(t); u8 *s=kmalloc(n+4,1); if(!s) return 0;
  s[0]=t[0]=='c'; for(u32 i=1;i<n;i++){ u8 k=0; while(kinds[k]!=t[i]) k++; s[i==1? 1 : i+1]=k; } s[2]=(u8)(n-2); return s;
}
static int words_of(const char *name){                                          /* a function that Willows lacks: words of arguments, -1: unknown */
  u64 l=strlen(name); for(unsigned i=0;i<sizeof wow_pops/sizeof *wow_pops;i++) for(const char *p=wow_pops[i].names;*p;){ const char *q=p; while(*q && *q!=' ') q++; if((u64)(q-p)==l && !memcmp(p,name,l)) return wow_pops[i].n; p= *q? q+1 : q; }
  return -1;
}
static int is_crt(const char *dll){ static const char *const c[]={"msvc","ucrt","vcru","api-ms-win-crt"}; for(int i=0;i<4;i++){ int k=0; while(c[i][k] && (dll[k]|32)==(c[i][k]|32)) k++; if(!c[i][k]) return 1; } return 0; }
/* the 32-bit address of dll!name. need: the program imports it, so something must stand there; otherwise (GetProcAddress) 0 if there is none */
static u32 import(const char *dll, const char *name, int pid, int need){
  const char *full=name; if(name[0]=='#'){ const char *n=win32_ordinal(dll,name); if(n) name=n; } if(name[0]=='_' && name[1]=='o' && name[2]=='_') name+=3;       /* (api-ms-win-crt-private: _o_<name>) */
  for(unsigned i=0;i<sizeof renamed/sizeof *renamed;i++) if(!strcmp(renamed[i].name,name)) name=renamed[i].is;
  for(unsigned i=0;i<sizeof native/sizeof *native;i++) if(!strcmp(native[i].name,name)) return P32(native[i].at);
  { u32 d=data_import(name,pid); if(d) return d; }
  for(u32 i=0;i<nent;i++) if(!strcmp(ents[i].name,name) && (need || !ents[i].soft)) return ents[i].stub;
  const u8 *sig=0; u64 fn=0; int soft=0;
  for(unsigned i=0;i<sizeof own/sizeof *own && !fn;i++) if(!strcmp(own[i].name,name)){ sig=sig_from(own[i].sig); fn=(u64)own[i].fn; }
  if(!fn && (sig=sig_of(name))) fn=(u64)win32_resolve(dll,name);
  if(!fn){
    if(!need){ kdbg("  [wow] GetProcAddress: %s has no %s for 32-bit programs\n",dll,full); return 0; }
    int w=words_of(name); if(w<0 && is_crt(dll)) w=0;                            /* cdecl: the caller removes the arguments, whatever their number */
    if(w>=0){ soft=1; u8 *s=kmalloc((u64)w+4,1); if(!s) return 0; s[0]=0; s[1]=KI; s[2]=(u8)w; memset(s+3,KI,(u64)w); sig=s; }
    else { fn=(u64)pe_make_stub(dll,full); sig=sig_from("cI"); }                 /* it cannot even fail without knowing its arguments: the stub ends the program and names it */
  }
  u64 l=strlen(name)+1; char *nm=kmalloc(l,1); if(!nm || !sig) return 0; memcpy(nm,name,l); u32 s=new_stub(fn,sig,nm); if(!s) return 0;
  struct ent *e=&ents[nent-1]; e->soft=(u8)soft; for(const char *p=name;*p;p++) if(!strcmp(p,"scanf") || !strcmp(p,"scanf_s")) e->scan=1;
  for(unsigned i=0;i<sizeof msgs/sizeof *msgs;i++) if(!strcmp(msgs[i].name,name)) e->msg=msgs[i].at;
  return s;
}
u32 wow_import(const char *dll, const char *name, int pid){ return import(dll,name,pid,1); }

/* ---- the 32-bit environment of a process, and of each of its threads ---- */
u8 *wow_teb(struct proc *p, u8 *t, u32 tid, u64 top, u64 lo){                    /* t: 4 KB. The 64-bit TEB's first word points to it, as on Windows */
  memset(t,0,0x1000); *(u32*)t=0xFFFFFFFFu; *(u32*)(t+0x04)=(u32)top; *(u32*)(t+0x08)=(u32)lo; *(u32*)(t+0x18)=P32(t);       /* SEH chain: end; the stack; self */
  *(u32*)(t+0x20)=(u32)p->pid; *(u32*)(t+0x24)=tid; *(u32*)(t+0x30)=P32(p->peb32); return t;
}
/* implicit TLS: the 32-bit TEB's list of blocks says the same as the 64-bit one's */
void wow_tls_sync(u64 *teb){
  if(teb[0]<A32_LO || teb[0]>=A32_HI || !teb[0x58/8]) return; u32 *l=(u32*)(teb[0]+0xC00); const u64 *arr=(const u64*)teb[0x58/8];       /* (in an unused part of the TEB's page) */
  for(int i=0;i<64;i++) l[i]=(u32)arr[i]; *(u32*)(teb[0]+0x2C)=P32(l);
}
void wow_tls_callbacks(u64 list, u64 base, u32 reason){ if(list) for(u32 *cb=(u32*)list; *cb; cb++) call32(*cb,(u32)base,reason,0,3); }
int wow_dll_main(u64 entry, u64 base, u32 reason, u32 reserved){ return (int)call32((u32)entry,(u32)base,reason,reserved,3); }
void wow_init_proc(struct proc *p, const struct pe_image *img){
  static u8 *pebs[MAXPROC];                                              /* a slot's pages are used again by the next program in it */
  u8 *pb=pebs[p->pid]; if(!pb) pb=pebs[p->pid]=vmem_alloc32(0x2000); if(!pb) return; u8 *t=pb+0x1000; memset(pb,0,0x1000); p->peb32=pb;
  if(wow_pool[wow_cbs[CB_WNDPROC]+2]!=4) kernel_panic("wowsig.h: callback 1 is not a window procedure");
  wow_teb(p,t,8+(u32)p->pid*4,img->stack_top,img->stack_lo);
  *(u32*)(pb+0x08)=(u32)img->base; *(u32*)(pb+0x18)=(u32)p->peb[0x30/8]; *(u32*)(pb+0x64)=1;         /* ImageBaseAddress, ProcessHeap, NumberOfProcessors */
  *(u32*)(pb+0xA4)=10; *(u32*)(pb+0xA8)=0; *(u16*)(pb+0xAC)=19045; *(u32*)(pb+0xB0)=2;                /* Windows 10.0.19045 */
  /* ProcessParameters (RTL_USER_PROCESS_PARAMETERS, 32-bit layout) in the same page: the CRT reads Flags at exit (py.exe crashed on a
     NULL here); CommandLine and ImagePathName are UNICODE_STRINGs { u16 len, max; u32 buffer } */
  u8 *pp=pb+0x800; *(u32*)(pb+0x10)=P32(pp);
  *(u32*)(pp+0x00)=*(u32*)(pp+0x04)=0x298; *(u32*)(pp+0x08)=1;           /* MaximumLength, Length; Flags: PARAMS_NORMALIZED */
  { u32 n=0; while(p->cmdline_w[n]) n++; u16 bytes=(u16)(n*2);
    for(int o=0x38;o<=0x40;o+=8){ *(u16*)(pp+o)=bytes; *(u16*)(pp+o+2)=(u16)(bytes+2); *(u32*)(pp+o+4)=P32(p->cmdline_w); } }   /* ImagePathName, CommandLine */
  struct wdata *d=wdata_of(p->pid); memset(d,0,sizeof *d); d->acmdln=P32(p->cmdline); d->wcmdln=P32(p->cmdline_w); d->winmajor=10; d->winver=0xA00; d->osver=19045;
  for(int i=0;i<ov_top;i++) if(ovs[i].pid==p->pid) ovs[i].p=0;            /* (left from the last program in this slot) */
  if(!w32_calls[0]){ w32_calls[0]=import("ntdll","RtlUnhandled32",p->pid,1); w32_calls[1]=import("ntdll","RtlFilters32",p->pid,1); }
  memset(veh32[p->pid],0,sizeof veh32[0]); filter32[p->pid]=0;
  p->teb[0]=(u64)t; p->teb32=t;
  if(img->tls_end>img->tls_start || img->tls_index){                      /* the program's own TLS block is number 0; its image is only there in its own page tables */
    u32 raw=(u32)(img->tls_end-img->tls_start); u8 *b=heap_alloc_for64(p->pid,(u64)raw+img->tls_zero+16); u64 was=mm_space_use(p->cr3);
    if(b && raw) memcpy(b,(void*)img->tls_start,raw); if(img->tls_index) *(u32*)img->tls_index=0; mm_space_use(was); ((u64*)p->teb[0x58/8])[0]=(u64)b; }
  wow_tls_sync(p->teb);
}
void wow_load_fs(struct proc *p){                                      /* FS must address the running 32-bit thread's TEB */
  if(!p->teb32) return; u64 b= cur_teb && cur_teb[0]>=0x10000 && !(cur_teb[0]>>32)? cur_teb[0] : (u64)p->teb32;
  gdt64[4]=0x00CF92000000FFFFull | ((b&0xFFFFFFull)<<16) | (((b>>24)&0xFFull)<<56);
  __asm__ volatile("mov %0,%%fs"::"r"((u16)0x20));
}
void wow_main(struct proc *p){
  u16 cw=0x27F; __asm__ volatile("fldcw %0"::"m"(cw));                    /* doubles are computed with 53 bits, as Windows has it */
  wow_tls_callbacks(p->img.tls_callbacks,p->img.base,1);
  u32 peb=P32(p->peb32); int code=(int)(u32)PROG(~0ull,wow_call32((u32)p->img.entry,&peb,1)); proc_exit(code); }        /* the main thread */
