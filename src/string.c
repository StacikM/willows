#include "kernel.h"
void *memcpy(void *d, const void *s, unsigned long n){ void *r=d; __asm__ volatile("rep movsb":"+D"(d),"+S"(s),"+c"(n)::"memory"); return r; }   /* returns the destination (rep movsb moves d to its end) */
void *memmove(void *d, const void *s, unsigned long n){ u8 *a=d; const u8 *b=s;
  if(a<b) while(n--) *a++=*b++; else { a+=n; b+=n; while(n--) *--a=*--b; } return d; }
void *memset(void *d, int c, unsigned long n){ void *r=d; __asm__ volatile("rep stosb":"+D"(d),"+c"(n):"a"(c):"memory"); return r; }
unsigned long strlen(const char *s){ unsigned long n=0; while(s[n]) n++; return n; }
int strcmp(const char *a, const char *b){ while(*a && *a==*b){a++;b++;} return (u8)*a-(u8)*b; }
static char lc(char c){ return (c>='A'&&c<='Z')? c+32 : c; }
/* ---- text that is not English ----
   Text inside the kernel (file names, window titles, the registry's names, command lines) is UTF-8; programs' ...W functions speak UTF-16.
   Every conversion goes through here. A byte that is not valid UTF-8 (an old file name, a program with its own code page) is taken
   as Latin-1, so nothing is lost and a conversion never fails. */
u32 u8next(const char **s){                                              /* the character at *s, and past it */
  const u8 *p=(const u8*)*s; u32 c=p[0]; int n= c<0xC2? 0 : c<0xE0? 1 : c<0xF0? 2 : c<0xF5? 3 : 0; if(c<0x80 || !n){ *s+=1; return c; }
  u32 v=c&(0x3Fu>>n); for(int i=1;i<=n;i++){ if((p[i]&0xC0)!=0x80){ *s+=1; return c; } v=v<<6|(p[i]&0x3F); }      /* (stops at the text's end: a 0 is no continuation) */
  if((n==2 && (v<0x800 || (v>=0xD800 && v<0xE000))) || (n==3 && (v<0x10000 || v>0x10FFFF))){ *s+=1; return c; }
  *s+=n+1; return v;
}
int u8put(char *o, u32 c){                                               /* returns the bytes written, 1 to 4 */
  if(c<0x80){ o[0]=(char)c; return 1; } if(c<0x800){ o[0]=(char)(0xC0|c>>6); o[1]=(char)(0x80|(c&63)); return 2; }
  if(c<0x10000){ o[0]=(char)(0xE0|c>>12); o[1]=(char)(0x80|(c>>6&63)); o[2]=(char)(0x80|(c&63)); return 3; }
  o[0]=(char)(0xF0|c>>18); o[1]=(char)(0x80|(c>>12&63)); o[2]=(char)(0x80|(c>>6&63)); o[3]=(char)(0x80|(c&63)); return 4;
}
int u16nto8(const u16 *w, int wn, char *a, int n){                       /* wn units (or up to a 0) into n bytes, always ended; a character that does not fit is left out whole */
  int k=0; if(n<=0) return 0;
  for(int i=0;w && i<wn && w[i];i++){ u32 c=w[i];
    if(c>=0xD800 && c<0xE000){ if(c<0xDC00 && i+1<wn && w[i+1]>=0xDC00 && w[i+1]<0xE000) c=0x10000+((c-0xD800)<<10)+(w[++i]-0xDC00); else c=0xFFFD; }
    char t[4]; int l=u8put(t,c); if(k+l>=n) break; for(int j=0;j<l;j++) a[k++]=t[j]; }
  a[k]=0; return k;
}
int u16to8(const u16 *w, char *a, int n){ return u16nto8(w,0x7FFFFFFF,a,n); }
int u8to16(const char *a, u16 *w, int n){                                /* returns the units written without the 0 */
  int k=0; if(n<=0) return 0;
  while(a && *a){ u32 c=u8next(&a); if(k+(c>=0x10000)+1>=n) break; if(c>=0x10000){ c-=0x10000; w[k++]=(u16)(0xD800|c>>10); w[k++]=(u16)(0xDC00|(c&0x3FF)); } else w[k++]=(u16)c; }
  w[k]=0; return k;
}
int u8len16(const char *a){ int k=0; while(a && *a) k+= u8next(&a)>=0x10000? 2 : 1; return k; }
/* positions in a text that is edited or cut: always between characters */
int u8cut(const char *s, int n){ int k=n; while(k>0 && n-k<4 && ((u8)s[k]&0xC0)==0x80) k--; return k; }                         /* n bytes, or fewer when that is inside a character */
int u8back(const char *s, int i){ if(i<=0) return 0; i--; for(int k=0;k<3 && i>0 && ((u8)s[i]&0xC0)==0x80;k++) i--; return i; }  /* one character back from i */
int u8fwd(const char *s, int i){ const char *p=s+i; if(*p) u8next(&p); return (int)(p-s); }
/* capitals and small letters:English, the accented Latin letters, Greek and Cyrillic */
u32 ch_lower(u32 c){
  if(c<0x80) return c>='A' && c<='Z'? c+32 : c;
  if((c>=0xC0 && c<=0xDE && c!=0xD7) || (c>=0x391 && c<=0x3A9) || (c>=0x410 && c<=0x42F)) return c+32;
  if(c>=0x400 && c<=0x40F) return c+80;
  if((c>=0x100 && c<=0x137) || (c>=0x14A && c<=0x177) || (c>=0x460 && c<=0x481) || (c>=0x48A && c<=0x4BF) || (c>=0x4D0 && c<=0x52F)) return c==0x130? 'i' : c==0x131? c : c|1;
  if((c>=0x139 && c<=0x148) || (c>=0x179 && c<=0x17E)) return c&1? c+1 : c; if(c==0x178) return 0xFF; return c;
}
u32 ch_upper(u32 c){
  if(c<0x80) return c>='a' && c<='z'? c-32 : c;
  if((c>=0xE0 && c<=0xFE && c!=0xF7) || (c>=0x3B1 && c<=0x3C9 && c!=0x3C2) || (c>=0x430 && c<=0x44F)) return c-32;
  if(c>=0x450 && c<=0x45F) return c-80;
  if((c>=0x100 && c<=0x137) || (c>=0x14A && c<=0x177) || (c>=0x460 && c<=0x481) || (c>=0x48A && c<=0x4BF) || (c>=0x4D0 && c<=0x52F)) return c==0x131? 'I' : c==0x130? c : c&~1u;
  if((c>=0x139 && c<=0x148) || (c>=0x179 && c<=0x17E)) return c&1? c : c-1; if(c==0xFF) return 0x178; return c;
}
int stricmp(const char *a, const char *b){
  for(;;){
    if(((u8)*a|(u8)*b)<0x80){ int d=lc(*a)-lc(*b); if(d || !*a) return d; a++; b++; }
    else { u32 x=ch_lower(u8next(&a)), y=ch_lower(u8next(&b)); if(x!=y) return x<y? -1 : 1; }         /* (at either one's end x or y is 0 and they differ) */
  }
}
int memcmp(const void *a, const void *b, unsigned long n){ const u8 *x=a,*y=b; for(;n;n--,x++,y++) if(*x!=*y) return *x-*y; return 0; }
