#include "kernel.h"
/* The sound mixer: programs' streams, in their own formats, mixed into the sound card's 48 kHz 16-bit stereo ring (hda.c).
   Runs in the timer interrupt (1 kHz): each tick fills the ring up to a little ahead of where the card is playing. Streams keep
   the bytes programs give them as they are (8/16/24/32-bit integer or 32-bit float PCM, any rate, mono or stereo), and the mixer
   converts and resamples (linear interpolation) as it goes - in integers: kernel code has no floating point. Without a sound card,
   streams are consumed at the same rate, so programs that wait for their sound to finish still see it finish. */
#define NS 16
#define RATE 48000
#define LEAD 1920                                                    /* frames kept ahead of the card's position: 40 ms */
struct stream {
  int used, owner, paused; u32 vol_l, vol_r;                          /* volume 0..65536 */
  int rate, ch, bits, flt, fsz;                                        /* source format; fsz = bytes per frame */
  u8 *buf; u64 cap;                                                    /* ring of source bytes (or a clip) */
  volatile u64 wr, rd;                                                 /* bytes written / consumed (rd advances in whole frames) */
  u64 phase;                                                           /* 16.16 fraction between source frames */
  int clip, loop;                                                      /* clip: buf holds a whole sound (PlaySound), played once or looped */
};
static struct stream S[NS];
static u32 mix_pos;                                                  /* where the next mixed frame goes in the card's ring (bytes) */
static u32 last_tick; static u64 frames_out;

static int sample16(const struct stream *s, const u8 *p){            /* one sample, as a signed 16-bit value */
  switch(s->bits){
    case 8: return ((int)*p-128)<<8;
    case 16: return *(const i16*)p;
    case 24: return (int)(i16)(p[1]|p[2]<<8);
    case 32: if(!s->flt) return *(const i32*)p>>16;
      { u32 b=*(const u32*)p; int e=(int)((b>>23)&0xFF)-127; u32 m=(b&0x7FFFFF)|0x800000; i32 v;   /* IEEE float, without the FPU */
        if(e<-16) return 0; if(e>=0) return (b>>31)? -32768 : 32767;
        v= e-8>=0? (i32)(m<<(e-8)) : (i32)(m>>(8-e)); if(v>32767) v=32767; return (b>>31)? -v : v; }
  }
  return 0;
}
static void frame_at(const struct stream *s, u64 off, int *l, int *r){   /* the source frame at byte offset off (in the ring) */
  const u8 *p=s->buf+(off%s->cap); int bs=s->bits/8;
  *l=sample16(s,p); *r= s->ch>1? sample16(s,p+bs) : *l;
}
/* the next output frame of a stream (48 kHz), 0 when it has nothing */
static int next_frame(struct stream *s, int *l, int *r){
  u64 avail=s->wr-s->rd; if(avail<(u64)s->fsz){ if(s->clip && s->loop && s->wr){ s->rd=0; s->phase=0; avail=s->wr; } else return 0; }
  int l0,r0,l1,r1; frame_at(s,s->rd,&l0,&r0);
  if(avail>=(u64)s->fsz*2){ frame_at(s,s->rd+s->fsz,&l1,&r1); } else { l1=l0; r1=r0; }
  int f=(int)(s->phase&0xFFFF);
  *l=l0+(int)(((i64)(l1-l0)*f)>>16); *r=r0+(int)(((i64)(r1-r0)*f)>>16);
  s->phase+=((u64)s->rate<<16)/RATE;
  while(s->phase>=0x10000 && s->wr-s->rd>=(u64)s->fsz){ s->phase-=0x10000; s->rd+=s->fsz; }
  return 1;
}
volatile int audio_master=70, audio_muted;                           /* the tray's volume, 0..100: squared, because ears hear loudness that way */
static void mix(u32 nframes, i16 *out){                              /* out: interleaved stereo, or 0 (no card: consume only) */
  int gain= audio_muted? 0 : audio_master*audio_master*65536/10000;
  for(u32 i=0;i<nframes;i++){
    int L=0, Rr=0;
    for(int k=0;k<NS;k++){ struct stream *s=&S[k]; if(!s->used || s->paused) continue;
      int l,r; if(next_frame(s,&l,&r)){ L+=(int)(((i64)l*s->vol_l)>>16); Rr+=(int)(((i64)r*s->vol_r)>>16); } }
    if(out){ L=(int)(((i64)L*gain)>>16); Rr=(int)(((i64)Rr*gain)>>16); if(L>32767) L=32767; if(L<-32768) L=-32768; if(Rr>32767) Rr=32767; if(Rr<-32768) Rr=-32768; out[2*i]=(i16)L; out[2*i+1]=(i16)Rr; }
  }
  frames_out+=nframes;
}
void audio_tick(void){                                               /* the timer interrupt */
  int any=0; for(int k=0;k<NS;k++) if(S[k].used) any=1;
  if(!hda_present()){                                                /* no card: time passes all the same */
    u32 now=ticks, ms=now-last_tick; last_tick=now; if(!any || ms>100) return; mix(ms*RATE/1000,0); return; }
  u32 ring=hda_ring_bytes(), play=hda_position();  u32 ahead=(mix_pos-play+ring)%ring;                                /* bytes already mixed in front of the card */
  if(ahead>LEAD*4+8192){ mix_pos=(play+64)%ring; ahead=64; }          /* fell behind (a long interrupt-free stretch): start again just ahead */
  u32 want=LEAD*4; if(ahead>=want) return;
  u32 bytes=(want-ahead)&~3u; u8 *ringp=hda_ring();
  while(bytes){ u32 n=ring-mix_pos; if(n>bytes) n=bytes;
    if(any) mix(n/4,(i16*)(ringp+mix_pos)); else memset(ringp+mix_pos,0,n);
    mix_pos=(mix_pos+n)%ring; bytes-=n; }
}

/* ---- streams for the Windows sound APIs (winmm.c) ---- */
int audio_open(int rate, int ch, int bits, int flt, u64 cap){
  if(rate<1000 || rate>384000 || ch<1 || ch>8 || (bits!=8 && bits!=16 && bits!=24 && bits!=32) || (flt && bits!=32)) return -1;
  int fsz=ch*bits/8; cap-=cap%(u64)fsz; if(cap<(u64)fsz*64) return -1;            /* whole frames: none straddles the ring's end */
  for(int k=0;k<NS;k++) if(!S[k].used){ struct stream *s=&S[k];
    u8 *b=heap_alloc(cap); if(!b) return -1;
    memset(s,0,sizeof *s); s->buf=b; s->cap=cap; s->rate=rate; s->ch=ch; s->bits=bits; s->flt=flt; s->fsz=ch*bits/8;
    s->vol_l=s->vol_r=65536; s->owner=cur? cur->pid : 0; s->used=1; return k; }
  return -1;
}
u64 audio_space(int k){ struct stream *s=&S[k]; return s->used? s->cap-(s->wr-s->rd) : 0; }
u64 audio_write(int k, const void *data, u64 n){                     /* copies what fits; the count of bytes taken */
  struct stream *s=&S[k]; if(!s->used || s->clip) return 0;
  u64 room=s->cap-(s->wr-s->rd); if(n>room) n=room; n-=n%s->fsz;
  for(u64 done=0; done<n; ){ u64 off=(s->wr+done)%s->cap, c=s->cap-off; if(c>n-done) c=n-done; memcpy(s->buf+off,(const u8*)data+done,c); done+=c; }
  __asm__ volatile("":::"memory"); s->wr+=n; return n;
}
int audio_clip(int k, const void *data, u64 n, int loop){            /* a whole sound at once (the stream was opened with cap >= n) */
  struct stream *s=&S[k]; if(!s->used || n>s->cap) return -1;
  n-=n%s->fsz; memcpy(s->buf,data,n); s->clip=1; s->loop=loop; s->rd=0; s->phase=0; __asm__ volatile("":::"memory"); s->wr=n; return 0;
}
u64 audio_played(int k){ return S[k].used? S[k].rd : 0; }           /* source bytes consumed */
u64 audio_queued(int k){ return S[k].used? S[k].wr-S[k].rd : 0; }
void audio_pause(int k, int p){ if(S[k].used) S[k].paused=p; }
void audio_volume(int k, u32 l, u32 r){ if(S[k].used){ S[k].vol_l=l; S[k].vol_r=r; } }
void audio_flush(int k){ struct stream *s=&S[k]; if(s->used){ s->rd=s->wr; s->phase=0; } }
void audio_close(int k){ struct stream *s=&S[k]; if(!s->used) return; s->used=0; __asm__ volatile("":::"memory"); heap_free(s->buf); s->buf=0; }
void audio_proc_exit(int pid){ for(int k=0;k<NS;k++) if(S[k].used && S[k].owner==pid) audio_close(k); }
