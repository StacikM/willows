/* smptest: programs on several CPU cores at once - what can go wrong when threads really run at the same time. It checks that threads that
   compute get faster with more cores, locks and atomic operations, memory that is freed and mapped again while other cores use it, threads that
   are started, suspended and ended while they run elsewhere, exceptions, and programs that end or are killed in the middle of all that.
   It works with one core as well. Usage: smptest > /Documents/smptest.txt */
#include <stdio.h>
#include <string.h>
#include "winui.h"
typedef unsigned long long U64;
typedef DWORD (WINAPI *THREADFN)(void*);
IMP(kernel32, HANDLE, CreateThread, (void*, U64, THREADFN, void*, DWORD, DWORD*))
IMP(kernel32, DWORD, WaitForSingleObject, (HANDLE, DWORD))
IMP(kernel32, DWORD, SuspendThread, (HANDLE))
IMP(kernel32, DWORD, ResumeThread, (HANDLE))
IMP(kernel32, BOOL, TerminateThread, (HANDLE, DWORD))
IMP(kernel32, DWORD, GetCurrentProcessorNumber, (void))
IMP(kernel32, void, GetSystemInfo, (void*))
IMP(kernel32, BOOL, QueryPerformanceCounter, (long long*))
IMP(kernel32, BOOL, QueryPerformanceFrequency, (long long*))
IMP(kernel32, void, InitializeCriticalSection, (void*))
IMP(kernel32, void, EnterCriticalSection, (void*))
IMP(kernel32, void, LeaveCriticalSection, (void*))
IMP(kernel32, void*, VirtualAlloc, (void*, U64, DWORD, DWORD))
IMP(kernel32, BOOL, VirtualFree, (void*, U64, DWORD))
IMP(kernel32, HANDLE, GetProcessHeap, (void))
IMP(kernel32, void*, HeapAlloc, (HANDLE, DWORD, U64))
IMP(kernel32, BOOL, HeapFree, (HANDLE, DWORD, void*))
IMP(kernel32, BOOL, GetExitCodeProcess, (HANDLE, DWORD*))
IMP(kernel32, void*, AddVectoredExceptionHandler, (DWORD, void*))
#define MAXT 32
static int total, good, ncores;
static void check(const char *what, int ok){ total++; good += ok != 0; printf("%s  %s\n", ok ? "PASS" : "FAIL", what); }
static int now_ms(void){ static long long f; long long t; if(!f) API(kernel32, QueryPerformanceFrequency)(&f); API(kernel32, QueryPerformanceCounter)(&t); return (int)(t * 1000 / f); }
static HANDLE start(THREADFN f, void *a){ return API(kernel32, CreateThread)(0, 0, f, a, 0, 0); }
static int join(HANDLE *h, int n){ int ok = 1; for(int i = 0; i < n; i++){ if(!h[i] || API(kernel32, WaitForSingleObject)(h[i], 20000)) ok = 0; API(kernel32, CloseHandle)(h[i]); } return ok; }
static int run(THREADFN f, int n){ HANDLE h[MAXT]; for(int i = 0; i < n; i++) h[i] = start(f, (void*)(U64)i); return join(h, n); }

static volatile U64 used;                                              /* the cores that did some of the work */
static DWORD WINAPI work(void *a){ (void)a; volatile U64 x = 0; for(int i = 0; i < 600000000; i++){ x += i; if(i % 10000000 == 0) __sync_fetch_and_or(&used, 1ull << API(kernel32, GetCurrentProcessorNumber)()); } return 0; }

static volatile long atomic, bad; static long plain; static U64 cs[8];
static DWORD WINAPI count(void *a){ (void)a;
  for(int i = 0; i < 20000; i++){ __sync_fetch_and_add(&atomic, 1); API(kernel32, EnterCriticalSection)(cs); plain++; API(kernel32, LeaveCriticalSection)(cs); } return 0; }

/* slim locks: one writer at a time, no reader meanwhile; and two threads that hand a number back and forth through a condition variable */
IMP(kernel32, void, AcquireSRWLockExclusive, (void*))
IMP(kernel32, void, ReleaseSRWLockExclusive, (void*))
IMP(kernel32, void, AcquireSRWLockShared, (void*))
IMP(kernel32, void, ReleaseSRWLockShared, (void*))
IMP(kernel32, unsigned char, TryAcquireSRWLockExclusive, (void*))
IMP(kernel32, BOOL, SleepConditionVariableSRW, (void*, void*, DWORD, DWORD))
IMP(kernel32, void, WakeAllConditionVariable, (void*))
IMP(kernel32, BOOL, SwitchToThread, (void))
static void *srw, *cv; static volatile long pair_a, pair_b, hand;
static DWORD WINAPI slim(void *a){
  for(int i = 0; i < 20000; i++){
    if((i + (int)(U64)a) % 4 == 0){ API(kernel32, AcquireSRWLockShared)(&srw); if(pair_a != pair_b) __sync_fetch_and_add(&bad, 1); API(kernel32, ReleaseSRWLockShared)(&srw); }
    else { if(i % 8 || !API(kernel32, TryAcquireSRWLockExclusive)(&srw)) API(kernel32, AcquireSRWLockExclusive)(&srw); pair_a++; if(i % 64 == 1) API(kernel32, SwitchToThread)(); pair_b++; API(kernel32, ReleaseSRWLockExclusive)(&srw); } }
  return 0; }
static DWORD WINAPI pingpong(void *a){ long me = (long)(U64)a;
  for(int i = 0; i < 2000; i++){ API(kernel32, AcquireSRWLockExclusive)(&srw); while(hand % 2 != me) if(!API(kernel32, SleepConditionVariableSRW)(&cv, &srw, 5000, 0)){ __sync_fetch_and_add(&bad, 1); break; }
    hand++; API(kernel32, ReleaseSRWLockExclusive)(&srw); API(kernel32, WakeAllConditionVariable)(&cv); } return 0; }

static DWORD WINAPI memory(void *a){                                  /* every thread its own memory, all of them at the same time */
  U64 me = (U64)a + 1;
  for(int r = 0; r < 300; r++){
    int n = 1 + (r * 7 + (int)me) % 40; U64 *p = API(kernel32, VirtualAlloc)(0, (U64)n * 4096, 0x3000, 4), *q = API(kernel32, HeapAlloc)(API(kernel32, GetProcessHeap)(), 0, 100 + r);
    if(!p || !q){ __sync_fetch_and_add(&bad, 1); continue; }
    for(int i = 0; i < n * 512; i += 64){ if(p[i]) __sync_fetch_and_add(&bad, 1); p[i] = me << 32 | (U64)i; }
    memset(q, (int)me, 100 + r);
    for(int i = 0; i < n * 512; i += 64) if(p[i] != (me << 32 | (U64)i)) __sync_fetch_and_add(&bad, 1);
    for(int i = 0; i < 100 + r; i++) if(((unsigned char*)q)[i] != me) __sync_fetch_and_add(&bad, 1);
    API(kernel32, VirtualFree)(p, 0, 0x8000); API(kernel32, HeapFree)(API(kernel32, GetProcessHeap)(), 0, q);
  }
  return 0;
}

/* one address, again and again with another page behind it: a core that remembers the old page reads the old number */
#define SPOT ((volatile U64*)0x2000000000ull)
static volatile long turn, seen;
static DWORD WINAPI reader(void *a){ (void)a;
  for(long last = 0;;){ long t = turn; if(t < 0) return 0; if(t == last){ __asm__ volatile("pause"); continue; }
    if(*SPOT != (U64)t) __sync_fetch_and_add(&bad, 1); last = t; __sync_fetch_and_add(&seen, 1); } }
static int remap(int readers){
  HANDLE h[MAXT]; void *keep[2] = {0, 0}; int ok = 1; turn = 0; for(int i = 0; i < readers; i++) h[i] = start(reader, 0);
  for(int r = 1; r <= 1500 && ok; r++){
    if(API(kernel32, VirtualAlloc)((void*)SPOT, 4096, 0x3000, 4) != (void*)SPOT){ ok = 0; break; }
    *SPOT = (U64)r; seen = 0; __sync_synchronize(); turn = r; int t0 = now_ms();
    while(seen < readers){ __asm__ volatile("pause"); if(now_ms() - t0 > 10000){ ok = 0; break; } }
    API(kernel32, VirtualFree)((void*)SPOT, 0, 0x8000);
    if(keep[r & 1]) API(kernel32, VirtualFree)(keep[r & 1], 0, 0x8000);
    keep[r & 1] = API(kernel32, VirtualAlloc)(0, 4096, 0x3000, 4); *(U64*)keep[r & 1] = 0xDEAD;     /* takes the page that was just freed */
  }
  turn = -1; return join(h, readers) && ok;
}

static int deep(int n){ volatile char big[3000]; big[0] = (char)n; big[2999] = 1; return n ? deep(n - 1) + big[2999] : 0; }
static DWORD WINAPI shortlived(void *a){ (void)a; if(deep(60) == 60) __sync_fetch_and_add(&atomic, 1); return 0; }       /* the stack grows by page faults */

static volatile U64 beat;
static DWORD WINAPI beater(void *a){ (void)a; for(;;) beat++; }
static int suspend(void){
  HANDLE h = start(beater, 0); int ok = 1; U64 b = beat; for(int i = 0; i < 1000 && beat == b; i++) API(kernel32, Sleep)(1);
  for(int r = 0; r < 60; r++){
    API(kernel32, SuspendThread)(h); U64 x = beat; for(volatile int i = 0; i < 200000; i++); if(beat != x) ok = 0; if(r % 8 == 0){ API(kernel32, Sleep)(3); if(beat != x) ok = 0; }
    API(kernel32, ResumeThread)(h); int t0 = now_ms(); while(beat == x){ API(kernel32, Sleep)(0); if(now_ms() - t0 > 3000){ ok = 0; break; } }
  }
  API(kernel32, TerminateThread)(h, 5); U64 x = beat; for(volatile int i = 0; i < 2000000; i++); if(beat != x) ok = 0;
  if(API(kernel32, WaitForSingleObject)(h, 1000)) ok = 0; API(kernel32, CloseHandle)(h); return ok;
}
static DWORD WINAPI allocator(void *a){ (void)a; for(;;){ void *p = API(kernel32, VirtualAlloc)(0, 65536, 0x3000, 4); if(p){ *(char*)p = 1; API(kernel32, VirtualFree)(p, 0, 0x8000); } } }
static int terminate(void){
  for(int r = 0; r < 15; r++){ HANDLE h[8]; for(int i = 0; i < 8; i++) h[i] = start(i & 1 ? allocator : beater, 0);
    API(kernel32, Sleep)(5); for(int i = 0; i < 8; i++) API(kernel32, TerminateThread)(h[i], 5); if(!join(h, 8)) return 0; }
  return 1;
}

static long WINAPI on_exception(U64 *p){                              /* EXCEPTION_POINTERS: skip ud2 */
  if(*(DWORD*)p[0] != 0xC000001D) return 0; *(U64*)(p[1] + 0xF8) += 2; __sync_fetch_and_add(&atomic, 1); return -1; }
static DWORD WINAPI faulter(void *a){ U64 v = (U64)a * 1000 + 7, w; for(int i = 0; i < 500; i++){ __asm__ volatile("mov %1, %0\n\t ud2" : "=&r"(w) : "r"(v) : "cc", "memory"); if(w != v) __sync_fetch_and_add(&bad, 1); } return 0; }

/* children: threads that are busy in every way, while the program ends (7) or is killed (9) */
static int child(int how){
  for(int i = 0; i < 8; i++) start(i % 3 == 0 ? beater : i % 3 == 1 ? allocator : memory, (void*)(U64)i);
  API(kernel32, Sleep)(how == 'e' ? 15 : 60000); API(kernel32, ExitProcess)(7); return 0; }
static int children(int how){
  int ok = 1;
  for(int r = 0; r < 12; r++){
    U64 si[13] = {104}; PROCESS_INFORMATION pi; char cmd[] = "smptest.exe ?"; cmd[12] = (char)how; DWORD code = 0;
    if(!API(kernel32, CreateProcessA)(0, cmd, 0, 0, 0, 0, 0, 0, si, &pi)) return 0; HANDLE p = *(HANDLE*)&pi;
    if(how == 'k'){ API(kernel32, Sleep)(15 + r); API(kernel32, TerminateProcess)(p, 9); }
    if(API(kernel32, WaitForSingleObject)(p, 10000) || !API(kernel32, GetExitCodeProcess)(p, &code) || code != (how == 'k' ? 9u : 7u)) ok = 0;
  }
  return ok;
}

int main(int argc, char **argv){
  if(argc > 1) return child(argv[1][0]);
  U64 si[8] = {0}; API(kernel32, GetSystemInfo)(si); ncores = (int)((DWORD*)si)[8]; int n = ncores > 8 ? 8 : ncores, many = n < 2 ? 4 : n * 2;
  int one = 1 << 30, all = 1 << 30;                                     /* the best of three: in a virtual machine the real PC may be busy with something else */
  for(int r = 0; r < 3; r++){ int t0 = now_ms(); run(work, 1); int t1 = now_ms(); run(work, n); int t2 = now_ms(); if(t1 - t0 < one) one = t1 - t0; if(t2 - t1 < all) all = t2 - t1; }
  if(all < 1) all = 1;
  int gain = one * n * 10 / all, cores = 0; for(U64 u = used; u; u &= u - 1) cores++;
  printf("%d cores: the work of one thread takes %d ms, that of %d threads %d ms: %d.%d times as fast\n", ncores, one, n, all, gain / 10, gain % 10);
  /* how much faster depends on what else the real PC does (8 threads, alone on 8 real cores: 7 times); hardly faster at all is Willows' fault */
  check("threads that compute run on all cores", cores >= n && (n < 2 || (gain >= n * 3 && gain >= 12)));
  API(kernel32, InitializeCriticalSection)(cs); int ok = run(count, many);
  check("atomic operations and a critical section count right", ok && atomic == many * 20000 && plain == many * 20000);
  int t0 = now_ms(); ok = run(slim, many); int t1 = now_ms(); check("slim locks: one writer or many readers", ok && !bad && !srw && pair_a == many * 15000 && pair_b == pair_a);
  ok = run(pingpong, 2); int t2 = now_ms(); check("two threads taking turns with a condition variable", ok && !bad && hand == 4000 && !srw); printf("  (slim locks %d ms, taking turns %d ms)\n", t1 - t0, t2 - t1);
  bad = 0; ok = run(memory, many); check("memory of its own for every thread", ok && !bad);
  bad = 0; ok = remap(n > 1 ? n - 1 : 1); check("an address with a new page behind it, seen by every core", ok && !bad);
  atomic = 0; ok = 1; for(int r = 0; r < 20; r++) ok &= run(shortlived, 16); check("320 short threads whose stacks grow", ok && atomic == 320);
  check("a suspended thread stands still, a resumed one goes on", suspend());
  check("ending threads that are running", terminate());
  bad = atomic = 0; API(kernel32, AddVectoredExceptionHandler)(1, (void*)on_exception); ok = run(faulter, many); check("exceptions in all threads at once", ok && !bad && atomic == many * 500);
  check("programs that end while their threads are busy", children('e'));
  check("programs that are killed while their threads are busy", children('k'));
  printf("%s: %d of %d checks passed\n", good == total ? "ALL TESTS PASSED" : "SOME TESTS FAILED", good, total); return good != total;
}
