/* Install or update Willows on a drive inside this PC. The kernel does the work and has the last word on what may be written to
   (src/install.c); this window shows what is on every drive, asks, and shows how far it is.
     winstall            the window
     winstall -list      the drives, as text (for the Terminal and TESTS.sh)
     winstall -update    update without a window, from the newest Willows disk plugged in (keeps the files) */
#include <stdio.h>
#include <string.h>
#include "winui.h"

struct disk { int d; unsigned flags; unsigned long long sectors, built; char name[44], version[64], what[220]; };   /* (the same in src/install.c) */
#define WM_TIMER 0x113
#define F_BOOT 1
#define F_USB 2
#define F_WILLOWS 4
#define F_SMALL 8
IMP(kernel32, int, WillowsDisks, (struct disk*, int))
IMP(kernel32, int, WillowsInstallStart, (int, int, unsigned long long, int, int, const char*))
IMP(kernel32, int, WillowsInstallStep, (char*, int))
IMP(kernel32, int, WillowsInstallError, (char*, int))
IMP(kernel32, unsigned, WillowsDiskTrouble, (void))

enum { CHOOSE, CONFIRM, WORK, FINISHED, FAILED };
static struct disk D[16]; static int nd, count, page, hover = -1;
static HANDLE hwnd, f_ui, f_big, f_small, f_bold; static int cw = 760, ch = 560;
static int from, to, erase, files = 1, percent; static char typed[16], step[120], err[200];

/* ---- buttons: drawn by paint(), which also remembers where they are ---- */
enum { B_NONE, B_BACK, B_GO, B_FILES, B_OFF, B_RESTART, B_CLOSE, B_ERASE = 100, B_UPDATE = 200 };
static struct { int x, y, w, h, id; } B[40]; static int nb;
static void fill(HANDLE dc, int x, int y, int w, int h, unsigned c){ if(w <= 0 || h <= 0) return; RECT r = {x, y, x + w, y + h}; HANDLE b = API(gdi32, CreateSolidBrush)(c); API(user32, FillRect)(dc, &r, b); API(gdi32, DeleteObject)(b); }
static void text(HANDLE dc, HANDLE f, int x, int y, const char *s, unsigned c){ API(gdi32, SelectObject)(dc, f); API(gdi32, SetTextColor)(dc, c); API(gdi32, TextOutA)(dc, x, y, s, (int)strlen(s)); }
static int width(HANDLE dc, HANDLE f, const char *s){ SIZE z = {0, 0}; API(gdi32, SelectObject)(dc, f); API(gdi32, GetTextExtentPoint32A)(dc, s, (int)strlen(s), &z); return z.cx; }
static HANDLE font(int px, int bold){ return API(gdi32, CreateFontA)(-px, 0, 0, 0, bold ? 700 : 400, 0, 0, 0, 0, 0, 0, 0, 0, "Open Sans"); }
static void hot(int x, int y, int w, int h, int id){ if(nb < 40){ B[nb].x = x; B[nb].y = y; B[nb].w = w; B[nb].h = h; B[nb++].id = id; } }
static int button(HANDLE dc, int right, int y, const char *s, int id, int kind){          /* kind: 0 plain, 1 blue, 2 red, 3 off; returns its left edge */
  static const unsigned bg[] = {0xF0EDEA, 0xEB6325, 0x2626DC, 0xE8E6E4}, over[] = {0xE4DFDB, 0xD84E1D, 0x1C1CB9, 0xE8E6E4}, fg[] = {0x374151, 0xFFFFFF, 0xFFFFFF, 0xA8A29E};
  int w = width(dc, f_ui, s) + 32, x = right - w; fill(dc, x, y, w, 36, hover == id ? over[kind] : bg[kind]); text(dc, f_ui, x + 16, y + 8, s, fg[kind]);
  if(kind != 3) hot(x, y, w, 36, id);
  return x;
}
static int lines(HANDLE dc, HANDLE f, int x, int y, int w, const char *s, unsigned c, int max){            /* wrapped text; returns the y after it */
  char l[300]; int n = 0; l[0] = 0;
  while(*s && max > 0){
    int k = 0; while(s[k] && s[k] != ' ' && s[k] != '\n') k++;
    int was = n; if(n + k + 2 >= (int)sizeof l) k = (int)sizeof l - n - 2;
    if(n) l[n++] = ' ';
    memcpy(l + n, s, (size_t)k); n += k; l[n] = 0;
    if(was && width(dc, f, l) > w){ l[was] = 0; text(dc, f, x, y, l, c); y += 22; max--; memcpy(l, s, (size_t)k); n = k; l[n] = 0; }
    s += k; if(*s == '\n'){ text(dc, f, x, y, l, c); y += 22; max--; n = 0; l[0] = 0; }
    if(*s) s++;
  }
  if(n && max > 0){ text(dc, f, x, y, l, c); y += 22; }
  return y;
}
static void size_text(char *o, size_t n, unsigned long long sectors){ snprintf(o, n, "%llu GB", (sectors + 976562) / 1953125); }

/* ---- what can be done with drive i? ---- */
static int newest(int not){ int b = -1; for(int i = 0; i < nd; i++) if(i != not && (D[i].flags & F_WILLOWS) && (b < 0 || D[i].built > D[b].built)) b = i; return b; }   /* the Willows disk to update from */
static int boot(void){ for(int i = 0; i < nd; i++) if(D[i].flags & F_BOOT) return i; return -1; }
static int can_update(int i, char *say, size_t n){                        /* the index to update from, or -1 and why not */
  int s = newest(i); say[0] = 0;
  if(s < 0) snprintf(say, n, "To update, plug in a stick with a newer Willows.");
  else if(D[s].built == D[i].built) snprintf(say, n, "Up to date: the same version as on %s.", D[s].flags & F_USB ? "the stick" : D[s].name);
  else if(D[s].built < D[i].built) snprintf(say, n, "Newer than the Willows on %s.", D[s].flags & F_USB ? "the stick" : D[s].name);
  else { snprintf(say, n, "Update to %s.", D[s].version[0] ? D[s].version : "the version on the stick"); return s; }
  return -1;
}
static int can_erase(int i){ int b = boot(); return b >= 0 && b != i && !(D[i].flags & (F_USB | F_SMALL)); }
static void look(void){ nd = API(kernel32, WillowsDisks)(D, 16); count = API(kernel32, WillowsDisks)(0, 0); }

static const char *no_drive(void){                                        /* no drive: what to do about it */
  unsigned t = API(kernel32, WillowsDiskTrouble)();
  if(t & 3) return t & 2 ?
    "Willows cannot see the drive inside this PC, because its drive controller is in RAID mode.\nOpen the PC's BIOS settings (often F2 or Del right after turning it on), look for the SATA or drive settings, choose AHCI instead of RAID, save, and come back here. (A Windows that is on the drive may not start any more after that, until it is changed back.)" :
    "Willows cannot see the drive inside this PC, because its drive controller is in the old IDE mode.\nOpen the PC's BIOS settings (often F2 or Del right after turning it on), look for the SATA or drive settings, choose AHCI instead of IDE, save, and come back here. (A Windows that is on the drive may not start any more after that, until it is changed back.)";
  if(t & 4) return "The drive inside this PC is an NVMe one, which Willows cannot use yet.";
  return "No drive inside this PC that Willows can use. It knows SATA and old IDE drives; NVMe drives not yet.";
}
static void paint_choose(HANDLE dc){
  int y = 74, shown = 0;
  y = lines(dc, f_ui, 28, y, cw - 56, "Put Willows on a drive inside this PC, so that it starts without the stick, or update the Willows that is already there.", 0x6B7280, 3) + 10;
  for(int i = 0; i < nd; i++){ struct disk *d = &D[i]; char sz[32], b[340]; if(d->flags & F_USB) continue;
    shown++; fill(dc, 28, y, cw - 56, 128, 0xE5E1DC); fill(dc, 30, y + 2, cw - 60, 124, 0xFFFFFF);
    size_text(sz, sizeof sz, d->sectors); snprintf(b, sizeof b, "%s, %s", d->name, sz); text(dc, f_bold, 46, y + 12, b, 0x1F2937);
    if(d->flags & F_WILLOWS){
      char say[160]; int s = can_update(i, say, sizeof say);
      snprintf(b, sizeof b, "Willows%s%s%s", d->version[0] ? ", " : "", d->version, d->flags & F_BOOT ? " - running now" : ""); text(dc, f_ui, 46, y + 38, b, 0x374151);
      text(dc, f_small, 46, y + 62, say, 0x6B7280);
      int x = cw - 46; if(s >= 0) x = button(dc, x, y + 82, "Update (keeps your files)", B_UPDATE + i, 1) - 10;
      if(can_erase(i)) button(dc, x, y + 82, "Erase and install again...", B_ERASE + i, 0);
    } else {
      snprintf(b, sizeof b, "On it: %s", d->what); lines(dc, f_ui, 46, y + 38, cw - 92, b, 0x374151, 2);
      if(can_erase(i)) button(dc, cw - 46, y + 82, "Install Willows here...", B_ERASE + i, 1);
      else text(dc, f_small, 46, y + 92, d->flags & F_SMALL ? "Too small for Willows." : d->flags & F_BOOT ? "" : "Start this PC from a Willows stick to install.", 0x6B7280);
    }
    y += 140;
  }
  if(!shown) lines(dc, f_ui, 28, y, cw - 56, no_drive(), 0x1F2937, 9);
}
static void paint_confirm(HANDLE dc){
  struct disk *t = &D[to]; char b[420], sz[32]; size_text(sz, sizeof sz, t->sectors); int y = 78;
  snprintf(b, sizeof b, "Everything on %s (%s) will be erased, for good.", t->name, sz); y = lines(dc, f_bold, 28, y, cw - 56, b, 0x2626DC, 2) + 6;
  snprintf(b, sizeof b, "On it now: %s", t->what); y = lines(dc, f_ui, 28, y, cw - 56, b, 0x1F2937, 4) + 14;
  fill(dc, 28, y, 22, 22, 0x9CA3AF); fill(dc, 30, y + 2, 18, 18, files ? 0xEB6325 : 0xFFFFFF); if(files) text(dc, f_bold, 33, y, "x", 0xFFFFFF);
  text(dc, f_ui, 60, y + 1, "Bring my files, settings and Wi-Fi network along", 0x1F2937); hot(28, y, 420, 24, B_FILES); y += 44;
  text(dc, f_ui, 28, y, "To go on, type ERASE:", 0x1F2937); y += 28;
  fill(dc, 28, y, 240, 38, 0xEB6325); fill(dc, 30, y + 2, 236, 34, 0xFFFFFF); snprintf(b, sizeof b, "%s|", typed); text(dc, f_ui, 40, y + 9, b, 0x1F2937);
  int ok = !strcmp(typed, "ERASE"), x = button(dc, cw - 28, ch - 60, "Erase and install", B_GO, ok ? 2 : 3); button(dc, x - 10, ch - 60, "Back", B_BACK, 0);
}
static void paint(HANDLE dc){
  API(gdi32, SetBkMode)(dc, 1); nb = 0; fill(dc, 0, 0, cw, ch, 0xF7F5F3);
  static const char *title[] = {"Install or update Willows", "Are you sure?", 0, 0, "That did not work"};
  const char *t = title[page]; if(page == WORK) t = erase ? "Installing Willows" : "Updating Willows"; if(page == FINISHED) t = erase ? "Willows is installed" : "Willows is updated";
  text(dc, f_big, 28, 24, t, 0x1F2937);
  if(page == CHOOSE) paint_choose(dc);
  else if(page == CONFIRM) paint_confirm(dc);
  else if(page == WORK){ char b[16];
    text(dc, f_ui, 28, 90, step, 0x374151); fill(dc, 28, 122, cw - 56, 14, 0xE5E1DC); fill(dc, 28, 122, (cw - 56) * percent / 100, 14, 0xEB6325);
    snprintf(b, sizeof b, "%d %%", percent); text(dc, f_ui, 28, 146, b, 0x6B7280);
    lines(dc, f_ui, 28, 190, cw - 56, "Leave the PC on and the stick plugged in until this is finished.", 0x1F2937, 2); }
  else if(page == FINISHED){
    lines(dc, f_ui, 28, 84, cw - 56, erase ? "Shut down, pull the stick out, then turn the PC on: it starts Willows by itself. If it does not, choose the drive in the PC's boot menu." :
      D[to].flags & F_BOOT ? "The new version starts with the next restart. Your files are untouched." : "Shut down and pull the stick out: the PC then starts the new version. Your files are untouched.", 0x1F2937, 5);
    int x = D[to].flags & F_BOOT ? button(dc, cw - 28, ch - 60, "Restart now", B_RESTART, 1) : button(dc, cw - 28, ch - 60, "Shut down", B_OFF, 1); button(dc, x - 10, ch - 60, "Close", B_CLOSE, 0); }
  else { lines(dc, f_ui, 28, 84, cw - 56, err, 0x1F2937, 5); button(dc, cw - 28, ch - 60, "Back", B_BACK, 1); }
}
static void redraw(void){ API(user32, InvalidateRect)(hwnd, 0, 0); }
static void go(void){
  if(API(kernel32, WillowsInstallStart)(D[from].d, D[to].d, D[to].sectors, erase, files, typed)){ page = WORK; percent = 0; step[0] = 0; API(user32, SetTimer)(hwnd, 2, 1, 0); }
  else { API(kernel32, WillowsInstallError)(err, sizeof err); page = FAILED; }
}
static void press(int id){
  if(id >= B_UPDATE){ char say[160]; to = id - B_UPDATE; from = can_update(to, say, sizeof say); if(from < 0) return; erase = 0; typed[0] = 0; go(); }
  else if(id >= B_ERASE){ to = id - B_ERASE; from = boot(); erase = 1; typed[0] = 0; page = CONFIRM; }
  else if(id == B_FILES) files = !files;
  else if(id == B_GO) go();
  else if(id == B_BACK){ look(); page = CHOOSE; }
  else if(id == B_OFF) API(user32, ExitWindowsEx)(1, 0);
  else if(id == B_RESTART) API(user32, ExitWindowsEx)(2, 0);
  else if(id == B_CLOSE) API(user32, PostQuitMessage)(0);
  hover = -1; redraw();
}
static int at(int x, int y){ for(int i = 0; i < nb; i++) if(x >= B[i].x && y >= B[i].y && x < B[i].x + B[i].w && y < B[i].y + B[i].h) return B[i].id; return -1; }
static LRESULT WINAPI wndproc(HANDLE h, UINT m, WPARAM wp, LPARAM lp){
  switch(m){
    case WM_PAINT: { PAINTSTRUCT ps; HANDLE dc = API(user32, BeginPaint)(h, &ps); if(dc) paint(dc); API(user32, EndPaint)(h, &ps); return 0; }
    case WM_SIZE: cw = (int)(lp & 0xFFFF); ch = (int)((lp >> 16) & 0xFFFF); API(user32, InvalidateRect)(h, 0, 0); return 0;
    case WM_MOUSEMOVE: { int id = at((int)(lp & 0xFFFF), (int)((lp >> 16) & 0xFFFF)); if(id != hover){ hover = id; API(user32, InvalidateRect)(h, 0, 0); } return 0; }
    case WM_LBUTTONDOWN: { int id = at((int)(lp & 0xFFFF), (int)((lp >> 16) & 0xFFFF)); if(id > 0) press(id); return 0; }
    case WM_CHAR: { int c = (int)wp, n = (int)strlen(typed); if(page != CONFIRM) return 0;
      if(c == 8){ if(n) typed[n - 1] = 0; } else if(c == 13){ if(!strcmp(typed, "ERASE")) go(); }
      else { if(c >= 'a' && c <= 'z') c -= 32; if(c >= 'A' && c <= 'Z' && n < 12){ typed[n] = (char)c; typed[n + 1] = 0; } }
      API(user32, InvalidateRect)(h, 0, 0); return 0; }
    case WM_TIMER:
      if(wp == 1 && page == CHOOSE && API(kernel32, WillowsDisks)(0, 0) != count){ look(); API(user32, InvalidateRect)(h, 0, 0); }      /* a stick was plugged in or pulled out */
      if(wp == 2 && page == WORK){ int r = API(kernel32, WillowsInstallStep)(step, sizeof step);
        if(r < 0){ API(kernel32, WillowsInstallError)(err, sizeof err); page = FAILED; } else if(r >= 100) page = FINISHED; else percent = r;
        if(page != WORK) API(user32, KillTimer)(h, 2);
        API(user32, InvalidateRect)(h, 0, 0); }
      return 0;
    case WM_CLOSE: if(page == WORK) return 0; break;                       /* (not in the middle of it) */
    case WM_DESTROY: API(user32, PostQuitMessage)(0); return 0;
  }
  return API(user32, DefWindowProcA)(h, m, wp, lp);
}
static int command(const char *a){
  look();
  if(!strcmp(a, "-list")){ for(int i = 0; i < nd; i++) printf("%s%s, %llu MB: %s %s\n", D[i].name, D[i].flags & F_BOOT ? " (started from)" : "", D[i].sectors / 2048, D[i].what, D[i].version); return 0; }
  if(!strcmp(a, "-update")) for(int i = 0; i < nd; i++) if((D[i].flags & (F_WILLOWS | F_USB)) == F_WILLOWS){
    char say[160]; int s = can_update(i, say, sizeof say); printf("%s: %s\n", D[i].name, say); if(s < 0) return 1;
    if(!API(kernel32, WillowsInstallStart)(D[s].d, D[i].d, D[i].sectors, 0, 0, "")){ API(kernel32, WillowsInstallError)(err, sizeof err); printf("%s\n", err); return 1; }
    int r; while((r = API(kernel32, WillowsInstallStep)(step, sizeof step)) >= 0 && r < 100) API(kernel32, Sleep)(1);
    if(r < 0){ API(kernel32, WillowsInstallError)(err, sizeof err); printf("%s\n", err); return 1; }
    printf("Updated. The new version starts with the next restart.\n"); return 0; }
  printf("winstall: nothing to update\nusage: winstall [-list | -update]\n"); return 1;
}
int main(int argc, char **argv){
  if(argc > 1) return command(argv[1]);
  HANDLE hi = API(kernel32, GetModuleHandleA)(0); look();
  f_ui = font(15, 0); f_big = font(24, 1); f_small = font(13, 0); f_bold = font(15, 1);
  WNDCLASSA wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = wndproc; wc.hInstance = hi; wc.lpszClassName = "WINSTALL"; wc.hCursor = API(user32, LoadCursorA)(0, (const char*)32512ull);
  API(user32, RegisterClassA)(&wc);
  hwnd = API(user32, CreateWindowExA)(0, "WINSTALL", "Install or update Willows", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 760, 560, 0, 0, hi, 0);
  API(user32, SetTimer)(hwnd, 1, 1000, 0);
  MSG m; while(API(user32, GetMessageA)(&m, 0, 0, 0)){ API(user32, TranslateMessage)(&m); API(user32, DispatchMessageA)(&m); }
  return 0;
}
