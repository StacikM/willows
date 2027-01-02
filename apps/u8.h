/* UTF-8 text in the built-in programs: file names and everything typed can be in any alphabet. Include after winui.h. */
static int u8n_(unsigned char c){ return c < 0xC0 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4; }
static inline unsigned u8_next(const char **s){                    /* the character at *s, which moves behind it; a stray byte counts as one character */
  const unsigned char *p = (const unsigned char *)*s; int n = u8n_(p[0]); unsigned c = n == 1 ? p[0] : p[0] & (0x7F >> n);
  for(int i = 1; i < n; i++){ if((p[i] & 0xC0) != 0x80){ *s += 1; return 0xFFFD; } c = c << 6 | (p[i] & 0x3F); }
  *s += n; return c;
}
static inline int u8_put(char *o, unsigned c){                     /* returns the bytes written (up to 3: what WM_CHAR brings is at most 0xFFFF) */
  if(c < 0x80){ o[0] = (char)c; return 1; } if(c < 0x800){ o[0] = (char)(0xC0 | c >> 6); o[1] = (char)(0x80 | (c & 63)); return 2; }
  o[0] = (char)(0xE0 | c >> 12); o[1] = (char)(0x80 | (c >> 6 & 63)); o[2] = (char)(0x80 | (c & 63)); return 3;
}
static inline int u8_cut(const char *s, int n){ while(n > 0 && ((unsigned char)s[n] & 0xC0) == 0x80) n--; return n; }        /* n bytes, or fewer when that is inside a character */
static inline int u8_back(const char *s, int i){ return i > 0 ? u8_cut(s, i - 1) : 0; }                                       /* one character back from i */
static inline int u8_fwd(const char *s, int i){ if(s[i]) i++; while(((unsigned char)s[i] & 0xC0) == 0x80) i++; return i; }    /* one on */
static inline int u8_count(const char *s, int n){ int k = 0; for(int i = 0; i < n && s[i]; i++) k += ((unsigned char)s[i] & 0xC0) != 0x80; return k; }
static inline unsigned u8_lower(unsigned c){                       /* Latin, Greek and Cyrillic */
  if(c < 0x80) return c >= 'A' && c <= 'Z' ? c + 32 : c;
  if((c >= 0xC0 && c <= 0xDE && c != 0xD7) || (c >= 0x391 && c <= 0x3A9) || (c >= 0x410 && c <= 0x42F)) return c + 32;
  if(c >= 0x400 && c <= 0x40F) return c + 80;
  return c;
}
static inline int u8_types(int c){ return c >= 32 && c != 127 && !(c >= 128 && c < 160) && !(c >= 0xD800 && c < 0xE000) && c < 0xFFFE; }     /* a WM_CHAR that is text (emoji, which come in two halves, are left out) */
static inline int u8_cmp(const char *a, const char *b){ for(;;){ if(!*a || !*b) return (unsigned char)*a - (unsigned char)*b; unsigned x = u8_lower(u8_next(&a)), y = u8_lower(u8_next(&b)); if(x != y) return x < y ? -1 : 1; } }      /* in any case */
static inline int u8_starts(const char *s, const char *nd){ while(*nd){ if(!*s || u8_lower(u8_next(&s)) != u8_lower(u8_next(&nd))) return 0; } return 1; }
