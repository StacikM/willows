/* latencytest: how quickly Willows wakes threads - what media playback depends on (Firefox's decoder, state machine and audio
   sink hand work to each other through events and WaitOnAddress many times a second). Prints the time of Sleep(1), a 2 ms wait
   timeout, and thread-to-thread round trips (events, WaitOnAddress), alone and with a busy thread competing for the CPU.
   Usage: latencytest > /Documents/latency.txt */
#include <stdio.h>
#include "winui.h"
IMP(kernel32, HANDLE, CreateThread, (void*, unsigned long long, DWORD (WINAPI*)(void*), void*, DWORD, DWORD*))
IMP(kernel32, HANDLE, CreateEventA, (void*, BOOL, BOOL, const char*))
IMP(kernel32, BOOL, SetEvent, (HANDLE))
IMP(kernel32, DWORD, WaitForSingleObject, (HANDLE, DWORD))
IMP(kernel32, BOOL, QueryPerformanceCounter, (long long*))
IMP(kernel32, BOOL, QueryPerformanceFrequency, (long long*))
IMP(kernel32, BOOL, WaitOnAddress, (volatile void*, void*, unsigned long long, DWORD))
IMP(kernel32, void, WakeByAddressSingle, (void*))
static long long freq;
static long long now_us(void){ long long t; API(kernel32, QueryPerformanceCounter)(&t); return t * 1000000 / freq; }
static HANDLE ping, pong; static volatile int stop, word;
static DWORD WINAPI echo_events(void *a){ (void)a; while(!stop){ if(API(kernel32, WaitForSingleObject)(ping, 1000) == 0) API(kernel32, SetEvent)(pong); } return 0; }
static DWORD WINAPI echo_address(void *a){ (void)a;                    /* word: 1 = ping, 2 = pong */
  while(!stop){ int v = word; if(v != 1){ API(kernel32, WaitOnAddress)(&word, &v, 4, 1000); continue; } word = 2; API(kernel32, WakeByAddressSingle)((void*)&word); }
  return 0; }
static DWORD WINAPI spin(void *a){ (void)a; volatile unsigned long long x = 0; while(!stop) x++; return 0; }
static void rounds(const char *what, int addr){
  const int N = 200; long long worst = 0, t0 = now_us();
  for(int i = 0; i < N; i++){
    long long a = now_us();
    if(addr){ word = 1; API(kernel32, WakeByAddressSingle)((void*)&word); while(word != 2){ int v = word; if(v == 2) break; API(kernel32, WaitOnAddress)(&word, &v, 4, 1000); } }
    else { API(kernel32, SetEvent)(ping); API(kernel32, WaitForSingleObject)(pong, 1000); }
    long long d = now_us() - a; if(d > worst) worst = d;
  }
  printf("%-44s average %5lld us, worst %6lld us\n", what, (now_us() - t0) / N, worst);
}
/* latencytest load [SECONDS]: a browser playing a video on a slow PC, as far as the scheduler can tell - many threads that compute, and pairs
   that keep waking each other. The desktop must go on: the kernel log has a [stall] line for every second and more it stood still. */
static volatile unsigned long long turns[10], sums[40];
static DWORD WINAPI pair_a(void *a){ HANDLE *e = a; while(!stop){ API(kernel32, SetEvent)(e[0]); API(kernel32, WaitForSingleObject)(e[1], 1000); turns[(int)(long long)e[2]]++; } return 0; }
static DWORD WINAPI pair_b(void *a){ HANDLE *e = a; while(!stop) if(API(kernel32, WaitForSingleObject)(e[0], 1000) == 0) API(kernel32, SetEvent)(e[1]); return 0; }
static DWORD WINAPI compute(void *a){ volatile unsigned long long *s = a; while(!stop) (*s)++; return 0; }
static int load(int seconds){
  static HANDLE e[10][3];
  for(int i = 0; i < 10; i++){ e[i][0] = API(kernel32, CreateEventA)(0, 0, 0, 0); e[i][1] = API(kernel32, CreateEventA)(0, 0, 0, 0); e[i][2] = (HANDLE)(long long)i;
    API(kernel32, CreateThread)(0, 0, pair_a, e[i], 0, 0); API(kernel32, CreateThread)(0, 0, pair_b, e[i], 0, 0); }
  for(int i = 0; i < 40; i++) API(kernel32, CreateThread)(0, 0, compute, (void*)&sums[i], 0, 0);
  long long t0 = now_us(), last = t0, worst = 0;
  while(now_us() - t0 < seconds * 1000000ll){ API(kernel32, Sleep)(10); long long t = now_us(); if(t - last > worst) worst = t - last; last = t; }
  stop = 1; API(kernel32, Sleep)(300);
  unsigned long long all = 0, least = ~0ull, most = 0; for(int i = 0; i < 10; i++) all += turns[i]; for(int i = 0; i < 40; i++){ if(sums[i] < least) least = sums[i]; if(sums[i] > most) most = sums[i]; }
  printf("load: %d hand-offs a second, worst Sleep(10) %d ms, computing threads got between %d and %d %% of the most any got\n", (int)(all / (unsigned)seconds), (int)(worst / 1000), (int)(most ? least * 100 / most : 0), 100);
  printf("latencytest: done\n"); return 0;
}
/* latencytest programs: 40 programs at the same time, three times over (LibreWolf starts one for every site that is open) */
IMP(kernel32, HANDLE, CreateSemaphoreA, (void*, int, int, const char*))
IMP(kernel32, BOOL, ReleaseSemaphore, (HANDLE, int, int*))
IMP(kernel32, BOOL, ResetEvent, (HANDLE))
IMP(kernel32, BOOL, GetExitCodeProcess, (HANDLE, DWORD*))
static int programs(int child){
  HANDLE go = API(kernel32, CreateEventA)(0, 1, 0, "latencytest-go"), here = API(kernel32, CreateSemaphoreA)(0, 0, 100, "latencytest-here");
  if(child){ API(kernel32, ReleaseSemaphore)(here, 1, 0); return API(kernel32, WaitForSingleObject)(go, 30000) == 0 ? 7 : 1; }
  int bad = 0;
  for(int round = 0; round < 3; round++){
    HANDLE p[40]; int started = 0, together = 0, ended = 0; API(kernel32, ResetEvent)(go);
    for(int i = 0; i < 40; i++){ unsigned long long si[13] = {104}; PROCESS_INFORMATION pi; char cmd[] = "latencytest.exe child"; p[i] = 0;
      if(API(kernel32, CreateProcessA)(0, cmd, 0, 0, 0, 0, 0, 0, si, &pi)){ p[i] = *(HANDLE*)&pi; started++; } }
    while(together < started && API(kernel32, WaitForSingleObject)(here, 10000) == 0) together++;
    API(kernel32, SetEvent)(go);
    for(int i = 0; i < 40; i++){ DWORD code = 0; if(p[i] && API(kernel32, WaitForSingleObject)(p[i], 10000) == 0 && API(kernel32, GetExitCodeProcess)(p[i], &code) && code == 7) ended++; }
    if(started != 40 || together != 40 || ended != 40) bad = 1;
    printf("programs: %d started, %d ran at the same time, %d ended well\n", started, together, ended);
  }
  printf("programs: %s\n", bad ? "FAILED" : "ok"); return bad;
}
int main(int argc, char **argv){
  API(kernel32, QueryPerformanceFrequency)(&freq);
  if(argc > 1 && (argv[1][0] == 'p' || argv[1][0] == 'c')) return programs(argv[1][0] == 'c');
  if(argc > 1 && argv[1][0] == 'l') return load(argc > 2 ? argv[2][0] - '0' : 8);
  long long t0 = now_us(); for(int i = 0; i < 50; i++) API(kernel32, Sleep)(1);
  printf("%-44s average %5lld us\n", "Sleep(1)", (now_us() - t0) / 50);
  HANDLE never = API(kernel32, CreateEventA)(0, 0, 0, 0);
  t0 = now_us(); for(int i = 0; i < 50; i++) API(kernel32, WaitForSingleObject)(never, 2);
  printf("%-44s average %5lld us\n", "WaitForSingleObject timeout 2 ms", (now_us() - t0) / 50);
  ping = API(kernel32, CreateEventA)(0, 0, 0, 0); pong = API(kernel32, CreateEventA)(0, 0, 0, 0);
  API(kernel32, CreateThread)(0, 0, echo_events, 0, 0, 0); API(kernel32, CreateThread)(0, 0, echo_address, 0, 0, 0);
  API(kernel32, Sleep)(50);
  rounds("event round trip (2 threads)", 0);
  rounds("WaitOnAddress round trip (2 threads)", 1);
  API(kernel32, CreateThread)(0, 0, spin, 0, 0, 0); API(kernel32, Sleep)(50);
  rounds("event round trip, one busy thread", 0);
  rounds("WaitOnAddress round trip, one busy thread", 1);
  API(kernel32, CreateThread)(0, 0, spin, 0, 0, 0); API(kernel32, CreateThread)(0, 0, spin, 0, 0, 0); API(kernel32, Sleep)(50);
  rounds("event round trip, three busy threads", 0);
  rounds("WaitOnAddress round trip, three busy threads", 1);
  stop = 1; API(kernel32, Sleep)(100);
  printf("latencytest: done\n");
  return 0;
}
