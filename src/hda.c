#include "kernel.h"
/* Intel High Definition Audio: the sound hardware of every PC since about 2006 (and QEMU's intel-hda). One output stream, 48 kHz
   16-bit stereo, played from a ring of DMA buffers that the mixer (audio.c) keeps filled from the timer interrupt.

   Setup: reset the controller, talk to the codecs through the CORB/RIRB command rings (polled), find the audio function group and
   in it the output pins that lead somewhere (line out, speaker, headphones), follow each pin's connections back to a DAC through
   mixers and selectors, unmute and turn up everything on the way, and give every DAC the same stream: all outputs play the same
   sound. */
static u32 pci_rd(u8 b, u8 d, u8 f, u8 o){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); return inl(0xCFC); }
static void pci_wr(u8 b, u8 d, u8 f, u8 o, u32 v){ outl(0xCF8,0x80000000u|((u32)b<<16)|((u32)d<<11)|((u32)f<<8)|(o&0xFC)); outl(0xCFC,v); }
static volatile u8 *R;                                               /* the controller's registers */
static inline u8  r8 (u32 o){ return *(volatile u8 *)(R+o); }  static inline void w8 (u32 o, u8 v){ *(volatile u8 *)(R+o)=v; }
static inline u16 r16(u32 o){ return *(volatile u16*)(R+o); }  static inline void w16(u32 o, u16 v){ *(volatile u16*)(R+o)=v; }
static inline u32 r32(u32 o){ return *(volatile u32*)(R+o); }  static inline void w32(u32 o, u32 v){ *(volatile u32*)(R+o)=v; }
static void delay_ms(u32 ms){ u32 t=ticks; while((u32)(ticks-t)<ms) __asm__ volatile("pause"); }

/* ---- codec commands: the CORB (commands out) and RIRB (responses in) rings ---- */
static u32 *corb; static u64 *rirb; static u16 corb_wp, rirb_rp; static int corb_n, rirb_n;
static int verb(int cad, int nid, u32 v, u32 *resp){                 /* v: 12-bit verb + 8-bit payload, or 4-bit verb + 16-bit payload */
  corb_wp=(u16)((corb_wp+1)%corb_n); corb[corb_wp]=((u32)cad<<28)|((u32)(nid&0x7F)<<20)|(v&0xFFFFF);
  __asm__ volatile("mfence":::"memory"); w16(0x48,corb_wp);
  for(u32 t=ticks;(u32)(ticks-t)<50;){
    u16 wp=r16(0x58)&0xFF;
    if(wp!=rirb_rp){ rirb_rp=(u16)((rirb_rp+1)%rirb_n); u64 e=rirb[rirb_rp];
      w8(0x5D,5);                                                      /* clear "responses arrived": controllers stop after RINTCNT of them until it is */
      if((e>>32)&0x10) continue;                                       /* unsolicited: not ours */
      if(resp) *resp=(u32)e; return 0; }
    __asm__ volatile("pause");
  }
  return -1;
}
static u32 param(int cad, int nid, int p){ u32 r=0; verb(cad,nid,0xF0000|p,&r); return r; }

/* ---- the codec's widgets: find a way from each output pin to a DAC ---- */
#define MAXN 128
static struct { u8 type, nconn, conn[16], used; u32 caps, pincap, cfg; } W[MAXN]; static int wn0, wn;
static int path[8], plen;
static int find_dac(int cad, int nid, int depth){                    /* depth-first from a pin; path[] holds nid .. DAC */
  if(depth>6 || nid<wn0 || nid>=wn0+wn) return 0;
  int i=nid-wn0; path[depth]=nid;
  if(W[i].type==0){ plen=depth+1; return 1; }                          /* an audio output converter (DAC) */
  if(W[i].type!=2 && W[i].type!=3 && W[i].type!=4) return 0;           /* mixer, selector, or the pin itself */
  for(int k=0;k<W[i].nconn;k++) if(find_dac(cad,W[i].conn[k],depth+1)){
    if(W[i].type!=2 && W[i].nconn>1) verb(cad,nid,0x70100|k,0);        /* selectors and pins: choose that input */
    return 1; }
  return 0;
}
static int g_afg;
static void unmute(int cad, int nid){                                 /* output and input amps to 0 dB (or the top of their range) */
  u32 oc=param(cad,nid,0x12), ic=param(cad,nid,0x0D);                  /* the widget's own amp caps, else the function group's */
  if(!oc) oc=param(cad,g_afg,0x12); if(!ic) ic=param(cad,g_afg,0x0D);
  int og=(int)(oc&0x7F), ig=(int)(ic&0x7F); if(!og) og=(int)((oc>>8)&0x7F); if(!ig) ig=(int)((ic>>8)&0x7F);
  u32 wc=param(cad,nid,9);                                             /* only the amps the widget has: a "set input amp" to a widget */
  if((wc&4) && oc) verb(cad,nid,0x3B000|(u32)og,0);                    /* without one may land on its output amp (QEMU: silence) */
  if((wc&2) && ic) for(int k=0;k<16;k++) verb(cad,nid,0x37000|((u32)k<<8)|(u32)ig,0);
}

/* ---- the output stream ---- */
#define NBDL 8
#define BDSZ 2048                                                    /* bytes per buffer: 8 x 2 KB = 85 ms at 48 kHz stereo */
static u8 *dma; static u64 *bdl; static u32 sd;                      /* sd: the stream descriptor's register offset */
static int ok; int hda_present(void){ return ok; }
u32 hda_ring_bytes(void){ return NBDL*BDSZ; }
u8 *hda_ring(void){ return dma; }
u32 hda_position(void){ return ok? r32(sd+4)%(NBDL*BDSZ) : 0; }      /* LPIB: where the hardware is reading */

/* Realtek codecs (most laptops) have coefficient registers behind widget 0x20 (some behind others). By default the chip switches the
   speaker amplifier (EAPD) by itself and may keep it off; Linux gives the control to the driver on each family (patch_realtek.c). */
static u32 coef_r(int cad, int nid, u32 ix){ u32 v=0; verb(cad,nid,0x50000|ix,0); verb(cad,nid,0xC0000,&v); return v&0xFFFF; }
static void coef_w(int cad, int nid, u32 ix, u32 v){ verb(cad,nid,0x50000|ix,0); verb(cad,nid,0x40000|v,0); }
static void coef_mod(int cad, int nid, u32 ix, u32 clear, u32 set){ coef_w(cad,nid,ix,(coef_r(cad,nid,ix)&~clear)|set); }
static void realtek_setup(int cad, u32 vid){
  if(vid>>16!=0x10EC) return;
  u32 c=vid&0xFFFF, was=coef_r(cad,0x20,0x10);
  switch(c){
    case 0x215: case 0x285: case 0x289: coef_mod(cad,0x20,0x36,1u<<13,0); __attribute__((fallthrough));
    case 0x230: case 0x233: case 0x235: case 0x236: case 0x245: case 0x255: case 0x256: case 0x257: case 0x282: case 0x283:
    case 0x286: case 0x287: case 0x288: case 0x298: case 0x300: coef_mod(cad,0x20,0x10,1u<<9,0); break;
    case 0x225: case 0x295: case 0x299: coef_mod(cad,0x20,0x67,0xF000,0x3000); coef_mod(cad,0x20,0x36,1u<<13,0); coef_mod(cad,0x20,0x10,1u<<9,0); break;
    case 0x234: case 0x274: case 0x294: case 0x700: case 0x701: case 0x703: case 0x711: coef_mod(cad,0x20,0x10,1u<<15,0); break;
    case 0x280: case 0x284: case 0x290: case 0x292: coef_mod(cad,0x20,4,1u<<15,0); break;
    case 0x293: coef_mod(cad,0x20,0xA,1u<<13,0); break;
    case 0x269: { u32 rev=coef_r(cad,0x20,0)&0xF0; if(rev==0x10) coef_mod(cad,0x20,0xD,0,1u<<14); if(rev==0x20) coef_mod(cad,0x20,4,1u<<15,0); if(rev==0x30) coef_mod(cad,0x20,0x10,1u<<9,0); break; }
    case 0x262: coef_mod(cad,0x20,7,0,1u<<5); break;
    case 0x267: case 0x268: coef_mod(cad,0x20,7,0,1u<<13); break;
    case 0x272: case 0x273: case 0x663: case 0x665: case 0x670: case 0x671: case 0x672: coef_mod(cad,0x20,0xD,0,1u<<14); break;
    default: return;
  }
  if(c==0x255){                                                        /* headphones: the output amplifier under our control, no headset detection */
    coef_w(cad,0x20,0x1B,0x0C0B); coef_w(cad,0x20,0x45,0xD089); coef_mod(cad,0x57,5,1u<<14,0); coef_w(cad,0x20,6,0x6104); coef_w(cad,0x57,3,0x8AA6); }
  kdbg("  [hda] codec %d: Realtek ALC%x, amplifier control taken over (register 10: %x, now %x)\n",cad,c,was,coef_r(cad,0x20,0x10));
}
/* for the saved log: is the card playing? (the position has to move) */
void hda_log_state(void){
  if(!ok) return; u32 a=hda_position(); delay_ms(5); u32 b=hda_position();
  kdbg("  [hda] stream control %x status %x, position %u then %u%s\n",r32(sd)&0xFFFFFF,r8(sd+3),a,b,a==b? " (not moving!)" : "");
}

static int setup_codec(int cad){
  u32 vid=0; int e=verb(cad,0,0xF0000,&vid);
  kdbg("  [hda] codec %d: vendor %x%s\n",cad,vid,e? " (no answer)" : "");
  if(e) return 0;
  u32 sub=param(cad,0,4); int fg0=(sub>>16)&0xFF, nfg=sub&0xFF, afg=-1;
  for(int f=fg0;f<fg0+nfg;f++) if((param(cad,f,5)&0xFF)==1){ afg=f; break; }
  if(afg<0){ kdbg("  [hda!] codec %d: no audio function group (nodes %x, first type %x)\n",cad,sub,param(cad,fg0,5)); return 0; }
  verb(cad,afg,0x70500,0);                                             /* power state D0, which takes a moment on a real codec */
  for(int i=0;i<20;i++){ u32 ps=0; verb(cad,afg,0xF0500,&ps); if(!((ps>>4)&0xF)) break; delay_ms(5); }
  if(vid>>16==0x10EC) delay_ms(20);
  realtek_setup(cad,vid);
  u32 ws=param(cad,afg,4); wn0=(ws>>16)&0xFF; wn=ws&0xFF; if(wn>MAXN) wn=MAXN;
  for(int i=0;i<wn;i++){ int nid=wn0+i; W[i].caps=param(cad,nid,9); W[i].type=(W[i].caps>>20)&0xF; W[i].used=0; W[i].nconn=0;
    if(W[i].caps&(1u<<8)){                                             /* connection list */
      u32 cl=param(cad,nid,0x0E); int n=cl&0x7F, lng=(cl>>7)&1; if(n>16) n=16;
      for(int k=0;k<n;){ u32 r=0; verb(cad,nid,0xF0200|k,&r);
        for(int j=0;j<(lng? 2 : 4) && k<n;j++,k++) W[i].conn[W[i].nconn++]=(u8)(lng? (r>>(16*j))&0xFFFF : (r>>(8*j))&0xFF); } }
    if(W[i].type==4){ W[i].pincap=param(cad,nid,0x0C); verb(cad,nid,0xF1C00,&W[i].cfg); }
    verb(cad,nid,0x70500,0); }
  int outs=0;
  kdbg("  [hda] codec %d: function group %d, widgets %d..%d\n",cad,afg,wn0,wn0+wn-1);
  for(int i=0;i<wn;i++) kdbg("  [hda]   widget %d: type %d caps %x conns %d (first %d) pincap %x config %x\n",wn0+i,W[i].type,W[i].caps,W[i].nconn,W[i].nconn? W[i].conn[0] : -1,W[i].pincap,W[i].cfg);
  for(int i=0;i<wn;i++){
    if(W[i].type!=4 || !(W[i].pincap&(1u<<4))) continue;              /* output-capable pins */
    u32 cfg=W[i].cfg; int conn=(cfg>>30)&3, dev=(cfg>>20)&0xF;
    if(conn==1) continue;                                              /* no physical connection */
    if(dev!=0 && dev!=1 && dev!=2) continue;                           /* line out, speaker, headphones */
    plen=0; if(!find_dac(cad,wn0+i,0)) continue;
    g_afg=afg; for(int k=0;k<plen;k++) unmute(cad,path[k]);
    int dac=path[plen-1];
    verb(cad,dac,0x70610,0);                                           /* stream 1, channel 0 */
    verb(cad,dac,0x20011,0);                                           /* 48 kHz, 16 bits, 2 channels */
    verb(cad,wn0+i,0x70740|(dev==2? 0x80 : 0),0);                      /* pin: output on (and the headphone amp) */
    if(W[i].pincap&(1u<<16)) verb(cad,wn0+i,0x70C02,0);                /* external amplifier (EAPD) on: laptops' speakers */
    kdbg("  [hda] codec %d: %s pin %d -> DAC %d (%d hops)\n",cad,dev==0? "line out" : dev==1? "speaker" : "headphone",wn0+i,dac,plen-1);    outs++;
  }
  return outs;
}

void hda_init(void){
  for(int b=0;b<256 && !ok;b++) for(int dv=0;dv<32 && !ok;dv++){
    if((pci_rd((u8)b,(u8)dv,0,0)&0xFFFF)==0xFFFF) continue;
    int nf=(pci_rd((u8)b,(u8)dv,0,0x0C)>>16)&0x80? 8 : 1;
    for(int f=0;f<nf && !ok;f++){
      u32 id=pci_rd((u8)b,(u8)dv,(u8)f,0); if((id&0xFFFF)==0xFFFF) continue;
      if((pci_rd((u8)b,(u8)dv,(u8)f,8)>>16)!=0x0403) continue;           /* multimedia, HD audio */
      u32 cmd=pci_rd((u8)b,(u8)dv,(u8)f,4); pci_wr((u8)b,(u8)dv,(u8)f,4,cmd|6u|(1u<<10));   /* memory, bus master; no legacy interrupt */
      u32 b0=pci_rd((u8)b,(u8)dv,(u8)f,0x10), b1= (b0&6)==4? pci_rd((u8)b,(u8)dv,(u8)f,0x14) : 0;
      u64 base=(b0&~0xFull)|((u64)b1<<32); if(!base) continue;
      if((id&0xFFFF)==0x1002 || (id&0xFFFF)==0x1022){                    /* AMD/ATI: let the controller snoop the CPU caches */
        u32 v=pci_rd((u8)b,(u8)dv,(u8)f,0x40); pci_wr((u8)b,(u8)dv,(u8)f,0x40,(v&~0x700u)|0x200u); }
      if((id&0xFFFF)==0x8086){                                           /* Intel: the firmware may leave the sound buffers to be read past the CPU caches (silence or noise) */
        u32 v=pci_rd((u8)b,(u8)dv,(u8)f,0x44); if(v&7) pci_wr((u8)b,(u8)dv,(u8)f,0x44,v&~7u);                    /* TCSEL: normal traffic class */
        v=pci_rd((u8)b,(u8)dv,(u8)f,0x78); if((v&0x800) && (id>>16)!=0x2668) pci_wr((u8)b,(u8)dv,(u8)f,0x78,(v&0xFFFF)&~0x800u); }   /* DEVC: no "no snoop" (the upper half, status, is cleared by writing ones). QEMU's ICH6 has no such register */
      R=mm_map_dev(base,0x4000,0); if(!R) continue;
      /* controller reset */
      w32(0x08,r32(0x08)&~1u); for(int i=0;i<100 && (r32(0x08)&1);i++) delay_ms(1);
      delay_ms(1); w32(0x08,r32(0x08)|1u); for(int i=0;i<100 && !(r32(0x08)&1);i++) delay_ms(1);
      if(!(r32(0x08)&1)){ kdbg("  [hda!] controller %04x:%04x did not come out of reset\n",id&0xFFFF,id>>16); continue; }
      delay_ms(2);
      u16 codecs=r16(0x0E); if(!codecs){ delay_ms(20); codecs=r16(0x0E); }
      /* command rings */
      corb=kmalloc(4096,4096); rirb=kmalloc(4096,4096); if(!corb || !rirb) return;
      w8(0x4C,0); w8(0x5C,0); delay_ms(1);
      u8 cs=r8(0x4E); corb_n= cs&0x40? 256 : cs&0x20? 16 : 2; w8(0x4E,corb_n==256? 2 : corb_n==16? 1 : 0);
      u8 rs=r8(0x5E); rirb_n= rs&0x40? 256 : rs&0x20? 16 : 2; w8(0x5E,rirb_n==256? 2 : rirb_n==16? 1 : 0);
      w32(0x40,(u32)(u64)corb); w32(0x44,(u32)((u64)corb>>32)); w32(0x50,(u32)(u64)rirb); w32(0x54,(u32)((u64)rirb>>32));
      w16(0x4A,0x8000); for(int i=0;i<10 && !(r16(0x4A)&0x8000);i++) delay_ms(1);   /* CORB read pointer reset (some controllers do not echo it) */
      w16(0x4A,0); for(int i=0;i<10 && (r16(0x4A)&0x8000);i++) delay_ms(1);
      w16(0x48,0); corb_wp=0; w16(0x58,0x8000); rirb_rp=0; w16(0x5A,0xFF);
      w8(0x4C,2); w8(0x5C,2);                                            /* both rings run */
      int outs=0;
      for(int c=0;c<15;c++) if(codecs&(1<<c)) outs+=setup_codec(c);
      if(!outs){ kdbg("  [hda!] %04x:%04x: no output found on its codecs (mask %x)\n",id&0xFFFF,id>>16,codecs); continue; }
      /* the first output stream descriptor, its buffer list, and go */
      int iss=(r16(0x00)>>8)&0xF; sd=0x80+0x20*(u32)iss;
      dma=kmalloc(NBDL*BDSZ,4096); bdl=kmalloc(NBDL*16,128); if(!dma || !bdl) return;
      for(int i=0;i<NBDL;i++){ bdl[i*2]=(u64)(dma+i*BDSZ); bdl[i*2+1]=BDSZ; }
      w8(sd,1); for(int i=0;i<100 && !(r8(sd)&1);i++) delay_ms(1);       /* stream reset */
      w8(sd,0); for(int i=0;i<100 && (r8(sd)&1);i++) delay_ms(1);
      w32(sd+0x18,(u32)(u64)bdl); w32(sd+0x1C,(u32)((u64)bdl>>32));
      w32(sd+8,NBDL*BDSZ); w16(sd+0xC,NBDL-1); w16(sd+0x12,0x0011);
      w8(sd+2,0x10);                                                     /* stream tag 1 (bits 20-23 of the control register) */
      w8(sd+3,0x1C);                                                     /* clear status */
      w8(sd,2);                                                          /* run */
      ok=1;
      kprintf("Sound: HD Audio %04x:%04x, %d output(s)\n",id&0xFFFF,id>>16,outs);
    }
  }
}
