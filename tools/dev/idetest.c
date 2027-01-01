/* Host test of the IDE driver (src/ata.c) with the saving in the background around it (src/ahci.c), against pretend controllers like the
   two of Intel's ICH10 in IDE mode: one at the old fixed addresses with four places, one at addresses of its own ("native") with two.
   QEMU has only the first kind, and its drives never fail. It checks that a drive is found at every place, that data is right, also past
   the 28-bit limit and when two drives share a channel, and what happens when DMA does not work, a sector is bad, a drive sleeps or
   dies. It cannot check that real controllers need nothing more. Run by TESTS.sh, or:
     gcc -g -O1 -w -no-pie -DIDE_HOST -fsanitize=address,undefined -fno-sanitize=alignment -o build/dev/idetest tools/dev/idetest.c && build/dev/idetest   (VERBOSE=1: the log) */
#define inb k_inb
#define outb k_outb
#define inl k_inl
#define outl k_outl
#include "../../src/kernel.h"
#undef inb
#undef outb
#undef inl
#undef outl
int printf(const char *, ...); int putchar(int); void *calloc(unsigned long, unsigned long); char *getenv(const char *); int rand(void); void srand(unsigned);
void *mmap(void *, unsigned long, int, int, int, long);
static int fails, verbose; static const char *what="";
#define CHECK(c,...) do{ if(!(c)){ if(fails++<40){ printf("FAIL (%s): ",what); printf(__VA_ARGS__); printf("\n"); } } }while(0)

/* ---------- the kernel around the drivers ---------- */
static u64 now;                                                            /* microseconds; looking at the clock or at a port takes some */
static u32 tick(void){ now+=10; return (u32)(now/1000); }
#define ticks tick()
typedef __builtin_ms_va_list margs;
static void out(const char *f, margs ap){ for(;*f;f++){ if(*f!='%'){ putchar(*f); continue; } while(f[1]>='0'&&f[1]<='9') f++; switch(*++f){
  case 's': printf("%s",__builtin_va_arg(ap,char*)); break; case 'x': printf("%x",__builtin_va_arg(ap,u32)); break; default: printf("%d",__builtin_va_arg(ap,int)); } } }
void WINAPI kdbg(const char *f, ...){ if(!verbose) return; margs a; __builtin_ms_va_start(a,f); out(f,a); __builtin_ms_va_end(a); }
void WINAPI kprintf(const char *f, ...){ if(!verbose) return; margs a; __builtin_ms_va_start(a,f); out(f,a); __builtin_ms_va_end(a); }
int WINAPI ksnprintf(char *b, u32 n, const char *f, ...){ b[0]='?'; b[1]=0; return 1; }
void *kmalloc(u64 n, u64 align){ return mmap(0,n,3,0x62,-1,0); }          /* (below 4 GB, as the kernel's) */
void kernel_alive(void){} void *mm_map_dev(u64 phys, u64 len, int wc){ return 0; }

/* ---------- the pretend drives ---------- */
enum { NONE, SHADOW, GHOST, HD, CD };                                     /* SHADOW: nothing, but the master answers for it; GHOST: the master, seen twice */
#define WIN 8192u                                                          /* sectors that exist: the first, the ones around 2^28, the last */
struct dev { int kind, lba48; u64 sectors; u16 id[256]; u8 *mem; char name;
  int dma_dead, dma_after, crc_once, dead; u64 bad; u32 sleep_ms;          /* faults. dma_after: DMA dies after that many commands */
  int busy, drq, err, dirty, asleep; u8 op, ereg; u64 t, lba; u32 left, dmas, pios, exts; };
static struct hc { u16 io, ctl, bm; struct dev d[2]; u8 sel, r[8], prev[8], devctl, bcmd, bst; u32 prd; } H[4];
static u8 *sector(struct dev *d, u64 lba){
  static u8 none[512]; if(lba>=d->sectors){ CHECK(0,"sector %llu of %llu",lba,d->sectors); return none; }
  if(lba<WIN) return d->mem+lba*512; if(lba>=d->sectors-WIN) return d->mem+(2*WIN+lba-(d->sectors-WIN))*512;
  if(lba>=(1u<<28)-WIN/2 && lba<(1u<<28)+WIN/2) return d->mem+(WIN+lba-((1u<<28)-WIN/2))*512;
  CHECK(0,"sector %llu: nobody asked for that",lba); return none;
}
static struct dev *dev(struct hc *h){ int s=h->sel>>4&1; return &h->d[s && h->d[1].kind==GHOST? 0 : s]; }
static void over(struct dev *d, u8 e){ d->busy=d->drq=0; d->left=0; d->err=e!=0; d->ereg=e; }
static void later(struct dev *d, u32 us){ d->busy=1; d->t=now+us; }
static int is_dma(u8 op){ return op==0xC8 || op==0xCA || op==0x25 || op==0x35; }
static int is_wr(u8 op){ return op==0xCA || op==0x35 || op==0x30 || op==0x34; }
static void dma(struct hc *h, struct dev *d){
  if(!(h->bcmd&1) || d->dma_dead) return;                                  /* (waits for the controller, for ever if it must) */
  if(d->crc_once){ d->crc_once=0; over(d,0x84); return; }
  if(d->bad && d->lba<=d->bad && d->lba+d->left>d->bad){ over(d,0x40); return; }
  CHECK(!!(h->bcmd&8)==!is_wr(d->op),"DMA the wrong way round"); CHECK(!(h->prd&3) && h->prd,"table at %x",h->prd);
  u32 *p=(u32*)(u64)h->prd; u64 n=(u64)d->left*512, at=0;
  for(int i=0;;i++){ u32 a=p[i*2], c=p[i*2+1]&0xFFFF; if(!c) c=0x10000; CHECK(!(a&1) && (a>>16)==((a+c-1)>>16),"a piece of memory crosses 64 KB"); CHECK(at+c<=n,"too much memory for the command");
    if(at+c>n) break;
    for(u32 k=0;k<c;k+=512){ u8 *s=sector(d,d->lba+(at+k)/512), *m=(u8*)(u64)(a+k); if(is_wr(d->op)) memcpy(s,m,512); else memcpy(m,s,512); }
    at+=c; if(p[i*2+1]>>31) break; }
  CHECK(at==n,"%llu of %llu bytes",at,n); h->bst=(h->bst&~1)|4; d->dmas++; if(is_wr(d->op)) d->dirty=1; over(d,0);
}
static void step(struct hc *h){ now++;
  for(int i=0;i<2;i++){ struct dev *d=&h->d[i]; if(!d->busy || d->dead || now<d->t) continue;
    if(d->op==0xEC){ d->busy=0; d->drq=1; }
    else if(is_dma(d->op)) dma(h,d);
    else if(d->op==0xEA || d->op==0xE7){ d->dirty=0; over(d,0); }
    else if(d->op==0xE0){ d->asleep=1; over(d,0); }
    else if(d->op==0xEF) over(d,0);
    else if(!d->left) over(d,0);                                           /* PIO */
    else if(!is_wr(d->op) && d->bad && d->lba==d->bad) over(d,0x40);
    else { d->busy=0; d->drq=1; } }
}
static void command(struct hc *h, u8 op){
  struct dev *d=dev(h); if(d->kind<GHOST) return;
  for(int i=0;i<2;i++) CHECK(h->d[i].dead || (!h->d[i].busy && !h->d[i].drq),"command %x while the %s is at work",op,i? "slave" : "master");
  CHECK(h->devctl&2,"interrupts are on"); if(d->dead) return; d->err=0; d->ereg=0; d->op=op;
  if(d->kind==CD){ h->r[4]=0x14; h->r[5]=0xEB; over(d,4); return; }
  if(op==0xEC){ later(d,500); return; }
  if(op==0xEA || op==0xE7 || op==0xE0 || op==0xEF){ if(op==0xEA && !d->lba48){ over(d,4); return; } later(d,2000); return; }
  int ext= op==0x25 || op==0x35 || op==0x24 || op==0x34; CHECK(h->sel&0x40,"old-style sector numbers");
  if(ext && !d->lba48){ CHECK(0,"a 48-bit command for a 28-bit drive"); d->exts++; over(d,4); return; }
  if(!ext && op!=0xC8 && op!=0xCA && op!=0x20 && op!=0x30){ CHECK(0,"command %x",op); over(d,4); return; }
  if(ext){ d->exts++; d->lba=h->r[3]|h->r[4]<<8|(u64)h->r[5]<<16|(u64)h->prev[3]<<24|(u64)h->prev[4]<<32|(u64)h->prev[5]<<40; d->left=h->r[2]|h->prev[2]<<8; if(!d->left) d->left=65536; }
  else { d->lba=h->r[3]|h->r[4]<<8|(u64)h->r[5]<<16|(u64)(h->sel&15)<<24; d->left=h->r[2]? h->r[2] : 256; }
  CHECK(d->lba+d->left<=d->sectors,"sectors %llu+%u of %llu",d->lba,d->left,d->sectors);
  if(is_dma(op)){ if(d->dma_after && !--d->dma_after) d->dma_dead=1; } else d->pios++;
  later(d,200+(d->asleep? d->sleep_ms*1000 : 0)); d->asleep=0;
}
static void chan_reset(struct hc *h){ h->sel=0; for(int i=0;i<2;i++){ struct dev *d=&h->d[i]; if(d->kind>=HD && !d->dead) over(d,0); } }

/* ---------- the ports ---------- */
static struct { u8 fn; u32 cls, bar[5], cmd; } F[2]; static u32 cfg_at;
static u32 pci_get(u32 a){
  u32 b=a>>16&255, d=a>>11&31, f=a>>8&7, o=a&0xFC; if(b || d!=0x1F) return 0xFFFFFFFFu;
  if(f==0) return o==0? 0x3A168086 : o==8? 0x06010000 : o==0xC? 0x800000 : 0;
  for(int i=0;i<2;i++) if(F[i].fn==f) return o==0? (i? 0x3A268086 : 0x3A208086) : o==4? F[i].cmd : o==8? F[i].cls<<8 : o>=0x10 && o<0x24? F[i].bar[(o-0x10)/4] : 0;
  return 0xFFFFFFFFu;
}
static struct hc *find(u16 p, int *reg){                                   /* reg: 0-7, 8 control, 16-23 bus master */
  for(int i=0;i<4;i++){ struct hc *h=&H[i]; if(p>=h->io && p<h->io+8){ *reg=p-h->io; return h; } if(p==h->ctl){ *reg=8; return h; } if(p>=h->bm && p<h->bm+8){ *reg=16+p-h->bm; return h; } }
  CHECK(0,"port %x belongs to nobody",p); return 0;
}
static u8 inb(u16 p){ int r; struct hc *h=find(p,&r); if(!h) return 0xFF;
  step(h); struct dev *d=dev(h); if(r==16) return h->bcmd; if(r==18) return h->bst; if(r>=16) return 0;
  if(d->kind==NONE) return 0x7F; if(r==7 || r==8) return d->kind==SHADOW? 0 : d->dead? 0x80 : d->busy? 0xD0 : 0x50|(d->drq? 8 : 0)|d->err;
  return r==1? d->ereg : r==6? h->sel : h->r[r]; }
static void outb(u16 p, u8 v){ int r; struct hc *h=find(p,&r); if(!h) return;
  step(h); struct dev *d=dev(h);
  if(r==16){ if((v&1) && !(h->bcmd&1)) h->bst|=1; if(!(v&1)) h->bst&=~1; h->bcmd=v; return; }
  if(r==18){ h->bst&=~(v&6); return; } if(r>=16) return;
  if(r==8){ if((h->devctl&4) && !(v&4)) chan_reset(h); h->devctl=v; return; }
  CHECK(d->dead || (!d->busy && !d->drq),"register %d written while the drive is busy",r);
  if(r==6){ h->sel=v; return; }
  if(r==7){ command(h,v); return; }
  h->prev[r]=h->r[r]; h->r[r]=v; }
static u32 inl(u16 p){ return p==0xCFC? pci_get(cfg_at) : 0; }
static void outl(u16 p, u32 v){ if(p==0xCF8){ cfg_at=v; return; }
  if(p==0xCFC){ for(int i=0;i<2;i++) if((cfg_at>>8&7)==F[i].fn && (cfg_at&0xFC)==4) F[i].cmd=v; return; }
  int r; struct hc *h=find(p,&r); if(h && r==20) h->prd=v; }
static void words_in(u16 p, void *b){ int r; struct hc *h=find(p,&r); struct dev *d=dev(h); CHECK(d->drq && !r,"data read that is not there");
  if(d->op==0xEC){ memcpy(b,d->id,512); over(d,0); return; }
  memcpy(b,sector(d,d->lba++),512); d->drq=0; if(--d->left) later(d,20); else over(d,0); }
static void words_out(u16 p, const void *b){ int r; struct hc *h=find(p,&r); struct dev *d=dev(h); CHECK(d->drq && is_wr(d->op) && !r,"data written that was not asked for");
  memcpy(sector(d,d->lba++),b,512); d->dirty=1; d->drq=0; d->left--; later(d,20); }

#include "../../src/ata.c"
#define pci_rd a_pci_rd
#define pci_wr a_pci_wr
#define ms_wait a_ms_wait
#include "../../src/ahci.c"

/* ---------- the tests ---------- */
static u8 *model[4][2], *memory[4][2];                                     /* model: what the drive should have */
static void text(u16 *w, int n, const char *s){ for(int i=0;i<n;i++){ char a=*s? *s++ : ' ', b=*s? *s++ : ' '; w[i]=(u16)(a<<8|(u8)b); } }
static void fresh(const char *name){
  what=name; memset(H,0,sizeof H); memset(C,0,sizeof C); memset(D,0,sizeof D); memset(P,0,sizeof P); nc=nd=np=0;
  static const u16 io[4]={0x1F0,0x170,0xD080,0xC880}, ct[4]={0x3F6,0x376,0xD002,0xC802}, bm[4]={0xF0A0,0xF0A8,0xC400,0xC408};
  for(int i=0;i<4;i++){ H[i].io=io[i]; H[i].ctl=ct[i]; H[i].bm=bm[i]; }
  F[0].fn=2; F[0].cls=0x01018A; F[0].bar[4]=0xF0A1; F[1].fn=5; F[1].cls=0x010185; F[1].bar[0]=0xD081; F[1].bar[1]=0xD001; F[1].bar[2]=0xC881; F[1].bar[3]=0xC801; F[1].bar[4]=0xC401;
  F[0].cmd=F[1].cmd=0;
}
static struct dev *plug(int c, int s, int kind, u64 sectors){
  struct dev *d=&H[c].d[s]; d->kind=kind; if(kind!=HD) return d;
  d->name=(char)('A'+c*2+s); d->sectors=sectors; d->lba48= sectors>=(1u<<28); u16 *id=d->id; memset(id,0,512);
  char ser[8]="SER-X", nm[16]="DRIVE X"; ser[4]=nm[6]=d->name; text(id+10,10,ser); text(id+27,20,nm);
  id[47]=0x8010; id[49]=0x300; u32 s28= sectors>0x0FFFFFFF? 0x0FFFFFFF : (u32)sectors; id[60]=(u16)s28; id[61]=(u16)(s28>>16); id[63]=7; id[76]=6;
  id[83]=(u16)(0x5000|(d->lba48? 0x2400 : 0)); id[88]=0x407F; *(u64*)(id+100)= d->lba48? sectors : 0; id[217]=7200;
  if(!memory[c][s]){ memory[c][s]=calloc(3*WIN,512); model[c][s]=calloc(3*WIN,512); }
  u32 *m=(u32*)memory[c][s]; for(u32 i=0;i<3*WIN*128;i++) m[i]=i*2654435761u^(u32)d->name; memcpy(model[c][s],m,3*WIN*512); d->mem=(u8*)m; return d;
}
static int port_of(char name){ for(int i=0;i<np;i++) if(P[i].name[6]==name) return i; return -1; }
static u64 pick(struct dev *d, u32 n, u32 *at){                            /* a place for n sectors: the sector, and where it is in the model */
  int w= d->lba48? rand()%3 : rand()%2*2; u32 o=(u32)rand()%(WIN-n); if(rand()%8==0) o=WIN-n; *at=w*WIN+o; return (w==0? 0 : w==1? (1u<<28)-WIN/2 : d->sectors-WIN)+o;
}
static u8 tmp[3000*512];
static void work(struct dev **ds, int k, int rounds){                      /* reads and writes on all of them in turn, compared with the model */
  for(int i=0;i<rounds;i++){ struct dev *d=ds[rand()%k]; int p=port_of(d->name), c=(d->name-'A')/2, s=(d->name-'A')&1; u32 at, n= rand()%3? 1+rand()%40 : 1+rand()%2600; u64 lba=pick(d,n,&at); u8 *m=model[c][s]+(u64)at*512;
    if(p<0){ CHECK(0,"drive %c is missing",d->name); return; }
    if(rand()%2){ for(u32 j=0;j<n*512;j+=4) *(u32*)(tmp+j)=(u32)rand(); CHECK(!ahci_write(p,(u32)lba,n,tmp),"writing %u+%u",(u32)lba,n); memcpy(m,tmp,n*512); }
    else { memset(tmp,0xEE,n*512); CHECK(!ahci_read(p,(u32)lba,n,tmp),"reading %u+%u",(u32)lba,n); CHECK(!memcmp(tmp,m,n*512),"wrong data read from %u+%u of %c",(u32)lba,n,d->name); }
    if(rand()%3==0) ahci_pump(); now+=rand()%3000; }
  ahci_drain();
  for(int i=0;i<k;i++){ struct dev *d=ds[i]; int c=(d->name-'A')/2, s=(d->name-'A')&1; CHECK(!memcmp(d->mem,model[c][s],3*WIN*512),"drive %c does not have what was written",d->name); CHECK(!d->dirty,"the cache of %c was not emptied",d->name); }
}
#define GB500 976773168ull
int main(void){
  verbose=getenv("VERBOSE")!=0; srand(7); struct dev *d, *two[3]; u64 t;
  for(int i=0;i<6;i++){ static char nm[]="one drive at place 0"; nm[19]=(char)('0'+i); int c= i<4? i/2 : i-2, s= i<4? i%2 : 0; fresh(nm);
    d=plug(c,s,HD,GB500); if(i==2) H[c].d[1].kind=SHADOW; if(i>=4) H[c].d[1].kind=GHOST;                    /* (every way to have nothing beside it) */
    ahci_init(); CHECK(np==1,"%d drives found",np); CHECK(port_of(d->name)==0,"the wrong name"); CHECK(ahci_sectors(0)==GB500,"size"); CHECK(ahci_serial(0)[4]==d->name,"serial number");
    CHECK((F[0].cmd&5)==5 && (F[1].cmd&5)==5,"the controllers are off"); work(&d,1,150); CHECK(d->dmas>100 && !d->pios,"%u by DMA, %u without",d->dmas,d->pios); CHECK(d->exts,"no 48-bit command"); }
  fresh("nothing plugged in"); ahci_init(); CHECK(np==0,"%d drives",np);
  fresh("three drives and a CD"); plug(0,0,CD,0); two[0]=plug(0,1,HD,GB500); two[1]=plug(1,0,HD,GB500); two[2]=plug(1,1,HD,150000000); ahci_init(); CHECK(np==3,"%d drives",np); work(two,3,900); CHECK(!two[2]->exts,"48-bit commands for a small drive");
  fresh("DMA never works"); d=plug(2,0,HD,GB500); d->dma_dead=1; ahci_init(); CHECK(np==1,"%d drives",np); work(&d,1,60); CHECK(d->pios>30,"PIO %u",d->pios);
  fresh("DMA stops working"); two[0]=plug(1,0,HD,GB500); two[1]=plug(1,1,HD,GB500); two[0]->dma_after=40; ahci_init(); work(two,2,300); CHECK(two[0]->pios && !two[1]->pios,"PIO %u, %u",two[0]->pios,two[1]->pios);
  fresh("a garbled transfer"); d=plug(0,0,HD,GB500); ahci_init(); d->crc_once=1; work(&d,1,60); CHECK(!d->pios,"DMA was given up after one error");
  fresh("a bad sector"); d=plug(0,0,HD,GB500); ahci_init(); d->bad=5000; CHECK(ahci_read(0,4990,20,tmp),"read anyway"); CHECK(!ahci_read(0,4000,900,tmp) && !memcmp(tmp,model[0][0]+4000*512,900*512),"the others cannot be read"); CHECK(ahci_ok(0) && !d->pios,"DMA or the drive was given up");
  fresh("a sleeping drive"); d=plug(0,0,HD,GB500); ahci_init(); d->asleep=1; d->sleep_ms=6000; memset(tmp,0x5A,512); memcpy(model[0][0]+700*512,tmp,512); t=now; CHECK(!ahci_write(0,700,1,tmp),"write"); CHECK(now-t<50000,"writing waited %llu ms",(now-t)/1000);
    for(int i=0;i<100;i++){ now+=100000; ahci_pump(); } CHECK(!ahci_busy(0) && !ahci_failed(0),"not written"); work(&d,1,20);
  fresh("turning off"); d=plug(0,0,HD,GB500); ahci_init(); ahci_write(0,9,1,tmp); ahci_off(); CHECK(d->asleep && !d->dirty,"not parked");
  fresh("a drive that dies"); d=plug(0,0,HD,GB500); ahci_init(); d->dead=1; t=now; CHECK(ahci_read(0,1,1,tmp),"read anyway"); CHECK(!ahci_ok(0),"still there"); CHECK(ahci_write(0,1,1,tmp),"written anyway"); CHECK(now-t<60000000,"took %llu s",(now-t)/1000000);
  fresh("locked"); d=plug(0,0,HD,GB500); d->id[128]=7; ahci_init(); CHECK(np==0,"used");
  fresh("4096-byte sectors"); d=plug(0,0,HD,GB500); d->id[106]=0x5000; ahci_init(); CHECK(np==0,"used");
  if(fails) printf("%d FAILED\n",fails); else printf("ALL TESTS PASSED\n"); return fails!=0;
}
