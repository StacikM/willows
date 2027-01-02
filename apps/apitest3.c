/* apitest3: Win32 batch 3 (GDI). `apitest3` checks pixels drawn into a DIB section and prints PASS/FAIL; `apitest3 gdi` opens a window showing the shapes. */
#include <stdio.h>
#include <string.h>
#include "winui.h"
typedef unsigned short WCHAR; typedef unsigned long long U64; typedef unsigned int U32;
#define W(s) ((const WCHAR *)u##s)
#define RGB(r, g, b) ((U32)((r) | ((g) << 8) | ((b) << 16)))
IMP(gdi32, HANDLE, CreateCompatibleDC, (HANDLE))
IMP(gdi32, HANDLE, CreateDIBSection, (HANDLE, const void*, UINT, void**, HANDLE, DWORD))
IMP(gdi32, BOOL, Ellipse, (HANDLE, int, int, int, int))
IMP(gdi32, BOOL, RoundRect, (HANDLE, int, int, int, int, int, int))
IMP(gdi32, BOOL, Polygon, (HANDLE, const POINT*, int))
IMP(gdi32, BOOL, Pie, (HANDLE, int, int, int, int, int, int, int, int))
IMP(gdi32, BOOL, Arc, (HANDLE, int, int, int, int, int, int, int, int))
IMP(gdi32, BOOL, PolyBezier, (HANDLE, const POINT*, DWORD))
IMP(gdi32, HANDLE, GetStockObject, (int))
IMP(gdi32, HANDLE, CreatePen, (int, int, DWORD))
IMP(gdi32, int, IntersectClipRect, (HANDLE, int, int, int, int))
IMP(gdi32, int, SelectClipRgn, (HANDLE, HANDLE))
IMP(gdi32, HANDLE, CreateRectRgn, (int, int, int, int))
IMP(gdi32, int, CombineRgn, (HANDLE, HANDLE, HANDLE, int))
IMP(gdi32, int, GetRgnBox, (HANDLE, RECT*))
IMP(gdi32, BOOL, PtInRegion, (HANDLE, int, int))
IMP(gdi32, int, SaveDC, (HANDLE))
IMP(gdi32, BOOL, RestoreDC, (HANDLE, int))
IMP(gdi32, BOOL, BitBlt, (HANDLE, int, int, int, int, HANDLE, int, int, DWORD))
IMP(gdi32, BOOL, AlphaBlend, (HANDLE, int, int, int, int, HANDLE, int, int, int, int, DWORD))
IMP(gdi32, BOOL, TransparentBlt, (HANDLE, int, int, int, int, HANDLE, int, int, int, int, DWORD))
IMP(gdi32, BOOL, GradientFill, (HANDLE, void*, DWORD, void*, DWORD, DWORD))
IMP(gdi32, int, GetDIBits, (HANDLE, HANDLE, DWORD, DWORD, void*, void*, DWORD))
IMP(gdi32, int, SetDIBitsToDevice, (HANDLE, int, int, DWORD, DWORD, int, int, DWORD, DWORD, const void*, const void*, DWORD))
IMP(gdi32, int, SetBkColor, (HANDLE, DWORD))
IMP(user32, int, DrawTextW, (HANDLE, const WCHAR*, int, RECT*, DWORD))
IMP(user32, HANDLE, GetDC, (HANDLE))
IMP(user32, int, ReleaseDC, (HANDLE, HANDLE))

static int fails, total, verbose;
static void check(const char *what, int ok){ total++; if(!ok || verbose) printf("%s  %s\n", ok ? "PASS" : "FAIL", what); if(!ok) fails++; }
static unsigned char bmi32[40];
static void mkbmi(unsigned char *b, int w, int h, int bpp){ memset(b, 0, 40); *(DWORD*)b = 40; *(int*)(b + 4) = w; *(int*)(b + 8) = h; *(unsigned short*)(b + 12) = 1; *(unsigned short*)(b + 14) = (unsigned short)bpp; }
static void fill(HANDLE dc, int l, int t, int r, int b, U32 col){ RECT rc = {l, t, r, b}; HANDLE br = API(gdi32, CreateSolidBrush)(col); API(user32, FillRect)(dc, &rc, br); API(gdi32, DeleteObject)(br); }
#define PIX(bits, w, x, y) (((U32*)(bits))[(y) * (w) + (x)] & 0xFFFFFF)
#define BGR(c) ((((c) & 255) << 16) | ((c) & 0xFF00) | (((c) >> 16) & 255))      /* COLORREF -> 0xRRGGBB as stored in pixels */

static void run_checks(void){
  HANDLE dc = API(gdi32, CreateCompatibleDC)(0); void *bits = 0; mkbmi(bmi32, 100, -100, 32);
  HANDLE bmp = API(gdi32, CreateDIBSection)(dc, bmi32, 0, &bits, 0, 0); check("CreateDIBSection (32-bit top-down) gives a pixel pointer", bmp && bits);
  API(gdi32, SelectObject)(dc, bmp); fill(dc, 0, 0, 100, 100, RGB(255, 255, 255));
  check("GDI drawing lands in the DIB bits", PIX(bits, 100, 50, 50) == 0xFFFFFF);
  fill(dc, 10, 10, 30, 30, RGB(255, 0, 0)); check("FillRect red is visible through the bits pointer", PIX(bits, 100, 15, 15) == 0xFF0000);

  /* shapes */
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, SelectObject)(dc, API(gdi32, GetStockObject)(8)); API(gdi32, SelectObject)(dc, API(gdi32, CreateSolidBrush)(RGB(0, 0, 255)));
  API(gdi32, Ellipse)(dc, 10, 10, 60, 60); check("Ellipse: centre is filled", PIX(bits, 100, 35, 35) == 0x0000FF); check("Ellipse: the corner of its bounding box is not", PIX(bits, 100, 11, 11) == 0xFFFFFF); check("Ellipse: edge midpoint is filled", PIX(bits, 100, 11, 35) == 0x0000FF);
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, RoundRect)(dc, 10, 10, 70, 50, 20, 20);
  check("RoundRect: centre filled", PIX(bits, 100, 40, 30) == 0x0000FF); check("RoundRect: the rounded corner is cut off", PIX(bits, 100, 10, 10) == 0xFFFFFF); check("RoundRect: a straight edge is filled", PIX(bits, 100, 40, 10) == 0x0000FF);
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); POINT tri[3] = {{50, 10}, {90, 80}, {10, 80}}; API(gdi32, Polygon)(dc, tri, 3);
  check("Polygon: inside the triangle", PIX(bits, 100, 50, 60) == 0x0000FF); check("Polygon: outside the triangle", PIX(bits, 100, 15, 20) == 0xFFFFFF);
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, Pie)(dc, 10, 10, 90, 90, 90, 50, 50, 10);
  { int filled = 0; for(int y = 0; y < 100; y++) for(int x = 0; x < 100; x++) if(PIX(bits, 100, x, y) == 0x0000FF) filled++; check("Pie fills a part of the circle", filled > 500 && filled < 5000); }
  POINT bz[4] = {{10, 90}, {30, 10}, {70, 10}, {90, 90}}; fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, SelectObject)(dc, API(gdi32, CreatePen)(0, 2, RGB(0, 128, 0))); API(gdi32, PolyBezier)(dc, bz, 4);
  { int drawn = 0; for(int y = 0; y < 100; y++) for(int x = 0; x < 100; x++) if(PIX(bits, 100, x, y) != 0xFFFFFF) drawn++; check("PolyBezier draws a curve", drawn > 60); }

  /* clipping and regions */
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, SaveDC)(dc); API(gdi32, IntersectClipRect)(dc, 10, 10, 20, 20); fill(dc, 0, 0, 100, 100, RGB(0, 200, 0));
  check("IntersectClipRect: drawing inside the clip", PIX(bits, 100, 15, 15) == 0x00C800); check("IntersectClipRect: nothing outside the clip", PIX(bits, 100, 50, 50) == 0xFFFFFF);
  API(gdi32, RestoreDC)(dc, -1); fill(dc, 40, 40, 60, 60, RGB(0, 200, 0)); check("RestoreDC removes the clip again", PIX(bits, 100, 50, 50) == 0x00C800);
  HANDLE r1 = API(gdi32, CreateRectRgn)(0, 0, 50, 50), r2 = API(gdi32, CreateRectRgn)(30, 30, 80, 80), rd = API(gdi32, CreateRectRgn)(0, 0, 1, 1); RECT box; API(gdi32, CombineRgn)(rd, r1, r2, 1); API(gdi32, GetRgnBox)(rd, &box);
  check("CombineRgn(AND) gives the overlap", box.left == 30 && box.top == 30 && box.right == 50 && box.bottom == 50); check("PtInRegion", API(gdi32, PtInRegion)(rd, 40, 40) && !API(gdi32, PtInRegion)(rd, 10, 10));
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, SelectClipRgn)(dc, rd); fill(dc, 0, 0, 100, 100, RGB(200, 0, 200)); check("SelectClipRgn clips to the region", PIX(bits, 100, 40, 40) == 0xC800C8 && PIX(bits, 100, 10, 10) == 0xFFFFFF); API(gdi32, SelectClipRgn)(dc, 0);

  /* text */
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); RECT tr = {0, 0, 40, 0}; int th = API(user32, DrawTextW)(dc, W("Hi there friend"), -1, &tr, 0x10 | 0x400);
  check("DrawTextW(DT_CALCRECT | DT_WORDBREAK) wraps into several lines", th > 20 && tr.bottom == th && tr.right <= 40);
  RECT dr = {5, 5, 95, 45}; API(gdi32, SetBkMode)(dc, 1); API(user32, DrawTextW)(dc, W("Willows"), -1, &dr, 1 | 4 | 0x20);
  { int ink = 0; for(int y = 5; y < 45; y++) for(int x = 5; x < 95; x++) if(PIX(bits, 100, x, y) != 0xFFFFFF) ink++; check("DrawTextW draws text inside its rectangle", ink > 30); }
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, SaveDC)(dc); API(gdi32, IntersectClipRect)(dc, 0, 60, 100, 100); API(user32, DrawTextW)(dc, W("Willows"), -1, &dr, 1 | 4 | 0x20 | 0x100); API(gdi32, RestoreDC)(dc, -1);
  { int ink = 0; for(int y = 0; y < 100; y++) for(int x = 0; x < 100; x++) if(PIX(bits, 100, x, y) != 0xFFFFFF) ink++; check("text outside the clip rectangle is not drawn", ink == 0); }

  /* blits */
  void *sb = 0; HANDLE sdc = API(gdi32, CreateCompatibleDC)(0); HANDLE sbmp = API(gdi32, CreateDIBSection)(sdc, bmi32, 0, &sb, 0, 0); API(gdi32, SelectObject)(sdc, sbmp);
  for(int i = 0; i < 100 * 100; i++) ((U32*)sb)[i] = 0x80FF0000u;                                    /* red at 50% alpha */
  fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, AlphaBlend)(dc, 0, 0, 50, 50, sdc, 0, 0, 50, 50, (1u << 24) | (255u << 16));
  { U32 p = PIX(bits, 100, 10, 10); check("AlphaBlend with per-pixel alpha mixes red into white", ((p >> 16) & 255) == 255 && ((p >> 8) & 255) > 100 && ((p >> 8) & 255) < 160); }
  for(int i = 0; i < 100 * 100; i++) ((U32*)sb)[i] = 0xFFFF00FF; ((U32*)sb)[5 * 100 + 5] = 0xFF00FF00; fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, TransparentBlt)(dc, 0, 0, 10, 10, sdc, 0, 0, 10, 10, RGB(255, 0, 255));
  check("TransparentBlt skips the key colour", PIX(bits, 100, 2, 2) == 0xFFFFFF && PIX(bits, 100, 5, 5) == 0x00FF00);
  { unsigned char tv[32]; memset(tv, 0, sizeof tv); *(int*)(tv + 0) = 0; *(int*)(tv + 4) = 0; *(unsigned short*)(tv + 8) = 0xFF00; *(int*)(tv + 16) = 100; *(int*)(tv + 20) = 100; *(unsigned short*)(tv + 28) = 0xFF00; U32 mesh[2] = {0, 1};
    API(gdi32, GradientFill)(dc, tv, 2, mesh, 1, 0); U32 a = PIX(bits, 100, 1, 50), z = PIX(bits, 100, 98, 50), m = PIX(bits, 100, 50, 50);
    check("GradientFill: red on the left, blue on the right, a mix in the middle", ((a >> 16) & 255) > 240 && (z & 255) > 240 && ((m >> 16) & 255) > 100 && (m & 255) > 100); }
  /* a 24-bit bottom-up DIB section is converted when it is blitted */
  { void *b24 = 0; unsigned char bi24[40]; mkbmi(bi24, 8, 8, 24); HANDLE d24 = API(gdi32, CreateCompatibleDC)(0); HANDLE h24 = API(gdi32, CreateDIBSection)(d24, bi24, 0, &b24, 0, 0); API(gdi32, SelectObject)(d24, h24);
    unsigned char *p = b24; for(int y = 0; y < 8; y++) for(int x = 0; x < 8; x++){ unsigned char *q = p + y * 24 + x * 3; q[0] = 255; q[1] = 0; q[2] = 0; }           /* blue pixels (BGR), stored bottom-up */
    p[7 * 24 + 0] = 0; p[7 * 24 + 1] = 0; p[7 * 24 + 2] = 255;                                                                                                          /* the LAST row is the top row: red at its first pixel */
    fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); API(gdi32, BitBlt)(dc, 0, 0, 8, 8, d24, 0, 0, 0xCC0020); check("24-bit bottom-up DIB: top-left pixel is the last stored row", PIX(bits, 100, 0, 0) == 0xFF0000 && PIX(bits, 100, 1, 1) == 0x0000FF); }
  /* GetDIBits and SetDIBitsToDevice */
  { static unsigned char out[100 * 100 * 3]; unsigned char bi[40]; mkbmi(bi, 100, 100, 24); fill(dc, 0, 0, 100, 100, RGB(255, 255, 255)); fill(dc, 0, 0, 10, 10, RGB(255, 0, 0));
    int n = API(gdi32, GetDIBits)(dc, bmp, 0, 100, out, bi, 0); check("GetDIBits(24-bit) reads 100 rows", n == 100);
    check("GetDIBits is bottom-up: the first row is the bitmap's last, the red square is at the end", out[0] == 255 && out[1] == 255 && out[2] == 255 && out[(99 * 100) * 3 + 2] == 255 && out[(99 * 100) * 3 + 0] == 0);
    fill(dc, 0, 0, 100, 100, RGB(0, 0, 0)); API(gdi32, SetDIBitsToDevice)(dc, 0, 0, 100, 100, 0, 0, 0, 100, out, bi, 0); check("SetDIBitsToDevice keeps the top-left red square at the top", PIX(bits, 100, 2, 2) == 0xFF0000 && PIX(bits, 100, 50, 50) == 0xFFFFFF); }
}

/* ---- the showcase window ---- */
static HANDLE wnd;
static void showcase(HANDLE dc){
  RECT all = {0, 0, 640, 480}; HANDLE bg = API(gdi32, CreateSolidBrush)(RGB(245, 245, 250)); API(user32, FillRect)(dc, &all, bg); API(gdi32, DeleteObject)(bg);
  API(gdi32, SetBkMode)(dc, 1); API(gdi32, SelectObject)(dc, API(gdi32, CreatePen)(0, 2, RGB(40, 40, 120)));
  API(gdi32, SelectObject)(dc, API(gdi32, CreateSolidBrush)(RGB(120, 170, 255))); API(gdi32, Ellipse)(dc, 20, 20, 140, 120);
  API(gdi32, SelectObject)(dc, API(gdi32, CreateSolidBrush)(RGB(255, 190, 120))); API(gdi32, RoundRect)(dc, 160, 20, 300, 120, 30, 30);
  POINT star[10];
  { static const POINT pts[10] = {{360,20},{375,60},{415,60},{383,85},{395,125},{360,100},{325,125},{337,85},{305,60},{345,60}}; memcpy(star, pts, sizeof star); API(gdi32, SelectObject)(dc, API(gdi32, CreateSolidBrush)(RGB(255, 220, 90))); API(gdi32, Polygon)(dc, star, 10); }
  API(gdi32, SelectObject)(dc, API(gdi32, CreateSolidBrush)(RGB(150, 220, 150))); API(gdi32, Pie)(dc, 440, 20, 560, 120, 560, 70, 500, 20);
  POINT bz[7] = {{20, 200}, {60, 130}, {100, 270}, {140, 200}, {180, 130}, {220, 270}, {260, 200}}; API(gdi32, SelectObject)(dc, API(gdi32, CreatePen)(0, 3, RGB(200, 40, 80))); API(gdi32, PolyBezier)(dc, bz, 7);
  { unsigned char tv[32]; memset(tv, 0, sizeof tv); *(int*)(tv) = 300; *(int*)(tv + 4) = 150; *(unsigned short*)(tv + 8) = 0xFF00; *(int*)(tv + 16) = 560; *(int*)(tv + 20) = 200; *(unsigned short*)(tv + 28) = 0xFF00; U32 mesh[2] = {0, 1}; API(gdi32, GradientFill)(dc, tv, 2, mesh, 1, 0); }
  RECT tr = {20, 290, 300, 400}; API(gdi32, SetTextColor)(dc, RGB(30, 30, 60)); API(user32, DrawTextW)(dc, W("DrawTextW wraps this long sentence inside its rectangle, with word breaks and a second line.\nA new paragraph follows."), -1, &tr, 0x10);
  RECT cr = {320, 290, 620, 360}; API(gdi32, SelectObject)(dc, API(gdi32, CreateSolidBrush)(RGB(255, 255, 255))); API(user32, FillRect)(dc, &cr, API(gdi32, GetStockObject)(0)); API(gdi32, SaveDC)(dc); API(gdi32, IntersectClipRect)(dc, 340, 300, 480, 350);
  RECT big = {320, 295, 620, 360}; API(user32, DrawTextW)(dc, W("Clipped to a rectangle: only the middle of this long line is visible"), -1, &big, 0x20 | 0x100); API(gdi32, RestoreDC)(dc, -1);
  API(user32, DrawTextW)(dc, W("Centered"), -1, &(RECT){320, 365, 620, 420}, 1 | 4 | 0x20);
}
/* vectored exception handlers: a NULL read is caught, the handler skips the instruction and sets rax; RaiseException is offered too */
IMP(kernel32, void*, AddVectoredExceptionHandler, (U32, void*))
IMP(kernel32, U32, RemoveVectoredExceptionHandler, (void*))
IMP(kernel32, void, RaiseException, (U32, U32, U32, const U64*))
static int veh_hits, raised; static U64 veh_addr; static U32 veh_code;
static long WINAPI on_exception(void **ptrs){
  unsigned char *rec = ptrs[0], *ctx = ptrs[1]; U32 code = *(U32*)rec;
  if(code == 0xE0001234){ raised++; return -1; }
  if(code == 0xC000001D && *(unsigned short*)*(U64*)(ctx + 0xf8) == 0x0b0f){ *(U64*)(ctx + 0xf8) += 2; *(U64*)(ctx + 0x78) = 43; return -1; }      /* skip "ud2" */
  if(code != 0xC0000005) return 0;
  veh_code = code; veh_addr = ((U64*)(rec + 0x20))[1]; veh_hits++;
  *(U64*)(ctx + 0xf8) += 3;      /* Rip: skip "mov rax, [rcx]" (48 8b 01) */
  *(U64*)(ctx + 0x78) = 42;      /* Rax */
  return -1;                     /* EXCEPTION_CONTINUE_EXECUTION */
}
static void exception_checks(void){
  void *h = API(kernel32, AddVectoredExceptionHandler)(1, (void*)on_exception); check("AddVectoredExceptionHandler", h != 0);
  U64 rax_out, xmm_out, in = 0x1122334455667788ull;
  __asm__ volatile("movq %[in], %%xmm6\n\t"
                   "mov $0x238, %%ecx\n\t"
                   "xor %%eax, %%eax\n\t"
                   ".byte 0x48, 0x8b, 0x01\n\t"          /* mov rax, [rcx]: reads a field of a NULL object */
                   "movq %%xmm6, %[x]\n\t"
                   : "=a"(rax_out), [x]"=r"(xmm_out) : [in]"r"(in) : "rcx", "xmm6", "memory");
  check("fault handled, execution resumes with the handler's registers", rax_out == 42 && veh_hits == 1);
  check("exception record: access violation reading address 0x238", veh_code == 0xC0000005 && veh_addr == 0x238);
  check("SSE registers survive the exception", xmm_out == in);
  { U64 ud; __asm__ volatile("xor %%eax, %%eax\n\t ud2" : "=a"(ud) : : "memory", "cc"); check("an illegal instruction goes to the handler too", ud == 43); }
  API(kernel32, RaiseException)(0xE0001234, 0, 0, 0); check("RaiseException reaches the handler and continues", raised == 1);
  check("RemoveVectoredExceptionHandler", API(kernel32, RemoveVectoredExceptionHandler)(h) != 0);
}
/* long paths: up to Windows' 259 characters, never cut short (LibreWolf's x.sqlite, x.sqlite-wal and x.sqlite-shm became one file when they were) */
IMP(kernel32, HANDLE, CreateFileW, (const WCHAR*, DWORD, DWORD, void*, DWORD, DWORD, HANDLE))
static int put_long(const char *p, const char *text){
  WCHAR w[600]; int k = 0; for(const char *q = "\\\\?\\"; *q; q++) w[k++] = *q; for(; *p; p++) w[k++] = *p; w[k] = 0; DWORD n = 0;
  HANDLE h = API(kernel32, CreateFileW)(w, 0x40000000, 0, 0, 2, 0, 0); if(h == (HANDLE)~0ull) return 0; int ok = API(kernel32, WriteFile)(h, text, (DWORD)strlen(text), &n, 0); API(kernel32, CloseHandle)(h); return ok; }
static int has_text(const char *p, const char *text){
  char b[32] = ""; DWORD n = 0; HANDLE h = API(kernel32, CreateFileA)(p, 0x80000000u, 0, 0, 3, 0, 0); if(h == (HANDLE)~0ull) return 0;
  API(kernel32, ReadFile)(h, b, sizeof b - 1, &n, 0); API(kernel32, CloseHandle)(h); return n == strlen(text) && !strcmp(b, text); }
IMP(kernel32, BOOL, SetFileInformationByHandle, (HANDLE, int, void*, DWORD))
static void shorten_check(void){                                       /* as Rust's File::create does it: open what is there, allocation size 0, write */
  const char *p = "C:\\Temp\\shorter.txt"; char got[40] = ""; DWORD n = 0; U64 zero = 0;
  HANDLE h = API(kernel32, CreateFileA)(p, 0x40000000, 7, 0, 2, 0, 0); API(kernel32, WriteFile)(h, "a long first version", 20, &n, 0); API(kernel32, CloseHandle)(h);
  h = API(kernel32, CreateFileA)(p, 0xC0000000, 7, 0, 4, 0, 0); int ok = API(kernel32, GetLastError)() == 183 && API(kernel32, SetFileInformationByHandle)(h, 5, &zero, 8);
  API(kernel32, WriteFile)(h, "short", 5, &n, 0); API(kernel32, CloseHandle)(h);
  h = API(kernel32, CreateFileA)(p, 0x80000000, 7, 0, 3, 0, 0); API(kernel32, ReadFile)(h, got, 39, &n, 0); API(kernel32, CloseHandle)(h);
  check("SetFileInformationByHandle(FileAllocationInfo) empties a file", ok && n == 5 && !strcmp(got, "short"));
}
static void path_checks(void){
  char d[300] = "C:\\Temp", a[300], b[300], c[300]; API(kernel32, CreateDirectoryA)(d, 0); int made = 1;
  shorten_check();
  static char part[81]; memset(part, 'p', 80);
  for(int i = 0; i < 2; i++){ strcat(d, "\\"); strcat(d, part); made &= API(kernel32, CreateDirectoryA)(d, 0) || API(kernel32, GetLastError)() == 183; }
  snprintf(a, sizeof a, "%s\\x.sqlite", d); snprintf(b, sizeof b, "%s\\x.sqlite-wal", d); snprintf(c, sizeof c, "%s\\x.sqlite-shm", d);
  check("files with long paths that differ at the end stay apart", made && put_long(a, "database") && put_long(b, "journal") && put_long(c, "shared") && has_text(a, "database") && has_text(b, "journal") && has_text(c, "shared"));
  WIN32_FIND_DATAA fd; char pat[300]; snprintf(pat, sizeof pat, "%s\\*-wal", d); HANDLE f = API(kernel32, FindFirstFileA)(pat, &fd); check("a folder with a long path can be listed", f != (HANDLE)~0ull && !strcmp(fd.name, "x.sqlite-wal"));
  API(kernel32, DeleteFileA)(a); API(kernel32, DeleteFileA)(b); API(kernel32, DeleteFileA)(c);
  int l = (int)strlen(d); d[l++] = '\\'; while(l < 259) d[l++] = 'z'; d[l] = 0; int most = put_long(d, "most") && has_text(d, "most"); API(kernel32, DeleteFileA)(d);
  strcat(d, "z"); check("259 characters are accepted, 260 are refused", most && !put_long(d, "too long") && API(kernel32, GetFileAttributesA)(d) == 0xFFFFFFFF);
  for(int i = 0; i < 2; i++){ *strrchr(d, '\\') = 0; API(kernel32, RemoveDirectoryA)(d); }
}
/* Stacks grow when they are touched, and an interrupt can come while the stack pointer is already in a part that has not been: it must
   not get lost (the clock stopped for good, and everything with it). Compute there for 200 ms, in a thread of its own; the time
   comes from the CPU's counter, as the clock may be what breaks. */
IMP(kernel32, HANDLE, CreateThread, (void*, U64, DWORD (WINAPI *)(void*), void*, DWORD, DWORD*))
IMP(kernel32, DWORD, GetTickCount, (void))
IMP(kernel32, DWORD, WaitForSingleObject, (HANDLE, DWORD))
static volatile int deep_done;
static DWORD WINAPI deep(void *cycles){
  __asm__ volatile("mov %%rsp, %%r12\n\t"
                   "sub $0x60000, %%rsp\n\t"
                   "rdtsc\n\t shl $32, %%rdx\n\t or %%rdx, %%rax\n\t lea (%%rax,%[n]), %%r13\n\t"
                   "1: rdtsc\n\t shl $32, %%rdx\n\t or %%rdx, %%rax\n\t cmp %%r13, %%rax\n\t jb 1b\n\t"
                   "mov %%r12, %%rsp" : : [n]"r"(cycles) : "rax", "rdx", "r12", "r13", "memory", "cc");
  deep_done = 1; return 0; }
static U64 tsc(void){ U32 a, d; __asm__ volatile("rdtsc" : "=a"(a), "=d"(d)); return (U64)d << 32 | a; }
static void stack_checks(void){
  U64 c0 = tsc(); DWORD t0 = API(kernel32, GetTickCount)(); API(kernel32, Sleep)(100); U64 per_ms = (tsc() - c0) / (API(kernel32, GetTickCount)() - t0);
  HANDLE h = API(kernel32, CreateThread)(0, 0x100000, deep, (void*)(per_ms * 200), 0x10000, 0); t0 = API(kernel32, GetTickCount)();      /* (0x10000: the size is what to reserve) */
  API(kernel32, WaitForSingleObject)(h, 5000); DWORD t1 = API(kernel32, GetTickCount)(); API(kernel32, CloseHandle)(h);
  check("the clock goes on while a thread is in a new part of its stack", deep_done && t1 - t0 >= 100 && t1 - t0 < 5000);
}
/* what the system says about itself: the page every Windows program may read at 0x7FFE0000, the firmware's tables, the network (fastfetch reads all of these) */
IMP(kernel32, U64, GetTickCount64, (void))
IMP(kernel32, U32, GetSystemFirmwareTable, (U32, U32, void*, U32))
IMP(kernel32, HANDLE, CreateFileA, (const char*, DWORD, DWORD, void*, DWORD, DWORD, HANDLE))
IMP(iphlpapi, U32, GetUnicastIpAddressTable, (U64, void**))
IMP(iphlpapi, U32, GetIpForwardTable2, (U64, void**))
IMP(iphlpapi, void, FreeMibTable, (void*))
IMP(kernel32, BOOL, GetConsoleScreenBufferInfo, (HANDLE, void*))
IMP(msvcrt, char***, __p__environ, (void))
IMP(msvcrt, unsigned short***, __p___wargv, (void))
IMP(kernel32, void*, VirtualAlloc, (void*, U64, DWORD, DWORD))
IMP(kernel32, BOOL, GetExitCodeProcess, (HANDLE, DWORD*))
IMP(bcrypt, int, BCryptGenRandom,(void*, void*, DWORD, DWORD))
static void system_checks(void){
  short ci[11] = {0}; int ok = API(kernel32, GetConsoleScreenBufferInfo)((HANDLE)7, ci);
  check("the console's size and window agree", ok && ci[0] >= 20 && ci[1] >= 4 && ci[5] == 0 && ci[6] == 0 && ci[7] - ci[5] + 1 == ci[0] && ci[8] - ci[6] + 1 == ci[1]);
  int home = 0; char **env = *API(msvcrt, __p__environ)(); for(int i = 0; env && env[i]; i++) if(!strcmp(env[i], "USERPROFILE=C:\\")) home = 1;
  check("the C runtime's list of environment variables", home);
  volatile U32 *us = (volatile U32*)0x7FFE0000ull; U64 up = *(volatile U64*)(us + 0x320/4), now = API(kernel32, GetTickCount64)();
  check("the shared page says Windows 10 on AMD64", us[0x26C/4] == 10 && us[0x260/4] == 19045 && ((volatile unsigned short*)us)[0x26A/2] == 9);
  check("the shared page's clock is the tick count", up <= now && now - up < 200);
  check("the shared page knows the memory", us[0x2E8/4] >= 0x8000 && us[0x2E8/4] < 0x10000000);
  static unsigned char t[70000]; U32 n = API(kernel32, GetSystemFirmwareTable)(0x52534D42, 0, 0, 0), m = n && n <= sizeof t ? API(kernel32, GetSystemFirmwareTable)(0x52534D42, 0, t, sizeof t) : 0;
  check("the firmware's tables (SMBIOS) are found", n > 12 && m == n && *(U32*)(t + 4) == n - 8);
  void *a = 0, *b = 0; U64 junk = 0x140210002ull; U32 e1 = API(iphlpapi, GetUnicastIpAddressTable)(junk, &a), e2 = API(iphlpapi, GetIpForwardTable2)(junk, &b);      /* AF_INET in 16 bits, the rest of the register is junk */
  check("the address family is 16 bits", e1 == e2 && (e1 == 0 ? *(U32*)a == 1 && *(U32*)b == 1 : e1 == 1168 && !a && !b)); if(a) API(iphlpapi, FreeMibTable)(a); if(b) API(iphlpapi, FreeMibTable)(b);
  HANDLE h = API(kernel32, CreateFileA)("C:\\", 0, 3, 0, 3, 0x02000000, 0); check("C:\\ itself can be opened", h != (HANDLE)-1ll); if(h != (HANDLE)-1ll) API(kernel32, CloseHandle)(h);
  unsigned char r[3][16]; API(bcrypt, BCryptGenRandom)(0, r[0], 16, 2); U64 t0 = API(kernel32, GetTickCount64)(); for(int i = 0; i < 20; i++) API(bcrypt, BCryptGenRandom)(0, r[1 + (i & 1)], 16, 2);      /* (the first one seeds the generator) */
  check("random numbers are quick, also without RDRAND", API(kernel32, GetTickCount64)() - t0 < 300 && memcmp(r[0], r[1], 16) && memcmp(r[1], r[2], 16));
}
/* fibers: two that take turns with the thread, each with its own stack, registers, floating point and FLS */
IMP(kernel32, void*, CreateFiberEx, (U64, U64, DWORD, void*, void*))
IMP(kernel32, void*, ConvertThreadToFiberEx, (void*, DWORD))
IMP(kernel32, BOOL, ConvertFiberToThread, (void))
IMP(kernel32, BOOL, IsThreadAFiber, (void))
IMP(kernel32, void, SwitchToFiber, (void*))
IMP(kernel32, void, DeleteFiber, (void*))
IMP(kernel32, DWORD, FlsAlloc, (void*))
IMP(kernel32, BOOL, FlsFree, (DWORD))
IMP(kernel32, void*, FlsGetValue, (DWORD))
IMP(kernel32, void*, FlsGetValue2, (DWORD))
IMP(kernel32, void, SetLastError, (DWORD))
IMP(kernel32, BOOL, FlsSetValue, (DWORD, void*))
static void *fib[3]; static int fib_turns, fib_bad, fls_gone; static DWORD fib_fls;
static void WINAPI fls_end(void *v){ fls_gone += (int)(U64)v; }
static void WINAPI fiber_fn(void *arg){
  int me = (int)(U64)arg; double d = me * 1.5; U64 x = me * 1000; if(API(kernel32, FlsGetValue)(fib_fls)) fib_bad++; API(kernel32, FlsSetValue)(fib_fls, arg);
  for(int i = 0;; i++){ char here; U64 lo = 0, hi = 0; __asm__("movq %%gs:16,%0; movq %%gs:8,%1" : "=r"(lo), "=r"(hi)); if((U64)&here < lo || (U64)&here >= hi) fib_bad++;
    if(d != me * 1.5 + i * 0.25 || x != (U64)me * 1000 + i || API(kernel32, FlsGetValue)(fib_fls) != arg || *(void**)({ void *p; __asm__("movq %%gs:0x20,%0" : "=r"(p)); p; }) != arg) fib_bad++;
    d += 0.25; x++; fib_turns++; API(kernel32, SwitchToFiber)(fib[me == 1 ? 2 : 0]); }
}
static void fiber_checks(void){
  fib_fls = API(kernel32, FlsAlloc)((void*)fls_end); int was = API(kernel32, IsThreadAFiber)(); API(kernel32, FlsSetValue)(fib_fls, (void*)100ull);
  fib[0] = API(kernel32, ConvertThreadToFiberEx)(0, 0); for(int i = 1; i < 3; i++) fib[i] = API(kernel32, CreateFiberEx)(0, 0x40000, 1, (void*)fiber_fn, (void*)(U64)i); double keep = 0.5;
  if(fib[0] && fib[1] && fib[2]) for(int i = 0; i < 1000; i++){ API(kernel32, SwitchToFiber)(fib[1]); keep += 1; if(API(kernel32, FlsGetValue)(fib_fls) != (void*)100ull) fib_bad++; }
  check("fibers take turns, each with its own stack and values", !was && API(kernel32, IsThreadAFiber)() && fib_turns == 2000 && !fib_bad && keep == 1000.5);
  API(kernel32, DeleteFiber)(fib[1]); API(kernel32, DeleteFiber)(fib[2]); API(kernel32, FlsSetValue)(fib_fls, 0);
  API(kernel32, FlsSetValue)(fib_fls, (void*)77ull); API(kernel32, SetLastError)(1234); void *two = API(kernel32, FlsGetValue2)(fib_fls);
  check("FlsGetValue2 gives the value and keeps the last error", two == (void*)77ull && API(kernel32, GetLastError)() == 1234); API(kernel32, FlsSetValue)(fib_fls, 0);
  check("a fiber's FLS values are ended with it", fls_gone == 3 && API(kernel32, ConvertFiberToThread)() && !API(kernel32, IsThreadAFiber)()); API(kernel32, FlsFree)(fib_fls);
}
/* Firefox puts a pointer of its own into argv[0].It is gone after the program's end, and freeing it killed whoever started the next program
   with the same process id: `apitest3 argv` does as Firefox does, and is started three times */
static int start_argv(U32 *pid){
  char si[104] = {0}; *(U32*)si = 104; struct { HANDLE p, t; U32 pid, tid; } pi = {0}; char cmd[] = "apitest3.exe argv"; DWORD code = 99;
  if(!API(kernel32, CreateProcessA)(0, cmd, 0, 0, 0, 0, 0, 0, si, (PROCESS_INFORMATION*)&pi)) return 0;
  API(kernel32, WaitForSingleObject)(pi.p, 10000); API(kernel32, GetExitCodeProcess)(pi.p, &code); API(kernel32, CloseHandle)(pi.p); API(kernel32, CloseHandle)(pi.t); *pid = pi.pid; return code == 7;
}
static void argv_checks(void){ U32 a = 0, b = 0, c = 0; int ok = start_argv(&a) && start_argv(&b) && start_argv(&c); check("a program's own argv[0] does not trouble the next program", ok); if(verbose) printf("  (process ids %u, %u, %u)\n", a, b, c); }
static void own_argv(void){ unsigned short **v = *API(msvcrt, __p___wargv)(); void *p = API(kernel32, VirtualAlloc)(0, 65536, 0x3000, 4); if(v && p) v[0] = (unsigned short*)((char*)p + 256); }
static LRESULT WINAPI wndproc(HANDLE h, UINT m, WPARAM wp, LPARAM lp){
  if(m == WM_PAINT){ PAINTSTRUCT ps; HANDLE dc = API(user32, BeginPaint)(h, &ps); if(dc) showcase(dc); API(user32, EndPaint)(h, &ps); return 0; }
  if(m == WM_DESTROY){ API(user32, PostQuitMessage)(0); return 0; }
  return API(user32, DefWindowProcA)(h, m, wp, lp);
}
/* what programs built on winit (egui) and SwiftShader's Vulkan count on */
IMP(user32, BOOL, IsWindowVisible, (HANDLE))
IMP(user32, BOOL, RedrawWindow, (HANDLE, const void*, HANDLE, UINT))
IMP(user32, BOOL, PostMessageA, (HANDLE, UINT, WPARAM, LPARAM))
IMP(user32, HANDLE, GetWindowDC, (HANDLE))
IMP(user32, BOOL, DestroyWindow, (HANDLE))
IMP(gdi32, DWORD, SetPixel, (HANDLE, int, int, DWORD))
IMP(gdi32, DWORD, GetPixel, (HANDLE, int, int))
static LRESULT WINAPI plainproc(HANDLE h, UINT m, WPARAM wp, LPARAM lp){ return API(user32, DefWindowProcA)(h, m, wp, lp); }
IMP(user32, HANDLE, SetWindowsHookExA, (int, void *, HANDLE, DWORD))
IMP(user32, int, UnhookWindowsHookEx, (HANDLE))
IMP(user32, LRESULT, CallNextHookEx, (HANDLE, int, WPARAM, LPARAM))
IMP(user32, HANDLE, WindowFromDC, (HANDLE))
IMP(user32, LRESULT, SendMessageA, (HANDLE, UINT, WPARAM, LPARAM))
IMP(kernel32, DWORD, GetCurrentThreadId, (void))
static int hook_order; static HANDLE hook1, hook2;                     /* digits: which ran, in order */
static LRESULT WINAPI hookproc1(int code, WPARAM wp, LPARAM lp){ if(!code && *(UINT*)(lp + 16) == 0x401) hook_order = hook_order * 10 + 1; return API(user32, CallNextHookEx)(hook1, code, wp, lp); }
static LRESULT WINAPI hookproc2(int code, WPARAM wp, LPARAM lp){ if(!code && *(UINT*)(lp + 16) == 0x401 && *(U64*)(lp + 8) == 7 && *(U64*)lp == 8) hook_order = hook_order * 10 + 2; return API(user32, CallNextHookEx)(hook2, code, wp, lp); }
static void hook_checks(HANDLE w, HANDLE dc){
  DWORD t = API(kernel32, GetCurrentThreadId)(); hook1 = API(user32, SetWindowsHookExA)(4, hookproc1, 0, t); hook2 = API(user32, SetWindowsHookExA)(4, hookproc2, 0, t);      /* WH_CALLWNDPROC */
  API(user32, SendMessageA)(w, 0x401, 7, 8); int both = hook_order; API(user32, UnhookWindowsHookEx)(hook2); API(user32, SendMessageA)(w, 0x401, 7, 8);
  check("SetWindowsHookEx: the newest hook first, then the next", hook1 && hook2 && both == 21 && hook_order == 211 && API(user32, UnhookWindowsHookEx)(hook1) && !API(user32, UnhookWindowsHookEx)(hook1));
  check("WindowFromDC", API(user32, WindowFromDC)(dc) == w && !API(user32, WindowFromDC)(0));
}
/* SendMessage between threads: the procedure runs in the window's own thread, and the sender takes what is sent to it meanwhile */
IMP(user32, BOOL, IsWindow, (HANDLE))
IMP(advapi32, BOOL, OpenProcessToken, (HANDLE, DWORD, HANDLE*))
IMP(advapi32, BOOL, GetTokenInformation, (HANDLE, int, void*, DWORD, DWORD*))
static HANDLE other_w, main_w; static DWORD seen_tid, back_tid; static volatile int other_go;
static LRESULT WINAPI tidproc(HANDLE h, UINT m, WPARAM wp, LPARAM lp){
  if(m == 0x8001){ seen_tid = API(kernel32, GetCurrentThreadId)(); return API(user32, SendMessageA)(main_w, 0x8002, wp + 1, 0) * 2; }
  if(m == 0x8002){ back_tid = API(kernel32, GetCurrentThreadId)(); return (LRESULT)wp + 10; }
  return API(user32, DefWindowProcA)(h, m, wp, lp);
}
static DWORD WINAPI other_thread(void *tid){
  *(DWORD *)tid = API(kernel32, GetCurrentThreadId)(); other_w = API(user32, CreateWindowExA)(0, "WTID", "", 0x80000000u, 0, 0, 10, 10, 0, 0, 0, 0); other_go = 1;
  MSG m; while(API(user32, GetMessageA)(&m, 0, 0, 0) && m.message != 0x8003) API(user32, DispatchMessageA)(&m);
  API(user32, DestroyWindow)(other_w); return 0;
}
static void thread_message_checks(void){
  WNDCLASSA wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = tidproc; wc.lpszClassName = "WTID"; API(user32, RegisterClassA)(&wc); DWORD tid = 0;
  main_w = API(user32, CreateWindowExA)(0, "WTID", "", 0x80000000u, 0, 0, 10, 10, 0, 0, 0, 0); HANDLE t = API(kernel32, CreateThread)(0, 0x100000, other_thread, &tid, 0x10000, 0);
  for(int i = 0; i < 500 && !other_go; i++) API(kernel32, Sleep)(1);
  LRESULT r = API(user32, SendMessageA)(other_w, 0x8001, 5, 0);
  check("SendMessage runs in the thread of the window", r == 32 && tid && seen_tid == tid);
  check("a thread that waits in SendMessage takes what is sent to it", back_tid == API(kernel32, GetCurrentThreadId)());
  API(user32, PostMessageA)(other_w, 0x8003, 0, 0); API(kernel32, WaitForSingleObject)(t, 2000); HANDLE old = main_w; API(user32, DestroyWindow)(main_w);
  main_w = API(user32, CreateWindowExA)(0, "WTID", "", 0x80000000u, 0, 0, 10, 10, 0, 0, 0, 0);
  check("the handle of a window that is gone is not that of a new one", main_w && main_w != old && !API(user32, IsWindow)(old) && API(user32, IsWindow)(main_w)); API(user32, DestroyWindow)(main_w);
  HANDLE tok = 0; U64 sid[10]; memset(sid, 0xAB, sizeof sid); DWORD n = 0; API(advapi32, OpenProcessToken)((HANDLE)-1, 8, &tok);
  check("GetTokenInformation: no app container (a whole null pointer)", API(advapi32, GetTokenInformation)(tok, 31, sid, sizeof sid, &n) && n >= 8 && !sid[0]);
}
/* `apitest3 bigmem`, started by wowtest: threads whose stacks are in gigabytes of the address space that nobody used before, while a 32-bit program runs */
static DWORD WINAPI bigmem_thread(void *p){ volatile char b[20000]; for(int i = 0; i < 150; i++){ b[(i * 997) % 20000] = (char)i; API(kernel32, Sleep)(1); } (void)p; return 0; }
static int bigmem(void){
  HANDLE t[4]; for(int i = 0; i < 4; i++){ if(!API(kernel32, VirtualAlloc)(0, 3ull << 30, 0x2000, 4)) return 1; t[i] = API(kernel32, CreateThread)(0, 0x100000, bigmem_thread, 0, 0, 0); if(!t[i]) return 2; }
  for(int i = 0; i < 4; i++) if(API(kernel32, WaitForSingleObject)(t[i], 20000)) return 3; return 9;
}
static void window_checks(void){ thread_message_checks();
  WNDCLASSA wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = plainproc; wc.lpszClassName = "WPLAIN"; API(user32, RegisterClassA)(&wc); MSG m;
  HANDLE w = API(user32, CreateWindowExA)(0, "WPLAIN", "", 0x80000000u, 10, 10, 100, 80, 0, 0, 0, 0), kid = API(user32, CreateWindowExA)(0, "WPLAIN", "", 0x50000000u, 0, 0, 10, 10, w, 0, 0, 0);
  check("a hidden window and what is in it are not visible", w && kid && !API(user32, IsWindowVisible)(w) && !API(user32, IsWindowVisible)(kid));
  HANDLE dc = API(user32, GetWindowDC)(w); API(user32, MoveWindow)(w, 10, 10, 300, 200, 0); API(gdi32, SetPixel)(dc, 250, 150, 0x563412);
  check("a window's DC grows with the window", API(gdi32, GetPixel)(dc, 250, 150) == 0x563412);
  while(API(user32, PeekMessageA)(&m, 0, 0, 0, 1)){}
  API(user32, RedrawWindow)(w, 0, 0, 2); int got = API(user32, PeekMessageA)(&m, w, 0, 0, 1) && m.message == WM_PAINT;
  check("RedrawWindow(RDW_INTERNALPAINT) brings a WM_PAINT", got);
  API(user32, PostMessageA)(w, 0x100, 'A', (LPARAM)(0x1E0001 | (U64)'a' << 32)); API(user32, PostMessageA)(w, 0x101, 'A', (LPARAM)0xC01E0001u);     /* (the character rides in the upper half in Willows) */
  got = API(user32, PeekMessageA)(&m, w, 0x100, 0x109, 1) && m.message == 0x100; API(user32, TranslateMessage)(&m);
  check("a key's character comes before the key's release", got && API(user32, PeekMessageA)(&m, w, 0x100, 0x109, 1) && m.message == 0x102 && m.wParam == 'a' && API(user32, PeekMessageA)(&m, w, 0x100, 0x109, 1) && m.message == 0x101);
  hook_checks(w, dc); API(user32, DestroyWindow)(w);
}
/* Russian: text between UTF-16, UTF-8 and the old code pages, file names, letters' case, and dates as Windows writes them */
typedef struct { DWORD attr, ct[2], at[2], wt[2], sizeHigh, sizeLow, r0, r1; WCHAR name[260], alt[14]; } FINDW;
IMP(kernel32, int, MultiByteToWideChar, (UINT, DWORD, const char*, int, WCHAR*, int))
IMP(kernel32, int, WideCharToMultiByte, (UINT, DWORD, const WCHAR*, int, char*, int, const char*, BOOL*))
IMP(kernel32, HANDLE, FindFirstFileW, (const WCHAR*, FINDW*))
IMP(kernel32, int, lstrcmpiW, (const WCHAR*, const WCHAR*))
IMP(kernel32, int, GetDateFormatEx, (const WCHAR*, DWORD, const SYSTEMTIME*, const WCHAR*, WCHAR*, int, const WCHAR*))
IMP(kernel32, DWORD, LocaleNameToLCID, (const WCHAR*, DWORD))
IMP(kernel32, DWORD, GetUserDefaultLCID, (void))
IMP(kernel32, int, GetUserDefaultLocaleName, (WCHAR*, int))
IMP(user32, WCHAR*, CharUpperW, (WCHAR*))
static int same(const WCHAR *a, const WCHAR *b){ while(*a && *a == *b){ a++; b++; } return *a == *b; }
static void text_checks(void){
  WCHAR w[64]; char b[64]; BOOL lost = 0;
  int n = API(kernel32, MultiByteToWideChar)(65001, 0, u8"Ёж, мир", -1, w, 64), m = API(kernel32, WideCharToMultiByte)(65001, 0, w, -1, b, 64, 0, 0);
  check("UTF-8 to UTF-16 and back", n == 8 && same(w, W("Ёж, мир")) && m == 13 && !strcmp(b, u8"Ёж, мир"));
  n = API(kernel32, MultiByteToWideChar)(1251, 0, "\xCF\xF0\xE8\xE2\xE5\xF2 \xA8", -1, w, 64); m = API(kernel32, WideCharToMultiByte)(1251, 0, W("Ёж漢"), -1, b, 64, 0, &lost);
  check("code page 1251", n == 9 && same(w, W("Привет Ё")) && m == 4 && !strcmp(b, "\xA8\xE6?") && lost);
  n = API(kernel32, WideCharToMultiByte)(65001, 0, W("мир"), -1, b, 5, 0, 0); check("a buffer that is too small is an error, not half a letter", !n && API(kernel32, GetLastError)() == 122);
  const char *old = u8"C:\\Temp\\Письмо маме.txt"; API(kernel32, CreateDirectoryA)("C:\\Temp", 0); DWORD k = 0; FINDW fd;
  HANDLE h = API(kernel32, CreateFileW)(W("C:\\Temp\\Письмо маме.txt"), 0x40000000, 0, 0, 2, 0, 0); API(kernel32, WriteFile)(h, "hello", 5, &k, 0); API(kernel32, CloseHandle)(h);
  check("a Russian file name, and the same in capitals", has_text(old, "hello") && has_text(u8"C:\\TEMP\\ПИСЬМО МАМЕ.TXT", "hello"));
  h = API(kernel32, FindFirstFileW)(W("C:\\Temp\\письмо*.txt"), &fd); check("FindFirstFileW gives the name as it was written", h != (HANDLE)~0ull && same(fd.name, W("Письмо маме.txt")));
  API(kernel32, FindClose)(h); check("DeleteFile", API(kernel32, DeleteFileA)(old) && !has_text(old, "hello"));
  WCHAR up[] = u"ёлка, été"; check("capital letters", same(API(user32, CharUpperW)(up), W("ЁЛКА, ÉTÉ")) && !API(kernel32, lstrcmpiW)(W("Ёлка"), W("ёЛКА")));
  SYSTEMTIME t = {2027, 1, 0, 2, 0, 0, 0, 0}; n = API(kernel32, GetDateFormatEx)(W("ru-RU"), 0, &t, W("dddd, d MMMM yyyy"), w, 64, 0);
  check("a date in Russian", n && same(w, W("суббота, 2 января 2027")) && API(kernel32, LocaleNameToLCID)(W("ru-RU"), 0) == 0x419);
}
/* `apitest3 language`: what programs are told about the user's language, and a text of Willows' own (TESTS.sh, after Russian was chosen in Settings) */
static int language(void){
  WCHAR w[16]; char b[32] = "", d[64] = ""; SYSTEMTIME t = {2027, 1, 0, 2, 0, 0, 0, 0}; API(kernel32, GetUserDefaultLocaleName)(w, 16); API(kernel32, WideCharToMultiByte)(65001, 0, w, -1, b, 32, 0, 0);
  API(kernel32, GetDateFormatA)(0x400, 2, &t, 0, d, 64); printf("%04x %s, %s, %s\n", API(kernel32, GetUserDefaultLCID)(), b, d, T("Delete")); return 0;
}
/* `apitest3 taskbar`: the taskbar at each side of the screen (TESTS.sh): what programs are told about the room that is left, and that their windows use it */
IMP(user32, int, GetSystemMetrics, (int))
IMP(user32, BOOL, GetWindowRect, (HANDLE, RECT*))
IMP(user32, BOOL, SystemParametersInfoA, (UINT, UINT, void*, UINT))
IMP(user32, BOOL, GetMonitorInfoA, (HANDLE, void*))
IMP(shell32, U64, SHAppBarMessage, (DWORD, void*))
static int sized; static LRESULT WINAPI barproc(HANDLE h, UINT m, WPARAM wp, LPARAM lp){ if(m == WM_SIZE) sized = (int)(lp & 0xFFFF); return API(user32, DefWindowProcA)(h, m, wp, lp); }
static void pump(void){ MSG m; for(int i = 0; i < 20; i++){ while(API(user32, PeekMessageA)(&m, 0, 0, 0, 1)) API(user32, DispatchMessageA)(&m); API(kernel32, Sleep)(5); } }
static int taskbar(void){
  static const char *const side[4] = {"at the bottom", "at the top", "on the left", "on the right"}; static const int edge[4] = {3, 1, 0, 2}; char s[80], v[4] = "0", was[8] = "0"; RECT a, w; API(kernel32, WillowsGetSetting)("taskbar_pos", was, sizeof was); HANDLE hi = API(kernel32, GetModuleHandleA)(0);
  WNDCLASSA wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = barproc; wc.hInstance = hi; wc.lpszClassName = "WBARTEST"; API(user32, RegisterClassA)(&wc);
  int sw = API(user32, GetSystemMetrics)(0), sh = API(user32, GetSystemMetrics)(1);
  HANDLE big = API(user32, CreateWindowExA)(0, "WBARTEST", "big", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 200, 200, 300, 200, 0, 0, hi, 0); API(user32, ShowWindow)(big, 3); pump();
  for(int k = 1; k <= 4; k++){ int p = k & 3, room = k == 4 ? 48 : 68;           /* (last at the bottom again, thin and from edge to edge) */
    v[0] = '0' + p; sized = 0; if(k == 4){ API(kernel32, WillowsSetSetting)("taskbar_full", "1"); API(kernel32, WillowsSetSetting)("taskbar_size", "0"); } API(kernel32, WillowsSetSetting)("taskbar_pos", v); pump();
    RECT r = {p == 2 ? room : 0, p == 1 ? room : 0, p == 3 ? sw - room : sw, p == 0 ? sh - room : sh}; API(user32, SystemParametersInfoA)(0x30, 0, &a, 0);
    snprintf(s, sizeof s, "the work area, taskbar %s", side[p]); check(s, !memcmp(&a, &r, sizeof a));
    DWORD mi[10] = {40}; API(user32, GetMonitorInfoA)((HANDLE)0x1234, mi); U64 ab[6] = {48}; API(shell32, SHAppBarMessage)(5, ab); U32 *e = (U32 *)ab; int *b = (int *)ab + 6;
    snprintf(s, sizeof s, "GetMonitorInfo and SHAppBarMessage, taskbar %s", side[p]); check(s, !memcmp(mi + 5, &r, sizeof r) && (int)e[5] == edge[p] && (p < 2 ? b[3] - b[1] : b[2] - b[0]) == room);
    API(user32, GetWindowRect)(big, &w); snprintf(s, sizeof s, "a maximized window fits itself in, taskbar %s", side[p]); check(s, !memcmp(&w, &r, sizeof r) && sized > 0 && sized <= r.right - r.left);
    HANDLE h = API(user32, CreateWindowExA)(0, "WBARTEST", "small", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 0, 0, 300, 200, 0, 0, hi, 0); API(user32, GetWindowRect)(h, &w); API(user32, DestroyWindow)(h);
    snprintf(s, sizeof s, "a window at 0, 0 is not under it, taskbar %s", side[p]); check(s, w.left == r.left && w.top == r.top && w.right - w.left == 300); }
  API(kernel32, WillowsSetSetting)("taskbar_full", "0"); API(kernel32, WillowsSetSetting)("taskbar_size", "1"); API(kernel32, WillowsSetSetting)("taskbar_pos", was); API(user32, DestroyWindow)(big);
  printf("%s: %d of %d checks passed\n", fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED", total - fails, total); return fails != 0;
}
int main(int argc, char **argv){
  if(argc > 1 && !strcmp(argv[1], "language")) return language();
  if(argc > 1 && !strcmp(argv[1], "taskbar")) return taskbar();
  if(argc > 1 && !strcmp(argv[1], "bigmem")) return bigmem();
  if(argc > 1 && !strcmp(argv[1], "argv")){ own_argv(); return 7; }
  if(argc > 1 && !strcmp(argv[1], "gdi")){
    HANDLE hi = API(kernel32, GetModuleHandleA)(0); WNDCLASSA wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = wndproc; wc.hInstance = hi; wc.lpszClassName = "WGDITEST"; wc.hCursor = API(user32, LoadCursorA)(0, (const char*)32512ull); API(user32, RegisterClassA)(&wc);
    wnd = API(user32, CreateWindowExA)(0, "WGDITEST", "GDI showcase", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 660, 470, 0, 0, hi, 0);
    MSG msg; while(API(user32, GetMessageA)(&msg, 0, 0, 0)){ API(user32, TranslateMessage)(&msg); API(user32, DispatchMessageA)(&msg); } return 0;
  }
  verbose = argc > 1; run_checks(); exception_checks(); path_checks(); stack_checks(); system_checks(); fiber_checks(); window_checks(); text_checks(); argv_checks(); printf("\n%s: %d of %d checks passed\n", fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED", total - fails, total); return fails;
}
