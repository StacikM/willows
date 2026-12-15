/* fstest: does the saved-data area keep files across reboots? Run once per boot (TESTS.sh boots it several times).
   Each run first checks every file the previous run left in C:\Documents\fst (contents are generated from the file number and
   its version, so any wrong byte shows), then changes them at random - new files, rewrites that shrink or grow (a quarter grows
   past the room its record has, so it must move), deletions - and writes the state the next run expects. The sizes (0 to 300 KB)
   exercise in-place rewrites, moved records, split and merged free space. Prints "fstest: boot N: ... ALL TESTS PASSED" or FAIL. */
#include <stdio.h>
#include <string.h>
#include "winui.h"
#define NF 40
static unsigned rng;
static unsigned rnd(void){ rng = rng * 1103515245u + 12345u; return (rng >> 8) & 0xFFFFFF; }
static unsigned char buf[320 * 1024], got[320 * 1024];
static int fsize(int i, int ver){ unsigned h = (unsigned)i * 2654435761u ^ (unsigned)ver * 40503u; h ^= h >> 13; int k = (int)(h % 10);   /* mostly small, some big */
  return k < 5 ? (int)(h % 3000) : k < 8 ? (int)(h % 40000) : (int)(h % 300000); }
static void fill(int i, int ver, int n){ unsigned s = (unsigned)i * 7919u + (unsigned)ver * 104729u + 1; for(int k = 0; k < n; k++){ s = s * 1664525u + 1013904223u; buf[k] = (unsigned char)(s >> 24); } }
static long strtol_(char *s, char **end){ while(*s == ' ') s++; int neg = *s == '-'; if(neg) s++; long v = 0; while(*s >= '0' && *s <= '9') v = v * 10 + (*s++ - '0'); *end = s; return neg ? -v : v; }
static void path(int i, char *p){ sprintf(p, "/Documents/fst/f%02d.bin", i); }
static int write_file(const char *p, const void *d, int n){
  HANDLE h = API(kernel32, CreateFileA)(p, 0x40000000u, 0, 0, 2, 0, 0); if(h == (HANDLE)~0ull) return 0;
  DWORD w = 0; int ok = !n || (API(kernel32, WriteFile)(h, d, (DWORD)n, &w, 0) && (int)w == n); API(kernel32, CloseHandle)(h); return ok;
}
static int read_file(const char *p, void *d, int max){                       /* bytes read, -1 if missing */
  HANDLE h = API(kernel32, CreateFileA)(p, 0x80000000u, 1, 0, 3, 0, 0); if(h == (HANDLE)~0ull) return -1;
  DWORD n = 0; API(kernel32, ReadFile)(h, d, (DWORD)max, &n, 0); API(kernel32, CloseHandle)(h); return (int)n;
}
int main(void){
  static int ver[NF]; int boot = 0, bad = 0, checked = 0; char p[64];
  API(kernel32, CreateDirectoryA)("/Documents/fst", 0);
  { char st[NF * 8 + 32]; int n = read_file("/Documents/fst/state.txt", st, sizeof st - 1);       /* "boot v0 v1 ... " (-1: no file) */
    if(n > 0){ st[n] = 0; char *q = st; boot = (int)strtol_(q, &q); for(int i = 0; i < NF; i++) ver[i] = (int)strtol_(q, &q); }
    else for(int i = 0; i < NF; i++) ver[i] = -1; }
  for(int i = 0; i < NF; i++){                                                 /* what the last boot left */
    path(i, p); int n = read_file(p, got, sizeof got);
    if(ver[i] < 0){ if(n >= 0){ printf("FAIL: f%02d should be deleted but has %d bytes\n", i, n); bad++; } continue; }
    int want = fsize(i, ver[i]); fill(i, ver[i], want); checked++;
    if(n != want){ printf("FAIL: f%02d version %d: %d bytes, expected %d\n", i, ver[i], n, want); bad++; continue; }
    if(memcmp(got, buf, (size_t)want)){ int k = 0; while(got[k] == buf[k]) k++; printf("FAIL: f%02d version %d: wrong byte at %d of %d\n", i, ver[i], k, want); bad++; }
  }
  rng = 0x9E3779B9u ^ (unsigned)boot * 2246822519u;
  int ops = 0;
  for(int step = 0; step < 60; step++){                                       /* this boot's changes */
    int i = (int)(rnd() % NF); path(i, p);
    if(ver[i] >= 0 && rnd() % 5 == 0){ if(API(kernel32, DeleteFileA)(p)) ver[i] = -1; else { printf("FAIL: cannot delete f%02d\n", i); bad++; } }
    else { int v = ver[i] < 0 ? boot * 100 + step : ver[i] + 1, n = fsize(i, v); fill(i, v, n);
      if(write_file(p, buf, n)) ver[i] = v; else { printf("FAIL: cannot write f%02d (%d bytes)\n", i, n); bad++; } }
    ops++;
  }
  { char st[NF * 12 + 32]; int k = sprintf(st, "%d ", boot + 1); for(int i = 0; i < NF; i++) k += sprintf(st + k, "%d ", ver[i]);
    if(!write_file("/Documents/fst/state.txt", st, k)){ printf("FAIL: cannot write the state\n"); bad++; } }
  if(bad) printf("fstest: boot %d: %d files checked, %d operations; %d FAILED\n", boot, checked, ops, bad);
  else printf("fstest: boot %d: %d files checked, %d operations; ALL TESTS PASSED\n", boot, checked, ops);
  return bad ? 1 : 0;
}
