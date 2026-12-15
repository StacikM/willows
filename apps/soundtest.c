/* soundtest: plays a tone through waveOut the way programs do (22050 Hz mono 8-bit, four buffers, an event callback) and checks that
   every buffer comes back done and the position counts the samples. Prints PASS/FAIL lines; the tone itself is checked from QEMU's
   recording (tools/dev/wavcheck.py: 550 Hz, about 2 s). Usage: soundtest > /Documents/sound.txt */
#include <stdio.h>
#include <string.h>
#include "winui.h"
typedef struct { unsigned short tag, ch; unsigned rate, avg; unsigned short align, bits, cb; } WAVEFORMATEX;
typedef struct { char *data; unsigned len, rec; unsigned long long user; unsigned flags, loops; void *next; unsigned long long res; } WAVEHDR;
IMP(winmm, unsigned, waveOutGetNumDevs, (void))
IMP(winmm, unsigned, waveOutOpen, (HANDLE*, unsigned, const WAVEFORMATEX*, unsigned long long, unsigned long long, unsigned))
IMP(winmm, unsigned, waveOutPrepareHeader, (HANDLE, WAVEHDR*, unsigned))
IMP(winmm, unsigned, waveOutUnprepareHeader, (HANDLE, WAVEHDR*, unsigned))
IMP(winmm, unsigned, waveOutWrite, (HANDLE, WAVEHDR*, unsigned))
IMP(winmm, unsigned, waveOutGetPosition, (HANDLE, unsigned*, unsigned))
IMP(winmm, unsigned, waveOutClose, (HANDLE))
IMP(kernel32, HANDLE, CreateEventA, (void*, BOOL, BOOL, const char*))
IMP(kernel32, DWORD, WaitForSingleObject, (HANDLE, DWORD))
static int fails;
static void check(int ok, const char *what){ printf("%s  %s\n", ok ? "PASS" : "FAIL", what); if(!ok) fails++; }
static const signed char sine[40] = {0,20,39,57,73,87,99,108,114,117,118,117,114,108,99,87,73,57,39,20,0,-20,-39,-57,-73,-87,-99,-108,-114,-117,-118,-117,-114,-108,-99,-87,-73,-57,-39,-20};
int main(void){
  check(API(winmm, waveOutGetNumDevs)() >= 1, "a wave output device");
  WAVEFORMATEX f = {1, 1, 22050, 22050, 1, 8, 0};
  HANDLE ev = API(kernel32, CreateEventA)(0, 0, 0, 0), h = 0;
  unsigned r = API(winmm, waveOutOpen)(&h, 0xFFFFFFFFu, &f, (unsigned long long)ev, 0, 0x50000);   /* CALLBACK_EVENT */
  check(r == 0 && h, "waveOutOpen 22050 Hz mono 8-bit");
  if(r) return 1;
  API(kernel32, WaitForSingleObject)(ev, 1000);                       /* WOM_OPEN */
  static char buf[4][11025]; WAVEHDR hd[4];                          /* 4 x 0.5 s of 551.25 Hz (40 samples per period) */
  for(int b = 0; b < 4; b++){ for(int i = 0; i < 11025; i++) buf[b][i] = (char)(128 + sine[i % 40]);
    memset(&hd[b], 0, sizeof hd[b]); hd[b].data = buf[b]; hd[b].len = 11025;
    API(winmm, waveOutPrepareHeader)(h, &hd[b], sizeof hd[b]); API(winmm, waveOutWrite)(h, &hd[b], sizeof hd[b]); }
  int done = 0; unsigned long long t0 = API(kernel32, GetTickCount64)();
  while(done < 4 && API(kernel32, GetTickCount64)() - t0 < 6000){
    API(kernel32, WaitForSingleObject)(ev, 500);
    done = 0; for(int b = 0; b < 4; b++) if(hd[b].flags & 1) done++;
  }
  unsigned ms = (unsigned)(API(kernel32, GetTickCount64)() - t0);
  check(done == 4, "all four buffers come back done");
  check(ms >= 1800 && ms <= 3000, "in about two seconds (the length of the sound)");
  unsigned mt[3] = {2, 0, 0}; API(winmm, waveOutGetPosition)(h, mt, 12);  /* TIME_SAMPLES */
  check(mt[0] == 2 && mt[1] >= 44000 && mt[1] <= 44100, "the position counts 44100 samples");
  for(int b = 0; b < 4; b++) API(winmm, waveOutUnprepareHeader)(h, &hd[b], sizeof hd[b]);
  check(API(winmm, waveOutClose)(h) == 0, "waveOutClose");
  printf("soundtest: played in %u ms, position %u samples; %s\n", ms, mt[1], fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED");
  return fails;
}
