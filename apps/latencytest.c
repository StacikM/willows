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
int main(void){
  API(kernel32, QueryPerformanceFrequency)(&freq);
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
