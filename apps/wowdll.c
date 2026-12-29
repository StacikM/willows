/* a 32-bit DLL for wowtest */
#include <windows.h>
__declspec(dllexport) int attached;
__declspec(dllexport) int __cdecl add(int a, int b){ return a + b; }
__declspec(dllexport) int WINAPI each(int (WINAPI *f)(int), int n){ int s = 0; for(int i = 1; i <= n; i++) s += f(i); return s; }
BOOL WINAPI DllMain(HINSTANCE h, DWORD why, void *r){ (void)h; (void)r; if(why == DLL_PROCESS_ATTACH) attached++; return TRUE; }
