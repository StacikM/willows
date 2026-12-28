/* Tests the USB input parser (src/hid.c) on the host, with report descriptors of real devices and with random bytes:
     gcc -DHID_HOST -fsanitize=address,undefined -Wall -o build/dev/hidtest tools/dev/hidtest.c && build/dev/hidtest
   hidtest FILE...  shows what Willows makes of a descriptor (on Linux: /sys/bus/hid/devices/.../report_descriptor); this is also the
   way to check the descriptor that dmesg shows for a device that does not work. */
#include <stdio.h>
#include <stdlib.h>
#include "../../src/hid.c"

static int bad;
#define CHECK(c) do{ if(!(c)){ printf("FAILED line %d: %s\n",__LINE__,#c); bad++; } }while(0)
static struct hid h; static struct hid_event e;
static int parse(const char *hex){ static u8 d[4096]; u32 n=0; unsigned v; for(const char *p=hex;*p;p++) if(*p!=' '){ sscanf(p,"%2x",&v); d[n++]=(u8)v; p++; } u8 *x=malloc(n); memcpy(x,d,n); int r=hid_parse(x,n,&h); free(x); return r; }
static int decode(const char *hex){ static u8 d[256]; u32 n=0; unsigned v; for(const char *p=hex;*p;p++) if(*p!=' '){ sscanf(p,"%2x",&v); d[n++]=(u8)v; p++; } u8 *x=malloc(n+!n); memcpy(x,d,n); int r=hid_decode(&h,x,n,&e); free(x); return r; }
static int key(int u){ return (e.keys[u>>3]>>(u&7))&1; }
static int nkeys(void){ int n=0; for(int i=0;i<256;i++) n+=key(i); return n; }

int main(int argc, char **argv){
  if(argc>1){ for(int i=1;i<argc;i++){ static u8 d[4096]; FILE *f=fopen(argv[i],"rb"); if(!f) continue; u32 n=(u32)fread(d,1,sizeof d,f); fclose(f); hid_parse(d,n,&h);
      printf("%s: %u bytes, %d fields, reports up to %u bytes%s%s%s\n",argv[i],n,h.n,h.maxlen,h.ids? ", IDs" : "",h.keys? ", keyboard" : "",h.mouse? h.abs? ", tablet" : ", mouse" : "");
      static const char *const k[]={"","key bits","key list","x","y","wheel","buttons"};
      for(int j=0;j<h.n;j++) printf("  report %d bit %u: %s %d x %d bits, usage %d, %d..%d%s\n",h.f[j].id,h.f[j].bit,k[h.f[j].kind],h.f[j].count,h.f[j].size,h.f[j].usage,h.f[j].lmin,h.f[j].lmax,h.f[j].abs? " absolute" : ""); }
    return 0; }
  /* an ordinary keyboard */
  CHECK(parse("05010906a101050719e029e71500250175019508810275089501810105071900 2aff00150026ff0075089506810005081901290325017501950391029505 9101c0")==2);
  CHECK(h.keys && !h.mouse && !h.ids && h.maxlen==8);
  CHECK(decode("02 00 04 00 00 00 00 00") && e.has_keys==1 && key(0xE1) && key(4) && nkeys()==2);
  CHECK(decode("00 00 01 01 01 01 01 01") && e.has_keys==-1);
  CHECK(!decode("00") || !key(4)); CHECK(!decode(""));
  /* the interface of a gaming keyboard that reports all keys at once, one bit each */
  CHECK(parse("05010906a101050719002aff00150025017501960001810205081901290325017501950391029505 9101c0")==1 && h.maxlen==32);
  CHECK(decode("10 00 04 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 02 00 00 00") && key(4) && key(0x12) && key(0xE1) && nkeys()==3);
  /* media keys and a mouse in one interface, with report IDs */
  parse("050c0901a1018501050c19002aff0f150026ff0f751095028100c005010902a10185020901a100a1020509190129081500250175019508810205010930093115 80257f75089502810609381580257f750895018106c0a102050c0a38021581257f750895018106c0c0c0");
  CHECK(h.mouse && !h.keys && h.ids && !h.abs);
  CHECK(decode("02 01 05 fb ff 00") && e.has_btn && e.btn==1 && e.x==5 && e.y==-5 && e.wheel==-1);
  CHECK(!decode("01 e9 00 00 00"));
  /* a wireless receiver: 16-bit movement; its keyboard half has five other reports */
  parse("05010902a1010901a1000509190129051500250195057501810295017503810105010930093116008026ff7f751095028106c0a1000501093815 81257f750895018106c0a100050c0a380295017508158125 7f8106c0c0");
  CHECK(decode("02 00 01 ff ff 01 00") && e.btn==2 && e.x==256 && e.y==-1 && e.wheel==1);
  parse("05010906a1018501050719e029e71500250175019508810205071900 2aff0095067508150026ff008100c00603ff0900a10185020900150026ff00750895078102c0050c0901a101850515 00263c021900 2a3c02751095018100c005010980a10185031981298315002501950375018102950175058101c0");
  CHECK(h.keys && h.ids && !h.mouse); CHECK(decode("01 01 1a 00 00 00 00 00") && key(0xE0) && key(0x1A)); CHECK(!decode("03 01"));
  /* QEMU's tablet: an absolute position */
  parse("05010902a1010901a1000509190129031500250195037501810295017505810105010930093115 0026ff7f3500 46ff7f75109502810205010938158125 7f35004500750895018106c0c0");
  CHECK(h.abs); CHECK(decode("01 ff 7f 00 00 01") && e.abs==3 && e.x==65535 && e.y==0 && e.btn==1 && e.wheel==1);
  CHECK(decode("00 ff ff 00 00 00") && e.abs==2);                       /* x outside its range: no position */
  /* a touchpad: a mouse report and the fingers, of which only the mouse counts */
  parse("05010902a10185010901a10005091901290225017501950281029506810105010930093115 81257f750895028106c0c0 050d0905a10185030922a102094715002501750195018102c0 05010930 26ff0f7510 95018102c0");
  CHECK(h.mouse && !h.abs); CHECK(decode("01 02 03 04") && e.btn==2 && e.x==3 && e.y==4); CHECK(!decode("03 01 11 22"));
  CHECK(hid_parse(hid_boot_kbd,hid_boot_kbd_len,&h) && h.maxlen==8 && decode("00 00 04 05 00 00 00 00") && key(4) && key(5) && nkeys()==2);
  CHECK(hid_parse(hid_boot_mouse,hid_boot_mouse_len,&h) && decode("01 ff 02") && e.btn==1 && e.x==-1 && e.y==2 && e.wheel==0);
  /* broken and hostile descriptors must only be refused: random bytes, and the good ones above with bytes changed */
  srand(1);
  for(int t=0;t<2000000;t++){
    u32 n; u8 d[128]; if(t&1){ n=(u32)rand()%128; for(u32 i=0;i<n;i++) d[i]=(u8)rand(); }
    else { n=hid_boot_mouse_len; memcpy(d,hid_boot_mouse,n); for(int k=0;k<4;k++) d[(u32)rand()%n]=(u8)rand(); }
    u8 *x=malloc(n+!n); memcpy(x,d,n); hid_parse(x,n,&h); free(x);
    u32 m=(u32)rand()%80; u8 *r=malloc(m+!m); for(u32 i=0;i<m;i++) r[i]=(u8)rand(); hid_decode(&h,r,m,&e); free(r); }
  puts(bad? "hidtest: FAILED" : "hidtest: all passed"); return bad!=0;
}
