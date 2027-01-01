#include "tls.h"
/* crypt32: certificates, as programs see them that use Windows' TLS (schannel.c) or look at a certificate themselves: contexts, stores kept in
   memory, chains and base64. Reading a certificate is cert.rs's work, deciding whether to trust one BearSSL's, with the same root certificates as
   our own HTTPS. Windows' system stores ("ROOT", "MY") open but are empty: the roots are built into the kernel as names and keys, without the
   certificates themselves. The structures are the 64-bit ones, so 32-bit programs do not get these functions (mkwow.py). */
typedef i32 BOOL; typedef u32 DWORD;
void win32_set_last_error(u32 e);
#define NOT_FOUND 0x80092004u                                             /* CRYPT_E_NOT_FOUND */
static void *fail(u32 e){ win32_set_last_error(e); return 0; }
struct blob { DWORD n, pad; u8 *p; };
struct algo { char *oid; struct blob params; };
struct bits { DWORD n, pad; u8 *p; DWORD unused, pad2; };
struct extension { char *oid; BOOL critical; DWORD pad; struct blob value; };
struct cert_info { DWORD version, pad; struct blob serial; struct algo sig; struct blob issuer; u64 from, to; struct blob subject; struct algo key_alg; struct bits key, id1, id2; DWORD nexts, pad2; struct extension *exts; };
struct store;
/* CERT_CONTEXT, then what is ours. A certificate lives in a store or by itself; one in a store lives as long as the store, which counts
   the handles to itself and to what is in it */
struct cert { DWORD encoding, pad; u8 *der; DWORD n, pad2; struct cert_info *info; struct store *store;   int refs; struct cert_info i; struct cert_parts at; };
struct store { u32 magic; int refs, n, cap; struct cert **v; };
#define STORE_MAGIC 0x45524F54u
_Static_assert(sizeof(struct cert_info)==208 && __builtin_offsetof(struct cert,store)==32,"Windows' layout");

/* ---- contexts ---- */
static struct cert *cert_new(const u8 *der, u32 n){
  struct cert_parts at; if(!der || !cert_read(der,n,&at)) return fail(0x80093102);                  /* CRYPT_E_ASN1_EOD */
  n=at.size; u64 head=(sizeof(struct cert)+15)&~15ull, ex=head+((n+15)&~15u), txt=ex+(u64)at.nexts*sizeof(struct extension), room=txt+((u64)at.nexts+2)*64+at.serial.len;
  u8 *m=heap_alloc_prog(room); if(!m) return fail(8);
  struct cert *c=(void*)m; c->der=m+head; memcpy(c->der,der,n); c->encoding=1; c->n=n; c->info=&c->i; c->refs=1; c->at=at;
  struct cert_info *i=&c->i; char *t=(char*)m+txt; u8 *d=c->der;
  #define BLOB(b,s) ((b).n=(s).len, (b).p=(s).len? d+(s).at : 0)
  #define OIDTXT(s) (cert_oid_text(d+(s).at,(s).len,t,64), t+=64, t-64)
  i->version=at.version; i->sig.oid=OIDTXT(at.sig_oid); BLOB(i->sig.params,at.sig_params); BLOB(i->issuer,at.issuer); BLOB(i->subject,at.subject); i->from=at.not_before; i->to=at.not_after;
  i->key_alg.oid=OIDTXT(at.key_oid); BLOB(i->key_alg.params,at.key_params); BLOB(i->key,at.key); i->key.unused=at.key_unused;
  i->nexts=at.nexts; i->exts= at.nexts? (void*)(m+ex) : 0;
  for(u32 k=0;k<at.nexts;k++){ struct cert_ext e; if(!cert_ext(d,n,&at.exts,k,&e)){ i->nexts=k; break; } i->exts[k].oid=OIDTXT(e.oid); i->exts[k].critical=(BOOL)e.critical; BLOB(i->exts[k].value,e.value); }
  i->serial.n=at.serial.len; i->serial.p=(u8*)t; for(u32 k=0;k<at.serial.len;k++) t[k]=(char)d[at.serial.at+at.serial.len-1-k];      /* numbers are stored lowest byte first */
  return c;
}
static void store_release(struct store *s){
  if(!s || s->magic!=STORE_MAGIC || --s->refs>0) return;
  for(int i=0;i<s->n;i++) heap_free(s->v[i]); s->magic=0; if(s->v) heap_free(s->v); heap_free(s);
}
static struct cert *cert_ref(struct cert *c){ if(c){ c->refs++; if(c->store) c->store->refs++; } return c; }
static void cert_release(struct cert *c){ if(!c) return; c->refs--; if(c->store) store_release(c->store); else if(c->refs<=0) heap_free(c); }
static struct store *store_new(void){ struct store *s=heap_alloc_prog(sizeof *s); if(!s) return fail(8); s->magic=STORE_MAGIC; s->refs=1; return s; }
static struct store *store_get(void *h){ struct store *s=h; return s && s->magic==STORE_MAGIC? s : 0; }
static struct cert *store_find(struct store *s, const u8 *der, u32 n){ for(int i=0;i<s->n;i++) if(s->v[i]->n==n && !memcmp(s->v[i]->der,der,n)) return s->v[i]; return 0; }
static struct cert *store_add(struct store *s, const u8 *der, u32 n){                                 /* (not a new reference) */
  if(s->n==s->cap){ int k= s->cap? s->cap*2 : 8; struct cert **v=heap_alloc_prog((u64)k*8); if(!v) return fail(8); if(s->v){ memcpy(v,s->v,(u64)s->n*8); heap_free(s->v); } s->v=v; s->cap=k; }
  struct cert *c=cert_new(der,n); if(!c) return 0; c->refs=0; c->store=s; s->v[s->n++]=c; return c;
}
void *cert_context_of_chain(u8 *const *der, const u32 *len, int n){
  struct store *s=store_new(); if(!s) return 0; struct cert *first=0;
  for(int i=0;i<n;i++){ struct cert *c=store_add(s,der[i],len[i]); if(!i) first=c; }
  cert_ref(first); store_release(s); return first;
}
static void *WINAPI c_CertCreateCertificateContext(DWORD enc, const u8 *der, DWORD n){ (void)enc; return cert_new(der,n); }
static void *WINAPI c_CertDuplicateCertificateContext(struct cert *c){ return cert_ref(c); }
static BOOL WINAPI c_CertFreeCertificateContext(struct cert *c){ cert_release(c); return 1; }
static void sha1(const u8 *p, u32 n, u8 *out){ br_sha1_context c; br_sha1_init(&c); br_sha1_update(&c,p,n); br_sha1_out(&c,out); }
static BOOL WINAPI c_CertGetCertificateContextProperty(struct cert *c, DWORD id, void *out, DWORD *n){
  if(!c || !n) return fail(87)!=0; if(id!=3) return fail(NOT_FOUND)!=0;                          /* CERT_SHA1_HASH_PROP_ID; others: none set */
  DWORD had=*n; *n=20; if(!out) return 1; if(had<20) return fail(234)!=0; sha1(c->der,c->n,out); return 1;
}

/* ---- stores ---- */
static void *WINAPI c_CertOpenStore(u64 provider, DWORD enc, u64 prov, DWORD flags, const void *para){ (void)provider;(void)enc;(void)prov;(void)flags;(void)para; return store_new(); }
static void *WINAPI c_CertOpenSystemStore(u64 prov, const void *name){ (void)prov;(void)name; return store_new(); }
static void *WINAPI c_CertDuplicateStore(void *h){ struct store *s=store_get(h); if(s) s->refs++; return s; }
static BOOL WINAPI c_CertCloseStore(void *h, DWORD flags){ (void)flags; struct store *s=store_get(h); if(h && !s) return fail(87)!=0; store_release(s); return 1; }
static BOOL WINAPI c_CertAddEncodedCertificateToStore(void *h, DWORD enc, const u8 *der, DWORD n, DWORD how, struct cert **out){
  (void)enc; struct store *s=store_get(h); if(out) *out=0; if(!s || !der) return fail(87)!=0;
  struct cert *c=store_find(s,der,n);
  if(c && how==1) return fail(0x80092005)!=0;                            /* CERT_STORE_ADD_NEW: CRYPT_E_EXISTS */
  if(!c && !(c=store_add(s,der,n))) return 0;
  if(out) *out=cert_ref(c); return 1;
}
static BOOL WINAPI c_CertAddCertificateContextToStore(void *h, struct cert *c, DWORD how, struct cert **out){
  if(!c) return fail(87)!=0; if(!h){ if(out) *out=cert_ref(c); return 1; } return c_CertAddEncodedCertificateToStore(h,1,c->der,c->n,how,out); }
static int after(struct store *s, struct cert *prev){ int i=0; if(prev){ while(i<s->n && s->v[i]!=prev) i++; i++; } return i; }
static void *WINAPI c_CertEnumCertificatesInStore(void *h, struct cert *prev){
  struct store *s=store_get(h); int i= s? after(s,prev) : 0; struct cert *c= s && i<s->n? cert_ref(s->v[i]) : 0; cert_release(prev); return c? c : fail(NOT_FOUND);
}
static int has_text(struct cert *c, const u16 *w, const char *a){        /* CERT_FIND_SUBJECT_STR: part of the common name or organisation, whatever the case */
  struct span s; const u8 *d=c->der+c->at.subject.at;
  for(int kind=3;kind<=10;kind+=7) if(cert_attribute(d,c->at.subject.len,(u32)kind,&s)) for(u32 i=0;i<s.len;i++){
    u32 k=0; for(;;k++){ u32 x= w? w[k] : (u8)a[k]; if(!x) return 1; if(i+k>=s.len) break; u32 y=d[s.at+i+k]; if(x-'A'<26) x|=32; if(y-'A'<26) y|=32; if(x!=y) break; } }
  return 0;
}
static void *WINAPI c_CertFindCertificateInStore(void *h, DWORD enc, DWORD flags, DWORD type, const void *para, struct cert *prev){
  (void)enc;(void)flags; struct store *s=store_get(h); struct cert *hit=0; const struct blob *b=para; const struct cert *o=para; u32 what=type>>16;
  if(what && !para){ cert_release(prev); return fail(87); }
  for(int i= s? after(s,prev) : 0;s && i<s->n && !hit;i++){ struct cert *c=s->v[i]; u8 id[20]; int ok=0;
    switch(what){
      case 0: ok=1; break;                                                 /* CERT_FIND_ANY */
      case 1: if(b->n==20){ sha1(c->der,c->n,id); ok=!memcmp(id,b->p,20); } break;                                   /* SHA1_HASH */
      case 2: { struct blob *v= (type&0xFFFF)==4? &c->i.issuer : &c->i.subject; ok= v->n==b->n && !memcmp(v->p,b->p,b->n); break; }       /* SUBJECT_NAME, ISSUER_NAME */
      case 7: ok=has_text(c,0,para); break; case 8: ok=has_text(c,para,0); break;      /* SUBJECT_STR */
      case 11: { const struct cert_info *w=para; ok= w->serial.n==c->i.serial.n && !memcmp(w->serial.p,c->i.serial.p,w->serial.n) && w->issuer.n==c->i.issuer.n && !memcmp(w->issuer.p,c->i.issuer.p,w->issuer.n); break; }   /* SUBJECT_CERT */
      case 12: ok= o->i.issuer.n==c->i.subject.n && !memcmp(o->i.issuer.p,c->i.subject.p,c->i.subject.n); break;      /* ISSUER_OF */
      case 13: ok= o->n==c->n && !memcmp(o->der,c->der,c->n); break;          /* EXISTING */
      default: kdbg("  [crypt32] looking for a certificate by %x is not supported\n",type); i=s->n; }
    if(ok) hit=c; }
  cert_ref(hit); cert_release(prev); return hit? hit : fail(NOT_FOUND);
}

/* ---- what a certificate says ---- */
static struct extension *WINAPI c_CertFindExtension(const char *oid, DWORD n, struct extension *e){ for(DWORD i=0;oid && e && i<n;i++) if(!strcmp(e[i].oid,oid)) return &e[i]; return 0; }
static u32 name_text(struct cert *c, DWORD type, DWORD flags, u16 *out, u32 max){                     /* returns the length with the 0; max 0: only that */
  const struct span *nm= flags&1? &c->at.issuer : &c->at.subject; const u8 *d=c->der+nm->at, *p=0; u32 len=0; struct span s;
  if(!(flags&1) && (type==6 || type==4 || type==5)){ struct extension *e=c_CertFindExtension("2.5.29.17",c->i.nexts,c->i.exts);
    if(type!=6 && cert_attribute(d,nm->len,3,&s)) e=0;                   /* a display name: the alternative name only when there is no other */
    for(u32 k=0;e && !p;k++){ int kind=cert_alt_name(e->value.p,e->value.n,k,&s); if(kind<0) break; if(kind==2){ p=e->value.p+s.at; len=s.len; } } }
  if(!p && type!=1 && (cert_attribute(d,nm->len,3,&s) || cert_attribute(d,nm->len,10,&s))){ p=d+s.at; len=s.len; }
  if(!max) return len+1; if(len>max-1) len=max-1; for(u32 i=0;i<len;i++) out[i]=p[i]<128? p[i] : '?'; out[len]=0; return len+1;
}
static DWORD WINAPI c_CertGetNameStringW(struct cert *c, DWORD type, DWORD flags, void *para, u16 *out, DWORD n){ (void)para; if(!c) return 0; return name_text(c,type,flags,out,out? n : 0); }
static DWORD WINAPI c_CertGetNameStringA(struct cert *c, DWORD type, DWORD flags, void *para, char *out, DWORD n){
  (void)para; if(!c) return 0; if(!out || !n) return name_text(c,type,flags,0,0); u16 w[256]; u32 k=name_text(c,type,flags,w,n<256? n : 256); for(u32 i=0;i<k;i++) out[i]=(char)w[i]; return k;
}
/* CryptDecodeObject(Ex): only alternative names (CERT_ALT_NAME_INFO), which programs compare with the server's name */
static BOOL decode(u64 type, const u8 *der, DWORD n, DWORD flags, void *out, DWORD *size){
  int san= type==12 || (type>0xFFFF && (!strcmp((const char*)type,"2.5.29.17") || !strcmp((const char*)type,"2.5.29.7")));
  if(!size) return fail(87)!=0;
  if(!san){ if(type>0xFFFF) kdbg("  [crypt32] decoding \"%s\" is not supported\n",(const char*)type); else kdbg("  [crypt32] decoding structure %u is not supported\n",(u32)type); return fail(2)!=0; }
  struct span s; u32 cnt=0, need=16; int kind; for(;(kind=cert_alt_name(der,n,cnt,&s))>=0;cnt++) need+=24+((s.len*2+2+7)&~7u);
  if(!cnt) return fail(0x80093102)!=0;
  u8 *o=out; if(flags&0x8000){ o=heap_alloc_prog(need); if(!o) return fail(8)!=0; *(u8**)out=o; } else if(!out){ *size=need; return 1; } else if(*size<need){ *size=need; return fail(234)!=0; }
  *size=need; memset(o,0,need); *(u32*)o=cnt; *(u8**)(o+8)=o+16; u8 *t=o+16+cnt*24;
  for(u32 k=0;k<cnt;k++){ kind=cert_alt_name(der,n,k,&s); u8 *e=o+16+k*24; *(u32*)e=(u32)kind+1;                        /* CERT_ALT_NAME_...: one more than the tag */
    if(kind==1 || kind==2 || kind==6){ *(u16**)(e+8)=(u16*)t; for(u32 i=0;i<s.len;i++) ((u16*)t)[i]=der[s.at+i]; }       /* text: an address, a host name, a URL */
    else { *(u32*)(e+8)=s.len; *(u8**)(e+16)=t; memcpy(t,der+s.at,s.len); }
    t+=(s.len*2+2+7)&~7u; }
  return 1;
}
static BOOL WINAPI c_CryptDecodeObjectEx(DWORD enc, u64 type, const u8 *der, DWORD n, DWORD flags, void *para, void *out, DWORD *size){ (void)enc;(void)para; return decode(type,der,n,flags,out,size); }
static BOOL WINAPI c_CryptDecodeObject(DWORD enc, u64 type, const u8 *der, DWORD n, DWORD flags, void *out, DWORD *size){ (void)enc; return decode(type,der,n,flags&~0x8000u,out,size); }

/* ---- can it be trusted? ---- */
/* BearSSL's answer for a chain, the server's certificate first. name: what the certificate must be for (0: not checked); roots: 0 for the built-in
   ones, or a store with the only ones that count. */
static int chain_check(struct cert **v, int n, const char *name, struct store *roots){
  size_t na; const br_x509_trust_anchor *a=tls_anchors(&na); br_x509_trust_anchor *own=0; br_x509_decoder_context *dec=0; int err=BR_ERR_X509_NOT_TRUSTED;
  br_ssl_client_context *sc=heap_alloc(sizeof *sc); br_x509_minimal_context *xc=heap_alloc(sizeof *xc); if(!sc || !xc) goto out;
  if(roots){ na=0; if(!roots->n) goto out; own=heap_alloc((u64)roots->n*sizeof *own); dec=heap_alloc((u64)roots->n*sizeof *dec); if(!own || !dec) goto out;
    for(int i=0;i<roots->n;i++){ struct cert *c=roots->v[i]; br_x509_decoder_init(&dec[i],0,0); br_x509_decoder_push(&dec[i],c->der,c->n); br_x509_pkey *k=br_x509_decoder_get_pkey(&dec[i]); if(!k) continue;
      own[na].dn.data=c->i.subject.p; own[na].dn.len=c->i.subject.n; own[na].flags= br_x509_decoder_isCA(&dec[i])? BR_X509_TA_CA : 0; own[na++].pkey=*k; }
    a=own; }
  br_ssl_client_init_full(sc,xc,a,na); tls_set_time(xc);                  /* (the client only because it gives the verifier its algorithms) */
  const br_x509_class **x=&xc->vtable; (*x)->start_chain(x,name);
  for(int i=0;i<n;i++){ (*x)->start_cert(x,v[i]->n); (*x)->append(x,v[i]->der,v[i]->n); (*x)->end_cert(x); }
  err=(int)(*x)->end_chain(x);
out: if(sc) heap_free(sc); if(xc) heap_free(xc); if(own) heap_free(own); if(dec) heap_free(dec); return err;
}
struct engine { u32 magic; struct store *roots; };
#define ENGINE_MAGIC 0x4E474E45u
static BOOL WINAPI c_CertCreateCertificateChainEngine(const u8 *cfg, struct engine **out){
  if(!cfg || !out) return fail(87)!=0; struct engine *e=heap_alloc_prog(sizeof *e); if(!e) return fail(8)!=0;
  e->magic=ENGINE_MAGIC; e->roots= *(const u32*)cfg>=72? store_get(*(void *const*)(cfg+64)) : 0; if(e->roots) e->roots->refs++; *out=e; return 1;      /* hExclusiveRoot */
}
static void WINAPI c_CertFreeCertificateChainEngine(struct engine *e){ if((u64)e>0xFFFF && e->magic==ENGINE_MAGIC){ e->magic=0; store_release(e->roots); heap_free(e); } }
struct element { DWORD size, pad; struct cert *c; DWORD err, info; u64 rest[4]; };
struct simple { DWORD size, err, info, n; struct element **v; u64 rest[2]; };
#define CHAINMAX 10
struct chain { DWORD size, err, info, n; struct simple **v; DWORD nlower, pad; void *lower; DWORD fresh[2], flags; u8 id[16]; DWORD pad2;   /* CERT_CHAIN_CONTEXT; then ours */
  struct simple *pv[1], s; struct element *pe[CHAINMAX], e[CHAINMAX]; struct store *roots; int refs; };
_Static_assert(sizeof(struct element)==56 && sizeof(struct simple)==40 && __builtin_offsetof(struct chain,pv)==72,"Windows' layout");
static int same(const struct blob *a, const struct blob *b){ return a->n==b->n && !memcmp(a->p,b->p,a->n); }
static BOOL WINAPI c_CertGetCertificateChain(struct engine *eng, struct cert *leaf, const u64 *when, void *extra, const void *para, DWORD flags, void *res, struct chain **out){
  (void)when;(void)para;(void)flags;(void)res; if(!leaf || !out) return fail(87)!=0;
  struct store *more=store_get(extra), *roots= (u64)eng>0xFFFF && eng->magic==ENGINE_MAGIC? eng->roots : 0; struct chain *c=heap_alloc_prog(sizeof *c); if(!c) return fail(8)!=0;
  struct cert *v[CHAINMAX]; int n=0; v[n++]=leaf;
  while(n<CHAINMAX && !same(&v[n-1]->i.issuer,&v[n-1]->i.subject)){ struct cert *up=0; struct store *in[3]={more,leaf->store,roots};
    for(int k=0;k<3 && !up;k++) for(int i=0;in[k] && i<in[k]->n && !up;i++){ struct cert *t=in[k]->v[i]; int seen=0; for(int j=0;j<n;j++) seen|= v[j]==t; if(!seen && same(&t->i.subject,&v[n-1]->i.issuer)) up=t; }
    if(!up) break; v[n++]=up; }
  int e=chain_check(v,n,0,roots), self=same(&v[n-1]->i.issuer,&v[n-1]->i.subject);
  u32 st= !e? 0 : e==BR_ERR_X509_EXPIRED? 1 : e==BR_ERR_X509_BAD_SIGNATURE? 8 : e==BR_ERR_X509_NOT_TRUSTED && self? 0x20 : 0x10000;      /* NOT_TIME_VALID, NOT_SIGNATURE_VALID, UNTRUSTED_ROOT, PARTIAL_CHAIN */
  c->size=72; c->err=c->s.err=st; c->info=c->s.info=0x100; c->n=1; c->v=c->pv; c->pv[0]=&c->s; c->s.size=40; c->s.n=(u32)n; c->s.v=c->pe; c->refs=1; c->roots=roots; if(roots) roots->refs++;
  for(int i=0;i<n;i++){ c->pe[i]=&c->e[i]; c->e[i].size=56; c->e[i].c=cert_ref(v[i]); c->e[i].err= i==(st==1||st==8? 0 : n-1)? st : 0; c->e[i].info= same(&v[i]->i.issuer,&v[i]->i.subject)? 0xC : 4; }
  if(e) kdbg("  [crypt32] a certificate chain of %d is not trusted: %s\n",n,tls_errtxt(e));
  *out=c; return 1;
}
static void WINAPI c_CertFreeCertificateChain(struct chain *c){ if(!c || --c->refs>0) return; for(u32 i=0;i<c->s.n;i++) cert_release(c->e[i].c); store_release(c->roots); heap_free(c); }
static void *WINAPI c_CertDuplicateCertificateChain(struct chain *c){ if(c) c->refs++; return c; }
static BOOL WINAPI c_CertVerifyCertificateChainPolicy(u64 policy, struct chain *c, const u8 *para, u32 *st){
  if(!c || !st) return fail(87)!=0; u32 fl= para? *(const u32*)(para+4) : 0, err=c->err; const u8 *x= para? *(u8 *const*)(para+8) : 0; st[2]=st[3]=0;
  if(policy<1 || policy>4){ kdbg("  [crypt32] certificate policy %p is not supported\n",(void*)policy); return fail(2)!=0; }
  u32 checks= policy==4 && x && *(const u32*)x>=24? *(const u32*)(x+8) : 0; const u16 *w= policy==4 && x && *(const u32*)x>=24? *(u16 *const*)(x+16) : 0;
  if((fl&0x10) || (checks&0x100)) err&=~0x10020u; if((fl&7) || (checks&0x2000)) err&=~1u;            /* what the program does not mind: an unknown issuer, the date */
  st[1]= err&8? 0x80096004 : err&0x20? 0x800B0109 : err&0x10000? 0x800B010A : err&1? 0x800B0101 : 0;      /* BAD signature, UNTRUSTEDROOT, CHAINING, EXPIRED */
  if(!st[1] && w && !(checks&0x1000)){ char name[256]; int i=0; for(;w[i] && i<255;i++) name[i]= w[i]<128? (char)w[i] : '?'; name[i]=0;
    struct cert *v[CHAINMAX]; for(u32 k=0;k<c->s.n;k++) v[k]=c->e[k].c; if(chain_check(v,(int)c->s.n,name,c->roots)==BR_ERR_X509_BAD_SERVER_NAME) st[1]=0x800B010F; }      /* CERT_E_CN_NO_MATCH */
  return 1;
}

/* ---- text and bytes ---- */
static int b64(u32 c){ return c-'A'<26? (int)(c-'A') : c-'a'<26? (int)(c-'a'+26) : c-'0'<10? (int)(c-'0'+52) : c=='+'? 62 : c=='/'? 63 : -1; }
static int at_line(const char *s, u32 n, u32 i){ return i+5<=n && !memcmp(s+i,"-----",5); }
static BOOL unbase64(const char *s, u32 n, DWORD how, u8 *out, DWORD *size, DWORD *skip, DWORD *used){       /* how: 0 with its BEGIN line, 1 without, 2 as it is, 6 and 7 find out */
  u32 i=0, k=0, acc=0; int bits=0, pad=0, head=0; if(!size) return fail(87)!=0; if(how>2 && how!=6 && how!=7){ kdbg("  [crypt32] text format %u is not supported\n",how); return fail(87)!=0; }
  if(how!=2) for(u32 j=0;j+11<=n;j++) if(!memcmp(s+j,"-----BEGIN ",11)){ head=1; i=j+11; while(i<n && !at_line(s,n,i)) i++; i+=5; if(skip) *skip=j; break; }
  if((how==0 && !head) || (how==1 && head)) return fail(13)!=0; if(skip && !head) *skip=0;
  if(how!=2){ for(;i<n;i++){ u32 c=(u8)s[i]; if(c<=' ') continue; if(head && at_line(s,n,i)) break; if(c=='='){ pad++; continue; } int v=b64(c); if(v<0 || pad){ bits=-1; break; }
      acc=acc<<6|(u32)v; bits+=6; if(bits>=8){ bits-=8; if(out && k<*size) out[k]=(u8)(acc>>bits); k++; } }
    if(bits<0 || bits==6 || pad>2){ if(how!=6 || head) return fail(13)!=0; k=0; how=2; } }
  if(how==2){ k=n; if(out) memcpy(out,s,n<*size? n : *size); }
  u32 had=*size; *size=k; if(used) *used= how==2? 2 : head? 0 : 1; if(out && k>had) return fail(234)!=0; return 1;
}
static BOOL WINAPI c_CryptStringToBinaryA(const char *s, DWORD n, DWORD how, u8 *out, DWORD *size, DWORD *skip, DWORD *used){ if(!s) return fail(87)!=0; return unbase64(s,n? n : (u32)strlen(s),how&0xFFFF,out,size,skip,used); }
static BOOL WINAPI c_CryptStringToBinaryW(const u16 *w, DWORD n, DWORD how, u8 *out, DWORD *size, DWORD *skip, DWORD *used){
  if(!w) return fail(87)!=0; if(!n) while(w[n]) n++; char *s=heap_alloc((u64)n+1); if(!s) return fail(8)!=0; for(u32 i=0;i<n;i++) s[i]= w[i]<128? (char)w[i] : '?';
  BOOL r=unbase64(s,n,how&0xFFFF,out,size,skip,used); heap_free(s); return r;
}
static BOOL to_text(const u8 *d, DWORD n, DWORD how, char *a, u16 *w, DWORD *size){
  DWORD kind=how&0xFFF, k=0, col=0; int cr=!(how&0xC0000000u), lf=!(how&0x40000000); if(!d || !size) return fail(87)!=0;
  if(kind!=0 && kind!=1 && kind!=12){ kdbg("  [crypt32] text format %u is not supported\n",kind); return fail(87)!=0; }
  DWORD max= a || w? *size : 0;
  #define OUT(ch) do{ if(k<max){ if(a) a[k]=(char)(ch); else w[k]=(u8)(ch); } k++; }while(0)
  #define TEXT(t) for(const char *q_=(t);*q_;q_++) OUT(*q_)
  #define EOL() do{ if(cr) OUT('\r'); if(lf) OUT('\n'); }while(0)
  static const char al[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", hx[]="0123456789abcdef";
  if(kind==0){ TEXT("-----BEGIN CERTIFICATE-----"); EOL(); }
  if(kind==12){ for(DWORD i=0;i<n;i++){ OUT(hx[d[i]>>4]); OUT(hx[d[i]&15]); } EOL(); }
  else { for(DWORD i=0;i<n;i+=3){ u32 v=(u32)d[i]<<16|(i+1<n? (u32)d[i+1]<<8 : 0)|(i+2<n? d[i+2] : 0); OUT(al[v>>18]); OUT(al[v>>12&63]); OUT(i+1<n? al[v>>6&63] : '='); OUT(i+2<n? al[v&63] : '='); if((col+=4)==64){ EOL(); col=0; } } if(col) EOL(); }
  if(kind==0){ TEXT("-----END CERTIFICATE-----"); EOL(); }
  OUT(0); if(!a && !w){ *size=k; return 1; } if(k>max){ *size=k; return fail(234)!=0; } *size=k-1; return 1;      /* written: the length without the 0 */
}
static BOOL WINAPI c_CryptBinaryToStringA(const u8 *d, DWORD n, DWORD how, char *out, DWORD *size){ return to_text(d,n,how,out,0,size); }
static BOOL WINAPI c_CryptBinaryToStringW(const u8 *d, DWORD n, DWORD how, u16 *out, DWORD *size){ return to_text(d,n,how,0,out,size); }
/* a certificate in memory, as it is or as base64 (what curl does with the files of a CA bundle); nothing else is recognised */
static BOOL WINAPI c_CryptQueryObject(DWORD kind, const struct blob *b, DWORD want, DWORD fmt, DWORD flags, DWORD *enc, DWORD *content, DWORD *format, void **store, void **msg, void **ctx){
  (void)fmt;(void)flags; if(store) *store=0; if(msg) *msg=0; if(ctx) *ctx=0; if(kind!=2 || !b || !b->p || !(want&2)) return fail(0x80092009)!=0;                     /* CRYPT_E_NO_MATCH */
  struct cert *c=0; DWORD n=b->n, used=2; u8 *t=0;
  if(n && b->p[0]!=0x30){ t=heap_alloc((u64)n+1); if(!t) return fail(8)!=0; if(unbase64((const char*)b->p,n,7,t,&n,0,&used)) c=cert_new(t,n); heap_free(t); } else c=cert_new(b->p,n);
  if(!c) return fail(0x80092009)!=0;
  if(enc) *enc=1; if(content) *content=1; if(format) *format= used==2? 1 : 2; if(store){ struct store *s=store_new(); if(s) store_add(s,c->der,c->n); *store=s; } if(ctx) *ctx=c; else cert_release(c); return 1;
}
static void *WINAPI c_PFXImportCertStore(const void *pfx, const u16 *pw, DWORD flags){ (void)pfx;(void)pw;(void)flags; kdbg("  [crypt32] certificates with a private key (.pfx) are not supported\n"); return fail(0x80092002); }

#define C(n) {"crypt32", #n, c_##n}
const struct export crypt32_exports[]={
  C(CertCreateCertificateContext), C(CertDuplicateCertificateContext), C(CertFreeCertificateContext), C(CertGetCertificateContextProperty), C(CertOpenStore), {"crypt32","CertOpenSystemStoreA",c_CertOpenSystemStore},
  {"crypt32","CertOpenSystemStoreW",c_CertOpenSystemStore}, C(CertDuplicateStore), C(CertCloseStore), C(CertAddEncodedCertificateToStore), C(CertAddCertificateContextToStore), C(CertEnumCertificatesInStore),
  C(CertFindCertificateInStore), C(CertFindExtension), C(CertGetNameStringA), C(CertGetNameStringW), C(CryptDecodeObject), C(CryptDecodeObjectEx), C(CertCreateCertificateChainEngine),
  C(CertFreeCertificateChainEngine), C(CertGetCertificateChain), C(CertFreeCertificateChain), C(CertDuplicateCertificateChain), C(CertVerifyCertificateChainPolicy), C(CryptStringToBinaryA),
  C(CryptStringToBinaryW), C(CryptBinaryToStringA), C(CryptBinaryToStringW), C(CryptQueryObject), C(PFXImportCertStore),
};
const unsigned crypt32_nexports=sizeof crypt32_exports/sizeof *crypt32_exports;
