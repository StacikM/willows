/* wasapi.cpp: the Windows Audio Session API (WASAPI) - what Firefox's audio library (cubeb) and most current programs play sound with.
   One output device ("Speakers"), shared mode only, any PCM or float format (the mixer in audio.c converts and resamples), events
   every 10 ms for programs that ask for them (AUDCLNT_STREAMFLAGS_EVENTCALLBACK, cubeb's way). Each IAudioClient is a mixer stream:
   GetBuffer hands out a staging buffer, ReleaseBuffer passes its frames to the mixer, GetCurrentPadding is what the mixer has not
   played yet. No microphone (capture endpoints: "not found").
   The objects are C++ classes whose virtual functions (ms_abi) line up with the COM interfaces' vtables; they live in the program's
   heap, so they go when it exits. Methods with float arguments (volumes) ignore them: kernel code has no floating point; Firefox
   applies its volume to the samples itself. */
#include "cxx.h"

#define COMCALL __attribute__((ms_abi))
typedef long HRESULT;
struct GUID { u32 a; u16 b, c; u8 d[8]; };
static bool eq(const void *x, const GUID &g){ return x && !memcmp(x,&g,16); }
#define S_OK 0
#define S_FALSE 1
#define E_NOINTERFACE ((HRESULT)0x80004002)
#define E_POINTER ((HRESULT)0x80004003)
#define E_NOTIMPL ((HRESULT)0x80004001)
#define E_INVALIDARG ((HRESULT)0x80070057)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_NOTFOUND ((HRESULT)0x80070490)
#define AUDCLNT_E_NOT_INITIALIZED ((HRESULT)0x88890001)
#define AUDCLNT_E_ALREADY_INITIALIZED ((HRESULT)0x88890002)
#define AUDCLNT_E_NOT_STOPPED ((HRESULT)0x88890005)
#define AUDCLNT_E_BUFFER_TOO_LARGE ((HRESULT)0x88890006)
#define AUDCLNT_E_UNSUPPORTED_FORMAT ((HRESULT)0x88890008)
#define AUDCLNT_E_EXCLUSIVE_MODE_NOT_ALLOWED ((HRESULT)0x8889000E)
#define AUDCLNT_E_EVENTHANDLE_NOT_SET ((HRESULT)0x88890014)

static const GUID CLSID_MMDeviceEnumerator={0xBCDE0395,0xE52F,0x467C,{0x8E,0x3D,0xC4,0x57,0x92,0x91,0x69,0x2E}};
static const GUID IID_IUnknown={0x00000000,0x0000,0x0000,{0xC0,0,0,0,0,0,0,0x46}};
static const GUID IID_IMMDeviceEnumerator={0xA95664D2,0x9614,0x4F35,{0xA7,0x46,0xDE,0x8D,0xB6,0x36,0x17,0xE6}};
static const GUID IID_IMMDevice={0xD666063F,0x1587,0x4E43,{0x81,0xF1,0xB9,0x48,0xE8,0x07,0x36,0x3F}};
static const GUID IID_IMMDeviceCollection={0x0BD7A1BE,0x7A1A,0x44DB,{0x83,0x97,0xCC,0x53,0x92,0x38,0x7B,0x5E}};
static const GUID IID_IMMEndpoint={0x1BE09788,0x6894,0x4089,{0x85,0x86,0x9A,0x2A,0x6C,0x26,0x5A,0xC5}};
static const GUID IID_IPropertyStore={0x886D8EEB,0x8CF2,0x4446,{0x8D,0x02,0xCD,0xBA,0x1D,0xBD,0xCF,0x99}};
static const GUID IID_IAudioClient={0x1CB9AD4C,0xDBFA,0x4C32,{0xB1,0x78,0xC2,0xF5,0x68,0xA7,0x03,0xB2}};
static const GUID IID_IAudioClient2={0x726778CD,0xF60A,0x4EDA,{0x82,0xDE,0xE4,0x76,0x10,0xCD,0x78,0xAA}};
static const GUID IID_IAudioClient3={0x7ED4EE07,0x8E67,0x4CD4,{0x8C,0x1A,0x2B,0x7A,0x59,0x87,0xAD,0x42}};
static const GUID IID_IAudioRenderClient={0xF294ACFC,0x3146,0x4483,{0xA7,0xBF,0xAD,0xDC,0xA7,0xC2,0x60,0xE2}};
static const GUID IID_IAudioClock={0xCD63314F,0x3FBA,0x4A1B,{0x81,0x2C,0xEF,0x96,0x35,0x87,0x28,0xE7}};
static const GUID IID_IAudioStreamVolume={0x93014887,0x242D,0x4068,{0x8A,0x15,0xCF,0x5E,0x93,0xB9,0x0F,0xE3}};
static const GUID IID_ISimpleAudioVolume={0x87CE5498,0x68D6,0x44E5,{0x92,0x15,0x6D,0xA4,0x7E,0xF8,0x83,0xD8}};
static const GUID IID_IAudioSessionControl={0xF4B1A599,0x7266,0x4319,{0xA8,0xCA,0xE7,0x0A,0xCB,0x11,0xE8,0xCD}};
static const GUID PKEY_Device={0xA45C254E,0xDF1C,0x4EFD,{0x80,0x20,0x67,0xD1,0x46,0xA8,0x50,0xE0}};                 /* FriendlyName 14, DeviceDesc 2 */
static const GUID PKEY_DeviceInterface={0x026E516E,0xB814,0x414B,{0x83,0xCD,0x85,0x6D,0x6F,0xEF,0x48,0x22}};       /* FriendlyName 2 */
static const GUID PKEY_AudioEndpoint={0x1DA5D803,0xD492,0x4EDD,{0x8C,0x23,0xE0,0xC0,0xFF,0xEE,0x7F,0x0E}};         /* FormFactor 0 */
static const GUID KSDATAFORMAT_SUBTYPE_IEEE_FLOAT={0x00000003,0x0000,0x0010,{0x80,0x00,0x00,0xAA,0x00,0x38,0x9B,0x71}};

static void *K(const char *dll, const char *fn){ return win32_resolve(dll,fn); }
static void *task_alloc(u64 n){ return ((void *(COMCALL *)(u64))K("ole32","CoTaskMemAlloc"))(n); }
static u16 *task_wstr(const char *s){ u64 n=strlen(s); u16 *w=(u16*)task_alloc((n+1)*2); if(w){ for(u64 i=0;i<=n;i++) w[i]=(u8)s[i]; } return w; }
static const char *dev_name(void){ return hda_present()? "Speakers (High Definition Audio Device)" : "Speakers (Willows, no sound card)"; }
#define DEVICE_ID "{0.0.0.00000000}.{57494c4c-4f57-5353-0000-000000000001}"

/* objects in the program's heap: freed by Release, or with the program */
template<class T> static T *make(){ void *p=heap_alloc_prog(sizeof(T)); if(!p) return nullptr; memset(p,0,sizeof(T)); return new(p) T(); }
#define REFCOUNT(T) u32 refs=1; \
  u32 COMCALL AddRef() override { return ++refs; } \
  u32 COMCALL Release() override { u32 r=--refs; if(!r){ gone(); heap_free(this); } return r; }

struct IUnk { virtual HRESULT COMCALL QueryInterface(const GUID *iid, void **out)=0; virtual u32 COMCALL AddRef()=0; virtual u32 COMCALL Release()=0; };
template<class I> static HRESULT answer(I *self, const GUID *iid, void **out, const GUID &mine, const GUID *also=nullptr, const GUID *also2=nullptr){
  if(!out) return E_POINTER;
  if(eq(iid,IID_IUnknown) || eq(iid,mine) || (also && eq(iid,*also)) || (also2 && eq(iid,*also2))){ self->AddRef(); *out=self; return S_OK; }
  *out=nullptr; return E_NOINTERFACE;
}

/* ---- the audio client and its services ---- */
struct Stream {                                                      /* shared by the client and its helper thread; the thread frees it */
  volatile int alive, started, thread_alive; u64 event; int s; u32 rate, fsz, buffer, slack;
};
/* What the program is told is still queued. Windows' engine reads 10 ms at a time, so programs (Firefox) keep only ~40 ms queued;
   Willows' mixer reads 40 ms ahead of the card, the card (QEMU's above all) reads in bursts, and a program's thread can wake late.
   So the padding reported is the real queue minus some slack, and programs keep that much more queued: no gaps, ~60 ms later. */
static u32 padding_of(Stream *st){
  u64 q=audio_queued(st->s)/st->fsz; q= q>st->slack? q-st->slack : 0; return q>st->buffer? st->buffer : (u32)q;
}
static u32 COMCALL event_thread(void *arg){                          /* every 10 ms while started: "there is room in the buffer" */
  Stream *st=(Stream*)arg; void (COMCALL *sleep)(u32)=(void (COMCALL*)(u32))K("kernel32","Sleep");
  i32 (COMCALL *set)(u64)=(i32 (COMCALL*)(u64))K("kernel32","SetEvent");
  u32 last=ticks;
  while(st->alive){                                                  /* every 10 ms, or sooner when the queue runs low */
    u32 now=ticks;
    if(st->started && st->event && (now-last>=10 || padding_of(st)<st->buffer/4)){ set(st->event); last=now; }
    sleep(5);
  }
  st->thread_alive=0; heap_free(st); return 0;
}
struct AudioClient;
struct RenderClient : IUnk {
  AudioClient *c;
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IAudioRenderClient); }
  REFCOUNT(RenderClient)
  virtual HRESULT COMCALL GetBuffer(u32 frames, u8 **data);
  virtual HRESULT COMCALL ReleaseBuffer(u32 frames, u32 flags);
  void gone();
};
struct AudioClock : IUnk {
  AudioClient *c;
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IAudioClock); }
  REFCOUNT(AudioClock)
  virtual HRESULT COMCALL GetFrequency(u64 *f);
  virtual HRESULT COMCALL GetPosition(u64 *pos, u64 *qpc);
  virtual HRESULT COMCALL GetCharacteristics(u32 *c){ if(c) *c=0; return S_OK; }
  void gone();
};
struct StreamVolume : IUnk {                                          /* IAudioStreamVolume: the levels are kept as float bits */
  AudioClient *c; u32 lv[8];
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IAudioStreamVolume); }
  REFCOUNT(StreamVolume)
  virtual HRESULT COMCALL GetChannelCount(u32 *n);
  virtual HRESULT COMCALL SetChannelVolume(u32 i, u64 level_in_xmm1, const GUID *ctx){ (void)i;(void)level_in_xmm1;(void)ctx; return S_OK; }   /* (the float is in XMM1: not read) */
  virtual HRESULT COMCALL GetChannelVolume(u32 i, u32 *level){ if(!level) return E_POINTER; *level= i<8 && lv[i]? lv[i] : 0x3F800000u; return S_OK; }
  virtual HRESULT COMCALL SetAllVolumes(u32 n, const u32 *levels){ for(u32 i=0;i<n && i<8 && levels;i++) lv[i]=levels[i]; return S_OK; }
  virtual HRESULT COMCALL GetAllVolumes(u32 n, u32 *levels){ for(u32 i=0;i<n && levels;i++) levels[i]= i<8 && lv[i]? lv[i] : 0x3F800000u; return S_OK; }
  void gone();
};
struct SimpleVolume : IUnk {
  u32 muted;
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_ISimpleAudioVolume); }
  REFCOUNT(SimpleVolume)
  virtual HRESULT COMCALL SetMasterVolume(u64 level_in_xmm0, const GUID *ctx){ (void)level_in_xmm0;(void)ctx; return S_OK; }   /* (float level: not read) */
  virtual HRESULT COMCALL GetMasterVolume(u32 *level){ if(!level) return E_POINTER; *level=0x3F800000u; return S_OK; }   /* 1.0 */
  virtual HRESULT COMCALL SetMute(i32 m, const GUID *ctx){ (void)ctx; muted=m!=0; return S_OK; }
  virtual HRESULT COMCALL GetMute(i32 *m){ if(!m) return E_POINTER; *m=(i32)muted; return S_OK; }
  void gone(){}
};
struct SessionControl : IUnk {                                       /* IAudioSessionControl: accepted and forgotten */
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IAudioSessionControl); }
  REFCOUNT(SessionControl)
  virtual HRESULT COMCALL GetState(u32 *s){ if(s) *s=1; return S_OK; }                            /* AudioSessionStateActive */
  virtual HRESULT COMCALL GetDisplayName(u16 **n){ if(n) *n=task_wstr(""); return S_OK; }
  virtual HRESULT COMCALL SetDisplayName(const u16 *n, const GUID *g){ (void)n;(void)g; return S_OK; }
  virtual HRESULT COMCALL GetIconPath(u16 **n){ if(n) *n=task_wstr(""); return S_OK; }
  virtual HRESULT COMCALL SetIconPath(const u16 *n, const GUID *g){ (void)n;(void)g; return S_OK; }
  virtual HRESULT COMCALL GetGroupingParam(GUID *g){ if(g) memset(g,0,16); return S_OK; }
  virtual HRESULT COMCALL SetGroupingParam(const GUID *g, const GUID *c){ (void)g;(void)c; return S_OK; }
  virtual HRESULT COMCALL RegisterAudioSessionNotification(void *n){ (void)n; return S_OK; }
  virtual HRESULT COMCALL UnregisterAudioSessionNotification(void *n){ (void)n; return S_OK; }
  void gone(){}
};

static int fmt_parse(const u8 *f, int *rate, int *ch, int *bits, int *flt){                     /* WAVEFORMATEX / EXTENSIBLE */
  if(!f) return -1;
  u16 tag=*(const u16*)f; *ch=*(const u16*)(f+2); *rate=(int)*(const u32*)(f+4); *bits=*(const u16*)(f+14);
  if(tag==0xFFFE){ u32 sub=*(const u32*)(f+24); tag= sub==3? 3 : sub==1? 1 : 0; }
  if(tag!=1 && tag!=3) return -1;
  *flt= tag==3; if(*flt && *bits!=32) return -1;
  return (*ch>=1 && *ch<=8 && (*bits==8 || *bits==16 || *bits==24 || *bits==32) && *rate>=8000 && *rate<=384000)? 0 : -1;
}
static u8 *mix_format(void){                                         /* WAVEFORMATEXTENSIBLE: 48 kHz stereo 32-bit float, what Windows reports */
  u8 *f=(u8*)task_alloc(40); if(!f) return nullptr; memset(f,0,40);
  *(u16*)f=0xFFFE; *(u16*)(f+2)=2; *(u32*)(f+4)=48000; *(u32*)(f+8)=48000*8; *(u16*)(f+12)=8; *(u16*)(f+14)=32; *(u16*)(f+16)=22;
  *(u16*)(f+18)=32; *(u32*)(f+20)=3; memcpy(f+24,&KSDATAFORMAT_SUBTYPE_IEEE_FLOAT,16); return f;
}
struct AudioClient : IUnk {                                          /* IAudioClient3 (and 2, and 1: one vtable) */
  Stream *st; u8 *staging; u32 pending; int inited, ch;
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IAudioClient,&IID_IAudioClient2,&IID_IAudioClient3); }
  REFCOUNT(AudioClient)
  virtual HRESULT COMCALL Initialize(u32 mode, u32 flags, i64 dur, i64 period, const u8 *fmt, const GUID *session){
    (void)period;(void)session;
    if(inited) return AUDCLNT_E_ALREADY_INITIALIZED;
    if(mode!=0) return AUDCLNT_E_EXCLUSIVE_MODE_NOT_ALLOWED;
    int rate, c, bits, flt; if(fmt_parse(fmt,&rate,&c,&bits,&flt)) return AUDCLNT_E_UNSUPPORTED_FORMAT;
    u32 fsz=(u32)(c*bits/8), frames=(u32)((u64)rate*(u64)(dur>0? dur : 0)/10000000);
    if(frames<(u32)rate/25) frames=(u32)rate/25;                       /* at least 40 ms */
    if(frames>(u32)rate*2) frames=(u32)rate*2;
    st=(Stream*)heap_alloc(sizeof(Stream)); if(!st) return E_OUTOFMEMORY; memset(st,0,sizeof(Stream));
    st->s=audio_open(rate,c,bits,flt,(u64)frames*fsz*2+(u64)fsz*64); if(st->s<0){ heap_free(st); st=nullptr; return E_OUTOFMEMORY; }   /* (room for the slack too) */
    st->slack=(u32)rate*60/1000; if(st->slack>frames/2) st->slack=frames/2;
    audio_pause(st->s,1);
    staging=(u8*)heap_alloc_prog((u64)frames*fsz); if(!staging){ audio_close(st->s); heap_free(st); st=nullptr; return E_OUTOFMEMORY; }
    st->rate=(u32)rate; st->fsz=fsz; st->buffer=frames; st->alive=1; ch=c; inited=1;
    if(flags&0x40000){                                                 /* AUDCLNT_STREAMFLAGS_EVENTCALLBACK: the helper thread signals the event */
      u64 (COMCALL *ct)(void*,u64,u64,u64,u32,u32*)=(u64 (COMCALL*)(void*,u64,u64,u64,u32,u32*))K("kernel32","CreateThread");
      st->thread_alive=1; u64 t=ct(nullptr,0x10000,(u64)event_thread,(u64)st,0,nullptr);
      if(t) ((i32 (COMCALL*)(u64))K("kernel32","CloseHandle"))(t); else st->thread_alive=0;
    }
    kdbg("  [wasapi] stream: %d Hz, %d channels, %d-bit%s, buffer %u frames%s\n",rate,c,bits,flt? " float" : "",frames,(flags&0x40000)? ", events" : "");
    return S_OK;
  }
  virtual HRESULT COMCALL GetBufferSize(u32 *n){ if(!n) return E_POINTER; if(!inited) return AUDCLNT_E_NOT_INITIALIZED; *n=st->buffer; return S_OK; }
  virtual HRESULT COMCALL GetStreamLatency(i64 *l){ if(!l) return E_POINTER; *l=400000; return S_OK; }   /* 40 ms (the mixer's lead) */
  virtual HRESULT COMCALL GetCurrentPadding(u32 *n){
    if(!n) return E_POINTER; if(!inited) return AUDCLNT_E_NOT_INITIALIZED;
    *n=padding_of(st); return S_OK; }
  virtual HRESULT COMCALL IsFormatSupported(u32 mode, const u8 *fmt, u8 **closest){
    if(closest) *closest=nullptr; int r, c, b, f;
    if(mode!=0) return AUDCLNT_E_UNSUPPORTED_FORMAT;
    return fmt_parse(fmt,&r,&c,&b,&f)? AUDCLNT_E_UNSUPPORTED_FORMAT : S_OK; }
  virtual HRESULT COMCALL GetMixFormat(u8 **f){ if(!f) return E_POINTER; *f=mix_format(); return *f? S_OK : E_OUTOFMEMORY; }
  virtual HRESULT COMCALL GetDevicePeriod(i64 *def, i64 *min){ if(def) *def=100000; if(min) *min=30000; return S_OK; }   /* 10 ms, 3 ms */
  virtual HRESULT COMCALL Start(){ if(!inited) return AUDCLNT_E_NOT_INITIALIZED; if(st->started) return AUDCLNT_E_NOT_STOPPED; st->started=1; audio_pause(st->s,0); return S_OK; }
  virtual HRESULT COMCALL Stop(){ if(!inited) return AUDCLNT_E_NOT_INITIALIZED; if(!st->started) return S_FALSE; st->started=0; audio_pause(st->s,1); return S_OK; }
  virtual HRESULT COMCALL Reset(){ if(!inited) return AUDCLNT_E_NOT_INITIALIZED; if(st->started) return AUDCLNT_E_NOT_STOPPED; audio_flush(st->s); return S_OK; }
  virtual HRESULT COMCALL SetEventHandle(u64 e){ if(!inited) return AUDCLNT_E_NOT_INITIALIZED; if(!e) return E_INVALIDARG; st->event=e; return S_OK; }
  virtual HRESULT COMCALL GetService(const GUID *iid, void **out){
    if(!out) return E_POINTER; *out=nullptr; if(!inited) return AUDCLNT_E_NOT_INITIALIZED;
    if(eq(iid,IID_IAudioRenderClient)){ RenderClient *r=make<RenderClient>(); if(!r) return E_OUTOFMEMORY; r->c=this; AddRef(); *out=r; return S_OK; }
    if(eq(iid,IID_IAudioClock)){ AudioClock *k=make<AudioClock>(); if(!k) return E_OUTOFMEMORY; k->c=this; AddRef(); *out=k; return S_OK; }
    if(eq(iid,IID_IAudioStreamVolume)){ StreamVolume *v=make<StreamVolume>(); if(!v) return E_OUTOFMEMORY; v->c=this; AddRef(); *out=v; return S_OK; }
    if(eq(iid,IID_ISimpleAudioVolume)){ SimpleVolume *v=make<SimpleVolume>(); if(!v) return E_OUTOFMEMORY; *out=v; return S_OK; }
    if(eq(iid,IID_IAudioSessionControl)){ SessionControl *s=make<SessionControl>(); if(!s) return E_OUTOFMEMORY; *out=s; return S_OK; }
    return E_NOINTERFACE;
  }
  /* IAudioClient2 */
  virtual HRESULT COMCALL IsOffloadCapable(u32 cat, i32 *cap){ (void)cat; if(cap) *cap=0; return S_OK; }
  virtual HRESULT COMCALL SetClientProperties(const void *p){ (void)p; return S_OK; }
  virtual HRESULT COMCALL GetBufferSizeLimits(const u8 *f, i32 ev, i64 *mn, i64 *mx){ (void)f;(void)ev; if(mn) *mn=30000; if(mx) *mx=20000000; return S_OK; }
  /* IAudioClient3 */
  virtual HRESULT COMCALL GetSharedModeEnginePeriod(const u8 *f, u32 *def, u32 *fund, u32 *mn, u32 *mx){
    int r=48000, c, b, fl; if(f) fmt_parse(f,&r,&c,&b,&fl); u32 p=(u32)r/100;
    if(def) *def=p; if(fund) *fund=p; if(mn) *mn=p; if(mx) *mx=p; return S_OK; }
  virtual HRESULT COMCALL GetCurrentSharedModeEnginePeriod(u8 **f, u32 *p){ if(f) *f=mix_format(); if(p) *p=480; return S_OK; }
  virtual HRESULT COMCALL InitializeSharedAudioStream(u32 flags, u32 period, const u8 *fmt, const GUID *session){
    (void)period; return Initialize(0,flags,200000,0,fmt,session); }
  void gone(){
    if(st){ audio_close(st->s); int t=st->thread_alive; st->alive=0; if(!t) heap_free(st); st=nullptr; }   /* (read before alive=0: the thread frees it once it sees that) */
    if(staging){ heap_free(staging); staging=nullptr; } }
};
HRESULT COMCALL RenderClient::GetBuffer(u32 frames, u8 **data){
  if(!data) return E_POINTER; *data=nullptr; Stream *st=c->st;
  if(frames>st->buffer-padding_of(st)) return AUDCLNT_E_BUFFER_TOO_LARGE;
  c->pending=frames; *data=c->staging; return S_OK;
}
HRESULT COMCALL RenderClient::ReleaseBuffer(u32 frames, u32 flags){
  Stream *st=c->st; if(frames>c->pending) return E_INVALIDARG;
  u64 n=(u64)frames*st->fsz; if(flags&2) memset(c->staging,0,n);       /* AUDCLNT_BUFFERFLAGS_SILENT */
  audio_write(st->s,c->staging,n); c->pending=0; return S_OK;
}
void RenderClient::gone(){ c->Release(); }
HRESULT COMCALL AudioClock::GetFrequency(u64 *f){ if(!f) return E_POINTER; *f=c->st->rate; return S_OK; }   /* positions are in frames */
HRESULT COMCALL AudioClock::GetPosition(u64 *pos, u64 *qpc){
  if(!pos) return E_POINTER; *pos=audio_played(c->st->s)/c->st->fsz; if(qpc) *qpc=(u64)ticks*10000; return S_OK; }   /* qpc: 100 ns units */
void AudioClock::gone(){ c->Release(); }
HRESULT COMCALL StreamVolume::GetChannelCount(u32 *n){ if(!n) return E_POINTER; *n=(u32)c->ch; return S_OK; }
void StreamVolume::gone(){ c->Release(); }

/* ---- the device, its properties, the collection and the enumerator ---- */
struct PropertyStore : IUnk {
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IPropertyStore); }
  REFCOUNT(PropertyStore)
  virtual HRESULT COMCALL GetCount(u32 *n){ if(n) *n=1; return S_OK; }
  virtual HRESULT COMCALL GetAt(u32 i, u8 *key){ if(!key || i) return E_INVALIDARG; memcpy(key,&PKEY_Device,16); *(u32*)(key+16)=14; return S_OK; }
  virtual HRESULT COMCALL GetValue(const u8 *key, u8 *pv){                                       /* PROPVARIANT: vt at 0, value at 8 */
    if(!pv) return E_POINTER; memset(pv,0,24);
    u32 pid= key? *(const u32*)(key+16) : 0;
    if(key && ((eq(key,PKEY_Device) && (pid==14 || pid==2)) || (eq(key,PKEY_DeviceInterface) && pid==2))){ *(u16*)pv=31; *(u16**)(pv+8)=task_wstr(dev_name()); return S_OK; }   /* VT_LPWSTR */
    if(key && eq(key,PKEY_AudioEndpoint) && pid==0){ *(u16*)pv=19; *(u32*)(pv+8)=1; return S_OK; }                   /* FormFactor: VT_UI4 Speakers */
    return S_OK;                                                                                  /* VT_EMPTY: not known */
  }
  virtual HRESULT COMCALL SetValue(const u8 *k, const u8 *v){ (void)k;(void)v; return (HRESULT)0x80030005; }   /* STG_E_ACCESSDENIED */
  virtual HRESULT COMCALL Commit(){ return S_OK; }
  void gone(){}
};
struct Endpoint : IUnk {                                             /* IMMEndpoint */
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IMMEndpoint); }
  REFCOUNT(Endpoint)
  virtual HRESULT COMCALL GetDataFlow(u32 *f){ if(!f) return E_POINTER; *f=0; return S_OK; }  /* eRender */
  void gone(){}
};
struct Device : IUnk {
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override {
    if(eq(iid,IID_IMMEndpoint)){ Endpoint *e=make<Endpoint>(); if(!out) return E_POINTER; *out=e; return e? S_OK : E_OUTOFMEMORY; }
    return answer(this,iid,out,IID_IMMDevice); }
  REFCOUNT(Device)
  virtual HRESULT COMCALL Activate(const GUID *iid, u32 ctx, void *params, void **out){
    (void)ctx;(void)params; if(!out) return E_POINTER; *out=nullptr;
    if(eq(iid,IID_IAudioClient) || eq(iid,IID_IAudioClient2) || eq(iid,IID_IAudioClient3)){ AudioClient *c=make<AudioClient>(); if(!c) return E_OUTOFMEMORY; *out=c; return S_OK; }
    kdbg("  [wasapi] IMMDevice::Activate: interface %x-%x not available\n",iid? iid->a : 0,iid? iid->b : 0);
    return E_NOINTERFACE;
  }
  virtual HRESULT COMCALL OpenPropertyStore(u32 acc, void **out){ (void)acc; if(!out) return E_POINTER; PropertyStore *p=make<PropertyStore>(); *out=p; return p? S_OK : E_OUTOFMEMORY; }
  virtual HRESULT COMCALL GetId(u16 **id){ if(!id) return E_POINTER; *id=task_wstr(DEVICE_ID); return *id? S_OK : E_OUTOFMEMORY; }
  virtual HRESULT COMCALL GetState(u32 *s){ if(!s) return E_POINTER; *s=1; return S_OK; }   /* DEVICE_STATE_ACTIVE */
  void gone(){}
};
struct Collection : IUnk {
  u32 n;
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IMMDeviceCollection); }
  REFCOUNT(Collection)
  virtual HRESULT COMCALL GetCount(u32 *c){ if(!c) return E_POINTER; *c=n; return S_OK; }
  virtual HRESULT COMCALL Item(u32 i, void **out){ if(!out) return E_POINTER; *out=nullptr; if(i>=n) return E_INVALIDARG; Device *d=make<Device>(); *out=d; return d? S_OK : E_OUTOFMEMORY; }
  void gone(){}
};
struct Enumerator : IUnk {
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IMMDeviceEnumerator); }
  REFCOUNT(Enumerator)
  virtual HRESULT COMCALL EnumAudioEndpoints(u32 flow, u32 mask, void **out){
    if(!out) return E_POINTER; Collection *c=make<Collection>(); if(!c) return E_OUTOFMEMORY;
    c->n= (flow==0 || flow==2) && (mask&1)? 1 : 0; *out=c; return S_OK; }                       /* eRender / eAll, DEVICE_STATE_ACTIVE */
  virtual HRESULT COMCALL GetDefaultAudioEndpoint(u32 flow, u32 role, void **out){
    (void)role; if(!out) return E_POINTER; *out=nullptr;
    if(flow!=0) return E_NOTFOUND;                                                                /* no microphone */
    Device *d=make<Device>(); *out=d; return d? S_OK : E_OUTOFMEMORY; }
  virtual HRESULT COMCALL GetDevice(const u16 *id, void **out){
    if(!out) return E_POINTER; *out=nullptr; const char *w=DEVICE_ID; u32 i=0;
    for(; id && w[i] && id[i]==(u8)w[i]; i++) ; if(!id || w[i] || id[i]) return E_NOTFOUND;
    Device *d=make<Device>(); *out=d; return d? S_OK : E_OUTOFMEMORY; }
  virtual HRESULT COMCALL RegisterEndpointNotificationCallback(void *c){ (void)c; return S_OK; }   /* the device never changes */
  virtual HRESULT COMCALL UnregisterEndpointNotificationCallback(void *c){ (void)c; return S_OK; }
  void gone(){}
};

extern "C" long wasapi_create(const u8 *clsid, const u8 *iid, void **out){   /* CoCreateInstance (win32y.c) */
  if(!eq(clsid,CLSID_MMDeviceEnumerator)) return (long)0x80040154;           /* REGDB_E_CLASSNOTREG: not ours */
  Enumerator *e=make<Enumerator>(); if(!e) return E_OUTOFMEMORY;
  HRESULT r=e->QueryInterface((const GUID*)iid,out); e->Release(); return r;
}

/* avrt: the "pro audio" thread priority (cubeb asks for it): accepted */
static u64 COMCALL av_set(const u16 *task, u32 *index){ (void)task; if(index) *index=1; return 0xA0710; }
static i32 COMCALL av_revert(u64 h){ (void)h; return 1; }
static i32 COMCALL av_prio(u64 h, i32 p){ (void)h;(void)p; return 1; }
extern "C" const kexport wasapi_exports[]; extern "C" const unsigned wasapi_nexports;   /* (C linkage: win32.c looks them up) */
const kexport wasapi_exports[] = {
  {"avrt","AvSetMmThreadCharacteristicsW",(void*)av_set}, {"avrt","AvSetMmThreadCharacteristicsA",(void*)av_set},
  {"avrt","AvRevertMmThreadCharacteristics",(void*)av_revert}, {"avrt","AvSetMmThreadPriority",(void*)av_prio},
};
const unsigned wasapi_nexports = sizeof wasapi_exports / sizeof *wasapi_exports;
