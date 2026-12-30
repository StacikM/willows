// shelltest: how programs put themselves into the Start menu, the dock (the taskbar) and the tray. Built with MinGW-w64, so with the Windows
// headers' own idea of every interface and structure. `shelltest` prints PASS/FAIL lines and a summary and leaves nothing behind;
// `shelltest gui` stays open with everything to look at and click on: a shortcut in the Start menu and on the desktop, a pinned program, an icon in the
// tray with a menu and a message, a progress bar and a small picture on its button. What is clicked goes to C:\Documents\shelltest.txt.
#define _WIN32_WINNT 0x0A00
#define UNICODE
#include <windows.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <propsys.h>
#include <propkey.h>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <string>

static int fails, total;
static void check(const char *what, bool ok){ total++; if(!ok) fails++; std::printf("%s  %s\n", ok ? "PASS" : "FAIL", what); }

static std::wstring folder(int csidl){ wchar_t p[MAX_PATH] = L""; return SHGetFolderPathW(nullptr, csidl, nullptr, 0, p) == S_OK ? p : L""; }
static std::wstring self(){ wchar_t p[MAX_PATH]; GetModuleFileNameW(nullptr, p, MAX_PATH); return p; }
static bool exists(const std::wstring &p){ return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; }

// as installers do it
static bool save_link(const std::wstring &file, const std::wstring &target, const wchar_t *args){
  IShellLinkW *l = nullptr; IPersistFile *f = nullptr; bool ok = false;
  if(FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, (void **)&l))) return false;
  l->SetPath(target.c_str()); l->SetArguments(args); l->SetWorkingDirectory(L"C:\\Documents"); l->SetDescription(L"What shelltest saved"); l->SetIconLocation(target.c_str(), 0); l->SetShowCmd(SW_SHOWNORMAL);
  if(SUCCEEDED(l->QueryInterface(IID_IPersistFile, (void **)&f))){ ok = SUCCEEDED(f->Save(file.c_str(), TRUE)); f->Release(); }
  l->Release(); return ok;
}
static void link_checks(){
  std::wstring menu = folder(CSIDL_PROGRAMS), all = folder(CSIDL_COMMON_PROGRAMS), desk = folder(CSIDL_DESKTOPDIRECTORY), file = menu + L"\\Shell test (check).lnk";
  check("the Start menu's folders are there", exists(menu) && exists(all) && exists(desk));
  PWSTR k = nullptr; check("known folder and old number agree", SHGetKnownFolderPath(FOLDERID_Programs, 0, nullptr, &k) == S_OK && menu == k); CoTaskMemFree(k);
  LPITEMIDLIST il = nullptr; wchar_t from[MAX_PATH] = L""; check("folders as item id lists", SHGetSpecialFolderLocation(nullptr, CSIDL_PROGRAMS, &il) == S_OK && SHGetPathFromIDListW(il, from) && menu == from); CoTaskMemFree(il);
  check("a shortcut can be saved", save_link(file, self(), L"some \"quoted words\"") && exists(file));

  IShellLinkW *l = nullptr; IShellLinkA *la = nullptr; IPersistFile *f = nullptr; wchar_t t[MAX_PATH] = L"", a[MAX_PATH] = L"", d[MAX_PATH] = L"", i[MAX_PATH] = L"", n[MAX_PATH] = L""; char ta[MAX_PATH] = ""; int idx = 7;
  bool got = SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IPersistFile, (void **)&f));
  check("a missing shortcut is not found", got && FAILED(f->Load(L"C:\\Documents\\no such.lnk", STGM_READ)));
  got = got && f->Load(file.c_str(), STGM_READ) == S_OK && SUCCEEDED(f->QueryInterface(IID_IShellLinkW, (void **)&l)) && SUCCEEDED(l->QueryInterface(IID_IShellLinkA, (void **)&la));
  if(got){ l->GetPath(t, MAX_PATH, nullptr, 0); l->GetArguments(a, MAX_PATH); l->GetWorkingDirectory(d, MAX_PATH); l->GetIconLocation(i, MAX_PATH, &idx); l->GetDescription(n, MAX_PATH); la->GetPath(ta, MAX_PATH, nullptr, 0); }
  check("it reads back as it was saved", got && !_wcsicmp(t, self().c_str()) && !std::wcscmp(a, L"some \"quoted words\"") && !_wcsicmp(d, L"C:\\Documents") && !_wcsicmp(i, self().c_str()) && idx == 0 && !std::wcscmp(n, L"What shelltest saved"));
  std::string narrow; for(const wchar_t *p = t; *p; p++) narrow += (char)*p; check("the narrow interface says the same", got && narrow == ta);
  IPropertyStore *ps = nullptr; PROPVARIANT v; memset(&v, 0, sizeof v); v.vt = VT_LPWSTR; v.pwszVal = const_cast<wchar_t *>(L"Willows.ShellTest");
  check("a shortcut takes an application id", got && SUCCEEDED(l->QueryInterface(IID_IPropertyStore, (void **)&ps)) && SUCCEEDED(ps->SetValue(PKEY_AppUserModel_ID, v)) && SUCCEEDED(ps->Commit())); if(ps) ps->Release();
  if(la) la->Release(); if(l) l->Release(); if(f) f->Release();
  check("a shortcut can be deleted", DeleteFileW(file.c_str()) && !exists(file));
}
static int dots(HDC dc, int n, COLORREF bg){ int k = 0; for(int y = 0; y < n; y++) for(int x = 0; x < n; x++) if(GetPixel(dc, x, y) != bg) k++; return k; }
static void icon_checks(){
  HICON big = LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1)), again = LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1)), stop = LoadIconW(nullptr, IDI_ERROR);
  check("the program's icon loads, once", big && big == again && stop && stop != big);
  HICON small = (HICON)LoadImageW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1), IMAGE_ICON, 16, 16, 0); ICONINFO ii; BITMAP b; memset(&b, 0, sizeof b);
  bool ok = small && GetIconInfo(small, &ii); if(ok){ GetObjectW(ii.hbmColor, sizeof b, &b); DeleteObject(ii.hbmColor); DeleteObject(ii.hbmMask); } check("its small one is 16 x 16", ok && b.bmWidth == 16 && b.bmHeight == 16);
  HDC dc = CreateCompatibleDC(nullptr); HBITMAP bm = CreateCompatibleBitmap(GetDC(nullptr), 64, 64); HGDIOBJ old = SelectObject(dc, bm); RECT r = { 0, 0, 64, 64 }; FillRect(dc, &r, (HBRUSH)GetStockObject(WHITE_BRUSH));
  check("it draws something, and only its own part", DrawIconEx(dc, 0, 0, big, 32, 32, 0, nullptr, DI_NORMAL) && dots(dc, 32, RGB(255, 255, 255)) > 200 && dots(dc, 64, RGB(255, 255, 255)) == dots(dc, 32, RGB(255, 255, 255)));
  // one built from bits: the left half red, the right half see-through
  BYTE mask[16 * 2]; DWORD col[16 * 16]; for(int y = 0; y < 16; y++){ mask[y * 2] = 0; mask[y * 2 + 1] = 0xFF; for(int x = 0; x < 16; x++) col[y * 16 + x] = x < 8 ? 0x00FF0000 : 0; }
  HICON own = CreateIcon(nullptr, 16, 16, 1, 32, mask, (BYTE *)col); FillRect(dc, &r, (HBRUSH)GetStockObject(WHITE_BRUSH));
  check("an icon made from bits: a solid and a see-through half", own && DrawIconEx(dc, 0, 0, own, 16, 16, 0, nullptr, DI_NORMAL) && GetPixel(dc, 3, 8) == RGB(255, 0, 0) && GetPixel(dc, 12, 8) == RGB(255, 255, 255));
  SelectObject(dc, old); DeleteObject(bm); DeleteDC(dc); check("icons can be destroyed", own && DestroyIcon(own) && DestroyIcon(small) && !GetIconInfo(own, &ii));
  HICON x = nullptr; check("icons in a program's file are counted and taken out", (int)(INT_PTR)ExtractIconExW(self().c_str(), -1, nullptr, nullptr, 0) == 1 && ExtractIconExW(self().c_str(), 0, &x, nullptr, 1) == 1 && x); if(x) DestroyIcon(x);
  SHFILEINFOW fi; memset(&fi, 0, sizeof fi); check("SHGetFileInfo: icon, name and kind", SHGetFileInfoW(self().c_str(), 0, &fi, sizeof fi, SHGFI_ICON | SHGFI_DISPLAYNAME | SHGFI_TYPENAME) && fi.hIcon && !_wcsicmp(fi.szDisplayName, L"shelltest.exe") && !std::wcscmp(fi.szTypeName, L"Application")); if(fi.hIcon) DestroyIcon(fi.hIcon);
}

static std::string story; static HWND wnd; static HICON icon;
static void tell(const char *s){ story += s; story += "\r\n"; HANDLE f = CreateFileW(L"C:\\Documents\\shelltest.txt", GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr); DWORD n; if(f != INVALID_HANDLE_VALUE){ WriteFile(f, story.data(), (DWORD)story.size(), &n, nullptr); CloseHandle(f); } InvalidateRect(wnd, nullptr, TRUE); }
static NOTIFYICONDATAW tray(UINT flags){ NOTIFYICONDATAW n; memset(&n, 0, sizeof n); n.cbSize = sizeof n; n.hWnd = wnd; n.uID = 5; n.uFlags = flags; n.uCallbackMessage = WM_APP + 1; n.hIcon = icon; wcscpy(n.szTip, L"Shell test: click me"); return n; }
static void menu(){
  HMENU m = CreatePopupMenu(), sub = CreatePopupMenu(); AppendMenuW(sub, MF_STRING, 21, L"First"); AppendMenuW(sub, MF_STRING, 22, L"Second");
  AppendMenuW(m, MF_STRING, 11, L"Say hello"); AppendMenuW(m, MF_STRING | MF_CHECKED, 12, L"Checked"); AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, L"More"); AppendMenuW(m, MF_SEPARATOR, 0, nullptr); AppendMenuW(m, MF_STRING, 13, L"Quit\tAlt+F4");
  POINT p; GetCursorPos(&p); SetForegroundWindow(wnd); int c = TrackPopupMenu(m, TPM_RETURNCMD | TPM_BOTTOMALIGN | TPM_RIGHTALIGN, p.x, p.y, 0, wnd, nullptr); DestroyMenu(m);
  char t[40]; std::snprintf(t, sizeof t, "menu: %d", c); tell(t); if(c == 13) DestroyWindow(wnd);
}
static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l){
  if(m == WM_APP + 1){ if(l == WM_LBUTTONUP) tell("tray: clicked"); if(l == WM_LBUTTONDBLCLK) tell("tray: twice"); if(l == WM_RBUTTONUP) menu(); if(l == NIN_BALLOONUSERCLICK) tell("message: clicked"); return 0; }
  if(m == WM_PAINT){ PAINTSTRUCT p; HDC dc = BeginPaint(h, &p); RECT r; GetClientRect(h, &r); FillRect(dc, &r, (HBRUSH)GetStockObject(WHITE_BRUSH)); int x = 20;
    for(int s : { 16, 24, 32, 48, 64 }){ DrawIconEx(dc, x, 20, icon, s, s, 0, nullptr, DI_NORMAL); x += s + 14; }
    for(LPCWSTR s : { IDI_ERROR, IDI_QUESTION, IDI_WARNING, IDI_INFORMATION, IDI_APPLICATION, IDI_SHIELD }){ DrawIcon(dc, x, 36, LoadIconW(nullptr, s)); x += 42; }
    r = { 20, 110, r.right, r.bottom }; DrawTextA(dc, story.c_str(), -1, &r, DT_LEFT); EndPaint(h, &p); return 0; }
  if(m == WM_DESTROY){ NOTIFYICONDATAW n = tray(0); Shell_NotifyIconW(NIM_DELETE, &n); PostQuitMessage(0); return 0; }
  return DefWindowProcW(h, m, w, l);
}
static void open_window(bool show){
  WNDCLASSEXW wc; memset(&wc, 0, sizeof wc); wc.cbSize = sizeof wc; wc.lpfnWndProc = proc; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"shelltest"; wc.hIcon = icon = LoadIconW(wc.hInstance, MAKEINTRESOURCEW(1)); RegisterClassExW(&wc);
  wnd = CreateWindowExW(0, L"shelltest", L"Shell test", WS_OVERLAPPEDWINDOW | (show ? WS_VISIBLE : 0), 200, 120, 640, 320, nullptr, nullptr, wc.hInstance, nullptr);
  DWORD pid = 0, tid = GetWindowThreadProcessId(wnd, &pid); check("a window knows its thread and process", tid == GetCurrentThreadId() && pid == GetCurrentProcessId());
}
static void bar_checks(){
  open_window(false); ITaskbarList3 *t = nullptr; bool ok = SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER, IID_ITaskbarList3, (void **)&t));
  check("the taskbar: progress, state, picture", ok && t->HrInit() == S_OK && t->SetProgressState(wnd, TBPF_NORMAL) == S_OK && t->SetProgressValue(wnd, 1, 3) == S_OK && t->SetOverlayIcon(wnd, icon, L"new") == S_OK && t->SetProgressState(wnd, TBPF_NOPROGRESS) == S_OK && t->SetOverlayIcon(wnd, nullptr, nullptr) == S_OK);
  check("the taskbar refuses what is no window", ok && FAILED(t->SetProgressValue((HWND)(INT_PTR)0x1234, 1, 3))); if(t) t->Release();
  NOTIFYICONDATAW n = tray(NIF_ICON | NIF_MESSAGE | NIF_TIP); BOOL add = Shell_NotifyIconW(NIM_ADD, &n), twice = Shell_NotifyIconW(NIM_ADD, &n), change = Shell_NotifyIconW(NIM_MODIFY, &n);
  NOTIFYICONIDENTIFIER id; memset(&id, 0, sizeof id); id.cbSize = sizeof id; id.hWnd = wnd; id.uID = 5; RECT r = { 0, 0, 0, 0 }; HRESULT hr = Shell_NotifyIconGetRect(&id, &r); BOOL del = Shell_NotifyIconW(NIM_DELETE, &n), gone = Shell_NotifyIconW(NIM_MODIFY, &n);
  check("a tray icon is added once, changed and removed", add && !twice && change && del && !gone); check("it has a place on the screen", hr == S_OK && r.right > r.left && r.bottom > r.top && r.top > GetSystemMetrics(SM_CYSCREEN) / 2);
  SendMessageW(wnd, WM_SETICON, ICON_BIG, (LPARAM)icon); check("WM_SETICON is remembered", (HICON)SendMessageW(wnd, WM_GETICON, ICON_BIG, 0) == icon && (HICON)GetClassLongPtrW(wnd, GCLP_HICON) == icon);
  APPBARDATA ab; memset(&ab, 0, sizeof ab); ab.cbSize = sizeof ab; check("the taskbar's place", SHAppBarMessage(ABM_GETTASKBARPOS, &ab) && ab.uEdge == ABE_BOTTOM && ab.rc.right > ab.rc.left);
  PWSTR s = nullptr; check("the application id is told back", SetCurrentProcessExplicitAppUserModelID(L"Willows.ShellTest") == S_OK && GetCurrentProcessExplicitAppUserModelID(&s) == S_OK && !std::wcscmp(s, L"Willows.ShellTest")); CoTaskMemFree(s);
}
static int gui(){
  std::wstring me = self(); save_link(folder(CSIDL_PROGRAMS) + L"\\Shell test.lnk", me, L"gui again"); CreateDirectoryW((folder(CSIDL_COMMON_PROGRAMS) + L"\\Some Company").c_str(), nullptr);
  save_link(folder(CSIDL_COMMON_PROGRAMS) + L"\\Some Company\\In a folder.lnk", L"C:\\Windows\\System32\\notepad.exe", L""); save_link(folder(CSIDL_DESKTOPDIRECTORY) + L"\\Shell test.lnk", me, L"gui again");
  ShellExecuteW(nullptr, L"taskbarpin", L"notes", nullptr, nullptr, 0);
  open_window(true); NOTIFYICONDATAW n = tray(NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_INFO); wcscpy(n.szInfoTitle, L"Shell test"); wcscpy(n.szInfo, L"This is how programs tell you that something has finished."); n.dwInfoFlags = NIIF_INFO; tell(Shell_NotifyIconW(NIM_ADD, &n) ? "tray: added" : "tray: failed");
  ITaskbarList3 *t = nullptr; if(SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER, IID_ITaskbarList3, (void **)&t))){ t->HrInit(); t->SetProgressValue(wnd, 60, 100); t->SetOverlayIcon(wnd, LoadIconW(nullptr, IDI_WARNING), L"!"); t->Release(); }
  MSG m; while(GetMessageW(&m, nullptr, 0, 0) > 0){ TranslateMessage(&m); DispatchMessageW(&m); } return 0;
}
int main(int argc, char **argv){
  CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED); if(argc > 1 && !std::strcmp(argv[1], "gui")) return gui();
  link_checks(); icon_checks(); bar_checks(); std::printf("\n%s: %d of %d checks passed\n", fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED", total - fails, total); return fails;
}
