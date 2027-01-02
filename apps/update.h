#pragma once
/* Updating Willows from the internet, for Settings > Updates and "update" in the Terminal. It looks only when somebody asks. The kernel checks that
   the update is genuine and writes it (src/update.c, src/install.c); this downloads and unpacks it. Runs in a thread of its own (up_start). */
#ifdef WEB_IMAGE_H                              /* (Settings reads pictures with a decoder of its own, whose names are the same) */
#define inf unz_inf
#define huff unz_huff
#define inf_bits unz_bits
#define inf_codes unz_codes
#define inflate_raw unz_inflate
#include "unzip.h"
#undef inf
#undef huff
#undef inf_bits
#undef inf_codes
#undef inflate_raw
#define UP_INFLATE unz_inflate
#else
#include "unzip.h"
#define UP_INFLATE inflate_raw
#endif
IMP(kernel32, HANDLE, CreateThread, (void*, unsigned long long, DWORD (WINAPI*)(void*), void*, DWORD, DWORD*))
IMP(kernel32, int, WillowsInstallStep, (char*, int))
IMP(kernel32, int, WillowsInstallError, (char*, int))
#define UP_URL "https://github.com/StacikM/willows/releases/latest/download/"
struct update_info { unsigned long long built; unsigned packed, raw; char version[64], notes[2000]; };       /* (the same in src/kernel.h) */
enum { UP_IDLE, UP_CHECKING, UP_NONE, UP_NEWER, UP_WORKING, UP_DONE, UP_FAILED };
static struct { volatile int state, percent; const char *url; const char *step; char why[240]; struct update_info info; unsigned char *head; DWORD headn; } up = { .url = UP_URL };
static const char *const up_steps[] = { /* lang: update steps */ "Downloading...", "Unpacking...", "Installing: do not turn the PC off", "The PC is not connected to the internet, or the server does not answer.", "There are no updates online yet.",
  "What the server sent is not a genuine update.", "The download stopped early. Nothing was changed.", "There is not enough memory. Close some programs first.", "The update was damaged on the way. Nothing was changed." /* lang: end */ };
static int up_fail(const char *s){ snprintf(up.why, sizeof up.why, "%s", s); up.state = UP_FAILED; return 0; }
static unsigned char *up_get(const char *name, DWORD max, DWORD exact, DWORD *got){      /* a file from the server into memory; exact: how long it must be, 0 = up to max */
  char u[400]; snprintf(u, sizeof u, "%s%s", up.url, name); static HANDLE net; if(!net) net = API(wininet, InternetOpenA)("Willows", 0, 0, 0, 0);
  HANDLE h = API(wininet, InternetOpenUrlA)(net, u, 0, 0, 0, 0); if(!h){ up_fail(up_steps[3]); return 0; }
  DWORD st = 0, l = 4, n = 0, k; API(wininet, HttpQueryInfoA)(h, 19 | 0x20000000, &st, &l, 0); unsigned char *b = 0;
  if(st != 200) up_fail(st == 404 ? up_steps[4] : up_steps[3]);
  else if(!(b = malloc(max))) up_fail(up_steps[7]);
  else { while(n < max && API(wininet, InternetReadFile)(h, b + n, max - n > 65536 ? 65536 : max - n, &k) && k){ n += k; if(exact) up.percent = (int)((unsigned long long)n * 60 / exact); }
    if(exact && n != exact){ free(b); b = 0; up_fail(up_steps[6]); } }
  API(wininet, InternetCloseHandle)(h); *got = n; return b;
}
static int up_check(void){                                          /* 1: there is a newer one (up.info) */
  up.state = UP_CHECKING; free(up.head); up.head = up_get("willows-latest.bin", 65536, 0, &up.headn); if(!up.head) return 0;
  int r = API(kernel32, WillowsUpdateInfo)(up.head, up.headn, &up.info); if(r < 0) return up_fail(up_steps[5]);
  up.state = r ? UP_NEWER : UP_NONE; return r;
}
static int up_install(void){                                        /* 1: the new version starts with the next restart */
  up.percent = 0; up.step = up_steps[0]; up.state = UP_WORKING; DWORD n; unsigned char *z = 0, *raw = 0;
  if(!up.info.packed || up.info.packed > 200u << 20 || up.info.raw > 64u << 20) return up_fail(up_steps[5]);
  if(!(z = up_get("willows-update.z", up.info.packed, up.info.packed, &n))) return 0;
  up.step = up_steps[1]; raw = malloc(up.info.raw); if(!raw){ free(z); return up_fail(up_steps[7]); }
  long r = UP_INFLATE(z, n, raw, up.info.raw); free(z); if(r != (long)up.info.raw){ free(raw); return up_fail(up_steps[8]); }
  up.step = up_steps[2]; up.percent = 65; char t[100]; int p = -1;
  if(API(kernel32, WillowsUpdateStart)(up.head, up.headn, raw)) while((p = API(kernel32, WillowsInstallStep)(t, sizeof t)) >= 0 && p < 100){ up.percent = 65 + p * 35 / 100; API(kernel32, Sleep)(1); }
  free(raw); if(p < 0){ API(kernel32, WillowsInstallError)(up.why, sizeof up.why); up.state = UP_FAILED; return 0; }
  up.percent = 100; up.state = UP_DONE; return 1;
}
static DWORD WINAPI up_thread(void *install){ if(install) up_install(); else up_check(); return 0; }
static void up_start(int install){
  if(up.state == UP_CHECKING || up.state == UP_WORKING) return; up.state = install ? UP_WORKING : UP_CHECKING; up.percent = 0; up.step = up_steps[0];
  if(!API(kernel32, CreateThread)(0, 0x100000, up_thread, install ? (void *)1 : 0, 0x10000, 0)) up_fail(up_steps[7]);
}
