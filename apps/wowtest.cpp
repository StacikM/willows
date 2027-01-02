// wowtest: a 32-bit (i686) program, built with MinGW-w64, that checks how Willows runs those: every kind of argument, structures whose 32-bit
// layout differs, functions of the program that Windows calls, windows, threads, locks, a 32-bit DLL, and exceptions. PASS/FAIL lines and a summary.
#define _WIN32_WINNT 0x0A00
#include <winsock2.h>
#include <windows.h>
#include <commctrl.h>
#include <tlhelp32.h>
#include <mmsystem.h>
#include <objbase.h>
#include <io.h>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <csetjmp>
#include <ctime>
#include <stdexcept>
#include <string>
static int fails, total;
static void check(const char *what, bool ok){ total++; if(!ok) fails++; std::printf("%s  %s\n", ok ? "PASS" : "FAIL", what); std::fflush(stdout); }

static int cmp_calls;
static int __cdecl cmp(const void *a, const void *b){ cmp_calls++; return *(const int *)a - *(const int *)b; }

// ---- windows ----
static bool hooked, got_create, got_param, got_pos, got_draw, got_copy, got_timer; static int subclassed; static WNDPROC old_proc;
static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l){
  switch(m){
    case WM_CREATE: { auto c = (CREATESTRUCTA *)l; got_create = c->cx == 320 && c->cy == 200 && !std::strcmp(c->lpszName, "wow window"); got_param = c->lpCreateParams == (void *)0x1234567; return 0; }
    case WM_WINDOWPOSCHANGED: { auto p = (WINDOWPOS *)l; if(p->hwnd == h) got_pos = true; break; }
    case WM_COPYDATA: { auto c = (COPYDATASTRUCT *)l; got_copy = c->dwData == 77 && c->cbData == 6 && !std::strcmp((char *)c->lpData, "hello"); return 5; }
    case WM_DRAWITEM: { auto d = (DRAWITEMSTRUCT *)l; got_draw = d->CtlType == ODT_BUTTON && d->CtlID == 9 && d->itemData == 0xABCD && d->rcItem.right == 40; return 1; }
    case WM_MEASUREITEM: ((MEASUREITEMSTRUCT *)l)->itemHeight = 33; return 1;
    case WM_DESTROY: PostQuitMessage(7); return 0;
  }
  return DefWindowProcA(h, m, w, l);
}
static LRESULT CALLBACK sub(HWND h, UINT m, WPARAM w, LPARAM l){ if(m == WM_USER + 1){ subclassed++; return (LRESULT)-2; } return CallWindowProcA(old_proc, h, m, w, l); }
static void CALLBACK timer(HWND, UINT, UINT_PTR id, DWORD){ got_timer = id != 0; }
static INT_PTR CALLBACK dlg(HWND h, UINT m, WPARAM w, LPARAM l){
  if(m == WM_INITDIALOG){ SetDlgItemInt(h, 100, (UINT)l, FALSE); PostMessageA(h, WM_COMMAND, IDOK, 0); return TRUE; }
  if(m == WM_COMMAND && w == IDOK){ BOOL ok; EndDialog(h, (INT_PTR)GetDlgItemInt(h, 100, &ok, FALSE) + 1); return TRUE; }
  return FALSE;
}
static void windows_(){
  WNDCLASSEXA c = {}; c.cbSize = sizeof c; c.lpfnWndProc = proc; c.hInstance = GetModuleHandleA(nullptr); c.lpszClassName = "wowclass"; c.hCursor = LoadCursorA(nullptr, IDC_ARROW); c.cbWndExtra = 8;
  check("RegisterClassEx", RegisterClassExA(&c) != 0);
  WNDCLASSEXA i = {}; i.cbSize = sizeof i; check("GetClassInfoEx gives the program's own function back", GetClassInfoExA(c.hInstance, "wowclass", &i) && i.lpfnWndProc == proc && i.cbWndExtra == 8);
  HWND h = CreateWindowExA(0, "wowclass", "wow window", WS_OVERLAPPEDWINDOW, 50, 60, 320, 200, nullptr, nullptr, c.hInstance, (void *)0x1234567);
  check("CreateWindowEx, WM_CREATE with its structure", h && got_create && got_param);
  { DWORD pid = 0, tid = GetWindowThreadProcessId(h, &pid); check("a window knows its thread and process", tid == GetCurrentThreadId() && pid == GetCurrentProcessId() && !GetWindowThreadProcessId((HWND)(ULONG_PTR)0x7777777, &pid)); }
  if(!h) return;
  struct H { static LRESULT CALLBACK seen(int code, WPARAM w, LPARAM l){ auto c = (CWPSTRUCT *)l; if(code == HC_ACTION && c->message == WM_WINDOWPOSCHANGED){ auto p = (WINDOWPOS *)c->lParam; hooked = p->hwnd == c->hwnd && p->cx == 330 && p->cy == 210 && !(p->flags & SWP_NOSIZE) && !got_pos; } return CallNextHookEx(nullptr, code, w, l); } };
  HHOOK hk = SetWindowsHookExA(WH_CALLWNDPROC, H::seen, nullptr, GetCurrentThreadId());
  SetWindowPos(h, nullptr, 70, 80, 330, 210, SWP_NOZORDER | SWP_SHOWWINDOW); check("WM_WINDOWPOSCHANGED", got_pos);
  check("SetWindowsHookEx: the hook sees it first, with its structures", hk && hooked && UnhookWindowsHookEx(hk));
  char data[6] = "hello"; COPYDATASTRUCT cd = {77, 6, data}; check("WM_COPYDATA through SendMessage", SendMessageA(h, WM_COPYDATA, 0, (LPARAM)&cd) == 5 && got_copy);
  DRAWITEMSTRUCT d = {}; d.CtlType = ODT_BUTTON; d.CtlID = 9; d.itemData = 0xABCD; d.rcItem.right = 40; SendMessageA(h, WM_DRAWITEM, 9, (LPARAM)&d); check("WM_DRAWITEM", got_draw);
  MEASUREITEMSTRUCT ms = {}; SendMessageA(h, WM_MEASUREITEM, 0, (LPARAM)&ms); check("WM_MEASUREITEM: the answer comes back", ms.itemHeight == 33);
  old_proc = (WNDPROC)SetWindowLongA(h, GWL_WNDPROC, (LONG)sub); check("SetWindowLong(GWL_WNDPROC) gives the old function", old_proc == proc && (WNDPROC)GetWindowLongA(h, GWL_WNDPROC) == sub);
  check("the new window procedure is called, negative results survive", SendMessageA(h, WM_USER + 1, 0, 0) == -2 && subclassed == 1);
  SetWindowLongA(h, 4, 0x55667788); SetWindowLongA(h, GWL_USERDATA, -5); check("window words", GetWindowLongA(h, 4) == 0x55667788 && GetWindowLongA(h, GWL_USERDATA) == -5);
  HWND b = CreateWindowExA(0, "BUTTON", "ok", WS_CHILD | WS_VISIBLE, 5, 5, 60, 20, h, (HMENU)3, c.hInstance, nullptr); WNDPROC bp = (WNDPROC)GetWindowLongA(b, GWL_WNDPROC);
  char t[16] = ""; if(bp) CallWindowProcA(bp, b, WM_GETTEXT, 16, (LPARAM)t); check("a built-in control's own procedure can be called", !std::strcmp(t, "ok"));
  PAINTSTRUCT ps = {}; ShowWindow(h, SW_SHOW); HDC dc = BeginPaint(h, &ps); check("BeginPaint", dc && ps.hdc == dc && ps.rcPaint.right > 100); EndPaint(h, &ps);
  HDC mem = CreateCompatibleDC(nullptr); BITMAPINFO bi = {}; bi.bmiHeader.biSize = sizeof bi.bmiHeader; bi.bmiHeader.biWidth = 8; bi.bmiHeader.biHeight = -8; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
  DWORD *px = nullptr; HBITMAP bm = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, (void **)&px, nullptr, 0); SelectObject(mem, bm); SetPixel(mem, 1, 0, RGB(1, 2, 3)); GdiFlush();
  BITMAP bo = {}; int n = GetObjectA(bm, sizeof bo, &bo); check("CreateDIBSection, GetObject(BITMAP)", px && (px[1] & 0xFFFFFF) == 0x010203 && n == sizeof bo && bo.bmWidth == 8 && bo.bmBits == px); DeleteDC(mem); DeleteObject(bm);
  SetTimer(h, 5, 20, timer); DWORD t0 = GetTickCount(); MSG m; while(!got_timer && GetTickCount() - t0 < 3000){ if(PeekMessageA(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageA(&m); else Sleep(5); } check("SetTimer with a function", got_timer); KillTimer(h, 5);
  struct { DLGTEMPLATE t; WORD menu, cls, title; DLGITEMTEMPLATE i; WORD c[2], text, extra; } __attribute__((packed, aligned(4))) dt = {}; dt.t.style = WS_POPUP | WS_CAPTION; dt.t.cdit = 1; dt.t.cx = 80; dt.t.cy = 40; dt.i.style = WS_CHILD | WS_VISIBLE; dt.i.id = 100; dt.i.cx = 40; dt.i.cy = 12; dt.c[0] = 0xFFFF; dt.c[1] = 0x81;
  check("DialogBoxIndirectParam: a dialog procedure and its result", DialogBoxIndirectParamA(c.hInstance, &dt.t, h, dlg, 41) == 42);
  PostMessageA(h, WM_USER + 1, 0, 0); DestroyWindow(h); int left = 0; while(GetMessageA(&m, nullptr, 0, 0) > 0 && left < 100){ DispatchMessageA(&m); left++; } check("GetMessage until WM_QUIT", m.message == WM_QUIT && m.wParam == 7);
}

// ---- threads and locks ----
static CRITICAL_SECTION cs; static SRWLOCK srw = SRWLOCK_INIT; static CONDITION_VARIABLE cv = CONDITION_VARIABLE_INIT; static volatile LONG sum, ready; static DWORD tls; static int in_order = 0;
static DWORD WINAPI worker(void *p){
  TlsSetValue(tls, p); for(int i = 0; i < 2000; i++){ EnterCriticalSection(&cs); LONG v = sum; if(!(i & 255)) SwitchToThread(); sum = v + 1; LeaveCriticalSection(&cs); }
  AcquireSRWLockExclusive(&srw); ready = ready + 1; ReleaseSRWLockExclusive(&srw); WakeAllConditionVariable(&cv); return TlsGetValue(tls) == p ? 100 + (DWORD)(ULONG_PTR)p : 0;
}
static DWORD WINAPI spinner(void *p){ volatile LONG *stop = (volatile LONG *)p; while(!*stop) ; return 3; }
static BOOL CALLBACK once(PINIT_ONCE, void *p, void **ctx){ in_order += (int)(ULONG_PTR)p; *ctx = (void *)0x40; return TRUE; }
static void threads(){
  InitializeCriticalSection(&cs); tls = TlsAlloc(); HANDLE h[4]; for(int i = 0; i < 4; i++) h[i] = CreateThread(nullptr, 0, worker, (void *)(ULONG_PTR)(i + 1), 0, nullptr);
  check("CreateThread", h[0] && h[3]); if(!h[3]) return;
  AcquireSRWLockExclusive(&srw); while(ready < 4 && SleepConditionVariableSRW(&cv, &srw, 5000, 0)) ; ReleaseSRWLockExclusive(&srw); check("a condition variable", ready == 4);
  check("WaitForMultipleObjects", WaitForMultipleObjects(4, h, TRUE, 5000) == WAIT_OBJECT_0); DWORD code = 0; GetExitCodeThread(h[2], &code); check("exit codes and TlsSetValue per thread", code == 103); check("a critical section keeps threads apart", sum == 8000);
  volatile LONG stop = 0; HANDLE s = CreateThread(nullptr, 0, spinner, (void *)&stop, 0, nullptr); Sleep(100); stop = 1; check("a thread that only computes does not hold up the others", WaitForSingleObject(s, 3000) == WAIT_OBJECT_0);
  INIT_ONCE io = INIT_ONCE_STATIC_INIT; void *ctx = nullptr; InitOnceExecuteOnce(&io, once, (void *)2, &ctx); InitOnceExecuteOnce(&io, once, (void *)2, &ctx); check("InitOnceExecuteOnce", in_order == 2 && ctx == (void *)0x40);
}

// ---- exceptions ----
static jmp_buf jb; static DWORD seen_code, seen_addr; static void *skip_to;
static LONG CALLBACK veh(EXCEPTION_POINTERS *p){
  seen_code = p->ExceptionRecord->ExceptionCode; if(seen_code != EXCEPTION_ACCESS_VIOLATION && seen_code != EXCEPTION_INT_DIVIDE_BY_ZERO && seen_code != 0xE0001234) return EXCEPTION_CONTINUE_SEARCH;
  seen_addr = p->ExceptionRecord->NumberParameters > 1 ? (DWORD)p->ExceptionRecord->ExceptionInformation[1] : 0; if(seen_code != 0xE0001234) p->ContextRecord->Eip = (DWORD)skip_to; return EXCEPTION_CONTINUE_EXECUTION;
}
struct Frame { Frame *prev; void *handler; }; static int handler_calls, unwinds;
extern "C" EXCEPTION_DISPOSITION __cdecl frame_handler(EXCEPTION_RECORD *r, void *, CONTEXT *c, void *){
  if(r->ExceptionFlags & 6){ unwinds++; return ExceptionContinueSearch; } handler_calls++; if(r->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return ExceptionContinueSearch; c->Eip = (DWORD)skip_to; return ExceptionContinueExecution;
}
static __attribute__((noinline)) bool fault_in_frame(){
  Frame f; f.handler = (void *)frame_handler; __asm__ volatile("movl %%fs:0,%0" : "=r"(f.prev)); __asm__ volatile("movl %0,%%fs:0" : : "r"(&f) : "memory");
  __asm__ volatile("movl $1f,%0\n movl $0,%%eax\n movl $5,(%%eax)\n1:" : "=m"(skip_to) : : "eax", "memory"); __asm__ volatile("movl %0,%%fs:0" : : "r"(f.prev) : "memory"); return handler_calls == 1;
}
static void exceptions(){
  void *v = AddVectoredExceptionHandler(1, veh);
  __asm__ volatile("movl $1f,%0\n movl $0x10,%%eax\n movl (%%eax),%%eax\n1:" : "=m"(skip_to) : : "eax", "memory"); check("a bad pointer is caught, with its address", seen_code == EXCEPTION_ACCESS_VIOLATION && seen_addr == 0x10);
  __asm__ volatile("movl $1f,%0\n xorl %%ecx,%%ecx\n movl $1,%%eax\n cltd\n idivl %%ecx\n1:" : "=m"(skip_to) : : "eax", "ecx", "edx", "memory"); check("division by zero", seen_code == EXCEPTION_INT_DIVIDE_BY_ZERO);
  ULONG_PTR a[2] = {1, 2}; seen_code = 0; RaiseException(0xE0001234, 0, 2, a); check("RaiseException, going on afterwards", seen_code == 0xE0001234 && seen_addr == 2); RemoveVectoredExceptionHandler(v);
  check("a handler in the stack's list of frames (SEH)", fault_in_frame());
  volatile int n = 0; if(!setjmp(jb)){ n = 1; std::longjmp(jb, 5); } else n = n + 10; check("setjmp and longjmp", n == 11);
  std::string s; try { try { throw std::runtime_error("inner"); } catch(const std::logic_error &){ s = "wrong"; } } catch(const std::exception &e){ s = e.what(); } check("C++ exceptions", s == "inner");
}

static void NTAPI apc(ULONG_PTR p){ *(int *)p = 9; }
int main(int argc, char **argv){
  setvbuf(stdout, nullptr, _IONBF, 0); if(argc > 1 && !std::strcmp(argv[1], "child")){ std::printf("hello, %s %s\n", argv[2], argv[3]); return 0; }
  BOOL wow = FALSE; check("a 32-bit program, and it knows", sizeof(void *) == 4 && IsWow64Process(GetCurrentProcess(), &wow) && wow); check("argc and argv", argc >= 1 && argv[0] && !argv[argc]);
  char b[200]; std::snprintf(b, sizeof b, "%d %s %.2f %lld %c %5u %x %*d|%-4d| %S", -3, "str", 2.5, -5000000000LL, 'q', 7u, 0xBEEF, 4, 12, 9, L"wide"); check("printf: numbers of all sizes", !std::strcmp(b, "-3 str 2.50 -5000000000 q     7 beef   12|9   | wide"));
  struct V { static int print(char *out, size_t n, const char *f, ...){ auto fn = (int(__cdecl *)(unsigned long long, char *, size_t, const char *, void *, va_list))GetProcAddress(LoadLibraryA("ucrtbase.dll"), "__stdio_common_vsprintf"); va_list l; va_start(l, f); int r = fn ? fn(0, out, n, f, nullptr, l) : -1; va_end(l); return r; } };
  check("the C runtime's own printf with a va_list", V::print(b, sizeof b, "%s %d %lld %.2f %s", "one", -2, -5000000000LL, 2.5, "two") == 27 && !std::strcmp(b, "one -2 -5000000000 2.50 two"));     // (std::snprintf is MinGW's)
  wsprintfA(b, "%d %s %08X", 5, "x", 0x1F); check("wsprintf", !std::strcmp(b, "5 x 0000001F"));
  int i1 = 0; long long l1 = 0; double d1 = 0; float f1 = 0; char w1[8] = ""; check("sscanf", std::sscanf("12 34567890123 2.5 1.25 abc", "%d %lld %lf %f %7s", &i1, &l1, &d1, &f1, w1) == 5 && i1 == 12 && l1 == 34567890123LL && d1 == 2.5 && f1 == 1.25f && !std::strcmp(w1, "abc"));
  char *end; check("strtol, strtod", std::strtol("123abc", &end, 10) == 123 && *end == 'a' && std::strtod("2.75x", &end) == 2.75 && *end == 'x');
  volatile double x = 0.5; check("doubles come back (sin, pow, floor, atof)", std::fabs(std::sin(x) - 0.479425538604) < 1e-9 && std::pow(x + 1.5, 10) == 1024 && std::floor(x + 2) == 2 && std::atof("3.25") == 3.25);
  int v[50]; for(int i = 0; i < 50; i++) v[i] = (i * 37) % 50; std::qsort(v, 50, sizeof *v, cmp); int key = 17, *f = (int *)std::bsearch(&key, v, 50, sizeof *v, cmp); check("qsort and bsearch call back", v[0] == 0 && v[49] == 49 && f == v + 17 && cmp_calls > 50);
  time_t t = 86400 * 365; struct tm *g = std::gmtime(&t); check("time functions", g && g->tm_year == 71 && std::time(nullptr) > 1600000000);
  char *p = (char *)std::malloc(300000); std::memset(p, 1, 300000); p = (char *)std::realloc(p, 600000); check("malloc and realloc, below 2 GB", p && p[299999] == 1 && (unsigned)p < 0x80000000u); std::free(p);
  void *va = VirtualAlloc(nullptr, 0x20000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE); MEMORY_BASIC_INFORMATION mi = {}; check("VirtualAlloc, VirtualQuery", va && VirtualQuery((char *)va + 5000, &mi, sizeof mi) == sizeof mi && mi.AllocationBase == va && mi.State == MEM_COMMIT); VirtualFree(va, 0, MEM_RELEASE);
  SYSTEM_INFO si = {}; GetSystemInfo(&si); MEMORYSTATUS mst = {}; GlobalMemoryStatus(&mst); check("GetSystemInfo, GlobalMemoryStatus", si.dwPageSize == 4096 && si.dwNumberOfProcessors >= 1 && si.dwAllocationGranularity == 0x10000 && mst.dwTotalPhys > 1000000);
  WIN32_FIND_DATAA fd; HANDLE h = FindFirstFileA("C:\\System\\*", &fd); check("FindFirstFile", h != INVALID_HANDLE_VALUE && fd.cFileName[0]); FindClose(h);
  char path[MAX_PATH], *part = nullptr; DWORD n = GetFullPathNameA("C:\\Documents\\..\\Documents\\wow.txt", MAX_PATH, path, &part); check("GetFullPathName's second result", n && part && !std::strcmp(part, "wow.txt"));
  FILE *o = std::fopen("C:\\Documents\\wowtest.tmp", "w+b"); long long big = 0; if(o){ std::fprintf(o, "%s-%d", "file", 42); std::fflush(o); std::rewind(o); char r[20] = ""; std::fgets(r, 20, o); big = !std::strcmp(r, "file-42"); std::fclose(o); } check("files of the C runtime", big == 1);
  h = CreateFileA("C:\\Documents\\wowtest.tmp", GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr); LARGE_INTEGER sz = {}; OVERLAPPED ov = {}; ov.Offset = 5; DWORD got = 0; char r[8] = ""; check("ReadFile with an OVERLAPPED, GetFileSizeEx", ReadFile(h, r, 2, &got, &ov) && got == 2 && r[0] == '4' && GetFileSizeEx(h, &sz) && sz.QuadPart == 7);
  SetFilePointerEx(h, {{3, 0}}, &sz, FILE_BEGIN); check("SetFilePointerEx: a 64-bit argument", sz.QuadPart == 3); CloseHandle(h); DeleteFileA("C:\\Documents\\wowtest.tmp");
  HKEY k = nullptr; DWORD dv = 77, dl = 4, dt = 0; check("the registry", !RegCreateKeyExA(HKEY_CURRENT_USER, "Software\\WowTest", 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &k, nullptr) && !RegSetValueExA(k, "v", 0, REG_DWORD, (BYTE *)&dv, 4) && (dv = 0, !RegQueryValueExA(k, "v", nullptr, &dt, (BYTE *)&dv, &dl)) && dv == 77); RegCloseKey(k); RegDeleteKeyA(HKEY_CURRENT_USER, "Software\\WowTest");
  HMODULE k32 = GetModuleHandleA("kernel32.dll"); auto gt = (DWORD(WINAPI *)())GetProcAddress(k32, "GetCurrentProcessId"); check("GetProcAddress", gt && gt() == GetCurrentProcessId() && !GetProcAddress(k32, "NoSuchFunction") && GetLastError() == ERROR_PROC_NOT_FOUND);
  char *msg = nullptr; n = FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_STRING | FORMAT_MESSAGE_ARGUMENT_ARRAY, "%1 and %2", 0, 0, (char *)&msg, 0, (va_list *)(const char *[]){"one", "two"}); check("FormatMessage", n && msg && !std::strcmp(msg, "one and two")); LocalFree(msg);
  int done = 0; QueueUserAPC(apc, GetCurrentThread(), (ULONG_PTR)&done); SleepEx(10, TRUE); check("QueueUserAPC", done == 9);
  HANDLE port = CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0, 0); ULONG_PTR ck = 0; OVERLAPPED *po = nullptr; PostQueuedCompletionStatus(port, 11, 0x88, (OVERLAPPED *)0x4444); check("completion ports", GetQueuedCompletionStatus(port, &got, &ck, &po, 100) && got == 11 && ck == 0x88 && po == (OVERLAPPED *)0x4444); CloseHandle(port);
  HANDLE rd, wr; SECURITY_ATTRIBUTES sa = {sizeof sa, nullptr, TRUE}; CreatePipe(&rd, &wr, &sa, 0); STARTUPINFOA su = {}; su.cb = sizeof su; su.dwFlags = STARTF_USESTDHANDLES; su.hStdOutput = wr; su.hStdError = wr; PROCESS_INFORMATION pi = {}; char cl[] = "wowtest child 32-bit parent"; bool ok = CreateProcessA(nullptr, cl, nullptr, nullptr, TRUE, 0, nullptr, nullptr, &su, &pi);
  if(ok){ WaitForSingleObject(pi.hProcess, 5000); got = 0; ReadFile(rd, b, 60, &got, nullptr); b[got] = 0; } check("CreateProcess with a pipe", ok && std::strstr(b, "32-bit parent"));
  { char cl3[] = "apitest3 bigmem"; PROCESS_INFORMATION p3 = {}; STARTUPINFOA s3 = {}; s3.cb = sizeof s3; DWORD code = 0;      /* (memory in new parts of the address space: this program's page tables must get them too, or the PC stops) */
    bool on = CreateProcessA(nullptr, cl3, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &s3, &p3); if(on){ for(int i = 0; i < 20000 && WaitForSingleObject(p3.hProcess, 1) == WAIT_TIMEOUT; i++) ; GetExitCodeProcess(p3.hProcess, &code); }
    check("a 64-bit program with much address space beside this one", on && code == 9); }
  HANDLE sn = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); PROCESSENTRY32 pe = {}; pe.dwSize = sizeof pe; bool me = false; for(BOOL more = Process32First(sn, &pe); more; more = Process32Next(sn, &pe)) if(pe.th32ProcessID == GetCurrentProcessId()) me = true; check("Process32First", me);
  WSADATA wd; check("WSAStartup, gethostbyname", !WSAStartup(MAKEWORD(2, 2), &wd) && wd.wVersion == 0x202); struct hostent *he = gethostbyname("127.0.0.1"); check("struct hostent", he && he->h_length == 4 && he->h_addr_list[0] && *(DWORD *)he->h_addr_list[0] == 0x0100007F);
  HMODULE dll = LoadLibraryA("wowdll.dll"); auto add = (int(__cdecl *)(int, int))GetProcAddress(dll, "add"); auto each = (int(WINAPI *)(int(WINAPI *)(int), int))GetProcAddress(dll, "each"); auto hits = (int *)GetProcAddress(dll, "attached");
  check("a 32-bit DLL: LoadLibrary, DllMain, its functions and variables", dll && add && add(3, 4) == 7 && hits && *hits == 1); struct S { static int WINAPI twice(int a){ return 2 * a; } }; check("the DLL calls back", each && each(S::twice, 4) == 20);
  if(dll) FreeLibrary(dll);
  { static volatile LONG opened, played; struct W { static void CALLBACK cb(HWAVEOUT, UINT m, DWORD_PTR inst, DWORD_PTR p1, DWORD_PTR){ if(m == WOM_OPEN && inst == 0x1234) opened++; if(m == WOM_DONE && ((WAVEHDR *)p1)->dwUser == 0x77) played++; } };
    static short quiet[2205]; WAVEFORMATEX wf = {WAVE_FORMAT_PCM, 1, 22050, 44100, 2, 16, 0}; WAVEHDR hd[2] = {}; HWAVEOUT wo = nullptr; bool good = !waveOutOpen(&wo, WAVE_MAPPER, &wf, (DWORD_PTR)W::cb, 0x1234, CALLBACK_FUNCTION);
    for(auto &x : hd){ x.lpData = (char *)quiet; x.dwBufferLength = sizeof quiet; x.dwUser = 0x77; if(waveOutPrepareHeader(wo, &x, sizeof x) || waveOutWrite(wo, &x, sizeof x)) good = false; }
    for(int i = 0; i < 300 && played < 2; i++) Sleep(10);
    check("waveOut: the program's function is called, its headers come back", good && opened == 1 && played == 2 && (hd[0].dwFlags & WHDR_DONE) && !(hd[1].dwFlags & WHDR_INQUEUE)); waveOutClose(wo); }
  { WIN32_FIND_DATAA a; struct _finddata_t f; HANDLE q = FindFirstFileA("C:\\System\\*.cfg", &a); intptr_t e = _findfirst("C:\\System\\*.cfg", &f); int n1 = q != INVALID_HANDLE_VALUE, n2 = e != -1; bool same = n1 && n2 && !std::strcmp(a.cFileName, f.name) && a.nFileSizeLow == f.size;
    while(n1 && FindNextFileA(q, &a)) n1++; while(n2 && !_findnext(e, &f)) n2++; check("_findfirst, _findnext", same && n1 == n2 && !_findclose(e) && _findfirst("C:\\nothing*", &f) == -1 && errno == ENOENT); FindClose(q); }
  { IUnknown *di = nullptr, *again = nullptr; static const GUID cls = {0x25E609E4, 0xB259, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0}}, iid = {0xBF798031, 0x483A, 0x4DA2, {0xAA, 0x99, 0x5D, 0x64, 0xED, 0x36, 0x97, 0}}; CoInitialize(nullptr);
    bool made = !CoCreateInstance(cls, nullptr, CLSCTX_INPROC_SERVER, iid, (void **)&di) && di; check("DirectInput's object can be called", made && !di->QueryInterface(iid, (void **)&again) && again == di && di->AddRef() > 0); }
  windows_(); threads(); exceptions();
  std::printf("\n%s: %d of %d checks passed\n", fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED", total - fails, total); return fails;
}
