/* The system's language: English or Russian (Settings > Language, the key "language"). Two things follow it: Willows' own texts, which
   tr() looks up in lang_ru.inc by their English wording, and what programs are told about the user's locale (most pick their own language from
   that). Code pages are here as well: the narrow functions speak UTF-8 (string.c), the old Russian and Western ones are converted when a
   program asks for them by number. */
#include "kernel.h"
typedef u32 DWORD; typedef i32 BOOL;
int ui_lang;                                                            /* 0 English, 1 Russian */
static const struct { const char *en, *ru; } texts[]={
#include "lang_ru.inc"
};
#define NTEXT (sizeof texts/sizeof *texts)
#define NHASH 2048                                                        /* (a power of two, well above twice the number of texts) */
_Static_assert(NTEXT*2<NHASH,"lang.c: NHASH is too small");
static u32 hash(const char *s){ u32 h=5381; for(;*s;s++) h=h*33^(u8)*s; return h; }
const char *tr(const char *s){                                           /* the text in the system's language; itself when there is no translation */
  static u16 tab[NHASH]; static int built; if(!ui_lang || !s) return s;
  if(!built){ for(u32 i=0;i<NTEXT;i++){ u32 h=hash(texts[i].en); while(tab[h&(NHASH-1)]) h++; tab[h&(NHASH-1)]=(u16)(i+1); } built=1; }
  for(u32 h=hash(s);tab[h&(NHASH-1)];h++) if(!strcmp(texts[tab[h&(NHASH-1)]-1].en,s)) return texts[tab[h&(NHASH-1)]-1].ru;
  return s;
}
void lang_set(const char *v){ ui_lang= (v[0]|32)=='r' && (v[1]|32)=='u'; }

/* ---- code pages ---- */
static const u16 cp1252_[32]={0x20AC,0x81,0x201A,0x192,0x201E,0x2026,0x2020,0x2021,0x2C6,0x2030,0x160,0x2039,0x152,0x8D,0x17D,0x8F,0x90,0x2018,0x2019,0x201C,0x201D,0x2022,0x2013,0x2014,0x2DC,0x2122,0x161,0x203A,0x153,0x9D,0x17E,0x178};
static const u16 cp1251_[64]={0x402,0x403,0x201A,0x453,0x201E,0x2026,0x2020,0x2021,0x20AC,0x2030,0x409,0x2039,0x40A,0x40C,0x40B,0x40F,0x452,0x2018,0x2019,0x201C,0x201D,0x2022,0x2013,0x2014,0x98,0x2122,0x459,0x203A,0x45A,0x45C,0x45B,0x45F,
  0xA0,0x40E,0x45E,0x408,0xA4,0x490,0xA6,0xA7,0x401,0xA9,0x404,0xAB,0xAC,0xAD,0xAE,0x407,0xB0,0xB1,0x406,0x456,0x491,0xB5,0xB6,0xB7,0x451,0x2116,0x454,0xBB,0x458,0x405,0x455,0x457};
static const u16 cp866_[64]={0x2591,0x2592,0x2593,0x2502,0x2524,0x2561,0x2562,0x2556,0x2555,0x2563,0x2551,0x2557,0x255D,0x255C,0x255B,0x2510,0x2514,0x2534,0x252C,0x251C,0x2500,0x253C,0x255E,0x255F,0x255A,0x2554,0x2569,0x2566,0x2560,0x2550,0x256C,0x2567,
  0x2568,0x2564,0x2565,0x2559,0x2558,0x2552,0x2553,0x256B,0x256A,0x2518,0x250C,0x2588,0x2584,0x258C,0x2590,0x2580};
static const u16 cp866e_[16]={0x401,0x451,0x404,0x454,0x407,0x457,0x40E,0x45E,0xB0,0x2219,0xB7,0x221A,0x2116,0xA4,0x25A0,0xA0};
int cp_is_utf8(u32 cp){ return cp<=3 || cp==65001; }                     /* CP_ACP, CP_OEMCP, CP_MACCP, CP_THREAD_ACP */
u32 cp_char(u32 cp, u8 b){
  if(b<0x80) return b;
  if(cp==1252) return b<0xA0? cp1252_[b-0x80] : b;
  if(cp==1251) return b>=0xC0? 0x410u+b-0xC0 : cp1251_[b-0x80];
  if(cp==866) return b<0xB0? 0x410u+b-0x80 : b<0xE0? cp866_[b-0xB0] : b<0xF0? 0x440u+b-0xE0 : cp866e_[b-0xF0];
  return b;
}
int cp_byte(u32 cp, u32 c){                                              /* -1: the code page does not have it */
  if(c<0x80) return (int)c; for(int b=0x80;b<0x100;b++) if(cp_char(cp,(u8)b)==c) return b; return -1;
}
static BOOL WINAPI l_IsValidCodePage(u32 cp){ return cp==1252||cp==1251||cp==866||cp==437||cp==65001||cp==850||cp==28591||cp==20127; }
static BOOL WINAPI l_GetCPInfo(u32 cp, u8 *info){ if(!info || (!cp_is_utf8(cp) && !l_IsValidCodePage(cp))){ win32_set_last_error(87); return 0; } memset(info,0,20); *(u32*)info= cp_is_utf8(cp)? 4 : 1; info[4]='?'; return 1; }
static u32 WINAPI l_GetOEMCP(void){ return 65001; }
static u32 WINAPI l_GetConsoleCP(void){ return 65001; }
static BOOL WINAPI l_SetConsoleCP(u32 cp){ (void)cp; return 1; }

/* ---- locales ---- */
static const char *const days[2][7]={ {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"}, {"понедельник","вторник","среда","четверг","пятница","суббота","воскресенье"} };
static const char *const sdays[2][7]={ {"Mon","Tue","Wed","Thu","Fri","Sat","Sun"}, {"Пн","Вт","Ср","Чт","Пт","Сб","Вс"} };
static const char *const months[3][12]={ {"January","February","March","April","May","June","July","August","September","October","November","December"},
  {"Январь","Февраль","Март","Апрель","Май","Июнь","Июль","Август","Сентябрь","Октябрь","Ноябрь","Декабрь"},
  {"января","февраля","марта","апреля","мая","июня","июля","августа","сентября","октября","ноября","декабря"} };      /* (beside a day's number) */
static const char *const smonths[2][12]={ {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"}, {"янв","фев","мар","апр","мая","июн","июл","авг","сен","окт","ноя","дек"} };
const char *lang_day(int wd){ return sdays[ui_lang][(wd+6)%7]; }          /* (0: Sunday) */
const char *lang_month(int m){ return smonths[ui_lang][(m+11)%12]; }      /* (1: January) */
static int of_lcid(u32 l){ l&=0xFFFF; return !l || l==0x400 || l==0x800 || l==0x1000? ui_lang : (l&0x3FF)==0x19; }
static int of_name(const u16 *n){ return !n || n[0]=='!'? ui_lang : (n[0]|32)=='r' && (n[1]|32)=='u' && (!n[2] || n[2]=='-' || n[2]=='_'); }      /* NULL: the user's; "!x-sys-default-locale" */
static u32 lcid(int l){ return l? 0x419 : 0x409; }
static const char *pattern(int l, int what){                               /* 0 short date, 1 long date, 2 month and year, 3 time, 4 time without seconds */
  static const char *const p[2][5]={ {"M/d/yyyy","dddd, MMMM d, yyyy","MMMM yyyy","HH:mm:ss","HH:mm"}, {"dd.MM.yyyy","d MMMM yyyy 'г.'","MMMM yyyy","H:mm:ss","H:mm"} };
  const char *c=settings_get("clock"); if(what>=3 && c && c[0]=='1' && c[1]=='2' && !l) return what==3? "h:mm:ss tt" : "h:mm tt"; return p[l][what]; }
static const char *info(int l, u32 t){                                     /* LOCALE_... (the names are those of winnls.h without LOCALE_) */
  static const struct { u16 t; const char *v[2]; } tab[]={
    {0x1,{"0409","0419"}}, {0x2,{"English (United States)","Русский (Россия)"}}, {0x3,{"ENU","RUS"}}, {0x4,{"English","русский"}}, {0x5,{"1","7"}}, {0x6,{"United States","Россия"}}, {0x7,{"USA","RUS"}}, {0x8,{"United States","Россия"}},
    {0x9,{"0409","0419"}}, {0xA,{"1","7"}}, {0xB,{"65001","65001"}}, {0xC,{",",";"}}, {0xD,{"1","0"}}, {0xE,{".",","}}, {0xF,{",","\u00A0"}}, {0x10,{"3;0","3;0"}}, {0x11,{"2","2"}}, {0x12,{"1","1"}}, {0x13,{"0123456789","0123456789"}},
    {0x14,{"$","₽"}}, {0x15,{"USD","RUB"}}, {0x16,{".",","}}, {0x17,{",","\u00A0"}}, {0x18,{"3;0","3;0"}}, {0x19,{"2","2"}}, {0x1A,{"2","2"}}, {0x1B,{"0","3"}}, {0x1C,{"0","8"}}, {0x1D,{"/","."}}, {0x1E,{":",":"}},
    {0x21,{"0","1"}}, {0x22,{"0","1"}}, {0x23,{"1","1"}}, {0x24,{"1","1"}}, {0x25,{"1","0"}}, {0x26,{"0","1"}}, {0x27,{"0","1"}}, {0x28,{"AM",""}}, {0x29,{"PM",""}}, {0x50,{"",""}}, {0x51,{"-","-"}}, {0x59,{"en","ru"}}, {0x5A,{"US","RU"}},
    {0x5C,{"en-US","ru-RU"}}, {0x67,{"eng","rus"}}, {0x68,{"USA","RUS"}}, {0x6D,{"en","ru"}}, {0x6F,{"English (United States)","Русский (Россия)"}}, {0x70,{"0","0"}}, {0x71,{"1","0"}}, {0x72,{"English (United States)","Russian (Russia)"}}, {0x73,{"English (United States)","русский (Россия)"}},
    {0x1001,{"English","Russian"}}, {0x1002,{"United States","Russia"}}, {0x1004,{"65001","65001"}}, {0x1005,{"0","0"}}, {0x1007,{"US Dollar","Russian Ruble"}}, {0x1008,{"US Dollar","российский рубль"}}, {0x1009,{"1","1"}}, {0x100A,{"1","1"}}, {0x100B,{"0","0"}}, {0x100C,{"6","0"}},
    {0x100D,{"0","0"}}, {0x1010,{"1","1"}}, {0x1011,{"10000","10000"}}, {0x1014,{"1","1"}}, {0x3A,{"",""}} };
  if(t>=0x2A && t<=0x30) return days[l][t-0x2A]; if(t>=0x31 && t<=0x37) return sdays[l][t-0x31]; if(t>=0x38 && t<=0x43) return months[l][t-0x38]; if(t>=0x44 && t<=0x4F) return smonths[l][t-0x44];
  if(t>=0x60 && t<=0x66) return sdays[l][t-0x60];                          /* SSHORTESTDAYNAME */
  switch(t){ case 0x1F: return pattern(l,0); case 0x20: return pattern(l,1); case 0x1006: return pattern(l,2); case 0x1003: return pattern(l,3); case 0x79: return pattern(l,4); case 0x78: return "MMMM d"; }
  for(u32 i=0;i<sizeof tab/sizeof *tab;i++) if(tab[i].t==t) return tab[i].v[l]; return 0;
}
static int give(const char *s, void *b, int n, int wide){                  /* text for a program: returns its length with the 0; n 0: only that */
  int len=1+(wide? u8len16(s) : (int)strlen(s)); if(!n) return len; if(!b || n<len){ win32_set_last_error(122); return 0; }
  if(wide) u8to16(s,b,n); else memcpy(b,s,(u64)len); return len;
}
static int locale_info(int l, u32 t, void *b, int n, int wide){
  const char *s=info(l,t&0xFFFF); if(!s){ win32_set_last_error(1004); return 0; }                                        /* ERROR_INVALID_FLAGS */
  if(!(t&0x20000000)) return give(s,b,n,wide);                                                                             /* LOCALE_RETURN_NUMBER */
  int want= wide? 2 : 4; if(!n) return want; if(!b || n<want){ win32_set_last_error(122); return 0; }
  u32 hex= (t&0xFFFF)==1 || (t&0xFFFF)==9, v=0; for(;*s;s++) v=v*(hex? 16 : 10)+(u32)(*s-'0'); *(u32*)b=v; return want;
}
static int WINAPI l_GetLocaleInfoA(u32 l, u32 t, char *b, int n){ return locale_info(of_lcid(l),t,b,n,0); }
static int WINAPI l_GetLocaleInfoW(u32 l, u32 t, u16 *b, int n){ return locale_info(of_lcid(l),t,b,n,1); }
static int WINAPI l_GetLocaleInfoEx(const u16 *name, u32 t, u16 *b, int n){ return locale_info(of_name(name),t,b,n,1); }
static u32 WINAPI l_GetUserDefaultLCID(void){ return lcid(ui_lang); }
static u32 WINAPI l_GetSystemDefaultLCID(void){ return lcid(ui_lang); }
static u32 WINAPI l_GetThreadLocale(void){ return lcid(ui_lang); }
static BOOL WINAPI l_SetThreadLocale(u32 l){ (void)l; return 1; }
static u16 WINAPI l_GetUserDefaultLangID(void){ return (u16)lcid(ui_lang); }
static u16 WINAPI l_SetThreadUILanguage(u16 l){ return l? l : (u16)lcid(ui_lang); }
static BOOL WINAPI l_IsValidLocale(u32 l, DWORD f){ (void)f; return l!=0; }
static BOOL WINAPI l_IsValidLocaleName(const u16 *n){ return n && n[0]; }
static int WINAPI l_GetUserDefaultLocaleName(u16 *b, int n){ return n>0? give(info(ui_lang,0x5C),b,n,1) : (win32_set_last_error(122),0); }
static int WINAPI l_LCIDToLocaleName(u32 l, u16 *b, int n, DWORD f){ (void)f; return give(info(of_lcid(l),0x5C),b,n,1); }
static int WINAPI l_ResolveLocaleName(const u16 *name, u16 *b, int n){ return give(info(of_name(name),0x5C),b,n,1); }
static u32 WINAPI l_LocaleNameToLCID(const u16 *name, DWORD f){ (void)f; if(!name) return lcid(ui_lang); if(!name[0]) return 0x7F;
  if(of_name(name)) return 0x419; if((name[0]|32)=='e' && (name[1]|32)=='n') return 0x409; win32_set_last_error(87); return 0; }
typedef BOOL (WINAPI *cb_name)(const u16*); typedef BOOL (WINAPI *cb_name1)(const u16*,i64); typedef BOOL (WINAPI *cb_name2)(const u16*,DWORD,i64);
static BOOL WINAPI l_EnumSystemLocalesW(cb_name cb, DWORD f){ (void)f; if(!cb){ win32_set_last_error(87); return 0; } u16 t[12]; for(int i=0;i<2;i++){ u8to16(i? "00000419" : "00000409",t,12); BOOL r=0; PROG(cb,r=cb(t)); if(!r) break; } return 1; }
static BOOL WINAPI l_EnumSystemLocalesEx(cb_name2 cb, DWORD f, i64 p, void *x){ (void)f;(void)x; if(!cb){ win32_set_last_error(87); return 0; } u16 t[12]; for(int i=0;i<2;i++){ u8to16(info(i,0x5C),t,12); BOOL r=0; PROG(cb,r=cb(t,2,p)); if(!r) break; } return 1; }
static BOOL WINAPI l_EnumUILanguagesW(cb_name1 cb, DWORD f, i64 p){ if(!cb){ win32_set_last_error(87); return 0; } u16 t[12]; for(int i=0;i<2;i++){ u8to16(f&8? info(i,0x5C) : info(i,1),t,12); BOOL r=0; PROG(cb,r=cb(t,p)); if(!r) break; } return 1; }
/* the languages the user wants, best first, each ended by a 0 and the list by another: as names ("ru-RU") or, with MUI_LANGUAGE_ID, as numbers */
static BOOL ui_langs(DWORD f, u32 *count, u16 *b, u32 *n){
  if(!count || !n){ win32_set_last_error(87); return 0; } u32 what= f&4? 1 : 0x5C; const char *a=info(ui_lang,what), *e= ui_lang? info(0,what) : 0;
  u32 need=(u32)strlen(a)+1+(e? (u32)strlen(e)+1 : 0)+1; *count= e? 2 : 1;
  if(!b || !*n){ *n=need; return 1; } if(*n<need){ *n=need; win32_set_last_error(122); return 0; }
  int k=u8to16(a,b,(int)*n)+1; if(e) k+=u8to16(e,b+k,(int)*n-k)+1; b[k]=0; *n=need; return 1;
}
static BOOL WINAPI l_GetUserPreferredUILanguages(DWORD f, u32 *c, u16 *b, u32 *n){ return ui_langs(f,c,b,n); }
static BOOL WINAPI l_GetProcessPreferredUILanguages(DWORD f, u32 *c, u16 *b, u32 *n){ (void)f; if(!c || !n){ win32_set_last_error(87); return 0; } *c=0; if(b && *n>=2) b[0]=b[1]=0; *n=2; return 1; }      /* none of its own */
static BOOL WINAPI l_SetProcessPreferredUILanguages(DWORD f, const u16 *l, u32 *c){ (void)f;(void)l; if(c) *c=0; return 1; }

/* ---- dates and times as text ---- */
struct systime { u16 y,mo,dow,d,h,mi,s,ms; };
static int put_num(char *o, int v, int w){ char t[12]; int n=0, k=0; do { t[n++]=(char)('0'+v%10); v/=10; } while(v); while(n<w) t[n++]='0'; while(n) o[k++]=t[--n]; return k; }
static int put_str(char *o, const char *s){ int n=(int)strlen(s); memcpy(o,s,(u64)n); return n; }
static int format_dt(const struct systime *t, const char *p, int l, int time, char *o, int max){      /* a picture such as "ddd, d MMMM yyyy" or "H:mm:ss" */
  int k=0, daynum=0; for(const char *q=p;*q;){ if(*q=='\''){ for(q++;*q && *q!='\'';) q++; if(*q) q++; continue; } int n=1; while(q[n]==*q) n++; if(*q=='d' && n<3) daynum=1; q+=n; }
  while(*p && k<max-40){
    if(*p=='\''){ p++; while(*p && k<max-40){ if(*p=='\''){ if(p[1]!='\''){ p++; break; } p++; } o[k++]=*p++; } continue; }
    int n=1, c=*p; while(p[n]==c) n++;
    if(!time && c=='d'){ k+= n<3? put_num(o+k,t->d,n) : put_str(o+k,(n==3? sdays : days)[l][(t->dow+6)%7]); }
    else if(!time && c=='M'){ k+= n<3? put_num(o+k,t->mo,n) : put_str(o+k,n==3? smonths[l][t->mo-1] : months[l && daynum? 2 : l][t->mo-1]); }
    else if(!time && c=='y') k+= n<3? put_num(o+k,t->y%100,n) : put_num(o+k,t->y,4);
    else if(!time && c=='g') k+=put_str(o+k,l? "н.э." : "A.D.");
    else if(time && c=='H') k+=put_num(o+k,t->h,n>1? 2 : 1); else if(time && c=='h') k+=put_num(o+k,t->h%12? t->h%12 : 12,n>1? 2 : 1);
    else if(time && c=='m') k+=put_num(o+k,t->mi,n>1? 2 : 1); else if(time && c=='s') k+=put_num(o+k,t->s,n>1? 2 : 1);
    else if(time && c=='t'){ const char *a=info(l,t->h<12? 0x28 : 0x29); if(n>1) k+=put_str(o+k,a); else if(*a) o[k++]=*a; }
    else for(int i=0;i<n && k<max-4;i++) o[k++]=(char)c;
    p+=n; }
  o[k]=0; return k;
}
static int date_time(int l, DWORD fl, const struct systime *st, const void *fmt, void *out, int n, int wide, int time){
  struct systime t; if(st) t=*st; else { void (WINAPI *now)(struct systime*)=win32_resolve("kernel32","GetLocalTime"); memset(&t,0,sizeof t); if(now) now(&t); }
  if(time? t.h>23 || t.mi>59 || t.s>59 : t.mo<1 || t.mo>12 || t.d<1 || t.d>31 || t.y<1601){ win32_set_last_error(87); return 0; }
  if(!time){ static const u8 k[12]={0,3,2,5,0,3,5,1,4,6,2,4}; int y=t.y-(t.mo<3); t.dow=(u16)((y+y/4-y/100+y/400+k[t.mo-1]+t.d)%7); }      /* (Windows does not trust the caller's weekday either) */
  char p[200], o[400];
  if(fmt){ if(wide) u16to8(fmt,p,sizeof p); else ksnprintf(p,sizeof p,"%s",(const char*)fmt); }
  else if(!time) ksnprintf(p,sizeof p,"%s",pattern(l,fl&2? 1 : fl&8? 2 : 0));                                            /* DATE_LONGDATE, DATE_YEARMONTH */
  else { ksnprintf(p,sizeof p,"%s",pattern(l,fl&3? 4 : 3)); if(fl&1){ int k=0; while(p[k] && p[k]!=':') k++; p[k]=0; } }  /* TIME_NOSECONDS, TIME_NOMINUTESORSECONDS */
  format_dt(&t,p,l,time,o,sizeof o); return give(o,out,n,wide);
}
static int WINAPI l_GetDateFormatW(u32 l, DWORD f, const struct systime *st, const u16 *p, u16 *o, int n){ return date_time(of_lcid(l),f,st,p,o,n,1,0); }
static int WINAPI l_GetDateFormatA(u32 l, DWORD f, const struct systime *st, const char *p, char *o, int n){ return date_time(of_lcid(l),f,st,p,o,n,0,0); }
static int WINAPI l_GetDateFormatEx(const u16 *l, DWORD f, const struct systime *st, const u16 *p, u16 *o, int n, const u16 *cal){ (void)cal; return date_time(of_name(l),f,st,p,o,n,1,0); }
static int WINAPI l_GetTimeFormatW(u32 l, DWORD f, const struct systime *st, const u16 *p, u16 *o, int n){ return date_time(of_lcid(l),f,st,p,o,n,1,1); }
static int WINAPI l_GetTimeFormatA(u32 l, DWORD f, const struct systime *st, const char *p, char *o, int n){ return date_time(of_lcid(l),f,st,p,o,n,0,1); }
static int WINAPI l_GetTimeFormatEx(const u16 *l, DWORD f, const struct systime *st, const u16 *p, u16 *o, int n){ return date_time(of_name(l),f,st,p,o,n,1,1); }

static const char *WINAPI l_WillowsText(const char *s){ return tr(s); }      /* Willows' own programs: T("Open") in winui.h */
#define L(n) {"kernel32", #n, l_##n}
const struct export lang_exports[]={
  L(WillowsText), L(IsValidCodePage), L(GetCPInfo), L(GetOEMCP), L(GetConsoleCP), L(SetConsoleCP), L(GetLocaleInfoA), L(GetLocaleInfoW), L(GetLocaleInfoEx), L(GetUserDefaultLCID), L(GetSystemDefaultLCID),
  L(GetThreadLocale), L(SetThreadLocale), L(GetUserDefaultLangID), {"kernel32","GetSystemDefaultLangID",l_GetUserDefaultLangID}, {"kernel32","GetUserDefaultUILanguage",l_GetUserDefaultLangID},
  {"kernel32","GetSystemDefaultUILanguage",l_GetUserDefaultLangID}, {"kernel32","GetThreadUILanguage",l_GetUserDefaultLangID}, L(SetThreadUILanguage), L(IsValidLocale), L(IsValidLocaleName),
  L(GetUserDefaultLocaleName), {"kernel32","GetSystemDefaultLocaleName",l_GetUserDefaultLocaleName}, L(LCIDToLocaleName), L(ResolveLocaleName), L(LocaleNameToLCID), L(EnumSystemLocalesW), L(EnumSystemLocalesEx), L(EnumUILanguagesW),
  L(GetUserPreferredUILanguages), {"kernel32","GetSystemPreferredUILanguages",l_GetUserPreferredUILanguages}, {"kernel32","GetThreadPreferredUILanguages",l_GetUserPreferredUILanguages},
  L(GetProcessPreferredUILanguages), L(SetProcessPreferredUILanguages), {"kernel32","SetThreadPreferredUILanguages",l_SetProcessPreferredUILanguages},
  L(GetDateFormatW), L(GetDateFormatA), L(GetDateFormatEx), L(GetTimeFormatW), L(GetTimeFormatA), L(GetTimeFormatEx),
};
const unsigned lang_nexports=sizeof lang_exports/sizeof *lang_exports;
