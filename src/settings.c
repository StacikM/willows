/* OS settings: a small key=value store kept in System\settings.cfg. A change applies at once (each part of the kernel takes its own keys:
   wm_setting, mouse_setting, kb_setting, power_setting) and is saved once things calm down: dragging a slider changes a setting many
   times a second, and every save writes to the disk. */
#include "kernel.h"
#include "font.h"
#define NSET 64
static struct { char k[24], v[40]; } set[NSET]; static int nset, unsaved; static u32 changed_t;
void wm_set_theme(int t); int wm_get_theme(void); void fs_flush(void); void wm_dirty(void);
int fs_append(struct ramfile *f, const void *d, u64 n);
static int ieq(const char *a, const char *b){ return stricmp(a,b)==0; }
const char *settings_get(const char *k){ for(int i=0;i<nset;i++) if(ieq(set[i].k,k)) return set[i].v; return 0; }
static int num(const char *v){ int neg= *v=='-', t=0; if(neg) v++; for(;*v>='0'&&*v<='9'&&t<100000000;v++) t=t*10+(*v-'0'); return neg? -t : t; }
static void apply(const char *k, const char *v){
  int n=num(v);
  if(ieq(k,"layouts")) kb_set_layouts(v);
  else if(ieq(k,"layout")) kb_set_latin(ieq(v,"azerty")||ieq(v,"fr") ? 1 : 0);
  else if(ieq(k,"language")) lang_set(v);
  else if(ieq(k,"russian")) kb_set_russian(n);
  else if(ieq(k,"theme")) wm_set_theme(n);
  else if(ieq(k,"volume")) audio_master= n<0? 0 : n>100? 100 : n;
  else if(ieq(k,"text")) text_sharp=!ieq(v,"soft");
  else if(ieq(k,"program_notes")) con_notes=n!=0;
  else if(ieq(k,"clock_adjust")) clock_adjust= n<-1440? -1440 : n>1440? 1440 : n;
  else if(!wm_setting(k,n) && !mouse_setting(k,n) && !kb_setting(k,n)) power_setting(k,n);
  wm_dirty();
}
static void store(const char *k, const char *v){
  int i=0; for(;i<nset;i++) if(ieq(set[i].k,k)) break;
  if(i==nset){ if(nset==NSET) return; nset++; }
  unsigned n=0; for(;k[n]&&n<23;n++) set[i].k[n]=k[n]; set[i].k[n]=0;
  n=0; for(;v[n]&&v[n]!='\n'&&n<39;n++) set[i].v[n]=v[n]; set[i].v[n]=0;
}
static void put_file(const char *path, const char *d, int n){                                    /* (absolute paths: this can run in any program, in its current folder) */
  fs_mkdir("/System"); struct ramfile *f=fs_create(path); if(!f) return;
  fs_append(f,d,(u64)n); f->persist=1; f->dirty=1; fs_flush();
}
void settings_flush(void){
  if(!unsaved) return; unsaved=0;
  static char buf[NSET*70]; int n=0;
  for(int i=0;i<nset;i++){ for(const char *p=set[i].k;*p;p++) buf[n++]=*p; buf[n++]='='; for(const char *p=set[i].v;*p;p++) buf[n++]=*p; buf[n++]='\n'; }
  put_file("/System/settings.cfg",buf,n);
}
void settings_service(void){ if(unsaved && (u32)(ticks-changed_t)>700) settings_flush(); }
void settings_set(const char *k, const char *v){ store(k,v); apply(k,v); unsaved=1; changed_t=ticks; }
void settings_load(void){
  struct ramfile *f=fs_find("/System/settings.cfg"); if(!f||f->isdir||!fs_load(f)) return;
  char *d=(char*)f->data; u64 sz=f->size, i=0;
  while(i<sz){
    char k[24], v[40]; int kn=0, vn=0; while(i<sz && d[i]!='=' && d[i]!='\n'){ if(kn<23) k[kn++]=d[i]; i++; }
    if(i<sz && d[i]=='='){ i++; while(i<sz && d[i]!='\n' && d[i]!='\r'){ if(vn<39) v[vn++]=d[i]; i++; } }
    while(i<sz && d[i]!='\n') i++; i++;
    k[kn]=0; v[vn]=0; if(kn){ store(k,v); apply(k,v); }
  }
}
/* kernel32 exports for the Settings app. Two keys are not in settings.cfg: the screen's brightness (the PC's own state) and the number of
   CPU cores, which is needed before anything else (cores.cfg, read by smp.c at the next start) */
static int WINAPI k_WillowsSetSetting(const char *k, const char *v){
  if(!k||!v) return 0;
  if(ieq(k,"brightness")){ if(backlight_get()<0) return 0; backlight_set(num(v)); wm_dirty(); return 1; }
  if(ieq(k,"cores")){ char b[8]; int n= ieq(v,"all")? ksnprintf(b,sizeof b,"all\n") : ksnprintf(b,sizeof b,"%d\n",num(v)<1? 1 : num(v)&255); put_file("/System/cores.cfg",b,n); return 1; }
  if(ieq(k,"screen")) return screen_choose(num(v));                        /* (on trial at the next start: screen.c saves it when it is kept) */
  if(ieq(k,"volume")) audio_muted=0;
  settings_set(k,v); return 1;
}
/* what the Settings app shows: "key" -> text. Returns its length, 0 when this PC has no such thing */
static int WINAPI k_WillowsQuery(const char *k, char *out, unsigned n){
  if(!k||!out||n<2) return 0; out[0]=0;
  if(ieq(k,"brightness")) return backlight_get()<0? 0 : ksnprintf(out,n,"%d",backlight_get());
  if(ieq(k,"volume")) return ksnprintf(out,n,"%d",audio_muted? 0 : audio_master);
  if(ieq(k,"theme")) return ksnprintf(out,n,"%d",wm_get_theme());
  if(ieq(k,"layouts")){ static const char *const id[3]={"us","fr","ru"}; int w=0; for(int i=0;i<kb_nlayouts && (unsigned)w+4<n;i++) w+=ksnprintf(out+w,n-(unsigned)w,i? ",%s" : "%s",id[kb_layout_at(i)]); return w; }
  if(ieq(k,"cores")) return ksnprintf(out,n,"%d %d",ncpu_found,ncpu);
  if(ieq(k,"cores_next")){ struct ramfile *f=fs_find("/System/cores.cfg"); if(!f || f->isdir || !fs_load(f) || !f->size) return ksnprintf(out,n,"1");
    return (f->data[0]|32)=='a'? ksnprintf(out,n,"all") : ksnprintf(out,n,"%d",num((const char*)f->data)); }
  if(ieq(k,"screen")) return screen_query(0)<0? 0 : ksnprintf(out,n,"%d %d",screen_query(0),screen_query(1));
  if(ieq(k,"power_button")) return acpi_power_button()? ksnprintf(out,n,"yes") : 0;
  if(ieq(k,"touchpad")) return tp_name()? ksnprintf(out,n,"%s",tp_name()) : 0;
  if(ieq(k,"sound")) return hda_present()? ksnprintf(out,n,"HD Audio") : 0;
  if(ieq(k,"battery")) return !battery.present? 0 : ksnprintf(out,n,"%d %% %s",battery.percent,tr(battery.charging? "(charging)" : battery.ac==1? "(plugged in)" : ""));
  if(ieq(k,"network")){ char ip[20]; if(!net_up()) return ksnprintf(out,n,"%s",tr("Not connected")); net_ip_str(net_ip(),ip); return ksnprintf(out,n,tr("%s, address %s"),tr(wifi_link()? "Wi-Fi" : "Cable"),ip); }
  if(ieq(k,"version")){ struct disk_info di; int d=fs_disk(); return d>=0 && disk_info(d,&di) && di.version[0]? ksnprintf(out,n,tr("0.9, built %s"),di.version) : ksnprintf(out,n,"0.9"); }
  return 0;
}
static int WINAPI k_WillowsGetSetting(const char *k, char *out, unsigned n){ const char *v=k?settings_get(k):0; if(!v||!out||!n) return 0; unsigned i=0; for(;v[i]&&i+1<n;i++) out[i]=v[i]; out[i]=0; return (int)i; }
static int WINAPI k_WillowsGetGpuName(char *out, unsigned n){ const char *g=hw_gpu_name(); unsigned i=0; for(;g[i]&&i+1<n;i++) out[i]=g[i]; out[i]=0; return (int)i; }
static u64 WINAPI k_WillowsGetMemory(int which){ return which ? mm_free() : mm_total(); }
static int WINAPI k_WillowsGetResolution(void){ return (gfx_w<<16)|gfx_h; }
#define S(n) {"kernel32", #n, k_##n}
const struct export settings_exports[] = { S(WillowsSetSetting), S(WillowsGetSetting), S(WillowsQuery), S(WillowsGetGpuName), S(WillowsGetMemory), S(WillowsGetResolution) };
const unsigned settings_nexports = sizeof settings_exports / sizeof *settings_exports;
