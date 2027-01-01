/* What OpenGL needs from Windows (included into wm.c after gdi2.inc). Willows draws no OpenGL itself: a real opengl32.dll does, Mesa's, which
   uses the CPU, beside the program or in C:\System. As on Windows, gdi32's pixel format functions and SwapBuffers only pass the call on to
   the opengl32.dll that the program has; the wgl and gl functions come from that DLL directly. */
u64 wow_call32(u32 fn, const u32 *args, u32 n);                       /* boot.S (see wow.c) */

/* opengl32's function: wgl + name. 0: there is no opengl32.dll. It is loaded if it was not, as gdi32 does */
static u64 wgl_fn(const char *name){
  u64 m = dll_modhandle("opengl32.dll"); if(!m) m = dll_loadlib("opengl32.dll");
  int real = 0; void *f = m ? dll_getproc(m, name, &real) : 0;
  if(!f || !real){ static int told; if(told != cur->pid){ told = cur->pid; kdbg("  [opengl] %s (pid %d) needs an opengl32.dll beside it or in C:\\System\n", cur->name, cur->pid); } win32_set_last_error(126); return 0; }
  return (u64)f;
}
static i32 wgl_call(const char *name, u64 a, u64 b, u64 c, u64 d, u32 n){
  u64 f = wgl_fn(name); if(!f) return 0;
  if(cur->img.is32){ u32 w[4] = {(u32)a, (u32)b, (u32)c, (u32)d}; return (i32)PROG(~0ull, wow_call32((u32)f, w, n)); }
  return (i32)PROG(f, ((i64 (WINAPI *)(u64, u64, u64, u64))f)(a, b, c, d));
}
static struct wnd *dc_window(u64 dc){ if(dc < DCBASE || dc >= DCBASE + MAXW) return 0; struct wnd *w = &W[dc - DCBASE]; return w->used && w->kind != K_MEM ? w : 0; }
static u64 WINAPI w_WindowFromDC(u64 dc){ struct wnd *w = dc_window(dc); return w ? hof(w) : 0; }
static i32 WINAPI w_ChoosePixelFormat(u64 dc, const void *pfd){ return wgl_call("wglChoosePixelFormat", dc, (u64)pfd, 0, 0, 2); }
static i32 WINAPI w_DescribePixelFormat(u64 dc, i32 i, u32 n, void *pfd){ return wgl_call("wglDescribePixelFormat", dc, (u64)(i64)i, n, (u64)pfd, 4); }
/* The format is remembered here, not asked from the DLL: Mesa itself calls these two while it makes a window known, and would ask itself. */
static i32 WINAPI w_GetPixelFormat(u64 dc){ struct wnd *w = dc_window(dc); if(!w){ win32_set_last_error(6); return 0; } if(!w->pixfmt) win32_set_last_error(2000); return w->pixfmt; }
static i32 WINAPI w_SetPixelFormat(u64 dc, i32 i, const void *pfd){
  struct wnd *w = dc_window(dc); if(!w){ win32_set_last_error(6); return 0; }
  if(w->pixfmt){ if(w->pixfmt == i) return 1; win32_set_last_error(2000); return 0; }      /* once per window, as on Windows (ERROR_INVALID_PIXEL_FORMAT) */
  u64 h = hof(w); w->pixfmt = i; int ok = wgl_call("wglSetPixelFormat", dc, (u64)(i64)i, (u64)pfd, 0, 3);
  if(!ok && get(h) == w) w->pixfmt = 0;
  return ok;
}
static i32 WINAPI w_SwapBuffers(u64 dc){ return wgl_call("wglSwapBuffers", dc, 0, 0, 0, 1); }

/* ---------- SetWindowsHookEx: WH_CALLWNDPROC ---------- */
/* A program's function that sees the messages sent to its windows before they do. Mesa learns from it that a window was resized or destroyed;
   it sets one for every thread it is loaded in. Other kinds of hooks are refused. */
#define WH_CALLWNDPROC 4
static struct hook { u64 fn; u32 tid; int pid; } hooks[512];          /* tid 0: every thread of the program */
#define HOOKBASE 0x7A000ull
static struct hook *hook_of(u64 h){ u64 i = (h - HOOKBASE) / 4; return h >= HOOKBASE && !(h & 3) && i < 512 && hooks[i].fn && hooks[i].pid == cur->pid ? &hooks[i] : 0; }
static i64 hook_run(int from, u32 tid, i64 code, u64 wp, i64 lp){     /* the newest hook below "from" for this thread; it calls the next with CallNextHookEx */
  for(int i = from - 1; i >= 0; i--){ struct hook *k = &hooks[i];
    if(k->fn && k->pid == cur->pid && (!k->tid || k->tid == tid)){ u64 f = k->fn; return PROG(f, ((i64 (WINAPI *)(i64, u64, i64))f)(code, wp, lp)); } }
  return 0;
}
static u64 WINAPI w_SetWindowsHookExA(i32 type, u64 fn, u64 mod, u32 tid){
  (void)mod; if(!fn){ win32_set_last_error(1427); return 0; }
  if(type != WH_CALLWNDPROC){ kdbg("  [soft] SetWindowsHookEx: hooks of kind %d are not supported (%s)\n", type, cur->name); win32_set_last_error(1426); return 0; }
  int top = -1; for(int i = 0; i < 512; i++) if(hooks[i].fn && hooks[i].pid == cur->pid && (hooks[i].tid == tid || !hooks[i].tid || !tid)) top = i;      /* above the older ones of the same thread */
  for(int i = top + 1; i < 512; i++) if(!hooks[i].fn){ hooks[i] = (struct hook){fn, tid, cur->pid}; nhooks++; return HOOKBASE + (u64)i * 4; }
  win32_set_last_error(8); return 0;
}
static i32 WINAPI w_UnhookWindowsHookEx(u64 h){ struct hook *k = hook_of(h); if(!k){ win32_set_last_error(1404); return 0; } k->fn = 0; nhooks--; return 1; }
static i64 WINAPI w_CallNextHookEx(u64 h, i32 code, u64 wp, i64 lp){ struct hook *k = hook_of(h); return k ? hook_run((int)(k - hooks), thread_cur_tid(), code, wp, lp) : 0; }
static void hooks_cleanup(int pid){ for(int i = 0; i < 512; i++) if(hooks[i].fn && hooks[i].pid == pid){ hooks[i].fn = 0; nhooks--; } }
static void hook_sent(struct wnd *w, u64 h, u32 m, u64 wp, i64 lp){
  if(!cur || w->owner != cur->pid) return;
  if(!cur->img.is32){ struct { i64 lp; u64 wp, m, h; } c = {lp, wp, m, h}; hook_run(512, w->tid, 0, 1, (i64)&c); return; }        /* CWPSTRUCT */
  u32 pos[7], c[4] = {(u32)lp, (u32)wp, m, (u32)h};                   /* its 32-bit layout, and that of the WINDOWPOS it may point to */
  if(m == 0x47 && lp){ const u8 *p = (const u8 *)lp; pos[0] = *(const u32 *)p; pos[1] = *(const u32 *)(p + 8); memcpy(pos + 2, p + 16, 20); c[0] = (u32)(u64)pos; }
  hook_run(512, w->tid, 0, 1, (i64)c);
}

#define OPENGL_EXPORTS \
  G2("gdi32",ChoosePixelFormat), G2("gdi32",DescribePixelFormat), G2("gdi32",GetPixelFormat), G2("gdi32",SetPixelFormat), G2("gdi32",SwapBuffers), G2("user32",WindowFromDC), \
  G2("user32",SetWindowsHookExA), {"user32","SetWindowsHookExW",w_SetWindowsHookExA}, G2("user32",UnhookWindowsHookEx), G2("user32",CallNextHookEx),
