#include "kernel.h"
/* Sound for programs (winmm): waveOut (what most programs that stream sound use), PlaySound / sndPlaySound (WAV files, resources and
   memory), Beep and MessageBeep. The samples go to the mixer (audio.c), which plays them on the sound card (hda.c), or lets them
   pass in time when there is none, so programs behave the same either way.
   Each waveOut device has a helper thread in its program, as Windows has: it feeds the buffers (WAVEHDR) to the mixer a little
   ahead of the sound, marks the played ones done and tells the program, through whichever callback it chose (a function, an
   event, a window or a thread message). */
typedef u32 DWORD; typedef i32 BOOL; typedef u64 HANDLE;
#define MMSYSERR_NOERROR 0
#define MMSYSERR_BADDEVICEID 2
#define MMSYSERR_INVALHANDLE 5
#define MMSYSERR_INVALPARAM 11
#define WAVERR_BADFORMAT 32
#define WAVERR_STILLPLAYING 33
#define WAVERR_UNPREPARED 34
#define WOM_OPEN 0x3BB
#define WOM_CLOSE 0x3BC
#define WOM_DONE 0x3BD
#define WHDR_DONE 1
#define WHDR_PREPARED 2
#define WHDR_INQUEUE 0x10
#define WAVE_MAPPER 0xFFFFFFFFu
/* WAVEHDR (x64): lpData 0, dwBufferLength 8, dwBytesRecorded 12, dwUser 16, dwFlags 24, dwLoops 28, lpNext 32, reserved 40 */
/* In a 32-bit program: 0, 4, 8, 12, 16, 20, 24, 28. The header stays the program's until the buffer was played, so it is read and written where it
   is (mkwow.py's EXTRA: no converted copy, as other structures get) */
#define HDR_LEN(h) (*(u32*)((u8*)(h)+(cur->img.is32? 4 : 8)))
#define HDR_FLAGS(h) (*(u32*)((u8*)(h)+(cur->img.is32? 16 : 24)))
#define HDR_DATA(h) (cur->img.is32? (u8*)(u64)*(u32*)(h) : *(u8**)(h))
u64 wow_call32(u32 fn, const u32 *args, u32 n);                      /* boot.S (see wow.c) */

/* WAVEFORMATEX (and WAVEFORMATEXTENSIBLE): format tag, channels, rate, bits */
static int wfx_parse(const u8 *f, int *rate, int *ch, int *bits, int *flt){
  if(!f) return -1;
  u16 tag=*(const u16*)f; *ch=*(const u16*)(f+2); *rate=(int)*(const u32*)(f+4); *bits=*(const u16*)(f+14);
  if(tag==0xFFFE){ u32 sub=*(const u32*)(f+24); tag= sub==3? 3 : sub==1? 1 : 0; }      /* EXTENSIBLE: the SubFormat GUID's first field */
  if(tag!=1 && tag!=3) return -1;
  *flt= tag==3; if(*flt && *bits!=32) return -1;
  return (*ch>=1 && *ch<=8 && (*bits==8 || *bits==16 || *bits==24 || *bits==32) && *rate>=1000)? 0 : -1;
}

/* ---- waveOut ---- */
#define NDEV 8
#define QMAX 256
struct wdev {
  int used, pid, stream, closing, fsz, rate; u32 cbtype; u64 cb, inst;
  u64 q[QMAX]; u64 qend[QMAX]; int qn, nfed; u32 fed;                /* queued headers; the first nfed are wholly in the mixer (qend: the byte count where each ends); fed: bytes of q[nfed] given so far */
  u64 written;                                                       /* bytes given to the mixer since the last reset */
  u64 base;                                                          /* the mixer's played count at the last reset */
  u32 volume;
};
static struct wdev D[NDEV];
static HANDLE hwo_of(int i){ return 0x7C00+(u64)i; }
static struct wdev *dev_of(HANDLE h){ u64 i=h-0x7C00; return (h>=0x7C00 && i<NDEV && D[i].used)? &D[i] : 0; }
static void *K(const char *dll, const char *fn){ return win32_resolve(dll,fn); }
static void notify(struct wdev *d, u32 msg, u64 p1){
  HANDLE h=hwo_of((int)(d-D));
  switch(d->cbtype){
    case 0x30000: if(d->cb && cur->img.is32){ u32 a[5]={(u32)h,msg,(u32)d->inst,(u32)p1,0}; PROGV(~0ull,wow_call32((u32)d->cb,a,5)); }
      else if(d->cb) PROGV(d->cb,((void (WINAPI*)(u64,u32,u64,u64,u64))d->cb)(h,msg,d->inst,p1,0)); break;            /* CALLBACK_FUNCTION */
    case 0x50000: if(d->cb) ((BOOL (WINAPI*)(u64))K("kernel32","SetEvent"))(d->cb); break;                         /* CALLBACK_EVENT */
    case 0x10000: if(d->cb) ((BOOL (WINAPI*)(u64,u32,u64,i64))K("user32","PostMessageA"))(d->cb,msg,h,(i64)p1); break;          /* CALLBACK_WINDOW */
    case 0x20000: if(d->cb) ((BOOL (WINAPI*)(u32,u32,u64,i64))K("user32","PostThreadMessageA"))((u32)d->cb,msg,h,(i64)p1); break;  /* CALLBACK_THREAD */
  }
}
/* feed the mixer, then retire the headers that have been played */
static void dev_work(struct wdev *d){
  u64 lead=(u64)d->rate*d->fsz*3/10;                                 /* keep about 300 ms queued in the mixer */
  while(d->nfed<d->qn && audio_queued(d->stream)<lead){
    u64 h=d->q[d->nfed]; u8 *data=HDR_DATA(h); u32 len=HDR_LEN(h);
    u64 took= len>d->fed? audio_write(d->stream,data+d->fed,len-d->fed) : 0;
    d->written+=took; d->fed+=(u32)took;
    if(d->fed>=len){ d->qend[d->nfed++]=d->written; d->fed=0; } else break;   /* the mixer is full for now */
  }
  u64 played=audio_played(d->stream)-d->base;
  while(d->nfed>0 && played>=d->qend[0]){                            /* played: the program may have its buffer back */
    u64 h=d->q[0];
    for(int j=1;j<d->qn;j++){ d->q[j-1]=d->q[j]; d->qend[j-1]=d->qend[j]; } d->qn--; d->nfed--;
    HDR_FLAGS(h)=(HDR_FLAGS(h)&~WHDR_INQUEUE)|WHDR_DONE;
    notify(d,WOM_DONE,h);
  }
}
static u32 WINAPI dev_thread(void *arg){                             /* the device's helper thread, in its program */
  struct wdev *d=arg; void (WINAPI *sleep)(u32)=K("kernel32","Sleep");
  while(d->used && !d->closing){ dev_work(d); sleep(5); }
  return 0;
}
static u32 WINAPI w_waveOutGetNumDevs(void){ return 1; }
static u32 WINAPI w_waveOutGetDevCapsA(u64 id, u8 *c, u32 sz){
  if(!c || sz<52) return MMSYSERR_INVALPARAM; memset(c,0,sz); *(u16*)c=1; *(u16*)(c+2)=1; *(u32*)(c+4)=0x0100;
  const char *n= hda_present()? "Speakers (High Definition Audio)" : "Willows sound (no sound card)"; for(int i=0;n[i] && i<31;i++) c[8+i]=n[i];
  *(u32*)(c+40)=0xFFFFF; *(u16*)(c+44)=2; *(u32*)(c+48)=0x0C; (void)id; return 0;    /* every standard format; volume + L/R volume */
}
static u32 WINAPI w_waveOutGetDevCapsW(u64 id, u8 *c, u32 sz){
  if(!c || sz<84) return MMSYSERR_INVALPARAM; memset(c,0,sz); *(u16*)c=1; *(u16*)(c+2)=1; *(u32*)(c+4)=0x0100;
  const char *n= hda_present()? "Speakers (High Definition Audio)" : "Willows sound (no sound card)"; for(int i=0;n[i] && i<31;i++) ((u16*)(c+8))[i]=(u8)n[i];
  *(u32*)(c+72)=0xFFFFF; *(u16*)(c+76)=2; *(u32*)(c+80)=0x0C; (void)id; return 0;
}
static u32 WINAPI w_waveOutOpen(HANDLE *ph, u32 id, const u8 *wfx, u64 cb, u64 inst, u32 fl){
  if(id!=WAVE_MAPPER && id!=0) return MMSYSERR_BADDEVICEID;
  int rate, ch, bits, flt; if(wfx_parse(wfx,&rate,&ch,&bits,&flt)) return WAVERR_BADFORMAT;
  if(fl&1) return MMSYSERR_NOERROR;                                   /* WAVE_FORMAT_QUERY */
  int i=0; for(;i<NDEV && D[i].used;i++) ; if(i==NDEV) return 4;      /* MMSYSERR_ALLOCATED */
  int s=audio_open(rate,ch,bits,flt,(u64)rate*ch*bits/8);              /* a second's room */
  if(s<0) return 7;                                                    /* MMSYSERR_NOMEM */
  struct wdev *d=&D[i]; memset(d,0,sizeof *d); d->pid=cur->pid; d->stream=s; d->fsz=ch*bits/8; d->rate=rate; d->cbtype=fl&0x70000; d->cb=cb; d->inst=inst; d->volume=0xFFFFFFFF; d->used=1;
  if(ph) *ph=hwo_of(i);
  HANDLE (WINAPI *ct)(void*,u64,u64,u64,u32,u32*)=K("kernel32","CreateThread");
  HANDLE t=ct(0,0x10000,(u64)dev_thread,(u64)d,0,0); if(t) ((BOOL (WINAPI*)(u64))K("kernel32","CloseHandle"))(t);
  notify(d,WOM_OPEN,0);
  return MMSYSERR_NOERROR;
}
static u32 WINAPI w_waveOutPrepareHeader(HANDLE h, u8 *hdr, u32 sz){ if(!dev_of(h)) return MMSYSERR_INVALHANDLE; if(!hdr || sz<32) return MMSYSERR_INVALPARAM; HDR_FLAGS(hdr)|=WHDR_PREPARED; return 0; }
static u32 WINAPI w_waveOutUnprepareHeader(HANDLE h, u8 *hdr, u32 sz){ (void)sz; if(!dev_of(h)) return MMSYSERR_INVALHANDLE; if(!hdr) return MMSYSERR_INVALPARAM;
  if(HDR_FLAGS(hdr)&WHDR_INQUEUE) return WAVERR_STILLPLAYING; HDR_FLAGS(hdr)&=~WHDR_PREPARED; return 0; }
static u32 WINAPI w_waveOutWrite(HANDLE h, u8 *hdr, u32 sz){
  struct wdev *d=dev_of(h); if(!d) return MMSYSERR_INVALHANDLE; if(!hdr || sz<32) return MMSYSERR_INVALPARAM;
  if(!(HDR_FLAGS(hdr)&WHDR_PREPARED)) return WAVERR_UNPREPARED;
  if(d->qn>=QMAX) return 7;
  HDR_FLAGS(hdr)=(HDR_FLAGS(hdr)&~WHDR_DONE)|WHDR_INQUEUE;
  d->q[d->qn]=(u64)hdr; d->qend[d->qn]=~0ull; d->qn++;
  dev_work(d); return 0;
}
static void dev_reset(struct wdev *d){                               /* stop, and give every buffer back */
  audio_flush(d->stream);
  while(d->qn){ u64 h=d->q[0]; for(int j=1;j<d->qn;j++){ d->q[j-1]=d->q[j]; d->qend[j-1]=d->qend[j]; } d->qn--;
    HDR_FLAGS(h)=(HDR_FLAGS(h)&~WHDR_INQUEUE)|WHDR_DONE; notify(d,WOM_DONE,h); }
  d->nfed=0; d->fed=0; d->written=0; d->base=audio_played(d->stream);
}
static u32 WINAPI w_waveOutReset(HANDLE h){ struct wdev *d=dev_of(h); if(!d) return MMSYSERR_INVALHANDLE; dev_reset(d); audio_pause(d->stream,0); return 0; }
static u32 WINAPI w_waveOutPause(HANDLE h){ struct wdev *d=dev_of(h); if(!d) return MMSYSERR_INVALHANDLE; audio_pause(d->stream,1); return 0; }
static u32 WINAPI w_waveOutRestart(HANDLE h){ struct wdev *d=dev_of(h); if(!d) return MMSYSERR_INVALHANDLE; audio_pause(d->stream,0); return 0; }
static u32 WINAPI w_waveOutClose(HANDLE h){
  struct wdev *d=dev_of(h); if(!d) return MMSYSERR_INVALHANDLE;
  if(d->qn) return WAVERR_STILLPLAYING;
  d->closing=1; notify(d,WOM_CLOSE,0); audio_close(d->stream); d->used=0; return 0;
}
/* MMTIME: wType, then the value (TIME_MS 1, TIME_SAMPLES 2, TIME_BYTES 4) */
static u32 WINAPI w_waveOutGetPosition(HANDLE h, u32 *mt, u32 sz){
  struct wdev *d=dev_of(h); if(!d) return MMSYSERR_INVALHANDLE; if(!mt || sz<8) return MMSYSERR_INVALPARAM;
  u64 b=audio_played(d->stream)-d->base;
  if(mt[0]==2) mt[1]=(u32)(b/d->fsz); else if(mt[0]==1) mt[1]=(u32)(b*1000/((u64)d->rate*d->fsz)); else { mt[0]=4; mt[1]=(u32)b; }
  return 0;
}
static u32 WINAPI w_waveOutSetVolume(HANDLE h, u32 v){
  struct wdev *d=dev_of(h); if(!d) return h? MMSYSERR_INVALHANDLE : 0; d->volume=v;
  u32 l=v&0xFFFF, r=v>>16; audio_volume(d->stream,l+(l>>15),r+(r>>15)); return 0;      /* 0xFFFF -> 65536 */
}
static u32 WINAPI w_waveOutGetVolume(HANDLE h, u32 *v){ struct wdev *d=dev_of(h); if(v) *v= d? d->volume : 0xFFFFFFFF; return 0; }
static u32 WINAPI w_waveOutGetErrorTextA(u32 e, char *t, u32 n){ const char *m= e==32? "Unsupported wave format" : e==33? "Still playing" : "Sound error";
  if(t && n){ u32 i=0; for(;m[i] && i<n-1;i++) t[i]=m[i]; t[i]=0; } return 0; }
static u32 WINAPI w_waveOutGetErrorTextW(u32 e, u16 *t, u32 n){ char a[64]; w_waveOutGetErrorTextA(e,a,sizeof a); if(t && n){ u32 i=0; for(;a[i] && i<n-1;i++) t[i]=(u8)a[i]; t[i]=0; } return 0; }
static u32 WINAPI w_waveOutMessage(HANDLE h, u32 m, u64 a, u64 b){ (void)h;(void)m;(void)a;(void)b; return 8; }   /* MMSYSERR_NOTSUPPORTED */
static u32 WINAPI w_waveOutGetID(HANDLE h, u32 *id){ if(!dev_of(h)) return MMSYSERR_INVALHANDLE; if(id) *id=0; return 0; }
void winmm_proc_exit(int pid){ for(int i=0;i<NDEV;i++) if(D[i].used && D[i].pid==pid){ D[i].closing=1; audio_close(D[i].stream); D[i].used=0; } }

/* ---- PlaySound: one sound at a time per system, as on Windows ---- */
static int ps_stream=-1;
static int wav_parse(const u8 *b, u64 n, const u8 **fmt, const u8 **data, u32 *dlen){
  if(n<12 || memcmp(b,"RIFF",4) || memcmp(b+8,"WAVE",4)) return -1;
  *fmt=0; *data=0;
  for(u64 o=12; o+8<=n; ){ u32 sz=*(const u32*)(b+o+4);
    if(!memcmp(b+o,"fmt ",4)) *fmt=b+o+8;
    else if(!memcmp(b+o,"data",4)){ *data=b+o+8; *dlen= o+8+sz<=n? sz : (u32)(n-o-8); }
    o+=8+sz+(sz&1); }
  return (*fmt && *data)? 0 : -1;
}
static BOOL play_bytes(const u8 *b, u64 n, u32 fl){
  const u8 *fmt, *data; u32 dlen; int rate, ch, bits, flt;
  if(wav_parse(b,n,&fmt,&data,&dlen) || wfx_parse(fmt,&rate,&ch,&bits,&flt)){ kdbg("  [sound] PlaySound: not a WAV file we can play\n"); return 0; }
  if(ps_stream>=0){ audio_close(ps_stream); ps_stream=-1; }
  int s=audio_open(rate,ch,bits,flt,dlen+64); if(s<0) return 0;
  audio_clip(s,data,dlen,(fl&8)!=0); ps_stream=s;
  if(!(fl&1) && !(fl&8)){                                               /* synchronous: wait until it has played */
    void (WINAPI *sleep)(u32)=K("kernel32","Sleep");
    while(ps_stream==s && audio_played(s)+(u64)ch*bits/8<dlen) sleep(10);
  }
  return 1;
}
static BOOL play_file(const char *path, u32 fl){
  HANDLE (WINAPI *cf)(const char*,u32,u32,void*,u32,u32,HANDLE)=K("kernel32","CreateFileA");
  HANDLE f=cf(path,0x80000000,1,0,3,0,0); if(f==(HANDLE)-1){ kdbg("  [sound] PlaySound: no file %s\n",path); return 0; }
  u32 hi=0, sz=((u32 (WINAPI*)(HANDLE,u32*))K("kernel32","GetFileSize"))(f,&hi);
  u8 *b= sz? heap_alloc(sz) : 0; u32 got=0;
  if(b) ((BOOL (WINAPI*)(HANDLE,void*,u32,u32*,void*))K("kernel32","ReadFile"))(f,b,sz,&got,0);
  ((BOOL (WINAPI*)(HANDLE))K("kernel32","CloseHandle"))(f);
  BOOL r= b? play_bytes(b,got,fl) : 0; if(b) heap_free(b); return r;
}
static BOOL system_sound(const char *alias, u32 fl);
static BOOL WINAPI w_PlaySoundA(const char *snd, u64 mod, u32 fl){
  if(!snd || (fl&0x40)){ if(ps_stream>=0){ audio_close(ps_stream); ps_stream=-1; } return 1; }   /* stop (SND_PURGE, or no sound) */
  if(fl&4) return play_bytes((const u8*)snd,1u<<30,fl);               /* SND_MEMORY: the whole file in memory (its RIFF header bounds it) */
  if((fl&0x40004)==0x40004){                                          /* SND_RESOURCE: a "WAVE" resource */
    u64 r=((u64 (WINAPI*)(u64,const char*,const char*))K("kernel32","FindResourceA"))(mod,snd,"WAVE"); if(!r) return 0;
    u32 sz=((u32 (WINAPI*)(u64,u64))K("kernel32","SizeofResource"))(mod,r); const u8 *p=((const u8 *(WINAPI*)(u64,u64))K("kernel32","LoadResource"))(mod,r);
    return p? play_bytes(p,sz,fl) : 0; }
  if(!(fl&0x20000) && system_sound(snd,fl)) return 1;                 /* SND_ALIAS or a name like "SystemAsterisk" */
  return play_file(snd,fl);
}
static BOOL WINAPI w_PlaySoundW(const u16 *snd, u64 mod, u32 fl){
  if(!snd || (fl&4)) return w_PlaySoundA((const char*)snd,mod,fl);
  if((fl&0x40004)==0x40004 && (u64)snd<0x10000) return w_PlaySoundA((const char*)snd,mod,fl);   /* MAKEINTRESOURCE */
  char a[260]; int i=0; for(;snd[i] && i<259;i++) a[i]=(char)snd[i]; a[i]=0; return w_PlaySoundA(a,mod,fl);
}
static BOOL WINAPI w_sndPlaySoundA(const char *s, u32 fl){ return w_PlaySoundA(s,0,fl&0xFF); }
static BOOL WINAPI w_sndPlaySoundW(const u16 *s, u32 fl){ return w_PlaySoundW(s,0,fl&0xFF); }

/* ---- tones: Beep (synchronous, as on Windows) and the system sounds, made here rather than read from WAV files ---- */
static const i16 sine64[64]={0,3212,6393,9512,12539,15446,18204,20787,23170,25329,27245,28898,30273,31356,32137,32609,32767,32609,32137,31356,30273,28898,27245,25329,
  23170,20787,18204,15446,12539,9512,6393,3212,0,-3212,-6393,-9512,-12539,-15446,-18204,-20787,-23170,-25329,-27245,-28898,-30273,-31356,-32137,-32609,
  -32767,-32609,-32137,-31356,-30273,-28898,-27245,-25329,-23170,-20787,-18204,-15446,-12539,-9512,-6393,-3212};
static int tone_stream=-1;
static int tone(u32 freq, u32 ms, int amp, int fade){               /* a sine tone (48 kHz mono 16-bit) into its own stream; the stream number */
  if(freq<37 || freq>32767 || !ms) return -1; if(ms>10000) ms=10000;
  u32 n=48*ms; i16 *b=heap_alloc((u64)n*2); if(!b) return -1;
  u64 ph=0, step=((u64)freq<<32)/48000*64;                             /* 32.32 position in the 64-entry table */
  for(u32 i=0;i<n;i++){ int v=sine64[(ph>>32)&63]*amp/100; ph+=step;
    u32 edge= i<240? i : n-i<240? n-i : 240; v=v*(int)edge/240;                     /* no clicks: 5 ms ramps at both ends */
    if(fade) v=(int)((i64)v*(n-i)/n);                                                /* a chime: dies away */
    b[i]=(i16)v; }
  if(tone_stream>=0){ audio_close(tone_stream); tone_stream=-1; }
  int s=audio_open(48000,1,16,0,(u64)n*2+64); if(s>=0){ audio_clip(s,b,(u64)n*2,0); tone_stream=s; }
  heap_free(b); return s;
}
static BOOL WINAPI w_Beep(u32 freq, u32 ms){
  int s=tone(freq,ms,40,0); if(s<0){ win32_set_last_error(87); return 0; }
  void (WINAPI *sleep)(u32)=K("kernel32","Sleep"); sleep(ms); return 1;
}
static BOOL system_sound(const char *a, u32 fl){                     /* SystemAsterisk, SystemExclamation, SystemHand, SystemQuestion, SystemDefault, .Default */
  (void)fl; u32 f;
  if(!strcmp(a,"SystemHand") || !strcmp(a,"SystemCriticalStop")) f=440; else if(!strcmp(a,"SystemExclamation")) f=660;
  else if(!strcmp(a,"SystemAsterisk") || !strcmp(a,"SystemQuestion") || !strcmp(a,"SystemDefault") || !strcmp(a,".Default") || !strcmp(a,"SystemNotification")) f=880;
  else return 0;
  return tone(f,140,30,1)>=0;
}
static BOOL WINAPI w_MessageBeep(u32 t){ return system_sound(t==0x10? "SystemHand" : t==0x30? "SystemExclamation" : "SystemDefault",1); }

#define M(n) {"winmm", #n, w_##n}
const struct export winmm_exports[] = {
  M(waveOutGetNumDevs), M(waveOutGetDevCapsA), M(waveOutGetDevCapsW), M(waveOutOpen), M(waveOutClose), M(waveOutPrepareHeader), M(waveOutUnprepareHeader),
  M(waveOutWrite), M(waveOutReset), M(waveOutPause), M(waveOutRestart), M(waveOutGetPosition), M(waveOutSetVolume), M(waveOutGetVolume),
  M(waveOutGetErrorTextA), M(waveOutGetErrorTextW), M(waveOutMessage), M(waveOutGetID),
  M(PlaySoundA), M(PlaySoundW), M(sndPlaySoundA), M(sndPlaySoundW), {"winmm","PlaySound",w_PlaySoundA},
  {"kernel32","Beep",w_Beep}, {"user32","MessageBeep",w_MessageBeep},
};
const unsigned winmm_nexports = sizeof winmm_exports / sizeof *winmm_exports;
