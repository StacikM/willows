/* Host test of the Wi-Fi driver (src/wifi.c) against a pretend QCA9377: QEMU has none. The pretend chip has the copy engines, the boot
   loader and a firmware that answers like the real one, and it is strict: a message that is malformed, too long, sent without credits
   or in the wrong order is a failure. Behind it is a pretend access point, to connect to with a password, exchange keys and send
   traffic; src/wpa.c is checked against published answers. It cannot check that real chips need nothing more. Run by TESTS.sh, or:
     b=third_party/bearssl; rustc --edition 2021 --crate-type staticlib -O -o build/dev/libwifi_rs.a src/rust/src/wifi.rs
     gcc -DWIFI_HOST -O1 -fsanitize=address,undefined -I$b/inc -I$b/src -o build/dev/wifitest tools/dev/wifitest.c build/dev/libwifi_rs.a \
       $b/src/hash/sha1.c $b/src/mac/hmac.c $b/src/symcipher/aes_ct64*.c $b/src/codec/*32?e.c && build/dev/wifitest
   VERBOSE=1 shows the driver's log; FW=dir runs it with real firmware files (firmware.bin, board-2.bin) instead of invented ones. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t i32; typedef int64_t i64;
#define WINAPI
#define barrier() __sync_synchronize()
#define margs va_list
#define __builtin_ms_va_start va_start
#define __builtin_ms_va_end va_end
#define kvsnprintf vsnprintf
#define MAXPROC 16
#define WIFI_MAXBSS 64
struct wifi_bss { u8 bssid[6], ssid_len, channel, ssid[32]; u16 caps, interval; u8 akm, pairwise, group, mfp, wpa1, ht, vht, pad; i32 signal; };
int wifi_parse_bss(const u8 *frame, u32 len, struct wifi_bss *out);
struct wpa_key { u16 info, data_off, data_len, total; u8 replay[8], nonce[32], mic[16]; };
struct wpa_data { u8 gtk[32], gtk_len, gtk_idx, have_rsn, akm, pairwise, group, mfp, pad; };
int wpa_parse_key(const u8 *msg, u32 len, struct wpa_key *out); void wpa_parse_data(const u8 *data, u32 len, struct wpa_data *out);
struct ramfile { const u8 *data; u64 size; int isdir, persist, dirty; };
struct proc { int used, pid; }; static struct proc procs[MAXPROC], *cur=&procs[1];
static volatile u32 ticks; static u32 us; static int fails, verbose; static const char *scene="";
#define CHECK(c,...) do{ if(!(c)){ fails++; printf("FAIL (%s): ",scene); printf(__VA_ARGS__); printf("\n"); } }while(0)
static char lastlog[65536]; static size_t nlog;
static void kdbg(const char *f, ...){ va_list a; char b[1024]; va_start(a,f); vsnprintf(b,sizeof b,f,a); va_end(a); size_t n=strlen(b); if(nlog+n<sizeof lastlog){ memcpy(lastlog+nlog,b,n+1); nlog+=n; } if(verbose) fputs(b,stdout); }
static void kernel_panic(const char *f, ...){ va_list a; va_start(a,f); vprintf(f,a); va_end(a); printf("\n"); exit(2); }
static void *kmalloc(u64 n, u64 al){ static u8 *p; static u64 left; n+=al; if(left<n){ left=n>(16u<<20)? n : 16u<<20; p=mmap(0,left,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_32BIT,-1,0); if(p==MAP_FAILED){ perror("mmap"); exit(2); } }
  u8 *r=(u8*)(((u64)p+al-1)/al*al); memset(r,0xA5,n-al); left-=(u64)(r-p)+n-al; p=r+n-al; return r; }
static void step(void);
static void udelay(u32 n){ us+=n; while(us>=1000){ us-=1000; ticks++; } step(); }
static void idle_wait(void){ ticks++; step(); }
static struct ramfile f_fw, f_b2, f_b; static int no_files;
static struct ramfile f_cfg; static u8 cfg_text[400]; static volatile int klog_save;
static int is_cfg(const char *p){ return !strcmp(p,"/System/wifi.cfg"); }
static struct ramfile *fs_create(const char *p){ CHECK(is_cfg(p),"wrote %s",p); f_cfg.data=cfg_text; f_cfg.size=0; return &f_cfg; }
static int fs_append(struct ramfile *f, const void *d, u64 n){ CHECK(f->size+n<=sizeof cfg_text,"settings of %d bytes",(int)n); memcpy(cfg_text+f->size,d,n); f->size+=n; return 1; }
static int fs_mkdir(const char *p){ (void)p; return 1; }  static void fs_flush(void){}  static int fs_remove(const char *p){ CHECK(is_cfg(p),"removed %s",p); f_cfg.data=0; return 1; }
static void random_bytes(void *b, u32 n){ u8 *p=b; while(n--) *p++=(u8)rand(); }
#include <bearssl.h>
#include "../../src/wpa.c"
static int fs_load(struct ramfile *f){ return f->data!=0; } static const u8 *fs_data(struct ramfile *f){ return f->data; }
static struct ramfile *fs_find(const char *p){ if(is_cfg(p)) return f_cfg.data? &f_cfg : 0; CHECK(!strncmp(p,"/System/firmware/qca9377/",25),"file %s: not an absolute path",p); if(no_files) return 0; return strstr(p,"firmware.bin")? &f_fw : strstr(p,"board-2.bin")? (f_b2.size? &f_b2 : 0) : strstr(p,"board.bin")? (f_b.size? &f_b : 0) : 0; }

/* ---- the chip ---- */
static u32 reg[0x200000/4], cfg[64]; static u8 ram[0x100000];              /* its memory, by the low 20 bits of the address */
static enum { ROM_BOOT, ROM_READY, FW_RUN } phase; static int want_wake; static u32 t_wake, t_init, resets, cold;
static int hello, greeted, flood, mode; enum { M_OK, M_DEAD, M_NOWAKE, M_NOBOOT, M_NOFWREADY, M_CRASHSCAN, M_NOSCAN, M_REFUSE, M_STUCKBMI, M_LYING, M_GONE };
static u8 *lzbuf; static u32 lzn, lzaddr, nlz; static u32 lzlen[8]; static u32 lzhash[8];
static int credit, given, vdevs, chans, scans, filter_ok, ring_ok, n_ev; static u32 scan_t; static int scanning, scan_one, svc_wmi, svc_htt, configured, inited, cfg_go;
static u32 fnv(const u8 *p, u32 n){ u32 h=2166136261u; while(n--) h=(h^*p++)*16777619u; return h; }
static u32 *CR(int i, u32 o){ return &reg[(0x34400+0x400*i+o)/4]; }
static u32 rd(u32 o){
  if(o>=0x200000 || (o&3)){ CHECK(0,"read of register %x",o); return 0; }
  if(mode==M_GONE && resets) return 0xFFFFFFFFu;
  if(o==0x80000) return want_wake && (i32)(ticks-t_wake)>=0 && mode!=M_NOWAKE? 3 : 0;
  if(o<0x80000 && !want_wake) CHECK(0,"register %x read while the chip sleeps",o);
  return reg[o/4];
}
static void ce_reset(void){ for(int i=0;i<8;i++) for(u32 o=0;o<0x60;o+=4) *CR(i,o)=0; }
static void wr(u32 o, u32 v){
  if(o>=0x200000 || (o&3)){ CHECK(0,"write of register %x",o); return; }
  if(o==0x80004){ want_wake=v&1; t_wake=ticks+2; reg[o/4]=v; return; }
  if(o==0x80008){ if(!(reg[o/4]&1) && (v&1)){ cold++; } if((reg[o/4]&1) && !(v&1)){ for(u32 i=0;i<0x20000;i++) reg[i]=0; reg[0x3A000/4]=0x802; want_wake=1; reg[0x80004/4]=1; t_wake=ticks+1; memset(ram,0,sizeof ram); phase=ROM_BOOT; t_init=ticks+30; ce_reset(); configured=cfg_go=inited=0; } reg[o/4]=v; return; }
  if(!want_wake) CHECK(0,"register %x written while the chip sleeps",o);
  if(o==0x800){ if((v&0x40)){ resets++; phase=ROM_BOOT; t_init=ticks+15; v&=~0x40u; configured=cfg_go=inited=0; memset(ram,0,sizeof ram);
      u32 a=0x500; memcpy(ram+0x8F8,&a,4); u32 p1=0x400600, p2=0x400700; memcpy(ram+0x500,&p1,4); memcpy(ram+0x504,&p2,4); u32 fl=0x21; memcpy(ram+0x520,&fl,4); u32 bd=0x402000; memcpy(ram+0x854,&bd,4); u32 of=0x40; memcpy(ram+0x810,&of,4); }
    if((v&1) && !(reg[o/4]&1)) ce_reset(); }
  if(o==0x3A000 && (v&0x2000)) cfg_go=1;
  reg[o/4]=v;
}
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ return b==3 && d==0 && f==0 && mode!=M_DEAD? cfg[o/4] : 0xFFFFFFFFu; }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ if(b||d||f){ if(o==4) cfg[1]=(cfg[1]&0xFFFF0000u)|(v&0xFFFF); else cfg[o/4]=v; } }
static u32 g(const u8 *p, u32 i){ u32 v; memcpy(&v,p+4*i,4); return v; }
static u16 g2(const u8 *p){ u16 v; memcpy(&v,p,2); return v; }
struct cdsc { u32 addr; u16 nbytes, flags; };
static int to_host(int pipe, const u8 *p, u32 n){                          /* a message for the driver: into the next buffer it posted */
  u32 nd=*CR(pipe,0xC), rdi=*CR(pipe,0x48), wri=*CR(pipe,0x40); if(!nd || rdi==wri){ CHECK(0,"no buffer for a message on CE%d",pipe); return 0; }
  struct cdsc *d=(struct cdsc*)(u64)*CR(pipe,8)+rdi; CHECK(d->nbytes==0,"CE%d: buffer %d posted without being cleared",pipe,rdi);
  memcpy((void*)(u64)d->addr,p,n); __sync_synchronize(); d->nbytes=(u16)n; *CR(pipe,0x48)=(rdi+1)&(nd-1); return 1;
}
static void htc(int pipe, int ep, const u8 *p, u32 n){                    /* with a trailer giving back credits when the driver is owed some */
  u8 m[2048]={0}; u32 tr=given? 8 : 0; m[0]=(u8)ep; m[1]=tr? 2 : 0; u32 len=n+tr; m[2]=(u8)len; m[3]=(u8)(len>>8); m[4]=(u8)tr; if(n) memcpy(m+8,p,n);
  if(tr){ u8 *t=m+8+n; t[0]=1; t[1]=4; t[4]=(u8)svc_wmi; t[5]=(u8)given; credit+=given; given=0; }
  to_host(pipe,m,8+len);
}
static u8 ev[2048]; static u32 en;
static void ev_new(u32 id){ memcpy(ev,&id,4); en=4; }
static u8 *ev_tlv(u32 tag, const void *p, u32 n){ u32 h=n|tag<<16; memcpy(ev+en,&h,4); if(p) memcpy(ev+en+4,p,n); else memset(ev+en+4,0,n); u8 *r=ev+en+4; en+=4+n; return r; }
static void ev_send(void){ htc(2,svc_wmi,ev,en); n_ev++; }
static u32 beacon(u8 *o, const char *name, u8 last, int ch, int kind){     /* kind: 0 open, 1 WPA2, 2 WPA3 and WPA2, 3 WEP, 4 802.1X */
  u8 *s=o; memset(o,0,36); o[0]=0x80; memset(o+4,0xFF,6); o[10]=o[16]=2; o[15]=o[21]=last; o[32]=100; o[34]=(u8)(kind? 0x11 : 1); o+=36;
  *o++=0; *o++=(u8)strlen(name); memcpy(o,name,strlen(name)); o+=strlen(name); if(ch){ *o++=3; *o++=1; *o++=(u8)ch; }
  static const u8 r1[]={48,20,1,0,0,15,172,4,1,0,0,15,172,4,1,0,0,15,172,2,0,0}, r2[]={48,24,1,0,0,15,172,4,1,0,0,15,172,4,2,0,0,15,172,2,0,15,172,8,0x80,0}, r4[]={48,20,1,0,0,15,172,4,1,0,0,15,172,4,1,0,0,15,172,1,0,0};
  if(kind==1){ memcpy(o,r1,22); o+=22; }
  if(kind==2){ memcpy(o,r2,26); o+=26; }
  if(kind==4){ memcpy(o,r4,22); o+=22; }
  return (u32)(o-s);
}
static void ev_beacon(const char *name, u8 last, int ch, int kind, int snr, u32 st){
  u8 f[300]={0}; u32 n=beacon(f,name,last,ch,kind); ev_new(0x7001); u32 h[10]={ (u32)(ch? ch : 40),(u32)snr,10,1,n,st }; ev_tlv(44,h,40); ev_tlv(17,f,(n+3)&~3u); ev_send();
}
/* the boot loader's commands */
static void bmi_cmd(const u8 *p, u32 n){
  u32 id=g(p,0), r[3]={0}; int rn=0; if(mode==M_STUCKBMI && nlz>=1) return;
  CHECK(cfg_go,"boot loader command %d before the chip was configured",id); CHECK(n<=256 && !(n&3),"boot loader command %d of %d bytes",id,n);
  switch(id){
    case 8: r[0]=12; r[1]=0x05020001; r[2]=7; rn=12; CHECK(n==4,"info size %d",n); break;
    case 2: CHECK(n==12 && g(p,2)==4,"read size"); memcpy(r,ram+(g(p,1)&0xFFFFF),4); rn=4; break;
    case 3: CHECK(g(p,2)==n-12,"write of %d bytes in a message of %d",g(p,2),n); memcpy(ram+(g(p,1)&0xFFFFF),p+12,n-12); break;
    case 4: CHECK(n==12 && g(p,1)==0x1234,"run at %x",g(p,1)); CHECK(nlz==1 && !lzaddr,"the calibration program was not loaded first"); r[0]=0x15; rn=4; break;
    case 6: r[0]=reg[g(p,1)/4]; if(g(p,1)==0xB2C) r[0]=0x500; rn=4; CHECK(n==8,"register read size"); break;
    case 7: reg[g(p,1)/4]=g(p,2); CHECK(n==12,"register write size"); break;
    case 13: if(lzaddr){ lzlen[nlz&7]=lzn; lzhash[nlz&7]=fnv(lzbuf,lzn); nlz++; } lzaddr=g(p,1); lzn=0; break;
    case 14: CHECK(lzaddr==0x1234,"download to %x",lzaddr); CHECK(g(p,1)==n-8,"download length"); memcpy(lzbuf+lzn,p+8,n-8); lzn+=n-8; break;
    case 1: { u32 v; CHECK(nlz==2 && !lzaddr,"started without firmware (%d downloads)",nlz); memcpy(&v,ram+0x858,4); CHECK(v==1,"no calibration data"); memcpy(&v,ram+0x800,4); CHECK(v==2,"HTC version %d",v);
      memcpy(&v,ram+0x810,4); CHECK(v==(0x40|1u<<9|2u<<12|1u<<3),"options %x",v); memcpy(&v,ram+0x8BC,4); CHECK(v==0x42,"device id %x",v); CHECK(!memcmp(ram+0x2000,"CALIBRATION",11) || getenv("FW"),"calibration data differs");
      greeted=0; phase=FW_RUN; reg[0x3A028/4]=2; svc_wmi=svc_htt=0; credit=given=0; vdevs=chans=filter_ok=ring_ok=inited=scanning=0;
      } break;
    default: CHECK(0,"boot loader command %d",id);
  }
  if(rn) to_host(1,(u8*)r,(u32)rn);
}

static const u8 *need(const u8 **p, u32 *n, u32 tag, u32 len, const char *what){   /* the next TLV has to be this one */
  static u8 zero[2048]; if(*n<4){ CHECK(0,"%s: missing",what); return zero; }
  u32 h=g(*p,0), l=h&0xFFFF; CHECK(h>>16==tag,"%s: tag %d, not %d",what,h>>16,tag); CHECK(len==~0u || l==len,"%s: %d bytes, not %d",what,l,len); if(l>*n-4){ CHECK(0,"%s: longer than the message",what); return zero; }
  const u8 *d=*p+4; *p+=4+l; *n-=4+l; return d;
}
static u32 last_len(const u8 *d){ return g(d-4,0)&0xFFFF; }

/* ---- a pretend access point, and the chip's part in talking to it ---- */
static const u8 AP[6]={2,0,0,0,0,0x77}, ME[6]={2,0x11,0x22,0x33,0x44,0x55}, PC[6]={2,0,0,0,0,0x99}, ALL[6]={255,255,255,255,255,255};
enum { A_OK, A_SILENT, A_REFUSE, A_NOASSOC, A_NOKEYS, A_LIES };             /* how it behaves; A_LIES: message 3 names other security than the beacons */
static struct { int on, how, five, group, open, wmi_mgmt; u8 pmk[32], ptk[48], an[32], gtk[32]; int gidx, gtk_ver;      /* what it is */
  int started, peer, assoc, up, auths, m1, m2, m4, g2, pkeys, gkeys, allowed; u32 t_m1; u64 replay; u8 last3[600]; u32 n3; u32 nmgmt, ndata, eapol_id; u8 got[1600]; u32 ngot; } A;
static u32 *cring, *cidx, crd;
static u32 A_freq(void){ return A.five? 5220 : 2437; }
static u32 ap_rsn(u8 *o, int group){ static const u8 r[]={48,24,1,0,0,15,172,4,2,0,0,15,172,2,0,15,172,4,1,0,0,15,172,2,0,0}; memcpy(o,r,26); o[7]=(u8)(group==1? 2 : 4); return 26; }                /* takes TKIP and AES, like many home routers */
static u32 ap_beacon(u8 *o){ u8 *s=o; memset(o,0,36); o[0]=0x80; memset(o+4,0xFF,6); memcpy(o+10,AP,6); memcpy(o+16,AP,6); o[32]=100; o[34]=(u8)(A.open? 1 : 0x11); o[35]=5; o+=36; memcpy(o,"\0\7My Home",9); o+=9;
  if(!A.open){ o+=ap_rsn(o,A.group); static const u8 w1[]={221,22,0,0x50,0xF2,1,1,0,0,0x50,0xF2,2,1,0,0,0x50,0xF2,2,1,0,0,0x50,0xF2,2}; memcpy(o,w1,24); o+=24; } return (u32)(o-s); }
static void mgmt_up(const u8 *f, u32 n){ ev_new(0x7001); u32 h[10]={ A.five? 44u : 6u,30,10,1,n,0 }; ev_tlv(44,h,40); ev_tlv(17,f,(n+3)&~3u); ev_send(); }
static void ap_mgmt(u8 kind, const u8 *body, u32 n){ u8 f[200]={0}; f[0]=kind; memcpy(f+4,ME,6); memcpy(f+10,AP,6); memcpy(f+16,AP,6); memcpy(f+24,body,n); mgmt_up(f,24+n); }
/* a received frame: into the next buffer of the ring, with the chip's notes in front. enc: 7 none, 4 TKIP, 6 AES */
static u32 rx_put(const u8 *da, const u8 *sa, const u8 *body, u32 n, u32 enc, u32 att, int fmt){
  CHECK(crd!=*cidx,"the receive ring ran empty"); u32 a=cring[crd]; crd=(crd+1)&2047; u8 *b=(u8*)(u64)a; CHECK(!(g(b,1)>>31),"a buffer handed back with its old notes");
  /* the notes, as in ath10k's struct htt_rx_desc_v1: attention is word 1, mpdu_start 3-5 (encryption: top of 3), msdu_start 6-9 (6 length, 7 flow_id_crc,
     8 info1 with the format in bits 8-9). Everything else is random: reading the wrong word must not work by luck (it did once: 7 for 8) */
  for(int i=8;i<300;i++) b[i]=(u8)rand();
  memset(b+300,0xDD,1748); u32 v=att|1u<<31; memcpy(b+4,&v,4); v=enc<<28|(g(b,3)&0x0FFFFFFF); memcpy(b+12,&v,4); v=(u32)fmt<<8|(g(b,8)&~0x300u); memcpy(b+32,&v,4);
  u8 *f=b+300; memset(f,0,24); f[0]=8; f[1]=2; memcpy(f+4,da,6); memcpy(f+10,AP,6); memcpy(f+16,sa,6); memcpy(f+24,"\xAA\xAA\x03\0\0\0",6); memcpy(f+30,body,n); return a;
}
static void rx_tell(const u32 *a, const u32 *len, u32 k){ u8 m[8+8*32]={0x12,16,0,0,0,0,(u8)k,0}; for(u32 i=0;i<k;i++){ memcpy(m+8+8*i,&a[i],4); u16 l=(u16)len[i]; memcpy(m+12+8*i,&l,2); } htc(1,svc_htt,m,8+8*k); }
static void ap_data(const u8 *da, const u8 *sa, const u8 *body, u32 n, u32 enc, u32 att){ u32 a=rx_put(da,sa,body,n,enc,att,1), l=30+n; rx_tell(&a,&l,1); }
static u32 ap_wrap(const u8 *kek, const u8 *in, u32 n, u8 *out){          /* AES key wrap (RFC 3394), written on its own */
  br_aes_ct64_cbcenc_keys k; br_aes_ct64_cbcenc_init(&k,kek,16); u8 a[8]; memset(a,0xA6,8); memcpy(out+8,in,n);
  for(u32 j=0;j<6;j++) for(u32 i=1;i<=n/8;i++){ u8 b[16], iv[16]={0}; memcpy(b,a,8); memcpy(b+8,out+8*i,8); br_aes_ct64_cbcenc_run(&k,iv,b,16); memcpy(a,b,8); a[7]^=(u8)(n/8*j+i); memcpy(out+8*i,b+8,8); }
  memcpy(out,a,8); return n+8; }
static void ap_key(u32 info, const u8 *nonce, const u8 *data, u32 dn, int bad){
  u8 m[600]={0x88,0x8E}, *e=m+2; u32 n=99+dn; A.replay++; e[0]=2; e[1]=3; e[2]=(u8)((n-4)>>8); e[3]=(u8)(n-4); e[4]=2; e[5]=(u8)(info>>8); e[6]=(u8)info; e[8]=16; for(int i=0;i<8;i++) e[9+i]=(u8)(A.replay>>(56-8*i));
  if(nonce) memcpy(e+17,nonce,32); e[97]=(u8)(dn>>8); e[98]=(u8)dn; if(dn) memcpy(e+99,data,dn); if(info&0x100){ br_hmac_key_context k; br_hmac_context c; u8 h[20]; br_hmac_key_init(&k,&br_sha1_vtable,A.ptk,16); br_hmac_init(&c,&k,0); br_hmac_update(&c,e,n); br_hmac_out(&c,h); memcpy(e+81,h,16); if(bad) e[90]^=1; }
  if(info==0x13CA){ memcpy(A.last3,m,2+n); A.n3=2+n; }
  ap_data(ME,AP,m,2+n+3,A.pkeys? 6 : 7,0);                                /* (3 bytes of padding, as on short frames) */
}
static void ap_m1(void){ for(int i=0;i<32;i++) if(!A.m1) A.an[i]=(u8)rand(); A.m1++; A.t_m1=ticks+1000; ap_key(0x8A,A.an,0,0,0); }
static u32 ap_gtk(u8 *d){ u32 l=A.group==1? 32 : 16; if(!A.gtk_ver++) for(int i=0;i<32;i++) A.gtk[i]=(u8)rand(); d[0]=0xDD; d[1]=(u8)(6+l); d[2]=0; d[3]=15; d[4]=172; d[5]=1; d[6]=(u8)A.gidx; d[7]=0; memcpy(d+8,A.gtk,l); return 8+l; }
static u32 ap_pad(u8 *d, u32 n){ if(n&7){ d[n++]=0xDD; while(n&7) d[n++]=0; } return n; }
static void ap_m3(void){ u8 d[200], w[208]; u32 n=ap_rsn(d,A.how==A_LIES? 3-A.group : A.group); n+=ap_gtk(d+n); n=ap_pad(d,n); n=ap_wrap(A.ptk+16,d,n,w); ap_key(0x13CA,A.an,w,n,0); }
static void ap_new_gtk(int bad){ u8 d[200], w[208]; A.gidx=3-A.gidx; for(int i=0;i<32;i++) A.gtk[i]=(u8)rand(); u32 n=ap_pad(d,ap_gtk(d)); n=ap_wrap(A.ptk+16,d,n,w); ap_key(0x1382,0,w,n,bad); if(bad){ A.gidx=3-A.gidx; } }
static void ap_eapol(const u8 *e, u32 n){
  CHECK(n>=99 && e[1]==3 && (u32)(e[2]<<8|e[3])==n-4 && e[4]==2,"key message of %d bytes",n); u32 info=(u32)(e[5]<<8|e[6]), dn=(u32)(e[97]<<8|e[98]); u8 z[300], h[20]; if(n>sizeof z) return; CHECK(dn==n-99,"key data of %d bytes in %d",dn,n);
  u8 rp[8]; for(int i=0;i<8;i++) rp[i]=(u8)(A.replay>>(56-8*i)); CHECK(!memcmp(rp,e+9,8),"answer to another message");
  if(!A.m2 && info==0x10A){ u8 p[48]; wpa_ptk(A.pmk,AP,ME,A.an,e+17,p); memcpy(A.ptk,p,48); }
  memcpy(z,e,n); memset(z+81,0,16); br_hmac_key_context k; br_hmac_context c; br_hmac_key_init(&k,&br_sha1_vtable,A.ptk,16); br_hmac_init(&c,&k,0); br_hmac_update(&c,z,n); br_hmac_out(&c,h); if(memcmp(h,e+81,16)) return;                /* another password */
  if(info==0x10A){ u8 r[22]={48,20,1,0,0,15,172,(u8)(A.group==1? 2 : 4),1,0,0,15,172,4,1,0,0,15,172,2,0,0}; CHECK(dn==22 && !memcmp(e+99,r,22),"message 2: security"); A.m2++; ap_m3(); }
  else if(info==0x30A){ CHECK(!dn && A.m2,"message 4"); A.m4++; }
  else if(info==0x302){ CHECK(!dn && A.m4,"group answer"); A.g2++; }
  else CHECK(0,"key message %x",info);
}
static void ap_got(const u8 *f, u32 n){                                   /* a management frame from the driver */
  A.nmgmt++; CHECK(n>=26 && !memcmp(f+4,AP,6) && !memcmp(f+10,ME,6) && !memcmp(f+16,AP,6),"management frame: addresses"); CHECK(A.peer,"a frame to nobody");
  if(f[0]==0xB0){ A.auths++; CHECK(n==30 && !memcmp(f+24,"\0\0\1\0\0\0",6),"asking to join: contents"); if(A.how==A_SILENT || (A.auths==1 && A.how==A_OK && A.wmi_mgmt)) return;                /* (the first one gets lost) */
    u8 r[6]={0,0,2,0,(u8)(A.how==A_REFUSE? 17 : 0),0}; ap_mgmt(0xB0,r,6); }
  else if(f[0]==0){ const u8 *q=f+28, *end=f+n; int ssid=0, rates=0, rsn=0, pw=0, ch=0; CHECK((f[24]&1) && !!(f[24]&0x10)==!A.open && (f[25]&1),"joining: abilities %x",f[24]|f[25]<<8);
    while(end-q>=2 && q[1]<=end-q-2){ if(q[0]==0) ssid=q[1]==7 && !memcmp(q+2,"My Home",7); if(q[0]==1) rates=q[1]==8 && q[2]==(A.five? 0x8C : 0x82); if(q[0]==48) rsn=1; if(q[0]==33) pw=q[1]==2; if(q[0]==36) ch=q[1]>=2 && !(q[1]&1); q+=2+q[1]; }
    CHECK(q==end,"joining: elements"); CHECK(ssid && rates && rsn==!A.open && pw && ch,"joining: name %d rates %d security %d power %d channels %d",ssid,rates,rsn,pw,ch); if(A.how==A_NOASSOC) return;
    u8 r[16]={0x11,5,0,0,5,0xC0,1,8,0x8C,18,0x98,36,0xB0,72,96,108}; ap_mgmt(0x10,r,16); }
  else if(f[0]==0xC0) A.assoc=0; else CHECK(0,"management frame %x",f[0]);
}
static void ap_tx(const u8 *q, u32 n){                                    /* HTT: a frame to send */
  CHECK(n>=16,"send message of %d bytes",n); u32 mode=q[1]>>5, fl=g2(q+2), len=g2(q+4), id=g2(q+6), at=g(q,2); CHECK((q[1]&0x1F)==1 && (fl&0x3F)==0 && (fl&0x800),"send flags %x %x",q[1],fl); CHECK(g2(q+12)==0xFFFF && g2(q+14)==0,"send: peer"); CHECK(n-16==(((len<50? len : 50)+3)&~3u),"send: %d bytes of the frame",n-16);
  const u8 *f; if(mode==3) f=(u8*)(u64)at; else { const u8 *l=(u8*)(u64)at; CHECK(g(l,1)==len && !g(l,2) && !g(l,3),"send: list"); f=(u8*)(u64)g(l,0); } CHECK(!memcmp(f,q+16,len<50? len : 50),"send: start of the frame");
  if(mode==3){ CHECK((fl>>6&31)==17 && !A.wmi_mgmt,"management: kind %d",fl>>6&31); ap_got(f,len); }
  else { CHECK(mode==1 && (fl>>6&31)==16,"data: format %d, kind %d",mode,fl>>6&31); CHECK(f[0]==8 && !memcmp(f+4,AP,6) && !memcmp(f+10,ME,6) && !memcmp(f+24,"\xAA\xAA\x03\0\0\0",6),"data: header"); CHECK(!!(f[1]&0x40)==(A.pkeys>0) && (f[1]&0x3F)==1,"data: flags %x with %d keys",f[1],A.pkeys);
    if(f[30]==0x88 && f[31]==0x8E){ CHECK(!memcmp(f+16,AP,6),"keys sent to someone else"); static u8 e[300]; u32 k=len-32; if(k<=sizeof e){ memcpy(e,f+32,k); u8 c[6]={7,0,1,0,(u8)id,(u8)(id>>8)}; htc(1,svc_htt,c,6); ap_eapol(e,k); } return; }
    CHECK(A.allowed || A.open,"traffic before the keys"); A.ndata++; memcpy(A.got,f+16,6); memcpy(A.got+6,f+10,6); memcpy(A.got+12,f+30,len-30); A.ngot=len-18; }
  u8 c[6]={7,(u8)(A.ndata%7==3? 2 : 0),1,0,(u8)id,(u8)(id>>8)}; htc(1,svc_htt,c,6);
}
static void ap_reset(void){ A.started=A.peer=A.assoc=A.up=A.auths=A.m1=A.m2=A.m4=A.g2=A.pkeys=A.gkeys=A.allowed=A.gtk_ver=0; A.gidx=1; }
static int ap_cmd(u32 id, const u8 **pp, u32 *pn){                        /* the commands for joining; 0: not one of them */
  const u8 *d; u32 v;
  #define OURS(at) CHECK(!memcmp(d+(at),AP,6),"command %x: address",id)
  if(id==0x5008){ d=need(pp,pn,95,12,"setting"); CHECK(!g(d,0) && ((g(d,1)==48 && g(d,2)==1) || (g(d,1)==3 && g(d,2)==100) || (g(d,1)==7 && g(d,2)==2)),"setting %d = %d",g(d,1),g(d,2)); }
  else if(id==0x5003){ d=need(pp,pn,88,72,"start"); CHECK(!g(d,0) && g(d,2)==100 && g(d,3)==1 && !g(d,4) && !g(d,5),"start: values"); d=need(pp,pn,80,24,"start: channel"); CHECK(g(d,0)==A_freq() && g(d,1)==A_freq() && !g(d,2) && g(d,3)==(A.five? 0u : 1u) && (g(d,4)>>8&0xFF)>0,"start: channel %d mode %d",g(d,0),g(d,3)); need(pp,pn,18,0,"start: end");
    CHECK(vdevs && !A.started,"started twice"); ap_reset(); A.started=1; u32 r[4]={0,0,0,0}; ev_new(0x5001); ev_tlv(40,r,16); ev_send(); }
  else if(id==0x6001){ d=need(pp,pn,97,16,"peer"); OURS(4); CHECK(A.started && !A.peer,"peer before the channel"); A.peer=1; u8 m[12]={3,0,9,0}; memcpy(m+4,AP,6); htc(1,svc_htt,m,12); }
  else if(id==0x6002){ d=need(pp,pn,98,12,"peer end"); OURS(4); CHECK(A.peer,"no peer"); A.peer=0; u8 m[4]={4,0,9,0}; htc(1,svc_htt,m,4); }
  else if(id==0x7008){ d=need(pp,pn,422,28,"management"); CHECK(A.wmi_mgmt,"management by command"); CHECK(!g(d,0) && !g(d,2) && !g(d,4),"management: values"); u32 l=g(d,5), c=((l<64? l : 64)+3)&~3u; CHECK(g(d,6)==c,"management: %d of %d",g(d,6),l); const u8 *f=(u8*)(u64)g(d,3); d=need(pp,pn,17,c,"management: start"); CHECK(!memcmp(d,f,c<l? c : l),"management: contents"); ap_got(f,l); }
  else if(id==0x6005){ d=need(pp,pn,101,76,"joined"); OURS(0); CHECK(!g(d,2) && g(d,3)==1 && g(d,4)==5 && g(d,5)==(A.open? 1u : 0x15u) && g(d,6)==0x511 && g(d,7)==1 && g(d,12)==1 && g(d,14)==(A.five? 0u : 1u) && !g(d,18),"joined: values (flags %x, %x)",g(d,5),g(d,6)); u32 nr=g(d,17); CHECK(nr==(A.five? 8u : 12u),"joined: %d rates",nr);
    d=need(pp,pn,17,(nr+3)&~3u,"joined: rates"); CHECK(d[0]==(A.five? 12 : 0x82),"joined: first rate"); need(pp,pn,17,0,"joined: fast rates"); need(pp,pn,102,16,"joined: faster rates"); A.assoc=1; }
  else if(id==0x5005){ d=need(pp,pn,92,16,"up"); OURS(8); CHECK(g(d,1)==5 && A.assoc,"up: number"); A.up=1; if(!A.open && A.how!=A_NOKEYS) A.t_m1=ticks+10; }
  else if(id==0x5007){ need(pp,pn,94,4,"down"); CHECK(A.up,"down before up"); A.up=0; }
  else if(id==0x5006){ need(pp,pn,93,4,"stop"); CHECK(A.started && !A.peer,"stopped with a peer"); A.started=0; v=0; ev_new(0x5002); ev_tlv(41,&v,4); ev_send(); }
  else if(id==0x9001){ d=need(pp,pn,108,8,"power saving"); CHECK(!g(d,1),"power saving on"); }
  else if(id==0x6004){ d=need(pp,pn,100,20,"peer setting"); OURS(4); if(g(d,3)==3){ CHECK(g(d,4)==1 && A.pkeys,"allowed without a key"); A.allowed=1; } else CHECK(g(d,3)==0xFF,"peer setting %d",g(d,3)); }
  else if(id==0x5009){ d=need(pp,pn,96,92,"key"); OURS(4); u32 grp=g(d,4), l=g(d,20); const u8 *k=need(pp,pn,17,l,"key: contents"); CHECK(A.m4,"a key before message 4");
    if(!grp){ CHECK(g(d,3)==0 && g(d,5)==4 && l==16 && !g(d,21) && !memcmp(k,A.ptk+32,16),"key: values"); A.pkeys++; }
    else if(A.group==1){ CHECK(g(d,3)==(u32)A.gidx && g(d,5)==2 && l==32 && g(d,21)==8 && g(d,22)==8 && !memcmp(k,A.gtk,16) && !memcmp(k+16,A.gtk+24,8) && !memcmp(k+24,A.gtk+16,8),"broadcast key (TKIP)"); A.gkeys++; }
    else { CHECK(g(d,3)==(u32)A.gidx && g(d,5)==4 && l==16 && !memcmp(k,A.gtk,16),"broadcast key"); A.gkeys++; }
    u8 m[16]={0xB,(u8)(grp? 0 : 0x80)}; htc(1,svc_htt,m,16); }
  else return 0;
  return 1;
}
static void ap_step(void){ if(phase==FW_RUN && A.up && !A.open && !A.m2 && A.how!=A_NOKEYS && A.m1<5 && (i32)(ticks-A.t_m1)>=0){ if(A.m1<4) ap_m1(); else { u8 r[2]={15,0}; A.m1++; ap_mgmt(0xC0,r,2); } } }
static void wmi_cmd(const u8 *p, u32 n){
  u32 id=g(p,0); p+=4; n-=4; const u8 *d;
  CHECK(id==1 || inited,"command %x before init",id);
  if(id==1){ static const u32 abi[4]={0x01000000,53,0x5F414351,0x4C4D};
    d=need(&p,&n,74,28,"init"); CHECK(!memcmp(d,abi,16),"init: interface version"); CHECK(g(d,6)==3,"init: %d chunks",g(d,6));
    d=need(&p,&n,75,176,"resources"); CHECK(g(d,0)==4 && g(d,1)==33 && g(d,2)==4 && g(d,5)==66 && g(d,13)==1 && g(d,28)==1056 && g(d,43)==0x200,"resources: values");
    d=need(&p,&n,18,60,"memory"); static const u32 want[3]={34*512,5*1000,3*4096}; for(int i=0;i<3;i++){ const u8 *c=d+20*i; CHECK(g(c,0)==(16|76u<<16),"chunk header"); CHECK(g(c,1)==(u32)(i+1),"chunk id"); CHECK(g(c,3)==want[i],"chunk %d: %d bytes, not %d",i,g(c,3),want[i]); memset((void*)(u64)g(c,2),0xEE,g(c,3)); }
    inited=1; if(mode==M_NOFWREADY) return;
    u32 r[9]={0x01000000,53}; ev_new(2); r[6]=0x33221102; r[7]=0x5544; ev_tlv(35,r,36); ev_send();
  } else if(id==0x5001){ d=need(&p,&n,86,20,"interface"); CHECK(g(d,0)==0 && g(d,1)==2 && g(d,2)==0,"interface: values"); CHECK(!memcmp(d+12,"\x02\x11\x22\x33\x44\x55",6),"interface: address"); CHECK(!vdevs,"interface made twice"); vdevs=1;
  } else if(id==0x5002){ d=need(&p,&n,87,4,"interface end"); CHECK(vdevs,"no interface to delete"); vdevs=0; filter_ok=1;
  } else if(id==0x1D001){ d=need(&p,&n,149,4,"echo"); u32 v=g(d,0); ev_new(0x1D001); ev_tlv(54,&v,4); ev_send();
  } else if(id==0x4001){ d=need(&p,&n,81,24,"region"); CHECK(g(d,1)==0x37 && g(d,4)==0x30,"region: %x %x",g(d,1),g(d,4));
  } else if(id==0x3003){ d=need(&p,&n,79,4,"channel list"); chans=(int)g(d,0); d=need(&p,&n,18,(u32)chans*28,"channels");
    for(int i=0;i<chans;i++){ const u8 *c=d+28*i; u32 f=g(c,1), fl=g(c,4); CHECK(g(c,0)==(24|80u<<16),"channel header"); CHECK((fl&63)==(f<5000? 1u : 0u),"channel %d: mode %d",f,fl&63);
      CHECK(f<=2462 || (fl&0x80),"channel %d may be called on",f); CHECK(!(f>=5260 && f<=5720) || (fl&0x400),"channel %d: radar",f); CHECK((g(c,5)>>8&0xFF)<=40 && (g(c,5)>>8&0xFF)>0,"channel %d: power",f); }
  } else if(id==0x3001){ d=need(&p,&n,77,100,"scan"); int nc=(int)g(d,16); scan_one=nc==1; CHECK(nc==chans || nc==1,"scan: %d channels of %d",nc,chans); CHECK(g(d,17)==1 && g(d,18)==1 && g(d,19)==16,"scan: counts"); CHECK(g(d,0)>>12==0xA && g(d,1)>>12==0xA,"scan: id"); CHECK(vdevs && ring_ok,"scan without an interface or receive buffers");
    d=need(&p,&n,16,(u32)nc*4,"scan channels"); CHECK(g(d,0)==(scan_one? A_freq() : 2412),"scan: first channel"); d=need(&p,&n,19,36,"scan names"); CHECK(g(d,0)==0,"scan: name"); d=need(&p,&n,19,8,"scan addresses"); CHECK(!memcmp(d,"\xFF\xFF\xFF\xFF\xFF\xFF",6),"scan: address"); d=need(&p,&n,17,16,"scan elements"); (void)last_len(d);
    scans++; if(mode==M_NOSCAN) return; scanning=1; scan_t=ticks+5;
    if(mode==M_REFUSE){ scanning=0; u32 e[6]={0x40,4,0,0xA001,0xA001,0}; ev_new(0x3001); ev_tlv(36,e,24); ev_send(); }
  } else if(ap_cmd(id,&p,&n)){
  } else if(id==0x3002){ need(&p,&n,78,16,"scan stop"); scanning=0;
  } else CHECK(0,"command %x",id);
  CHECK(!n,"command %x: %d bytes too many",id,n);
}
static u8 sq[9];
static void fw_msg(int pipe, const u8 *p, u32 n){
  CHECK(n>=8 && (u32)(p[2]|p[3]<<8)==n-8,"message length %d in %d bytes",p[2]|p[3]<<8,n); int ep=p[0]; const u8 *q=p+8;
  if(!hello && ep==0 && g2(q)==2 && !svc_htt) memset(sq,0,sizeof sq);
  if(ep<9){ CHECK(p[5]==sq[ep],"endpoint %d: message %d, not %d",ep,p[5],sq[ep]); sq[ep]=p[5]+1; }
  if(ep==0){ CHECK(pipe==0,"control message on CE%d",pipe); int id=g2(q);
    if(id==2){ int svc=g2(q+2), fl=g2(q+4); u8 r[8]={3,0,q[2],q[3],0,0,0,8}; CHECK(n==16,"connect size");
      if(svc==0x300){ svc_htt=1; r[5]=1; CHECK(fl==8,"data flags %x",fl); } else if(svc==0x100){ svc_wmi=2; r[5]=2; credit=fl>>8; CHECK((fl&0xFF)==0 && credit==2,"command flags %x",fl); } else CHECK(0,"service %x",svc);
      htc(1,0,r,8); }
    else if(id==5){ CHECK(n==20,"set-up size %d",n); CHECK(svc_wmi && svc_htt,"set up before the services"); hello=1;
      u32 s[41]={0x1234,0x01000000,53,0x5F414351,0x4C4D}; s[9]=1; s[18]=3; s[19]=39; ev_new(1); ev_tlv(32,s,164); u32 h[9]={0x80FA,0x1F,0,0,0,2312,2732,4912,6100}; ev_tlv(33,h,36);
      u32 b[40]={0}; b[16]=2; b[19]=A.wmi_mgmt? 1 : 8;                    /* service 65; 76 or 75: how management frames are sent */ ev_tlv(16,b,160); u32 m[15]={16|34u<<16,1,510,2,0, 16|34u<<16,2,1000,1,0, 16|34u<<16,3,4096,0,3}; ev_tlv(18,m,60); ev_tlv(16,b,8); ev_send(); }
    else CHECK(0,"control message %d",id); }
  else if(ep==svc_wmi && svc_wmi){ u32 c=(n+1791)/1792; CHECK(pipe==3,"command on CE%d",pipe); CHECK(credit>=(int)c,"command without credits"); CHECK(p[1]&1,"command does not ask for credits"); credit-=(int)c; given+=(int)c; int gv=given; wmi_cmd(q,n-8); if(given==gv && given) htc(2,0,0,0); }
  else if(ep==svc_htt && svc_htt){ CHECK(pipe==4,"data message on CE%d",pipe);
    if(q[0]==0){ u8 r[4]={0,3,3,0}; CHECK(filter_ok,"data channel before the receive filter"); htc(1,svc_htt,r,4); }
    else if(q[0]==1) ap_tx(q,n-8);
    else if(q[0]==2){ cring=(u32*)(u64)g(q,2); cidx=(u32*)(u64)g(q,1); crd=0; CHECK(n==48 && q[1]==1,"receive ring message of %d bytes",n); u32 *ring=(u32*)(u64)g(q,2), *idx=(u32*)(u64)g(q,1); CHECK(g2(q+12)==2048 && g2(q+14)==2048 && g2(q+16)==0xFFFF && g2(q+18)==1023,"receive ring values"); CHECK(*idx==1023,"ring index %d",*idx);
      static const u16 off[10]={59,75,21,31,3,20,6,10,1,2}; CHECK(!memcmp(q+20,off,20),"receive descriptor layout"); for(int i=0;i<1023;i++) memset((u8*)(u64)ring[i]+8,0xDD,2040); ring_ok=1; }
    else CHECK(0,"data message %d",q[0]); }
  else CHECK(0,"message for endpoint %d",ep);
}
static void (*on_tick)(void);                                             /* a test's own doings while the driver waits */
static void step(void){
  static int in; if(in) return; in=1;
  if(mode==M_GONE && resets){ in=0; return; }
  if(phase==ROM_BOOT && resets+cold && (i32)(ticks-t_init)>=0 && mode!=M_NOBOOT){ phase=ROM_READY; reg[0x3A028/4]=2; if(!g(ram,0x8F8/4) ){} }
  if(cfg[1]&4) for(int i=0;i<8;i++){ u32 ns=*CR(i,4); struct cdsc *s=(struct cdsc*)(u64)*CR(i,0); if(!ns || !s) continue;
    while(*CR(i,0x44)!=*CR(i,0x3C)){ struct cdsc d=s[*CR(i,0x44)]; u32 max=*CR(i,0x10)&0xFFFF; CHECK(d.nbytes && d.nbytes<=max,"CE%d: %d bytes, limit %d",i,d.nbytes,max);
      if(i==7){ u32 r=*CR(7,0x48), nd=*CR(7,0xC); struct cdsc *q=(struct cdsc*)(u64)*CR(7,8)+r; if(r==*CR(7,0x40)) break; int wrt=(q->addr>>21)==2; u32 a=   /* window addresses: the core control register's low bits (2, see the cold reset) from bit 21 up, bit 20 set except for the first megabyte (here only the set-up structure at 500) */
(wrt? q->addr : d.addr)&0xFFFFF; void *h=(void*)(u64)(wrt? d.addr : q->addr);
        CHECK((wrt? q->addr : d.addr)>>20==(a>=0x500 && a<0x600? 4u : 5u),"window address %x",wrt? q->addr : d.addr); if(wrt) memcpy(ram+a,h,d.nbytes); else memcpy(h,ram+a,d.nbytes); q->nbytes=d.nbytes; *CR(7,0x48)=(r+1)&(nd-1); *CR(7,0x44)=(*CR(7,0x44)+1)&(ns-1); continue; }
      static u8 m[4096]; memcpy(m,(void*)(u64)d.addr,d.nbytes); *CR(i,0x44)=(*CR(i,0x44)+1)&(ns-1);
      if(phase==ROM_READY) bmi_cmd(m,d.nbytes); else if(phase==FW_RUN) fw_msg(i,m,d.nbytes); else CHECK(0,"message on CE%d while the chip starts",i); } }
  if(phase==FW_RUN && !hello && *CR(1,0x40)!=*CR(1,0x48) && !svc_htt && ((*CR(1,0x40)-*CR(1,0x48))&511)>400){ if(!greeted){ greeted=1; u8 r[8]={1,0,2,0,0,7,8,0}; htc(1,0,r,8); } }
  ap_step(); if(on_tick) on_tick();
  if(scanning && (i32)(ticks-scan_t)>=0){ scanning=0; if(!flood){ u32 e[6]={1,0,0,0xA001,0xA001,0}; ev_new(0x3001); ev_tlv(36,e,24); ev_send(); }
    if(mode==M_CRASHSCAN){ reg[0x3A028/4]=3; u32 a=0x403000; memcpy(ram+0x804,&a,4); memset(ram+0x3000,0x11,240); }
    else {
      if(A.on){ u8 f[300]={0}; mgmt_up(f,ap_beacon(f)); }
      if(!scan_one) ev_beacon("Livebox-1234",1,6,1,40,0); ev_beacon("Freebox",2,11,2,30,0); ev_beacon("",3,1,1,20,0); ev_beacon("Livebox-1234",1,6,1,35,0); ev_beacon("damaged",9,6,1,50,1);
      ev_beacon("cafe",4,0,0,10,0); ev_beacon("old\x1b[31m",5,3,3,60,0); ev_beacon("eduroam",6,1,4,25,0);
      if(mode==M_LYING){ u32 h[10]={6,40,0,0,60000,0}; ev_new(0x7001); ev_tlv(44,h,40); ev_tlv(17,h,40); ev_send(); ev_new(0x7001); ev_tlv(17,h,40); ev_send(); ev_new(0x3001); ev_tlv(36,h,4); ev_send(); u8 z[3]={1,2,3}; to_host(2,z,3); u8 y[12]={2,2,200,0,9}; to_host(2,y,12);
        for(;flood<700;){ int i=flood++; char nm[20]; sprintf(nm,"net%d",i%200); ev_beacon(nm,(u8)(i%200+10),1+i%11,1,i%70,0); if(i%50==49){ scanning=1; scan_t=ticks+1; in=0; return; } } }
      u32 f[6]={2,0,0,0xA001,0xA001,0}; ev_new(0x3001); ev_tlv(36,f,24); ev_send(); u32 q[6]={0x10,0,0,0xA001,0xA001,0}; ev_new(0x3001); ev_tlv(36,q,24); ev_send(); } }
  in=0;
}
/* (the Rust parser is not built with the address sanitizer: check the length it is given) */
void wifi_off(void); void wifi_poll(void);
#define wifi_parse_bss(f,l,o)(({ CHECK((l)<=len,"a frame of %d bytes in %d",(int)(l),(int)len); }), wifi_parse_bss(f,l,o))
#include "../../src/wifi.c"
#undef wifi_parse_bss

static void power(int m, const char *name){ scene=name; mode=m; memset(reg,0,sizeof reg); memset(cfg,0,sizeof cfg); phase=ROM_BOOT; want_wake=0; resets=cold=nlz=lzaddr=lzn=0; hello=scanning=scans=flood=0; nlog=0; lastlog[0]=0;
  cfg[0]=0x0042168C; cfg[1]=0x00100000; cfg[0x2C/4]=0x080611AD; cfg[0x34/4]=0x40; cfg[0x40/4]=0x5001; cfg[0x44/4]=3; cfg[0x50/4]=0x7005; cfg[0x70/4]=0x10; cfg[0x80/4]=3; reg[0]=0; state=W_OFF; rings_live=0; }
/* ---- connecting ---- */
static int hexeq(const u8 *p, u32 n, const char *h){ for(u32 i=0;i<n;i++){ unsigned v; sscanf(h+2*i,"%2x",&v); if(p[i]!=v) return 0; } return 1; }
static void ap_on(int how, int five, int group, int open, int wmi){ memset(&A,0,sizeof A); A.on=1; A.how=how; A.five=five; A.group=group; A.open=open; A.wmi_mgmt=wmi; A.gidx=1; wpa_pmk("correct horse",(const u8*)"My Home",7,A.pmk); }
static int join_ap(const char *pass){ return wifi_connect((const u8*)"My Home",7,pass); }
static int frame_waits(const u8 *want, u32 n){ u32 l=0; const u8 *f=wifi_rx(&l); int ok=f && l==n && !memcmp(f,want,n); if(f) wifi_rx_done(); return ok; }
static void polls(u32 ms){ for(u32 i=0;i<ms;i++){ idle_wait(); wifi_poll(); } }
static u32 auto_t; static int auto_seen; static void auto_tick(void){       /* while wifi_auto runs: the connection drops, and has to come back */
  if(!auto_t) auto_t=ticks; if(linked && !auto_seen){ auto_seen=1; u8 r[2]={7,0}; ap_mgmt(0xC0,r,2); }
  else if(auto_seen==1 && !linked) auto_seen=2; else if(auto_seen==2 && linked){ auto_seen=3; wanted=0; }
  if(ticks-auto_t>200000) wanted=0; }
static void auto_poll(void){ static int in; if(in) return; in=1; if(linked && J.lost) linked=0; auto_tick(); in=0; }
static void connecting(void){
  scene="password arithmetic (published answers)"; { u8 k[32], p[64], an[32], sn[32], m[99]; static const u8 aa[6]={2,0,0,0,0,1};
    CHECK(wpa_pmk("password",(const u8*)"IEEE",4,k) && hexeq(k,32,"f42c6fc52df0ebef9ebb4b90b38a5f902e83fe1b135a70e23aed762e9710a12e"),"master key"); CHECK(!wpa_pmk("short",(const u8*)"IEEE",4,k),"a password of 5 characters");
    CHECK(wpa_pmk("f42c6fc52df0ebef9ebb4b90b38a5f902e83fe1b135a70e23aed762e9710A12E",(const u8*)"x",1,p) && !memcmp(k,p,32),"the key as hex digits");
    for(int i=0;i<32;i++) an[i]=(u8)i, sn[i]=(u8)(100+i); wpa_ptk(k,aa,ME,an,sn,p); CHECK(hexeq(p,48,"23ed6f006865396eb9766712017b81a7bb9b5b97497ee4228acedd59e44a0e9594c0e9ad009d9639da599bb4890e5e72"),"session keys");   /* (from Python's hmac module) */
    u8 q[48]; wpa_ptk(k,ME,aa,sn,an,q); CHECK(!memcmp(p,q,48),"session keys, the other way round"); for(int i=0;i<99;i++) m[i]=(u8)i; u8 s[16], z[99]; memcpy(z,m,99); memset(z+81,0,16); wpa_mic(p,m,99,81,s); wpa_mic(p,z,99,81,q); CHECK(!memcmp(s,q,16),"signature");
    u8 kek[16], w[24]={0x1F,0xA6,0x8B,0x0A,0x81,0x12,0xB4,0x47,0xAE,0xF3,0x4B,0xD8,0xFB,0x5A,0x7B,0x82,0x9D,0x3E,0x86,0x23,0x71,0xD2,0xCF,0xE5}; for(int i=0;i<16;i++) kek[i]=(u8)i;
    CHECK(wpa_unwrap(kek,w,24,q) && hexeq(q,16,"00112233445566778899aabbccddeeff"),"key unwrap (RFC 3394)"); w[9]^=1; CHECK(!wpa_unwrap(kek,w,24,q),"a damaged key was taken"); }
  static const struct { const char *name; int five, group, open, wmi; } nets[]={ {"mixed WPA/WPA2 on 5 GHz",1,1,0,1}, {"the same, frames through the data channel",1,1,0,0}, {"AES only on 2.4 GHz",0,2,0,1}, {"no password",1,2,1,0} };
  for(unsigned i=0;i<4;i++){ power(M_OK,nets[i].name); f_cfg.data=0; ap_on(A_OK,nets[i].five,nets[i].group,nets[i].open,nets[i].wmi); int ok=join_ap(nets[i].open? "" : "correct horse"); CHECK(ok && wifi_link(),"not connected: %s",wifi_error()); if(!ok) continue;
    if(!A.open) CHECK(A.m4==1 && A.pkeys==1 && A.gkeys==1 && A.allowed,"keys: %d %d %d",A.m4,A.pkeys,A.gkeys); CHECK(!strstr(lastlog,"My Home") && !strstr(lastlog,"correct"),"name or password in the log"); CHECK(f_cfg.data && !strstr((char*)cfg_text,"correct"),"not remembered, or the password itself was");
    u32 enc=A.open? 7 : 6, genc=A.open? 7 : A.group==1? 4 : 6; u8 e[1514], body[1502]; memcpy(e,PC,6); memcpy(e+6,ME,6); for(int k=12;k<1514;k++) e[k]=(u8)(k*3); e[12]=8; e[13]=0; CHECK(wifi_send(e,1514)==0,"sending"); step(); CHECK(A.ngot==1514 && !memcmp(A.got,e,1514),"a sent frame arrived changed (%d bytes)",A.ngot); CHECK(wifi_send(e,60)==0 && (step(),A.ngot==60) && !memcmp(A.got,e,60),"a short frame"); CHECK(wifi_send(e,1515)<0 && wifi_send(e,13)<0,"impossible lengths");
    u8 want[1514]; memcpy(body,"\x08\0",2); for(int k=2;k<1502;k++) body[k]=(u8)(k*5); memcpy(want,ME,6); memcpy(want+6,PC,6); memcpy(want+12,body,1502); u32 none;
    ap_data(ME,PC,body,1502,enc,0); CHECK(frame_waits(want,1514),"a received frame arrived changed"); memcpy(want,ALL,6); ap_data(ALL,PC,body,48,genc,4); CHECK(frame_waits(want,60),"a broadcast");
    ap_data(ALL,ME,body,48,genc,4); CHECK(!wifi_rx(&none),"our own broadcast came back"); ap_data(ME,PC,body,48,enc,1u<<29); ap_data(ME,PC,body,48,enc,1u<<30); ap_data(ALL,PC,body,48,genc,1u<<28); CHECK(!wifi_rx(&none),"damaged frames were taken"); if(!A.open){ ap_data(ME,PC,body,48,7,0); CHECK(!wifi_rx(&none),"an unencrypted frame was taken"); }
    u32 a=rx_put(ME,PC,body,48,enc,0,0), l=78; rx_tell(&a,&l,1); CHECK(!wifi_rx(&none),"an undecrypted frame was taken"); memcpy(want,ME,6);
    for(int r=0;r<3000;r++){ u32 as[8], ls[8]; for(int k=0;k<8;k++){ body[2]=(u8)k; as[k]=rx_put(ME,PC,body,46+(u32)k*100,enc,0,1); ls[k]=76+(u32)k*100; } rx_tell(as,ls,8); for(int k=0;k<8;k++){ want[14]=(u8)k; if(!frame_waits(want,58+(u32)k*100)){ CHECK(0,"round %d, frame %d",r,k); r=3000; break; } } if(wifi_send(e,300)){ CHECK(0,"sending stopped after %d",r); break; } if(r%50==0){ idle_wait(); wifi_poll(); } }
    step(); pump(); for(int k=0;k<NTX;k++) if(txage[k]) CHECK(0,"send buffer %d not given back",k);
    if(!A.open){ scene="new keys"; int was=A.gkeys; ap_new_gtk(1); polls(5); CHECK(A.gkeys==was && !A.g2 && linked,"a key message with a wrong signature was answered"); ap_new_gtk(0); polls(5); CHECK(A.g2==1 && A.gkeys==was+1 && linked,"new broadcast key: answered %d, installed %d",A.g2,A.gkeys);
      ap_data(ME,AP,A.last3,A.n3,6,0); polls(5); CHECK(A.pkeys==1 && A.gkeys==was+1,"an old message 3 installed keys again"); A.replay+=5; ap_m3(); polls(300); CHECK(A.m4==2 && A.pkeys==1 && A.gkeys==was+1,"message 3 repeated: answered %d times, installed %d %d",A.m4,A.pkeys,A.gkeys);
      A.m1=A.m2=0; ap_m1(); int pk=A.pkeys; polls(300); CHECK(A.m4==3 && A.pkeys==pk+1 && linked,"new session keys: %d answers, %d keys",A.m4,A.pkeys); CHECK(wifi_send(e,100)==0,"sending after new keys"); }
    scene="scan while connected"; static struct wifi_bss b[64]; CHECK(wifi_scan(b,64)==7 && linked,"scan");
    scene="disconnect, forget"; CHECK(wifi_forget(0) && !linked && !A.up && !A.peer && !A.started && f_cfg.data,"left behind: up %d peer %d channel %d",A.up,A.peer,A.started); CHECK(wifi_send(e,100)<0,"sent without a connection"); CHECK(join_ap(nets[i].open? "" : "correct horse"),"again: %s",wifi_error()); CHECK(wifi_forget(1) && !f_cfg.data,"not forgotten"); }
  static const struct { int how; const char *pass, *name, *err; } bad[]={ {A_OK,"wrong password","wrong password","does not accept the password"}, {A_SILENT,"correct horse","never answers","does not answer"}, {A_REFUSE,"correct horse","refuses","refused us (status 17)"}, {A_NOASSOC,"correct horse","stops halfway","stopped answering"},
    {A_NOKEYS,"correct horse","never starts the keys","did not start the key"}, {A_LIES,"correct horse","beacons were changed","not what its beacons said"}, {A_OK,"","needs a password","needs a password"}, {A_OK,"short","password too short","8 to 63"} };
  for(unsigned i=0;i<sizeof bad/sizeof *bad;i++){ power(M_OK,bad[i].name); f_cfg.data=0; ap_on(bad[i].how,1,1,0,1); u32 t=ticks; CHECK(!join_ap(bad[i].pass) && !wifi_link(),"connected"); CHECK(strstr(wifi_error(),bad[i].err),"said: %s",wifi_error()); CHECK(ticks-t<40000,"took %u ms",ticks-t); CHECK(!f_cfg.data,"remembered all the same"); CHECK(!A.up && !A.peer && !A.started,"left behind: %d %d %d",A.up,A.peer,A.started); CHECK(!A.gkeys && !A.pkeys,"keys installed");
    A.how=A_OK; A.on=1; scene="right after a failure"; CHECK(join_ap("correct horse"),"%s",wifi_error()); }
  power(M_OK,"other networks"); ap_on(A_OK,1,1,0,1); CHECK(!wifi_connect((const u8*)"nobody",6,"correct horse") && strstr(wifi_error(),"no network of that name"),"said: %s",wifi_error()); CHECK(!wifi_connect((const u8*)"eduroam",7,"correct horse") && strstr(wifi_error(),"company"),"said: %s",wifi_error()); CHECK(!wifi_connect((const u8*)"cafe",4,"correct horse") && strstr(wifi_error(),"has no password"),"said: %s",wifi_error());
  power(M_OK,"staying connected"); f_cfg.data=0; ap_on(A_OK,1,1,0,1); CHECK(join_ap("correct horse"),"%s",wifi_error()); wifi_off(); wanted=0; hello=0; nlz=0; ap_reset(); A.up=0; auto_t=0; auto_seen=0; on_tick=auto_poll; wifi_auto(); on_tick=0; CHECK(auto_seen==3,"stage %d (%s)",auto_seen,wifi_error()); CHECK(A.pkeys==1,"keys");
  scene="firmware crash while connected"; CHECK(linked,"not connected"); reg[0x3A028/4]=3; polls(1100); CHECK(!wifi_link() && state==W_DEAD,"still says connected"); reg[0x3A028/4]=2; hello=0; nlz=0; ap_reset(); CHECK(join_ap("correct horse"),"starting again: %s",wifi_error());
  scene="random traffic"; { static u8 e[2048]; int sv=verbose; verbose=0; for(int i=0;i<200000;i++){ nlog=0; u32 len=(u32)rand()%700, at=rx_put(ME,PC,e,60,6,(u32)rand()&(u32)rand()&(u32)rand()&0x7FFFFFFF,rand()&3); u8 *b=(u8*)(u64)at; for(int k=rand()%6;k>0;k--) b[300+rand()%40]=(u8)rand(); if(i%9==0) len=(u32)rand()&0xFFFF; if(i%7==0){ b[330]=0x88; b[331]=0x8E; } rx_tell(&at,&len,1); u32 n; if(wifi_rx(&n)) wifi_rx_done(); if(linked) key_messages(); }
      for(int i=0;i<200000;i++){ u32 z=(u32)rand()%60+1; u8 *c=malloc(z); for(u32 k=0;k<z;k++) c[k]=(u8)rand(); static const u8 ty[]={3,4,7,0xB,0x12}; c[0]=ty[i%5]; htt_event(c,z); free(c); }
      for(int i=0;i<200000;i++){ u8 m[300]; u32 z=99+(u32)rand()%200; for(u32 k=0;k<z;k++) m[k]=(u8)rand(); m[1]=3; m[2]=0; m[3]=(u8)(rand()%250); m[4]=2; if(i&1){ m[5]=0x13; m[6]=0xCA; m[97]=0; } z=(u32)rand()%z+1; u8 *c=malloc(z); memcpy(c,m,z); struct wpa_key k; if(wpa_parse_key(c,z,&k)) CHECK((u32)k.data_off+k.data_len<=k.total && k.total<=z,"key message: %d+%d of %d",k.data_off,k.data_len,z); struct wpa_data d; wpa_parse_data(c,z,&d); CHECK(d.gtk_len<=32,"key of %d bytes",d.gtk_len); free(c); }
      verbose=sv; }
}
static u32 put(u8 *o, u32 id, const void *p, u32 n){ memcpy(o,&id,4); memcpy(o+4,&n,4); if(p) memcpy(o+8,p,n); return 8+((n+3)&~3u); }
static struct wifi_bss *by_name(struct wifi_bss *b, int n, const char *s){ for(int i=0;i<n;i++) if(b[i].ssid_len==strlen(s) && !memcmp(b[i].ssid,s,strlen(s))) return b+i; return 0; }
static void slurp(const char *dir, const char *n, struct ramfile *f){ char p[500]; snprintf(p,sizeof p,"%s/%s",dir,n); FILE *h=fopen(p,"rb"); f->size=0; if(!h) return; u8 *b=malloc(8<<20); f->size=fread(b,1,8<<20,h); f->data=b; fclose(h); }
int main(void){
  verbose=!!getenv("VERBOSE"); lzbuf=malloc(4<<20); procs[1].used=1; procs[1].pid=1;
  static u8 fw[40000], b2[20000], bd[8124], img[20001], otp[3000]; u32 n=12, op=4; for(u32 i=0;i<sizeof img;i++) img[i]=(u8)(i*7+(i>>8)); for(u32 i=0;i<sizeof otp;i++) otp[i]=(u8)(i*13);
  memcpy(fw,"QCA-ATH10K",11); n+=put(fw+n,0,"PRETEND-1.0",11); n+=put(fw+n,4,otp,sizeof otp); n+=put(fw+n,3,img,sizeof img); n+=put(fw+n,5,&op,4); f_fw=(struct ramfile){fw,n,0};
  strcpy((char*)bd,"CALIBRATION"); n=20; memcpy(b2,"QCA-ATH10K-BOARD",17);
  { static u8 r[9000]; const char *nm[2]={"bus=pci,vendor=168c,device=0042,subsystem-vendor=168c,subsystem-device=334f","bus=pci,vendor=168c,device=0042,subsystem-vendor=11ad,subsystem-device=0806"}; static u8 wrong[8124]="WRONG";
    for(int i=0;i<2;i++){ u32 k=put(r,0,nm[i],(u32)strlen(nm[i])); k+=put(r+k,1,i? bd : wrong,8124); n+=put(b2+n,0,r,k); } } f_b2=(struct ramfile){b2,n,0};
  if(getenv("FW")){ slurp(getenv("FW"),"firmware.bin",&f_fw); slurp(getenv("FW"),"board-2.bin",&f_b2); }
  static struct wifi_bss b[64]; int k;

  power(M_OK,"scan"); k=wifi_scan(b,64); CHECK(k==6,"%d networks, not 6 (%s)",k,wifi_error());
  if(k>0){ CHECK(cold==1 && resets==2,"%d cold and %d warm resets",cold,resets); CHECK(!(cfg[0x80/4]&3),"link power saving left on"); CHECK(!(cfg[0x44/4]&3),"not at full power"); CHECK((cfg[1]&0x406)==0x406,"PCI command %x",cfg[1]);
    if(!getenv("FW")){ CHECK(lzlen[0]==sizeof otp && lzhash[0]==fnv(otp,sizeof otp),"calibration program arrived damaged"); u32 pad=(sizeof img+3)&~3u; static u8 im2[20004]; memcpy(im2,img,sizeof img); CHECK(lzlen[1]==pad && lzhash[1]==fnv(im2,pad),"firmware arrived damaged"); }
    static const u32 pc[42]={0,2,32,256,0,0, 1,1,32,2048,0,0, 2,1,64,2048,0,0, 3,2,32,2048,0,0, 4,2,256,256,0,0, 5,2,32,2048,0,0, 6,3,32,4096,0,0}; CHECK(!memcmp(ram+0x600,pc,sizeof pc),"pipe table"); CHECK(g(ram,(0x700+15*12)/4)==0x300 && g(ram,(0x700+15*12+8)/4)==1,"service table"); CHECK(g(ram,0x520/4)==0x20,"link flags"); CHECK(g(ram,0x900/4)==0x6D8A0009,"memory banks %x",g(ram,0x900/4)); CHECK(g(ram,0x8CC/4)&0x10,"early configuration");
    CHECK(reg[(0x1000+0x14)/4]==0x12 && reg[(0x800+0x2F4)/4]==(0x15551|1u<<18) && reg[(0x1000+0x18)/4]==1920,"clock settings");
    CHECK(b[0].signal==-35 && b[0].ssid_len==8 && b[0].channel==3 && !b[0].akm && (b[0].caps&0x10),"strongest first, WEP");
    struct wifi_bss *x=by_name(b,k,"Livebox-1234"); CHECK(x && x->signal==-55 && x->channel==6 && x->akm==1 && x->pairwise==2 && x->group==2 && !x->mfp,"WPA2 network");
    x=by_name(b,k,"Freebox"); CHECK(x && x->akm==5 && x->mfp==1 && x->channel==11,"WPA3 network"); x=by_name(b,k,"cafe"); CHECK(x && !x->akm && !(x->caps&0x10) && x->channel==40,"open network"); x=by_name(b,k,"eduroam"); CHECK(x && x->akm==2,"802.1X network"); CHECK(by_name(b,k,"") && !by_name(b,k,"damaged"),"hidden network, damaged frame"); }
  CHECK(!strstr(lastlog,"Livebox"),"network names in the log");
  scene="scan again"; for(int i=0;i<40;i++){ k=wifi_scan(b,64); CHECK(k==6,"scan %d: %d networks (%s)",i,k,wifi_error()); wifi_poll(); } CHECK(cold==1,"started again for a second scan");
  scene="few results wanted"; CHECK(wifi_scan(b,2)==2,"limit"); scene="closed halfway"; busy_pid=1; CHECK(wifi_scan(b,64)==-1 && strstr(wifi_error(),"already"),"two at once"); busy_pid=9; CHECK(wifi_scan(b,64)==6,"after the program that searched was closed");
  scene="off"; wifi_off(); CHECK(!(cfg[1]&4),"the chip may still write into memory"); hello=0; nlz=0; k=wifi_scan(b,64); CHECK(k==6,"start after off: %d (%s)",k,wifi_error());
  power(M_LYING,"strange messages, many networks"); k=wifi_scan(b,64); CHECK(k>0 && k<=64,"%d networks (%s)",k,wifi_error());
  static const struct { int m; const char *name, *err; } bad[]={ {M_DEAD,"no card","no supported"}, {M_NOWAKE,"does not wake","wake"}, {M_NOBOOT,"no boot code","did not start"}, {M_STUCKBMI,"dies during the download","calibration program does not run"}, {M_GONE,"falls off the bus","bus"},
    {M_NOFWREADY,"firmware never ready","did not start"}, {M_CRASHSCAN,"crash while scanning","crashed"}, {M_NOSCAN,"scan never starts","did not start"}, {M_REFUSE,"scan refused","refused"} };
  for(unsigned i=0;i<sizeof bad/sizeof *bad;i++){ power(bad[i].m,bad[i].name); u32 t=ticks; k=wifi_scan(b,64); CHECK(k==-1,"%d networks",k); CHECK(strstr(wifi_error(),bad[i].err),"said: %s",wifi_error()); CHECK(ticks-t<30000,"took %u ms",ticks-t); if(verbose) printf("  -- %s: %u ms\n",bad[i].name,ticks-t);
    if(bad[i].m==M_CRASHSCAN) CHECK(strstr(lastlog,"11111111"),"no crash report"); }
  power(M_OK,"no files"); no_files=1; CHECK(wifi_scan(b,64)==-1 && strstr(wifi_error(),"no firmware"),"said: %s",wifi_error()); no_files=0;
  connecting(); memset(&A,0,sizeof A);
  { scene="damaged files";struct ramfile keep=f_fw; for(u32 i=0;i<200;i++){ u8 *c=malloc(keep.size); memcpy(c,keep.data,keep.size); u32 at=(i*37)%80; c[at]^=(u8)(1u<<(i&7)); f_fw=(struct ramfile){c,i&1? keep.size : (i*211)%keep.size,0}; fw_parse(); free(c); } f_fw=keep;
    keep=f_b2; for(u32 i=0;i<200;i++){ u64 z=(i*97)%keep.size+1; u8 *c=malloc(z); memcpy(c,keep.data,z); if(i&1) c[(i*7)%z]^=0x80; f_b2=(struct ramfile){c,z,0}; struct blob o; board_find(&o,0x080611AD); free(c); } f_b2=keep; }
  { scene="random messages"; srand(1); ep_wmi=2; ep_htt=1; for(int i=0;i<200000;i++){ u32 z=(u32)rand()%200; u8 *c=malloc(z? z : 1); for(u32 j=0;j<z;j++) c[j]=(u8)rand(); static const u32 ids[]={1,2,0x3001,0x7001,0x1D005}, tg[]={16,17,18,32,33,34,35,36,44}; if(z>=20 && (i&3)){ c[0]=(u8)(1+i%2); c[1]&=2; u16 l=(u16)(z-8); memcpy(c+2,&l,2); u32 id=ids[i%5]; memcpy(c+8,&id,4); u16 q=(u16)((u32)rand()%(z-12)); memcpy(c+12,&q,2); q=(u16)tg[rand()%9]; memcpy(c+14,&q,2); } int sv=verbose; verbose=0; nlog=0; htc_rx(c,z); verbose=sv; free(c); }
    { scene="too many memory requests"; u8 *c=calloc(1,16+40*20); u16 v=8+40*20; c[0]=2; memcpy(c+2,&v,2); c[8]=1; u32 h=(40u*20)|18u<<16; memcpy(c+12,&h,4);
      for(int i=0;i<40;i++){ u32 m[5]={16|34u<<16,(u32)i+1,64,0,1}; memcpy(c+16+20*i,m,20); } htc_rx(c,16+40*20); CHECK(nreq==NREQ,"%d requests kept",nreq); free(c); }
    scene="random beacons"; for(int i=0;i<300000;i++){ u8 f[400]; u32 z=beacon(f,"some network",1,6,i%5); for(int j=0;j<rand()%4;j++) f[(u32)rand()%z]=(u8)rand(); z=(u32)rand()%(z+1); u8 *c=malloc(z? z : 1); memcpy(c,f,z); struct wifi_bss o; if(wifi_parse_bss(c,z,&o)) CHECK(o.ssid_len<=32,"name of %d bytes",o.ssid_len); free(c); } }
  if(fails) printf("%d FAILED\n",fails); else printf("ALL TESTS PASSED\n"); return !!fails;
}
