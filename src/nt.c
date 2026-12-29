#include "kernel.h"
/* ntdll system queries that programs like fastfetch, Task Manager clones and runtimes use to learn about the machine:
   NtQuerySystemInformation, NtQueryInformationProcess/Token, RtlExpandEnvironmentStrings, RtlGetNtVersionNumbers, BrandingFormatString. */
typedef u32 DWORD; typedef u64 HANDLE;
#define ST_OK 0
#define ST_INFO_LENGTH_MISMATCH 0xC0000004
#define ST_INVALID_INFO_CLASS 0xC0000003
#define ST_BUFFER_TOO_SMALL 0xC0000023
#define ST_NOT_IMPLEMENTED 0xC0000002
static void *K32(const char *n){ return win32_resolve("kernel32",n); }
static int wlen(const u16 *s){ int n=0; while(s&&s[n]) n++; return n; }
static int a2w(const char *a, u16 *w, int n){ int i=0; for(;a[i]&&i<n-1;i++) w[i]=(u8)a[i]; w[i]=0; return i; }
static u64 filetime_now(void){ void (WINAPI *f)(u64*)=K32("GetSystemTimeAsFileTime"); u64 t=0; if(f) f(&t); return t; }

static long WINAPI nt_NtQuerySystemInformation(u32 cls, u8 *buf, u32 len, u32 *ret){
  u64 up_ms=ticks;                                                         /* the tick counter is in milliseconds */
  switch(cls){
    case 0: {                                                             /* SystemBasicInformation */
      if(ret) *ret=64; if(len<64) return (long)ST_INFO_LENGTH_MISMATCH; memset(buf,0,64);
      *(u32*)(buf+4)=156250; *(u32*)(buf+8)=4096; u32 pages=(u32)(mm_total()/4096); *(u32*)(buf+12)=pages; *(u32*)(buf+16)=1; *(u32*)(buf+20)=pages; *(u32*)(buf+24)=65536;
      *(u64*)(buf+32)=0x10000; *(u64*)(buf+40)=0x7FFFFFFEFFFFull; *(u64*)(buf+48)=(1ull<<ncpu)-1; buf[56]=(u8)ncpu; return 0; }
    case 1: {                                                             /* SystemProcessorInformation: architecture 9 = AMD64 */
      if(ret) *ret=12; if(len<12) return (long)ST_INFO_LENGTH_MISMATCH; memset(buf,0,12); *(u16*)buf=9; *(u16*)(buf+2)=6; *(u16*)(buf+4)=0x9E0A; *(u16*)(buf+6)=1; *(u32*)(buf+8)=0; return 0; }
    case 3: {                                                             /* SystemTimeOfDayInformation: boot time, current time (100 ns since 1601) */
      if(ret) *ret=48; if(len<48) return (long)ST_INFO_LENGTH_MISMATCH; memset(buf,0,48); u64 now=filetime_now(); *(u64*)buf=now-up_ms*10000ull; *(u64*)(buf+8)=now; return 0; }
    case 8: {                                                             /* SystemProcessorPerformanceInformation: one entry per CPU */
      u32 n=len/48; if(n>(u32)ncpu) n=(u32)ncpu; if(ret) *ret=48*(n? n : (u32)ncpu); if(!n) return (long)ST_INFO_LENGTH_MISMATCH; memset(buf,0,48*n); u64 t=up_ms*10000ull;
      for(;n--;buf+=48){ *(u64*)buf=t*9/10; *(u64*)(buf+8)=t/10; *(u64*)(buf+16)=t/20; } return 0; }
    case 18: { if(ret) *ret=0; return 0; }                                /* SystemPagefileInformation: there is none */
    case 76: {                                                            /* SystemFirmwareTableInformation: provider, action, table, size, then the table */
      if(len<16) return (long)ST_INFO_LENGTH_MISMATCH; if(*(u32*)buf!=0x52534D42 || *(u32*)(buf+4)!=1) return (long)ST_NOT_IMPLEMENTED;      /* 'RSMB', get */
      u32 n; const u8 *t=boot_smbios(&n); if(!t) return (long)0xC0000225; *(u32*)(buf+12)=n; if(ret) *ret=16+n;                              /* STATUS_NOT_FOUND */
      if(len<16+n) return (long)ST_BUFFER_TOO_SMALL; memcpy(buf+16,t,n); return 0; }
    case 123: {                                                           /* SystemBasicPerformanceInformation: free pages, committed, the most that can be, the most there was */
      if(ret) *ret=32; if(len<32) return (long)ST_INFO_LENGTH_MISMATCH; u64 t=mm_total()/4096, f=mm_free()/4096; ((u64*)buf)[0]=f; ((u64*)buf)[1]=t>f? t-f : 0; ((u64*)buf)[2]=t; ((u64*)buf)[3]=t>f? t-f : 0; return 0; }
    case 0x4B: {                                                          /* SystemProcessorBrandString-like requests are not provided */
      return (long)ST_NOT_IMPLEMENTED; }
    default: return (long)ST_INVALID_INFO_CLASS;
  }
}
/* kernel32's GetSystemFirmwareTable (only the SMBIOS one) */
static u32 WINAPI nt_GetSystemFirmwareTable(u32 sig, u32 id, void *buf, u32 size){
  (void)id; u32 n; const u8 *t= sig==0x52534D42? boot_smbios(&n) : 0; if(!t){ win32_set_last_error(1); return 0; }
  if(!buf || size<n){ win32_set_last_error(122); return n; } memcpy(buf,t,n); return n;
}
/* SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX records: each core (no hyper-threading here: Willows counts them all the same), one package, one group */
static u32 lpi(u32 rel, u8 *buf, u32 len){
  u32 n=0, cores= rel==0xFFFF || rel==0? (u32)ncpu : 0; u64 all=(1ull<<ncpu)-1;
  for(u32 i=0;i<cores+2;i++){ u32 kind= i<cores? 0 : i==cores? 3 : 4, sz= kind==4? 80 : 48; if(kind && rel!=0xFFFF && rel!=kind) continue;
    if(buf && n+sz<=len){ u8 *r=buf+n; memset(r,0,sz); *(u32*)r=kind; *(u32*)(r+4)=sz;
      if(kind==4){ *(u16*)(r+8)=1; *(u16*)(r+10)=1; r[32]=(u8)ncpu; r[33]=(u8)ncpu; *(u64*)(r+72)=all; }
      else { *(u16*)(r+30)=1; *(u64*)(r+32)= kind? all : 1ull<<i; } }
    n+=sz; }
  return n;
}
static long WINAPI nt_NtQuerySystemInformationEx(u32 cls, const u32 *in, u32 inl, u8 *buf, u32 len, u32 *ret){
  if(cls!=107 || !in || inl<4) return (long)ST_INVALID_INFO_CLASS; u32 n=lpi(*in,0,0); if(ret) *ret=n; if(len<n) return (long)ST_INFO_LENGTH_MISMATCH; lpi(*in,buf,len); return 0;
}
static int WINAPI nt_GetLogicalProcessorInformationEx(u32 rel, u8 *buf, u32 *len){
  if(!len){ win32_set_last_error(87); return 0; } u32 n=lpi(rel,0,0), have=*len; *len=n; if(!buf || have<n){ win32_set_last_error(122); return 0; } lpi(rel,buf,have); return 1;
}

/* KUSER_SHARED_DATA: the page at 0x7FFE0000 that programs read without asking anybody (mm_shared_page) */
static u8 usd[4096] __attribute__((aligned(4096))); static int usd_on; static u64 usd_tsc; static u32 usd_t0;
static u64 tsc(void){ u32 lo, hi; __asm__ volatile("rdtsc":"=a"(lo),"=d"(hi)); return (u64)hi<<32|lo; }
static void ksystem_time(u32 off, u64 v){ volatile u32 *p=(volatile u32*)(usd+off); p[2]=(u32)(v>>32); __asm__ volatile("":::"memory"); *(volatile u64*)p=v; }      /* High2, then Low and High1: readers on other cores compare the two */
void usd_tick(void){
  if(!usd_on) return; ksystem_time(0x08,(u64)ticks*10000); ksystem_time(0x320,ticks);                /* InterruptTime, TickCount */
  if(!(ticks&15)){ ksystem_time(0x14,(time_now()+11644473600ull)*10000000ull+(u64)(ticks%1000)*10000ull);      /* SystemTime, as often as on Windows */
    *(volatile u32*)(usd+0x3C0)=(u32)ncpu; u64 pages=mm_total()/4096; *(volatile u32*)(usd+0x2E8)=(u32)pages; *(volatile u64*)(usd+0x310)=pages; }      /* the cores, and RAM above 4 GB, are found after usd_init */
}
void usd_init(void){
  *(u32*)(usd+4)=1u<<24; *(u16*)(usd+0x2C)=0x8664; *(u16*)(usd+0x2E)=0x8664; a2w("C:\\Willows",(u16*)(usd+0x30),260);        /* TickCountMultiplier: our ticks are milliseconds */
  *(u32*)(usd+0x244)=0x200000; *(u32*)(usd+0x260)=19045; *(u32*)(usd+0x264)=1; usd[0x268]=1; *(u16*)(usd+0x26A)=9; *(u32*)(usd+0x26C)=10;        /* large pages, build, workstation, AMD64, version 10.0 */
  static const u8 has[]={6,10,12,13,14,17}; for(u32 i=0;i<sizeof has;i++) usd[0x274+has[i]]=1;        /* ProcessorFeatures, as IsProcessorFeaturePresent (win32.c) */
  *(u32*)(usd+0x2D8)=1; *(u64*)(usd+0x300)=1000000;                       /* session, QueryPerformanceFrequency */
  usd[0x3C4]=1; (void)time_now();                                         /* one processor group; the PC's clock is read now, not in the timer interrupt */
 usd_tsc=tsc(); usd_t0=ticks; mm_shared_page(usd); usd_on=1;
}
u32 cpu_mhz(void){ u32 t=ticks-usd_t0; return t<20? 2400 : (u32)((tsc()-usd_tsc)/t/1000); }      /* measured since boot */
void cpu_vendor(char *o){ u32 a=0,b,c=0,d; __asm__ volatile("cpuid":"+a"(a),"=b"(b),"+c"(c),"=d"(d)); memcpy(o,&b,4); memcpy(o+4,&d,4); memcpy(o+8,&c,4); o[12]=0; }

/* NtQueryVolumeInformationFile: what a drive is and how full, by a handle to anything on it */
static long WINAPI nt_NtQueryVolumeInformationFile(HANDLE h, u64 *iosb, u8 *buf, u32 len, u32 cls){
  struct ramfile *f=fs_handle_file(h); if(!f) return (long)0xC0000008; char root[4]="C:\\"; if(f->name[0] && f->name[1]==':') root[0]=f->name[0];
  char label[40]="", type[16]=""; DWORD sn=0, mc=0, fl=0; u64 av=0, tot=0, fr=0;
  int (WINAPI *gv)(const char*,char*,DWORD,DWORD*,DWORD*,DWORD*,char*,DWORD)=K32("GetVolumeInformationA"), (WINAPI *gs)(const char*,u64*,u64*,u64*)=K32("GetDiskFreeSpaceExA");
  if(!gv || !gs || !gv(root,label,sizeof label,&sn,&mc,&fl,type,sizeof type)) return (long)0xC0000013; gs(root,&av,&tot,&fr); tot/=4096; av/=4096; fr/=4096;      /* STATUS_NO_MEDIA_IN_DEVICE */
  u32 n; const char *s=0;
  switch(cls){
    case 1: s=label; n=18; break; case 5: s=type; n=12; break;            /* volume and attributes: a name at the end */
    case 3: n=24; break; case 4: n=8; break; case 7: n=32; break; case 14: n=96; break;
    default: return (long)ST_INVALID_INFO_CLASS; }
  u32 sl= s? (u32)strlen(s)*2 : 0; if(len<n+sl) return (long)ST_INFO_LENGTH_MISMATCH; memset(buf,0,n);
  switch(cls){
    case 1: *(u32*)(buf+8)=sn; *(u32*)(buf+12)=sl; break;
    case 3: *(u64*)buf=tot; *(u64*)(buf+8)=av; *(u32*)(buf+16)=8; *(u32*)(buf+20)=512; break;
    case 4: *(u32*)buf=7; *(u32*)(buf+4)= root[0]=='C'? 0x20 : 0x23; break;                          /* FILE_DEVICE_DISK; mounted (, removable, read-only) */
    case 5: *(u32*)buf=fl; *(u32*)(buf+4)=mc; *(u32*)(buf+8)=sl; break;
    case 7: *(u64*)buf=tot; *(u64*)(buf+8)=av; *(u64*)(buf+16)=fr; *(u32*)(buf+24)=8; *(u32*)(buf+28)=512; break;
    case 14: ((u64*)buf)[0]=tot; ((u64*)buf)[1]=fr; ((u64*)buf)[3]=tot; ((u64*)buf)[4]=av; ((u64*)buf)[6]=tot-fr; *(u32*)(buf+88)=8; *(u32*)(buf+92)=512; break; }
  for(u32 i=0;i<sl/2;i++) *(u16*)(buf+n+i*2)=(u8)s[i];
  if(iosb){ iosb[0]=0; iosb[1]=n+sl; } return 0;
}

/* QueryDisplayConfig: one screen on one graphics card */
static int WINAPI nt_IsThreadDesktopComposited(void){ return 1; }
static long WINAPI nt_GetDisplayConfigBufferSizes(u32 fl, u32 *np, u32 *nm){ (void)fl; if(!np || !nm) return 87; *np=1; *nm=2; return 0; }
static void video_signal(u8 *s){ u32 w=gfx_w, h=gfx_h; *(u64*)s=(u64)w*h*60; *(u32*)(s+8)=h*60; *(u32*)(s+12)=1; *(u32*)(s+16)=60; *(u32*)(s+20)=1; *(u32*)(s+24)=w; *(u32*)(s+28)=h; *(u32*)(s+32)=w; *(u32*)(s+36)=h; *(u32*)(s+44)=1; }
static long WINAPI nt_QueryDisplayConfig(u32 fl, u32 *np, u8 *path, u32 *nm, u8 *mode, u32 *topo){
  if(!np || !nm || !path || !mode) return 87; if(*np<1 || *nm<2) return 122; *np=1; *nm=2; memset(path,0,72); memset(mode,0,128);
  *(u32*)path=1; *(u32*)(path+16)=1; *(u32*)(path+20)=1; *(u32*)(path+32)=1; *(u32*)(path+36)= battery.present? 0x80000000u : 5;       /* adapter 1, source 0, target 0; a laptop's own screen, else HDMI */
  *(u32*)(path+40)=1; *(u32*)(path+44)=1; *(u32*)(path+48)=60; *(u32*)(path+52)=1; *(u32*)(path+56)=1; *(u32*)(path+60)=1; *(u32*)(path+64)=1; *(u32*)(path+68)=1;
  *(u32*)mode=1; *(u32*)(mode+8)=1; *(u32*)(mode+16)=gfx_w; *(u32*)(mode+20)=gfx_h; *(u32*)(mode+24)=4;                               /* source: size, 32 bits per pixel, at 0,0 */
  *(u32*)(mode+64)=2; *(u32*)(mode+72)=1; video_signal(mode+80); if((fl&4) && topo) *topo=1; return 0;
}
static long WINAPI nt_DisplayConfigGetDeviceInfo(u8 *p){                  /* header: type, size, adapter, id */
  if(!p) return 87; u32 t=*(u32*)p, n=*(u32*)(p+4);
  if(t==1 && n>=84){ a2w("\\\\.\\DISPLAY1",(u16*)(p+20),32); return 0; }
  if(t==2 && n>=420){ memset(p+20,0,400); *(u32*)(p+20)=1; *(u32*)(p+24)= battery.present? 0x80000000u : 5; a2w("Willows Monitor",(u16*)(p+36),64); a2w("\\\\?\\DISPLAY#WLW0001#1&0&0&UID0#{e6f07b5f-ee97-4a90-b076-33f57bf4eaa7}",(u16*)(p+164),128); return 0; }
  if(t==3 && n>=80){ memset(p+20,0,60); *(u32*)(p+20)=gfx_w; *(u32*)(p+24)=gfx_h; video_signal(p+32); return 0; }
  return 50;                                                             /* ERROR_NOT_SUPPORTED */
}
static long WINAPI nt_NtQueryInformationProcess(HANDLE h, u32 cls, u8 *buf, u32 len, u32 *ret){
  (void)h;
  switch(cls){
    case 0: {                                                             /* ProcessBasicInformation */
      if(ret) *ret=48; if(len<48) return (long)ST_INFO_LENGTH_MISMATCH; memset(buf,0,48); *(u64*)(buf+8)=(u64)cur->peb; *(u64*)(buf+16)=1; *(u64*)(buf+32)=(u64)cur->pid; return 0; }
    case 26: { if(ret) *ret=8; if(len<8) return (long)ST_INFO_LENGTH_MISMATCH; *(u64*)buf=0; return 0; }              /* ProcessWow64Information: not WOW64 */
    case 27: {                                                            /* ProcessImageFileName: a UNICODE_STRING followed by its text */
      char t[80]="\\??\\C:\\Willows\\"; int n=(int)strlen(t); for(int i=0;cur->name[i]&&n<78;i++) t[n++]=cur->name[i]; t[n]=0;
      u32 need=16+(u32)(n+1)*2; if(ret) *ret=need; if(len<need) return (long)ST_INFO_LENGTH_MISMATCH;
      u16 *w=(u16*)(buf+16); a2w(t,w,n+1); *(u16*)buf=(u16)(n*2); *(u16*)(buf+2)=(u16)(n*2+2); *(u64*)(buf+8)=(u64)w; return 0; }
    case 23: {                                                            /* ProcessDeviceMap: which drives there are, and what kind each is */
      if(ret) *ret=36; if(len<36) return (long)ST_INFO_LENGTH_MISMATCH; memset(buf,0,36); DWORD (WINAPI *ld)(void)=K32("GetLogicalDrives"); u32 (WINAPI *dt)(const char*)=K32("GetDriveTypeA");
      u32 m= ld? ld() : 4; *(u32*)buf=m; for(int i=0;i<26;i++) if(m>>i&1){ char r[4]={(char)('A'+i),':','\\',0}; buf[4+i]= dt? (u8)dt(r) : 3; } return 0; }
    case 7: { if(ret) *ret=8; if(len<8) return (long)ST_INFO_LENGTH_MISMATCH; *(u64*)buf=0; return 0; }                                 /* ProcessDebugPort: not debugged */
    case 31: { if(ret) *ret=4; if(len<4) return (long)ST_INFO_LENGTH_MISMATCH; *(u32*)buf=0; return 0; }                              /* ProcessDebugFlags */
    default: return (long)ST_INVALID_INFO_CLASS;
  }
}
static u8 fake_sid[16] = {1, 2, 0,0,0,0,0, 5, 21,0,0,0, 1,0,0,0};          /* S-1-5-21-1: one sub-authority */
static long WINAPI nt_NtQueryInformationToken(HANDLE h, u32 cls, u8 *buf, u32 len, u32 *ret){
  (void)h;
  switch(cls){
    case 1: {                                                             /* TokenUser: SID_AND_ATTRIBUTES then the SID */
      u32 need=16+16; if(ret) *ret=need; if(len<need) return (long)ST_BUFFER_TOO_SMALL; memcpy(buf+16,fake_sid,16); *(u64*)buf=(u64)(buf+16); *(u32*)(buf+8)=0; return 0; }
    case 8: { if(ret) *ret=4; if(len<4) return (long)ST_BUFFER_TOO_SMALL; *(u32*)buf=1; return 0; }                                    /* TokenType: primary */
    case 18: { if(ret) *ret=4; if(len<4) return (long)ST_BUFFER_TOO_SMALL; *(u32*)buf=1; return 0; }                                  /* TokenElevationType: default */
    case 20: { if(ret) *ret=4; if(len<4) return (long)ST_BUFFER_TOO_SMALL; *(u32*)buf=0; return 0; }                                  /* TokenElevation: not elevated */
    case 12: { if(ret) *ret=4; if(len<4) return (long)ST_BUFFER_TOO_SMALL; *(u32*)buf=1; return 0; }                                  /* TokenSessionId */
    default: return (long)ST_INVALID_INFO_CLASS;
  }
}
/* RtlExpandEnvironmentStrings(env, src, srcChars, dst, dstChars, &needed): replace %NAME% using the process environment */
static long expand(const u16 *src, u32 n, u16 *dst, u32 dmax, u32 *need){
  u32 o=0; u32 total=0; DWORD (WINAPI *ge)(const u16*,u16*,DWORD)=K32("GetEnvironmentVariableW");
  for(u32 i=0;i<n && src[i];){
    if(src[i]=='%'){ u32 j=i+1; while(j<n && src[j] && src[j]!='%') j++;
      if(j<n && src[j]=='%' && j>i+1){ u16 name[64]; u32 k=0; for(u32 q=i+1;q<j&&k<63;q++) name[k++]=src[q]; name[k]=0; u16 val[260]; DWORD vl= ge? ge(name,val,260) : 0;
        if(vl && vl<260){ for(DWORD q=0;q<vl;q++){ if(o<dmax) dst[o]=val[q]; o++; total++; } i=j+1; continue; } } }
    if(o<dmax) dst[o]=src[i]; o++; total++; i++;
  }
  if(o<dmax) dst[o]=0; o++; if(need) *need=o; return o<=dmax? 0 : (long)ST_BUFFER_TOO_SMALL;
}
static long WINAPI nt_RtlExpandEnvironmentStrings(void *env, const u16 *src, u32 sn, u16 *dst, u32 dn, u32 *need){ (void)env; return expand(src,sn,dst,dn,need); }
static long WINAPI nt_RtlExpandEnvironmentStrings_U(void *env, const u8 *src, u8 *dst, u32 *need){
  (void)env; const u16 *s=*(const u16*const*)(src+8); u32 sn=*(const u16*)src/2; u16 *d=*(u16**)(dst+8); u32 dn=*(const u16*)(dst+2)/2; u32 nd=0; long r=expand(s,sn,d,dn,&nd);
  if(need) *need=nd*2; if(r==0){ *(u16*)dst=(u16)((nd-1)*2); } return r;
}
static void WINAPI nt_RtlGetNtVersionNumbers(u32 *maj, u32 *min, u32 *build){ if(maj) *maj=10; if(min) *min=0; if(build) *build=19045|0xF0000000u; }
static u16 *WINAPI nt_BrandingFormatString(const u16 *fmt){                /* winbrand: expands %WINDOWS_LONG% and friends */
  static const char *const names[]={"%WINDOWS_LONG%","%WINDOWS_SHORT%","%WINDOWS_GENERIC%","%WINDOWS_COPYRIGHT%"}; static const char *const vals[]={"Windows 10 Pro","Windows 10","Windows","Microsoft Corporation"};
  char in[200]; int n=0; for(;fmt&&fmt[n]&&n<199;n++) in[n]=fmt[n]<0x80? (char)fmt[n] : '?'; in[n]=0;
  u16 *out=heap_alloc(512*2); if(!out) return 0; int o=0;
  for(int i=0;in[i]&&o<500;){ int hit=0; for(int k=0;k<4&&!hit;k++){ int l=(int)strlen(names[k]); if(!memcmp(in+i,names[k],l)){ for(const char *v=vals[k];*v;v++) out[o++]=(u8)*v; i+=l; hit=1; } } if(!hit) out[o++]=(u8)in[i++]; }
  out[o]=0; (void)wlen; return out;
}
#define NT(n) {"ntdll", #n, nt_##n}
const struct export nt_exports[] = {
  NT(NtQuerySystemInformation), {"ntdll","ZwQuerySystemInformation",nt_NtQuerySystemInformation}, NT(NtQueryInformationProcess), {"ntdll","ZwQueryInformationProcess",nt_NtQueryInformationProcess}, NT(NtQueryInformationToken),
  NT(RtlExpandEnvironmentStrings), {"ntdll","RtlExpandEnvironmentStrings_U",nt_RtlExpandEnvironmentStrings_U}, NT(RtlGetNtVersionNumbers), {"winbrand","BrandingFormatString",nt_BrandingFormatString},
  NT(NtQuerySystemInformationEx), NT(NtQueryVolumeInformationFile), {"ntdll","ZwQueryVolumeInformationFile",nt_NtQueryVolumeInformationFile},
  {"kernel32","GetSystemFirmwareTable",nt_GetSystemFirmwareTable}, {"kernel32","GetLogicalProcessorInformationEx",nt_GetLogicalProcessorInformationEx},
  {"user32","IsThreadDesktopComposited",nt_IsThreadDesktopComposited}, {"user32","GetDisplayConfigBufferSizes",nt_GetDisplayConfigBufferSizes},
  {"user32","QueryDisplayConfig",nt_QueryDisplayConfig}, {"user32","DisplayConfigGetDeviceInfo",nt_DisplayConfigGetDeviceInfo},
};
const unsigned nt_nexports = sizeof nt_exports / sizeof *nt_exports;
