#ifndef WIFI_HOST                                                        /* (tools/dev/wifitest.c checks this file against published answers) */
#include <bearssl.h>
#include "kernel.h"
#endif
/* The arithmetic of WPA2 with a password (IEEE 802.11, chapter 12), on BearSSL's SHA-1 and AES. src/wifi.c has the exchange itself.
     password + network name -> PMK, the master key (slow on purpose: 8192 rounds)
     PMK + both addresses + a random number from each side -> PTK: 16 bytes to sign the exchange's messages (KCK), 16 to decrypt the
       keys in them (KEK), 16 for the traffic (TK) */
static void hmac1(const u8 *key, u32 kn, const u8 *a, u32 an, const u8 *b, u32 bn, u8 out[20]){
  br_hmac_key_context k; br_hmac_context c; br_hmac_key_init(&k,&br_sha1_vtable,key,kn); br_hmac_init(&c,&k,0);
  br_hmac_update(&c,a,an); if(bn) br_hmac_update(&c,b,bn); br_hmac_out(&c,out);
}
int wpa_pmk(const char *pass, const u8 *ssid, u32 sn, u8 pmk[32]){       /* 0: not a possible password (8-63 characters, or the key itself as 64 hex digits) */
  u32 n=(u32)strlen(pass); if(sn>32) return 0;
  if(n==64){ for(int i=0;i<64;i++){ char c=pass[i]; int v= c>='0'&&c<='9'? c-'0' : c>='a'&&c<='f'? c-'a'+10 : c>='A'&&c<='F'? c-'A'+10 : -1; if(v<0) return 0; pmk[i/2]=(u8)(i&1? pmk[i/2]|v : v<<4); } return 1; }
  if(n<8 || n>63) return 0;
  br_hmac_key_context k; br_hmac_key_init(&k,&br_sha1_vtable,pass,n);
  for(u8 blk=1;blk<=2;blk++){ u8 u[20], t[20], be[4]={0,0,0,blk}; br_hmac_context c;
    br_hmac_init(&c,&k,0); br_hmac_update(&c,ssid,sn); br_hmac_update(&c,be,4); br_hmac_out(&c,u); memcpy(t,u,20);
    for(int r=1;r<4096;r++){ br_hmac_init(&c,&k,0); br_hmac_update(&c,u,20); br_hmac_out(&c,u); for(int i=0;i<20;i++) t[i]^=u[i]; }
    memcpy(pmk+20*(blk-1),t,blk==1? 20 : 12); }
  return 1;
}
void wpa_ptk(const u8 pmk[32], const u8 aa[6], const u8 sa[6], const u8 an[32], const u8 sn[32], u8 ptk[48]){
  static const char label[]="Pairwise key expansion";                     /* (its ending 0 is part of the input) */
  u8 d[sizeof label+76+1], h[20], *p=d+sizeof label; memcpy(d,label,sizeof label);
  int f=memcmp(aa,sa,6)<0; memcpy(p,f? aa : sa,6); memcpy(p+6,f? sa : aa,6); f=memcmp(an,sn,32)<0; memcpy(p+12,f? an : sn,32); memcpy(p+44,f? sn : an,32);
  for(u8 i=0;i<3;i++){ p[76]=i; hmac1(pmk,32,d,sizeof d,0,0,h); memcpy(ptk+20*i,h,i<2? 20 : 8); }
}
void wpa_mic(const u8 *kck, const u8 *msg, u32 n, u32 mic_off, u8 mic[16]){                                          /* the signature of a message, counting the signature in it as zeros */
  static const u8 zero[16]; u8 h[20]; br_hmac_key_context k; br_hmac_context c; br_hmac_key_init(&k,&br_sha1_vtable,kck,16); br_hmac_init(&c,&k,0);
  br_hmac_update(&c,msg,mic_off); br_hmac_update(&c,zero,16); br_hmac_update(&c,msg+mic_off+16,n-mic_off-16); br_hmac_out(&c,h); memcpy(mic,h,16);
}
int wpa_unwrap(const u8 *kek, const u8 *in, u32 n, u8 *out){             /* AES key unwrap (RFC 3394): n-8 bytes to out, 0 when it was not made with this key */
  if(n<24 || (n&7)) return 0;
  br_aes_ct64_cbcdec_keys k; br_aes_ct64_cbcdec_init(&k,kek,16);
  u8 a[8]; memcpy(a,in,8); memmove(out,in+8,n-8); u32 blocks=n/8-1;
  for(int j=5;j>=0;j--) for(u32 i=blocks;i>=1;i--){ u8 b[16], iv[16]={0}; u32 t=blocks*(u32)j+i;
    memcpy(b,a,8); memcpy(b+8,out+8*(i-1),8); b[7]^=(u8)t; b[6]^=(u8)(t>>8); b[5]^=(u8)(t>>16);
    br_aes_ct64_cbcdec_run(&k,iv,b,16);                                   /* (one block, with zeros to chain from: plain AES decryption) */
    memcpy(a,b,8); memcpy(out+8*(i-1),b+8,8); }
  u8 bad=0; for(int i=0;i<8;i++) bad|=a[i]^0xA6;
  return !bad;
}
