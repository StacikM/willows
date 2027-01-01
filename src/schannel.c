#include "tls.h"
/* Schannel: TLS 1.2 for Windows programs, through SSPI (secur32). The program moves the bytes over its own socket; this turns what it received
   into what it should send (InitializeSecurityContext, until the connection is set up), then text into records and back (EncryptMessage,
   DecryptMessage). BearSSL does the work, one engine per connection.
   Only the client side, without a certificate of its own. Certificates are checked here, against Mozilla's roots, the date and the server's
   name, unless the program says that it does that itself (SCH_CRED_MANUAL_CRED_VALIDATION). Nobody asks whether a certificate was revoked:
   programs that want that (git) get no error. 32-bit programs do not get these functions: the structures are the 64-bit ones. */
typedef u32 DWORD; typedef i32 STATUS;
struct sechandle { u64 lo, hi; };
struct secbuf { u32 n, type; u8 *p; };
struct secdesc { u32 ver, n; struct secbuf *v; };
enum { B_EMPTY, B_DATA, B_TOKEN, B_EXTRA=5, B_TRAILER, B_HEADER, B_MISSING=4, B_ALPN=18 };
#define OK 0
#define CONTINUE ((STATUS)0x00090312)
#define CLOSED ((STATUS)0x00090317)                                       /* SEC_I_CONTEXT_EXPIRED: the other side said goodbye */
#define INCOMPLETE ((STATUS)0x80090318)
#define BAD_HANDLE ((STATUS)0x80090301)
#define UNSUPPORTED ((STATUS)0x80090302)
#define BAD_TOKEN ((STATUS)0x80090308)
#define NO_MEMORY ((STATUS)0x80090300)
#define CRED_MAGIC 0x44455243u
#define CTX_MAGIC 0x54585443u
#define MAXCERTS 10
struct cred { u32 magic, flags; };
struct ctx { u32 magic, flags; int ready, closing, hdr, xerr; char name[256], alpn[128]; const char *protos[8];
  u8 *out; u32 nout, cap;                                                  /* records waiting to be handed to the program */
  const br_x509_class *check;                                              /* our certificate checker: keeps what the server sent, asks BearSSL's */
  br_x509_minimal_context xc; br_x509_decoder_context dec; u8 *der[MAXCERTS]; u32 len[MAXCERTS], got; int ncert;
  br_ssl_client_context sc; u8 io[BR_SSL_BUFSIZE_BIDI]; };

/* ---- the certificate checker ---- */
#define CTX_OF(x) ((struct ctx*)((u8*)(x)-__builtin_offsetof(struct ctx,check)))
#define MANUAL 8
#define NO_NAME 4                                                         /* SCH_CRED_NO_SERVERNAME_CHECK */
static void x_start(const br_x509_class **x, const char *name){ struct ctx *c=CTX_OF(x); const br_x509_class **m=&c->xc.vtable; (*m)->start_chain(m, c->flags&NO_NAME? 0 : name); br_x509_decoder_init(&c->dec,0,0); }
static void x_cert(const br_x509_class **x, uint32_t n){ struct ctx *c=CTX_OF(x); const br_x509_class **m=&c->xc.vtable; (*m)->start_cert(m,n);
  c->got=0; if(c->ncert<MAXCERTS && n && n<=65536 && (c->der[c->ncert]=heap_alloc_prog(n))) c->len[c->ncert]=n; }
static void x_bytes(const br_x509_class **x, const unsigned char *p, size_t n){ struct ctx *c=CTX_OF(x); const br_x509_class **m=&c->xc.vtable; (*m)->append(m,p,n);
  if(c->ncert<MAXCERTS && c->der[c->ncert] && c->got+n<=c->len[c->ncert]){ memcpy(c->der[c->ncert]+c->got,p,n); c->got+=(u32)n; if(!c->ncert) br_x509_decoder_push(&c->dec,p,n); } }
static void x_cert_end(const br_x509_class **x){ struct ctx *c=CTX_OF(x); const br_x509_class **m=&c->xc.vtable; (*m)->end_cert(m);
  if(c->ncert<MAXCERTS && c->der[c->ncert] && c->got==c->len[c->ncert]) c->ncert++; }
static unsigned x_end(const br_x509_class **x){ struct ctx *c=CTX_OF(x); const br_x509_class **m=&c->xc.vtable; c->xerr=(int)(*m)->end_chain(m);
  if(c->flags&MANUAL) return c->ncert && br_x509_decoder_get_pkey(&c->dec)? 0 : BR_ERR_X509_EMPTY_CHAIN;
  return (unsigned)c->xerr; }
static const br_x509_pkey *x_key(const br_x509_class *const *x, unsigned *use){ struct ctx *c=CTX_OF(x); const br_x509_class **m=&c->xc.vtable;
  if(!(c->flags&MANUAL)) return (*m)->get_pkey(m,use); if(use) *use=BR_KEYTYPE_KEYX|BR_KEYTYPE_SIGN; return br_x509_decoder_get_pkey(&c->dec); }
static const br_x509_class checker={ sizeof(br_x509_class*), x_start, x_cert, x_bytes, x_cert_end, x_end, x_key };

/* ---- credentials: what the program wants of its connections ---- */
static int wide_is(const u16 *w, const char *a){ if(!w) return 0; for(;*a;a++,w++) if(*w!=(u8)*a) return 0; return !*w; }
static const char *const packages[]={"Microsoft Unified Security Protocol Provider","Schannel"};
static STATUS acquire(int known, DWORD use, const u32 *a, struct sechandle *h, u64 *until){
  if(!known) return (STATUS)0x80090305;                                    /* SEC_E_SECPKG_NOT_FOUND: NTLM, Kerberos ... */
  if(!h) return BAD_HANDLE; if(!(use&2)){ kdbg("  [schannel] the server side of TLS is not supported\n"); return UNSUPPORTED; }
  u32 flags=0; if(a && a[0]==4){ flags=a[18]; if(a[14] && !(a[14]&0x800)) return (STATUS)0x80090331; }       /* SCHANNEL_CRED; protocols without TLS 1.2: SEC_E_ALGORITHM_MISMATCH */
  else if(a && a[0]==5) flags=a[13];                                         /* SCH_CREDENTIALS */
  else if(a){ kdbg("  [schannel] unknown credentials, version %u\n",a[0]); return (STATUS)0x8009030D; }
  struct cred *c=heap_alloc_prog(sizeof *c); if(!c) return NO_MEMORY; c->magic=CRED_MAGIC; c->flags=flags; h->lo=(u64)c; h->hi=0; if(until) *until=0x7FFFFFFFFFFFFFFFull; return OK;
}
static STATUS WINAPI s_AcquireCredentialsHandleA(const char *who, const char *pkg, DWORD use, void *id, const void *auth, void *fn, void *arg, struct sechandle *h, u64 *until){ (void)who;(void)id;(void)fn;(void)arg; return acquire(pkg && (!strcmp(pkg,packages[0]) || !stricmp(pkg,packages[1])),use,auth,h,until); }
static STATUS WINAPI s_AcquireCredentialsHandleW(const u16 *who, const u16 *pkg, DWORD use, void *id, const void *auth, void *fn, void *arg, struct sechandle *h, u64 *until){ (void)who;(void)id;(void)fn;(void)arg; return acquire(wide_is(pkg,packages[0]) || wide_is(pkg,packages[1]) || wide_is(pkg,"SCHANNEL"),use,auth,h,until); }
static STATUS WINAPI s_FreeCredentialsHandle(struct sechandle *h){ struct cred *c= h? (void*)h->lo : 0; if((u64)c<0x10000 || c->magic!=CRED_MAGIC) return BAD_HANDLE; c->magic=0; heap_free(c); h->lo=0; return OK; }

/* ---- the engine ---- */
static struct ctx *ctx_of(const struct sechandle *h){ struct ctx *c= h? (void*)h->lo : 0; return (u64)c>=0x10000 && c->magic==CTX_MAGIC? c : 0; }
static void ctx_free(struct ctx *c){ c->magic=0; for(int i=0;i<MAXCERTS;i++) if(c->der[i]) heap_free(c->der[i]); if(c->out) heap_free(c->out); memset(&c->sc,0,sizeof c->sc); memset(c->io,0,sizeof c->io); heap_free(c); }
static int drain(struct ctx *c){                                           /* the records BearSSL has ready; 0: none */
  int any=0; for(;;){ size_t n; if(!(br_ssl_engine_current_state(&c->sc.eng)&BR_SSL_SENDREC)) return any; u8 *p=br_ssl_engine_sendrec_buf(&c->sc.eng,&n); if(!p || !n) return any;
    if(c->nout+n>c->cap){ u32 k=(c->nout+(u32)n+4095)&~4095u; u8 *b=heap_alloc_prog(k); if(!b) return any; if(c->out){ memcpy(b,c->out,c->nout); heap_free(c->out); } c->out=b; c->cap=k; }
    memcpy(c->out+c->nout,p,n); c->nout+=(u32)n; br_ssl_engine_sendrec_ack(&c->sc.eng,n); any=1; }
}
static int feed(struct ctx *c, const u8 *p, u32 n){                       /* one whole record. 0: the connection is over, or it does not want it */
  while(n){ size_t k; u8 *b=br_ssl_engine_recvrec_buf(&c->sc.eng,&k); if(!b || !k){ if(drain(c)) continue; return 0; }
    if(k>n) k=n; memcpy(b,p,k); br_ssl_engine_recvrec_ack(&c->sc.eng,k); p+=k; n-=(u32)k; }
  drain(c); return 1;
}
static u32 record(const u8 *p, u32 n){ return n<5? 5 : 5+((u32)p[3]<<8|p[4]); }      /* its length, as far as is known */
static STATUS why(struct ctx *c){                                           /* what BearSSL's error is called on Windows */
  int e=br_ssl_engine_last_error(&c->sc.eng); if(!e) return CLOSED;
  kdbg("  [schannel] %s: %s\n",c->name,tls_errtxt(e));
  switch(e){
    case BR_ERR_X509_NOT_TRUSTED: case BR_ERR_X509_DN_MISMATCH: return (STATUS)0x80090325;        /* SEC_E_UNTRUSTED_ROOT */
    case BR_ERR_X509_EXPIRED: return (STATUS)0x80090328; case BR_ERR_X509_BAD_SERVER_NAME: return (STATUS)0x80090322;      /* SEC_E_CERT_EXPIRED, SEC_E_WRONG_PRINCIPAL */
    case BR_ERR_BAD_CIPHER_SUITE: case BR_ERR_UNSUPPORTED_VERSION: return (STATUS)0x80090331;     /* SEC_E_ALGORITHM_MISMATCH */
    case BR_ERR_BAD_MAC: return (STATUS)0x8009030F;                           /* SEC_E_MESSAGE_ALTERED */
  }
  return e>=32 && e<64? (STATUS)0x80090327 : (STATUS)0x80090326;               /* SEC_E_CERT_UNKNOWN, SEC_E_ILLEGAL_MESSAGE */
}
static struct secbuf *find(const struct secdesc *d, u32 type){ for(u32 i=0;d && i<d->n;i++) if((d->v[i].type&0x0FFFFFFF)==type) return &d->v[i]; return 0; }
static STATUS hand_over(struct ctx *c, struct secdesc *out, DWORD req, STATUS st){                    /* what is to be sent, in the program's buffer or in one of ours */
  struct secbuf *b=find(out,B_TOKEN); if(!b) b=find(out,B_EMPTY);
  if(!c->nout){ if(b) b->n=0; return st; }
  if(!b) return BAD_TOKEN;
  if(req&0x100){ u8 *m=heap_alloc_prog(c->nout); if(!m) return NO_MEMORY; b->p=m; }                      /* ISC_REQ_ALLOCATE_MEMORY: FreeContextBuffer is for this */
  else if(!b->p || b->n<c->nout) return (STATUS)0x80090321;                 /* SEC_E_BUFFER_TOO_SMALL */
  memcpy(b->p,c->out,c->nout); b->n=c->nout; b->type=B_TOKEN; c->nout=0; return st;
}
static void set_alpn(struct ctx *c, const struct secbuf *b){               /* SEC_APPLICATION_PROTOCOLS: the protocols that the program would speak ("h2", "http/1.1") */
  const u8 *p=b->p; if(!p || b->n<10 || *(const u32*)(p+4)!=2) return; u32 end=10+*(const u16*)(p+8), at=10, k=0, n=0; if(end>b->n) end=b->n;
  while(at<end && n<8){ u32 l=p[at++]; if(!l || at+l>end || k+l+1>sizeof c->alpn) break; c->protos[n++]=c->alpn+k; memcpy(c->alpn+k,p+at,l); k+=l; c->alpn[k++]=0; at+=l; }
  if(n) br_ssl_engine_set_protocol_names(&c->sc.eng,c->protos,n);
}
static STATUS start(struct cred *cr, const char *name, const struct secdesc *in, struct ctx **out){
  static const u16 suites[]={ BR_TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256, BR_TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256, BR_TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384, BR_TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384,
    BR_TLS_ECDHE_ECDSA_WITH_CHACHA20_POLY1305_SHA256, BR_TLS_ECDHE_RSA_WITH_CHACHA20_POLY1305_SHA256, BR_TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA256, BR_TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256,
    BR_TLS_ECDHE_ECDSA_WITH_AES_256_CBC_SHA384, BR_TLS_ECDHE_RSA_WITH_AES_256_CBC_SHA384, BR_TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA, BR_TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA,
    BR_TLS_ECDHE_ECDSA_WITH_AES_256_CBC_SHA, BR_TLS_ECDHE_RSA_WITH_AES_256_CBC_SHA, BR_TLS_RSA_WITH_AES_128_GCM_SHA256, BR_TLS_RSA_WITH_AES_256_GCM_SHA384 };
  struct ctx *c=heap_alloc_prog(sizeof *c); if(!c) return NO_MEMORY; size_t na; const br_x509_trust_anchor *ta=tls_anchors(&na);
  c->magic=CTX_MAGIC; c->flags=cr->flags; u32 k=0; for(;name[k] && k<255;k++) c->name[k]=name[k]; if(k && c->name[k-1]=='.') c->name[k-1]=0;
  br_ssl_client_init_full(&c->sc,&c->xc,ta,na); tls_set_time(&c->xc); c->check=&checker; br_ssl_engine_set_x509(&c->sc.eng,&c->check);
  br_ssl_engine_set_versions(&c->sc.eng,BR_TLS12,BR_TLS12); br_ssl_engine_set_suites(&c->sc.eng,suites,sizeof suites/sizeof *suites);
  const struct secbuf *al=find(in,B_ALPN); if(al) set_alpn(c,al);
  br_ssl_engine_set_buffer(&c->sc.eng,c->io,sizeof c->io,1);
  if(!br_ssl_client_reset(&c->sc,c->name,0)){ ctx_free(c); return (STATUS)0x80090304; } drain(c); *out=c; return CONTINUE;
}
static int suite_hdr(u16 s){ return s==BR_TLS_ECDHE_ECDSA_WITH_CHACHA20_POLY1305_SHA256 || s==BR_TLS_ECDHE_RSA_WITH_CHACHA20_POLY1305_SHA256? 5 :     /* a record's head, with the nonce that is sent along */
  s==BR_TLS_RSA_WITH_AES_128_GCM_SHA256 || s==BR_TLS_RSA_WITH_AES_256_GCM_SHA384 || (s>=BR_TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256 && s<=BR_TLS_ECDH_RSA_WITH_AES_256_GCM_SHA384)? 13 : 21; }
static STATUS initialize(const struct sechandle *cred, const struct sechandle *old, const char *name, DWORD req, const struct secdesc *in, struct sechandle *h, struct secdesc *out, DWORD *attr, u64 *until){
  struct ctx *c=0; STATUS st; if(attr) *attr=req; if(until) *until=0x7FFFFFFFFFFFFFFFull;                    /* (what was asked for: sequence and replay detection, secrecy, a stream) */
  if(!old || !old->lo){ struct cred *cr= cred? (void*)cred->lo : 0; if((u64)cr<0x10000 || cr->magic!=CRED_MAGIC || !h) return BAD_HANDLE;
    st=start(cr,name? name : "",in,&c); if(!c) return st; h->lo=(u64)c; h->hi=0; return hand_over(c,out,req,st); }
  if(!(c=ctx_of(old))) return BAD_HANDLE; if(h){ h->lo=(u64)c; h->hi=0; }
  if(c->closing){ if(c->closing==1){ br_ssl_engine_close(&c->sc.eng); drain(c); c->closing=2; } return hand_over(c,out,req,OK); }
  if(c->ready) return UNSUPPORTED;                                            /* (renegotiation) */
  struct secbuf *t=find(in,B_TOKEN), *more= in && in->n>1? &in->v[1] : 0; if(!t || (!t->p && t->n)) return BAD_TOKEN; u32 at=0; br_ssl_engine_context *e=&c->sc.eng;
  while(at<t->n && !c->ready){ u32 n=record(t->p+at,t->n-at); if(n>5+16384+2048) return BAD_TOKEN;
    if(n>t->n-at){ if(at) break; if(more && more->type==B_EMPTY){ more->type=B_MISSING; more->n=n-t->n; } return INCOMPLETE; }
    if(!feed(c,t->p+at,n) || br_ssl_engine_current_state(e)==BR_SSL_CLOSED){ st=why(c); return st==CLOSED? (STATUS)0x80090326 : st; } at+=n;
    if(br_ssl_engine_current_state(e)&BR_SSL_SENDAPP){ c->ready=1; c->hdr=suite_hdr(e->session.cipher_suite); } }
  if(!t->n) return INCOMPLETE;
  if(more && more!=t){ more->type= at<t->n? B_EXTRA : B_EMPTY; more->n=t->n-at; if(at<t->n) more->p=t->p+at; }
  return hand_over(c,out,req,c->ready? OK : CONTINUE);
}
static STATUS WINAPI s_InitializeSecurityContextA(const struct sechandle *cred, const struct sechandle *old, const char *name, DWORD req, DWORD r1, DWORD rep, const struct secdesc *in, DWORD r2, struct sechandle *h, struct secdesc *out, DWORD *attr, u64 *until){ (void)r1;(void)rep;(void)r2; return initialize(cred,old,name,req,in,h,out,attr,until); }
static STATUS WINAPI s_InitializeSecurityContextW(const struct sechandle *cred, const struct sechandle *old, const u16 *name, DWORD req, DWORD r1, DWORD rep, const struct secdesc *in, DWORD r2, struct sechandle *h, struct secdesc *out, DWORD *attr, u64 *until){
  (void)r1;(void)rep;(void)r2; char a[256]; int i=0; for(;name && name[i] && i<255;i++) a[i]= name[i]<128? (char)name[i] : '?'; a[i]=0; return initialize(cred,old,a,req,in,h,out,attr,until);
}
static STATUS WINAPI s_DeleteSecurityContext(struct sechandle *h){ struct ctx *c=ctx_of(h); if(!c) return BAD_HANDLE; ctx_free(c); h->lo=0; return OK; }
static STATUS WINAPI s_ApplyControlToken(struct sechandle *h, const struct secdesc *in){                 /* SCHANNEL_SHUTDOWN: the next InitializeSecurityContext gives the goodbye */
  struct ctx *c=ctx_of(h); if(!c) return BAD_HANDLE; struct secbuf *b=find(in,B_TOKEN); if(!b || !b->p || b->n<4) return BAD_TOKEN;
  if(*(u32*)b->p!=1) return UNSUPPORTED; if(!c->closing) c->closing=1; return OK;
}
static STATUS WINAPI s_FreeContextBuffer(void *p){ if(p) heap_free(p); return OK; }

/* ---- the connection is set up: text to records and back ---- */
static STATUS WINAPI s_EncryptMessage(struct sechandle *h, DWORD qop, struct secdesc *m, DWORD seq){
  (void)qop;(void)seq; struct ctx *c=ctx_of(h); if(!c) return BAD_HANDLE; struct secbuf *head=find(m,B_HEADER), *d=find(m,B_DATA), *tail=find(m,B_TRAILER); if(!head || !d || !tail) return BAD_TOKEN;
  br_ssl_engine_context *e=&c->sc.eng; if(c->closing || br_ssl_engine_current_state(e)==BR_SSL_CLOSED) return CLOSED; if(!c->ready) return BAD_HANDLE;
  if(c->nout){ kdbg("  [schannel] %s asked for a new handshake\n",c->name); return (STATUS)0x80090329; }        /* (BearSSL's refusal is a record of its own, which has no place here) */
  size_t room; u8 *p=br_ssl_engine_sendapp_buf(e,&room); if(!p || room<d->n || !d->n) return (STATUS)0x80090329;    /* SEC_E_ENCRYPT_FAILURE */
  memcpy(p,d->p,d->n); br_ssl_engine_sendapp_ack(e,d->n); br_ssl_engine_flush(e,0); drain(c);
  u32 n=c->nout, hd=(u32)c->hdr; c->nout=0; if(n<hd+d->n || record(c->out,n)!=n || head->n<hd || tail->n<n-hd-d->n) return (STATUS)0x80090329;
  memcpy(head->p,c->out,hd); memcpy(d->p,c->out+hd,d->n); tail->n=n-hd-d->n; head->n=hd; memcpy(tail->p,c->out+hd+d->n,tail->n); return OK;
}
static STATUS WINAPI s_DecryptMessage(struct sechandle *h, struct secdesc *m, DWORD seq, DWORD *qop){
  (void)seq; struct ctx *c=ctx_of(h); if(!c) return BAD_HANDLE; if(qop) *qop=0; if(!m || m->n<4) return BAD_TOKEN; struct secbuf *d=find(m,B_DATA); if(!d || !d->p) return BAD_TOKEN; if(!c->ready) return BAD_HANDLE;
  u8 *p=d->p; u32 n=d->n, r=record(p,n), got=0; if(r>5+16384+2048) return (STATUS)0x80090330;              /* SEC_E_DECRYPT_FAILURE */
  br_ssl_engine_context *e=&c->sc.eng; if(br_ssl_engine_current_state(e)==BR_SSL_CLOSED) return CLOSED;
  if(n<r){ struct secbuf *b=find(m,B_EMPTY); if(b){ b->type=B_MISSING; b->n=r-n; } return INCOMPLETE; }
  int fed=feed(c,p,r); u32 hd=(u32)c->hdr;
  for(;;){ size_t k; u8 *t=br_ssl_engine_recvapp_buf(e,&k); if(!t || !k || hd+got+k>r) break; memcpy(p+hd+got,t,k); got+=(u32)k; br_ssl_engine_recvapp_ack(e,k); }
  drain(c); int over=br_ssl_engine_current_state(e)==BR_SSL_CLOSED || !fed; if(over && br_ssl_engine_last_error(e)){ why(c); return (STATUS)0x80090330; }
  m->v[0]=(struct secbuf){hd,B_HEADER,p}; m->v[1]=(struct secbuf){got,B_DATA,p+(hd<r? hd : 0)}; m->v[2]=(struct secbuf){r>hd+got? r-hd-got : 0,B_TRAILER,p+(r>hd+got? hd+got : 0)};
  m->v[3]= n>r? (struct secbuf){n-r,B_EXTRA,p+r} : (struct secbuf){0,B_EMPTY,0};
  return over? CLOSED : OK;
}

/* ---- questions ---- */
static STATUS WINAPI s_QueryContextAttributes(struct sechandle *h, DWORD what, void *out){
  struct ctx *c=ctx_of(h); u32 *o=out; if(!c || !out) return BAD_HANDLE; u16 s=c->sc.eng.session.cipher_suite;
  switch(what){
    case 4: { size_t room; if(!c->ready || !br_ssl_engine_sendapp_buf(&c->sc.eng,&room)) return BAD_HANDLE;                 /* STREAM_SIZES; a little under 16 KB with a CBC cipher */
      o[0]=(u32)c->hdr; o[1]= c->hdr==21? 64 : 16; o[2]= room<16384? (u32)room : 16384; o[3]=4; o[4]= c->hdr==21? 16 : 1; return OK; }
    case 35: { const char *p=br_ssl_engine_get_selected_protocol(&c->sc.eng); memset(o,0,264); if(p){ u32 n=(u32)strlen(p); o[0]=1; o[1]=2; ((u8*)o)[8]=(u8)n; memcpy((u8*)o+9,p,n); } return OK; }       /* APPLICATION_PROTOCOL */
    case 0x53: { if(!c->ncert) return (STATUS)0x8009030E; void *x=cert_context_of_chain(c->der,c->len,c->ncert); if(!x) return NO_MEMORY; *(void**)out=x; return OK; }          /* REMOTE_CERT_CONTEXT */
    case 0x5A: { if(!c->ready) return BAD_HANDLE; int big= s==BR_TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384 || s==BR_TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384 || s==BR_TLS_RSA_WITH_AES_256_GCM_SHA384 || s==BR_TLS_ECDHE_ECDSA_WITH_AES_256_CBC_SHA384 ||
        s==BR_TLS_ECDHE_RSA_WITH_AES_256_CBC_SHA384 || s==BR_TLS_ECDHE_ECDSA_WITH_AES_256_CBC_SHA || s==BR_TLS_ECDHE_RSA_WITH_AES_256_CBC_SHA || c->hdr==5;                      /* CONNECTION_INFO */
      o[0]=0x800; o[1]= big? 0x6610 : 0x660E; o[2]= big? 256 : 128; o[3]=0x800C; o[4]=256; o[5]=0xAE06; o[6]=256; return OK; }
  }
  kdbg("  [schannel] attribute %x of a connection is not known\n",what); return UNSUPPORTED;
}
static STATUS package(void **out, int wide){                                 /* SecPkgInfo, with its texts behind it */
  static const char *const t[]={"Microsoft Unified Security Protocol Provider","Schannel Security Package"}; if(!out) return BAD_HANDLE; u32 w= wide? 2 : 1, a=(u32)strlen(t[0])+1, b=(u32)strlen(t[1])+1; u8 *m=heap_alloc_prog(32+(a+b)*w); if(!m) return NO_MEMORY;
  *(u32*)m=0x107B3; *(u16*)(m+4)=1; *(u16*)(m+6)=14; *(u32*)(m+8)=24576; *(u8**)(m+16)=m+32; *(u8**)(m+24)=m+32+a*w;
  for(u32 i=0;i<a;i++) m[32+i*w]=(u8)t[0][i]; for(u32 i=0;i<b;i++) m[32+(a+i)*w]=(u8)t[1][i]; *out=m; return OK;
}
static STATUS WINAPI s_QuerySecurityPackageInfoA(const char *name, void **out){ return name && (!strcmp(name,packages[0]) || !stricmp(name,packages[1]))? package(out,0) : (STATUS)0x80090305; }
static STATUS WINAPI s_QuerySecurityPackageInfoW(const u16 *name, void **out){ return wide_is(name,packages[0]) || wide_is(name,packages[1])? package(out,1) : (STATUS)0x80090305; }
static STATUS WINAPI s_EnumerateSecurityPackagesA(u32 *n, void **out){ if(n) *n=1; return package(out,0); }
static STATUS WINAPI s_EnumerateSecurityPackagesW(u32 *n, void **out){ if(n) *n=1; return package(out,1); }
static STATUS WINAPI none(void){ return UNSUPPORTED; }

/* ---- the same functions as a table, which is how curl asks for them ---- */
static void *table(int wide){
  if(cur && cur->teb32) return 0;
  static void *t[2][31]; void **f=t[wide]; if(f[0]) return f;
  for(int i=1;i<31;i++) f[i]=(void*)none; f[1]= wide? (void*)s_EnumerateSecurityPackagesW : (void*)s_EnumerateSecurityPackagesA; f[3]= wide? (void*)s_AcquireCredentialsHandleW : (void*)s_AcquireCredentialsHandleA;
  f[4]=s_FreeCredentialsHandle; f[6]= wide? (void*)s_InitializeSecurityContextW : (void*)s_InitializeSecurityContextA; f[9]=s_DeleteSecurityContext; f[10]=s_ApplyControlToken; f[11]=s_QueryContextAttributes;
  f[16]=s_FreeContextBuffer; f[17]= wide? (void*)s_QuerySecurityPackageInfoW : (void*)s_QuerySecurityPackageInfoA; f[5]=f[18]=f[19]=f[23]=0; f[25]=s_EncryptMessage; f[26]=s_DecryptMessage;
  gate_table(f+1,30); f[0]=(void*)1; return f;
}
static void *WINAPI s_InitSecurityInterfaceA(void){ return table(0); }
static void *WINAPI s_InitSecurityInterfaceW(void){ return table(1); }

#define S(n) {"secur32", #n, s_##n}
const struct export schannel_exports[]={
  S(InitSecurityInterfaceA), S(InitSecurityInterfaceW), S(AcquireCredentialsHandleA), S(AcquireCredentialsHandleW), S(FreeCredentialsHandle), S(InitializeSecurityContextA), S(InitializeSecurityContextW),
  S(DeleteSecurityContext), S(ApplyControlToken), S(FreeContextBuffer), S(EncryptMessage), S(DecryptMessage), {"secur32","QueryContextAttributesA",s_QueryContextAttributes}, {"secur32","QueryContextAttributesW",s_QueryContextAttributes},
  S(QuerySecurityPackageInfoA), S(QuerySecurityPackageInfoW), S(EnumerateSecurityPackagesA), S(EnumerateSecurityPackagesW),
};
const unsigned schannel_nexports=sizeof schannel_exports/sizeof *schannel_exports;
