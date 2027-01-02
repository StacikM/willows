/* Settings. A change applies at once and is saved by the kernel (src/settings.c) in C:\System\settings.cfg.
   Every page is a function that draws rows from top to bottom; a control adds itself to the list of things that can be clicked
   (hits) while it is drawn. "settings sound" opens a page by name. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "winui.h"
#include "draw.h"
#include "web/image.h"
#include "update.h"

#define SIDE 214
#define ROWH 62
#define GAP 6
static HANDLE hwnd; static int cw = 900, ch = 590, page, scroll, content_h;
static char try_[310]; static int try_len; static const char *note;            /* note: a line under the pictures (loading, an error) */
static HANDLE f_title;

/* ---- the settings: key in settings.cfg, value when it is not there, range ---- */
enum { O_ACCENT, O_GLASS, O_SHADOWS, O_ANIM, O_CLOCK, O_ADJUST, O_MSPEED, O_SWAP, O_MREV, O_PSIZE, O_TSPEED, O_TREV, O_TAP, O_KDELAY, O_KRATE, O_POWER, O_THEME, O_NOTES,
       O_BPOS, O_BCOLOR, O_BGLASS, O_BFROST, O_BFULL, O_BSIZE, O_BALIGN, O_BROUND,
       O_VOLUME, O_BRIGHT, O_SHARP, O_CORES, O_SCREEN, O_LANG, O_FIRST, NOPT };
static struct { const char *key; int val, min, max, step; } opt[NOPT] = {
  {"accent", 0, 0, 7, 1}, {"glass", 1, 0, 1, 1}, {"shadows", 1, 0, 1, 1}, {"animations", 1, 0, 1, 1}, {"clock", 24, 12, 24, 12}, {"clock_adjust", 0, -1440, 1440, 30},
  {"mouse_speed", 100, 30, 300, 10}, {"mouse_swap", 0, 0, 1, 1}, {"mouse_reverse", 0, 0, 1, 1}, {"pointer_size", 1, 1, 3, 1},
  {"touchpad_speed", 100, 30, 300, 10}, {"touchpad_reverse", 0, 0, 1, 1}, {"touchpad_tap", 1, 0, 1, 1}, {"key_delay", 500, 200, 1000, 50}, {"key_rate", 30, 2, 30, 1},
  {"power_button", 0, 0, 2, 1}, {"theme", 0, 0, 100, 1}, {"program_notes", 1, 0, 1, 1},
  {"taskbar_pos", 0, 0, 3, 1}, {"taskbar_color", 0, 0, 9, 1}, {"taskbar_glass", 45, 0, 100, 5}, {"taskbar_blur", 1, 0, 1, 1}, {"taskbar_full", 0, 0, 1, 1}, {"taskbar_size", 1, 0, 2, 1}, {"taskbar_align", 0, 0, 1, 1}, {"taskbar_round", 18, 0, 28, 2},
  {"volume", 100, 0, 100, 1}, {"brightness", 100, 1, 100, 1}, {"text", 1, 0, 1, 1}, {"cores", 0, 0, 1, 1}, {"screen", 0, 0, 3, 1}, {"language", 0, 0, 1, 1}, {"layouts", 0, 0, 2, 1} };
/* the keyboard layouts in use, 0 US, 1 French, 2 Russian; the first is the one the PC starts with (opt[O_FIRST]) */
static const char *const lay_id[3] = {"us", "fr", "ru"}; static int lay[3], nlay = 1, ru_added;
static void lay_save(void){
  char b[16] = ""; for(int i = 0; i < nlay; i++){ if(i) strcat(b, ","); strcat(b, lay_id[lay[i]]); }
  opt[O_FIRST].val = lay[0]; try_len = 0; try_[0] = 0; API(kernel32, WillowsSetSetting)("layouts", b);
}
static int lay_has(int k){ for(int i = 0; i < nlay; i++) if(lay[i] == k) return 1; return 0; }
static void lay_set(int k, int on, int first){                                  /* the last one cannot be taken away */
  int n = 0, l[4]; if(!on && nlay < 2) return; if(on && first) l[n++] = k;
  for(int i = 0; i < nlay; i++) if(lay[i] != k) l[n++] = lay[i]; if(on && !first) l[n++] = k;
  nlay = n; for(int i = 0; i < n; i++) lay[i] = l[i]; lay_save();
}
static char q_[120];
static const char *query(const char *k){ return API(kernel32, WillowsQuery)(k, q_, sizeof q_) ? q_ : 0; }       /* 0: this PC has no such thing */
static int has_bright, has_pad, has_sound, cores_found, cores_used, screen_now = -1;     /* screen_now: -1 when the size cannot be chosen */
static void refresh(void){                                 /* what can change without us: the tray's sliders, the volume keys */
  const char *s = query("brightness"); has_bright = s != 0; if(s) opt[O_BRIGHT].val = atoi(s);
  if((s = query("volume"))) opt[O_VOLUME].val = atoi(s);
  has_pad = query("touchpad") != 0; has_sound = query("sound") != 0;
}
static void load_all(void){
  char v[40];
  for(int i = 0; i < O_VOLUME; i++) if(API(kernel32, WillowsGetSetting)(opt[i].key, v, sizeof v)) opt[i].val = atoi(v);
  if(opt[O_CLOCK].val != 12) opt[O_CLOCK].val = 24;
  if(API(kernel32, WillowsGetSetting)("text", v, sizeof v)) opt[O_SHARP].val = v[0] != 's' || v[1] != 'o';
  { const char *l = query("layouts"); if(l && l[0]){ nlay = 0; for(; *l && nlay < 3; l += l[2] ? 3 : 2) lay[nlay++] = l[0] == 'f' ? 1 : l[0] == 'r' ? 2 : 0; opt[O_FIRST].val = lay[0]; } }
  if(API(kernel32, WillowsGetSetting)("language", v, sizeof v)) opt[O_LANG].val = (v[0] | 32) == 'r';
  const char *s = query("cores"); cores_found = cores_used = 1; if(s){ cores_found = atoi(s); s = strchr(s, ' '); if(s) cores_used = atoi(s + 1); }
  s = query("screen"); if(s){ screen_now = atoi(s); s = strchr(s, ' '); opt[O_SCREEN].val = s ? atoi(s + 1) : screen_now; }
  s = query("cores_next");opt[O_CORES].val = s && (s[0] == 'a' || atoi(s) > 1);
  refresh();
}
static void set_opt(int o, int v){
  if(v < opt[o].min) v = opt[o].min; if(v > opt[o].max) v = opt[o].max; if(v == opt[o].val && o != O_THEME) return;
  if(o == O_FIRST){ lay_set(v, 1, 1); return; }
  char b[16]; opt[o].val = v; snprintf(b, sizeof b, "%d", v);
  const char *s = o == O_SHARP ? (v ? "sharp" : "soft") : o == O_CORES ? (v ? "all" : "1") : o == O_LANG ? (v ? "ru" : "en") : b;
  API(kernel32, WillowsSetSetting)(opt[o].key, s);
  if(o == O_LANG){ API(user32, SetWindowTextA)(hwnd, T("Settings"));
    if(v && !lay_has(2)){ lay_set(2, 1, 0); ru_added = 1; } else if(!v && ru_added){ lay_set(2, 0, 0); ru_added = 0; } }        /* whoever reads Russian will want to type it; whoever only had a look will not */
  if(o == O_ACCENT) accent = accents[v];
}

/* ---- things that can be clicked ---- */
enum { H_NONE, H_PAGE, H_TOGGLE, H_VALUE, H_SLIDER, H_PICTURE, H_BEEP, H_RESTART, H_LAYOUT, H_CHECK, H_UPDATE };
static struct hit { int x, y, w, h, id, o, v; } hits[80]; static int nhits; static int mx, my;
static struct hit drag;                                    /* the slider being dragged */
static int hit(int x, int y, int w, int h, int id, int o, int v){                 /* returns 1 when the mouse is on it */
  if(nhits < 80) hits[nhits++] = (struct hit){x, y, w, h, id, o, v};
  return !drag.id && mx >= x && mx < x + w && my >= y && my < y + h;
}
static void invalidate(void){ API(user32, InvalidateRect)(hwnd, 0, 0); }

/* ---- rows and controls ---- */
static int cx, cwid, y;                                    /* the content's left edge and width; where the next row goes */
static void head(const char *s){ y += 14; txtc(cx + 2, y + 10, cwid, f_semi, T(s), C_TEXT); y += 28; }
static void para(const char *s){                                                  /* on a second line when it is too long for one (Russian is longer) */
  s = T(s); int n = (int)strlen(s), c = n; while(c > 0 && tw(f_small, s, c) > cwid){ c--; while(c > 0 && s[c] != ' ') c--; }
  if(c > 0 && c < n && c < 300){ char a[304]; memcpy(a, s, c); a[c] = 0; txtc(cx + 2, y + 9, cwid, f_small, a, C_MUTED); s += c + 1; y += 19; }
  txtc(cx + 2, y + 9, cwid, f_small, s, C_MUTED); y += 24; }
static int row(const char *title, const char *hint, int right){                    /* `right`: the room its control needs. Returns the row's middle */
  title = T(title); if(hint) hint = T(hint); rbox(cx, y, cwid, ROWH - GAP, 9, C_BG, C_LINE, 1); int mid = y + (ROWH - GAP) / 2, w = cwid - 34 - right;
  if(hint){ txtc(cx + 18, mid - 9, w, f_reg, title, C_TEXT); txtc(cx + 18, mid + 10, w, f_small, hint, C_MUTED); } else txtc(cx + 18, mid, w, f_reg, title, C_TEXT);
  y += ROWH; return mid;
}
static void switch_row(const char *title, const char *hint, int on, int id, int o, int v){
  int m = row(title, hint, 90), x = cx + cwid - 62, hot = hit(cx, m - 28, cwid, 56, id, o, v);
  if(on) rr(x, m - 11, 44, 22, 11, hot ? mix(accent, 0, 25) : accent); else rbox(x, m - 11, 44, 22, 11, hot ? C_HOT : C_BG, 0x8A92A3, 1.4f);
  disc(on ? x + 33 : x + 11, m, on ? 7.5f : 6, on ? 0xFFFFFF : 0x6B7385, 255);
}
static void toggle(const char *title, const char *hint, int o){ switch_row(title, hint, opt[o].val, H_TOGGLE, o, 0); }
static void swatches(const char *title, const char *hint, int o, const u32 *col, int n){
  int m = row(title, hint, n * 32 + 34), x = cx + cwid - 14 - n * 32;
  for(int i = 0; i < n; i++){ int c = x + i * 32 + 16, hot = hit(c - 16, m - 16, 32, 32, H_VALUE, o, i), light = (col[i] >> 8 & 255) > 200; float r = hot ? 11.5f : 10.5f;
    if(light){ disc(c, m, r, 0xB4BBC8, 255); r -= 1.2f; } disc(c, m, r, col[i], 255);
    if(opt[o].val == i){ u32 k = light ? 0x1F2937 : 0xFFFFFF; seg(c - 4.5f, m + 0.5f, c - 1.2f, m + 3.8f, 2, k); seg(c - 1.2f, m + 3.8f, c + 5, m - 3.6f, 2, k); } }
}
static void slider(const char *title, const char *hint, int o, const char *unit){
  int m = row(title, hint, 310), w = 200, x = cx + cwid - 18 - w; char b[24]; snprintf(b, sizeof b, "%d%s", opt[o].val, T(unit));
  txtc(x - 16 - tw(f_reg, b, -1), m, 0, f_reg, b, C_MUTED);
  int hot = hit(x - 10, m - 16, w + 20, 32, H_SLIDER, o, x) || (drag.id && drag.o == o);
  float at = (float)(opt[o].val - opt[o].min) / (opt[o].max - opt[o].min) * w;
  rr(x, m - 2, w, 4, 2, 0xD5D9E0); rr(x, m - 2, at, 4, 2, accent);
  disc(x + at, m, 10, 0x9AA2B1, 90); disc(x + at, m, 9.3f, 0xFFFFFF, 255); disc(x + at, m, hot ? 6.2f : 5, accent, 255);
}
/* a choice between a few values, side by side */
static void choice(const char *title, const char *hint, int o, int n, const char *const *names, const int *vals){
  int w[4], tot = 6; for(int i = 0; i < n; i++) tot += w[i] = tw(f_reg, T(names[i]), -1) + 28;
  int m = row(title, hint, tot + 10), x = cx + cwid - 14 - tot; rr(x, m - 17, tot, 34, 8, 0xE9ECF1); x += 3;
  for(int i = 0; i < n; i++){
    int on = opt[o].val == vals[i], hot = hit(x, m - 17, w[i], 34, H_VALUE, o, vals[i]);
    if(on){ rra(x, m - 13, w[i], 28, 6, 0x0B1220, 30); rr(x, m - 14, w[i], 28, 6, 0xFFFFFF); } else if(hot) rr(x, m - 14, w[i], 28, 6, 0xDDE1E8);
    txt_mid(x + w[i] / 2, m, w[i], f_reg, T(names[i]), on ? mix(accent, 0, 40) : C_TEXT); x += w[i];
  }
}
static void button(int right, int m, const char *s, int id, int main){             /* its right edge is at `right` */
  s = T(s); int w = tw(f_reg, s, -1) + 32, x = right - w, hot = hit(x, m - 16, w, 32, id, 0, 0);
  if(main) rr(x, m - 16, w, 32, 7, hot ? mix(accent, 0, 30) : accent); else rbox(x, m - 16, w, 32, 7, hot ? C_HOT : C_BG, 0xCDD2DB, 1);
  txt_mid(x + w / 2, m, w, f_reg, s, main ? 0xFFFFFF : C_TEXT);
}
static void info(const char *k, const char *v){
  rbox(cx, y, cwid, 40, 8, C_BG, C_LINE, 1); txtc(cx + 18, y + 20, 160, f_reg, T(k), C_MUTED); txtc(cx + 190, y + 20, cwid - 208, f_reg, v, C_TEXT); y += 45;
}

/* ---- wallpapers ---- */
#define TW 160
#define TH 92
#define NTHEME 9
static const struct { const char *name; u32 top, bot, g[3]; } themes[NTHEME] = /* lang: wallpapers */ {                                 /* (the colours of themes[] in src/wm.c) */
  {"Willow", 0x0B1026, 0x1A2A5C, {0x7C3AED, 0x06B6D4, 0x2563EB}}, {"Forest", 0x07160F, 0x123524, {0x16A34A, 0x65A30D, 0x0D9488}}, {"Sunset", 0x1F0B14, 0x4A1D2E, {0xF97316, 0xE11D48, 0xA21CAF}},
  {"Midnight", 0x05060A, 0x10131C, {0x475569, 0x334155, 0x1E3A8A}}, {"Ocean", 0x06192B, 0x0B3A5C, {0x0EA5E9, 0x14B8A6, 0x3B82F6}}, {"Graphite", 0x1A1A1D, 0x2B2B31, {0x9CA3AF, 0x6B7280, 0x4B5563}},
  {"Blossom", 0x2A1230, 0x7A3560, {0xF472B6, 0xFDA4AF, 0xC084FC}}, {"Dawn", 0x0B2447, 0x9A4B2E, {0xFBBF24, 0xFB7185, 0x38BDF8}}, {"Aurora", 0x04150F, 0x06283A, {0x34D399, 0xA3E635, 0x22D3EE}} };      /* lang: end */
static u32 thumb[NTHEME + 1][TW * TH]; static int have_pic;
#define WP_FILE "C:\\System\\wallpaper.bin"
#define WP_MAGIC 0x31505757u                                /* "WWP1", width, height, then the pixels: read by picture_load in src/wm.c */
static void pic_thumb(void){                               /* a small copy of the picture in use, read line by line */
  HANDLE f = API(kernel32, CreateFileA)(WP_FILE, 0x80000000u, 1, 0, 3, 0, 0); if(f == (HANDLE)-1) return;
  u32 hd[3]; DWORD n = 0; API(kernel32, ReadFile)(f, hd, 12, &n, 0);
  if(n == 12 && hd[0] == WP_MAGIC && hd[1] >= 2 && hd[2] >= 2 && hd[1] <= 8192 && hd[2] <= 8192){
    u32 *ln = malloc(hd[1] * 4); int ok = ln != 0;
    for(int j = 0; j < TH && ok; j++){
      API(kernel32, SetFilePointer)(f, 12 + (int)(j * hd[2] / TH * hd[1] * 4), 0, 0); if(!API(kernel32, ReadFile)(f, ln, hd[1] * 4, &n, 0) || n != hd[1] * 4){ ok = 0; break; }
      for(int i = 0; i < TW; i++){                         /* the average of the pixels under it, so that lines don't break up */
        u32 a = i * hd[1] / TW, b = (i + 1) * hd[1] / TW, r = 0, g = 0, bl = 0; if(b <= a) b = a + 1;
        for(u32 k = a; k < b; k++){ r += ln[k] >> 16 & 255; g += ln[k] >> 8 & 255; bl += ln[k] & 255; } b -= a; thumb[NTHEME][j * TW + i] = r / b << 16 | g / b << 8 | bl / b; }
    }
    free(ln); have_pic = ok;
  }
  API(kernel32, CloseHandle)(f);
}
static void make_thumbs(void){
  static const float gx[3] = {0.2f, 0.85f, 0.55f}, gy[3] = {0.25f, 0.4f, 1.0f};
  for(int t = 0; t < NTHEME; t++) for(int j = 0; j < TH; j++) for(int i = 0; i < TW; i++){
    u32 c = mix(themes[t].top, themes[t].bot, j * 255 / (TH - 1));
    for(int k = 0; k < 3; k++){ float dx = ((float)i / TW - gx[k]) * 1.7f, dy = (float)j / TH - gy[k], d = 1 - (dx * dx + dy * dy) * 2.4f; if(d > 0) c = mix(c, themes[t].g[k], (int)(d * d * 150)); }
    thumb[t][j * TW + i] = c; }
  pic_thumb();
}
static void blit(int x, int y0, int w, int h, float r, const u32 *s){            /* a w x h picture with round corners */
  for(int j = 0; j < h; j++) for(int i = 0; i < w; i++){
    float qx = fabs_(i + 0.5f - w / 2.0f) - (w / 2.0f - r), qy = fabs_(j + 0.5f - h / 2.0f) - (h / 2.0f - r), cov = 1;
    if(qx > 0 && qy > 0){ cov = r + 0.5f - fsqrt(qx * qx + qy * qy); if(cov > 1) cov = 1; if(cov <= 0) continue; }
    put(x + i, y0 + j, s[j * w + i], (int)(cov * 255)); }
}
/* the chosen picture is cut and shrunk to exactly the screen's size once, here, with every pixel the average of those it covers */
static const char *use_picture(const char *path){                                 /* lang: what can go wrong; row() translates it */
  HANDLE f = API(kernel32, CreateFileA)(path, 0x80000000u, 1, 0, 3, 0, 0); if(f == (HANDLE)-1) return "That file can't be opened.";
  DWORD n = API(kernel32, GetFileSize)(f, 0), got = 0; if(!n || n > 64u << 20){ API(kernel32, CloseHandle)(f); return "That file is too large."; }
  unsigned char *d = malloc(n); BOOL ok = d && API(kernel32, ReadFile)(f, d, n, &got, 0) && got == n; API(kernel32, CloseHandle)(f);
  wimg *im = ok ? img_decode(d, (int)n) : 0; free(d);
  if(!im) return "That is not a picture Willows can read (PNG, JPEG or GIF, up to 16 megapixels).";
  int res = API(kernel32, WillowsGetResolution)(), W = res >> 16, H = res & 0xFFFF; const char *err = 0;
  int sw = im->w, sh = im->h; if((long long)sw * H > (long long)sh * W) sw = (int)((long long)sh * W / H); else sh = (int)((long long)sw * H / W);       /* the part with the screen's shape */
  int ox = (im->w - sw) / 2, oy = (im->h - sh) / 2; if(sw < W || sh < H){ W = sw; H = sh; }              /* a small picture stays as it is; the desktop enlarges it */
  if(W < 2 || H < 2){ img_free(im); return "That picture is too small."; }
  u32 *o = malloc(12 + (size_t)W * H * 4);
  if(!o) err = "There is not enough memory for that picture."; else {
    o[0] = WP_MAGIC; o[1] = W; o[2] = H;
    for(int j = 0; j < H; j++) for(int i = 0; i < W; i++){
      int x0 = (int)((long long)i * sw / W), x1 = (int)((long long)(i + 1) * sw / W), y0 = (int)((long long)j * sh / H), y1 = (int)((long long)(j + 1) * sh / H); if(x1 <= x0) x1 = x0 + 1; if(y1 <= y0) y1 = y0 + 1;
      u32 r = 0, g = 0, b = 0, k = (x1 - x0) * (y1 - y0);
      for(int v = y0; v < y1; v++){ const u32 *p = im->px + (size_t)(oy + v) * im->w + ox; for(int u = x0; u < x1; u++){ r += p[u] >> 16 & 255; g += p[u] >> 8 & 255; b += p[u] & 255; } }
      o[3 + (size_t)j * W + i] = r / k << 16 | g / k << 8 | b / k; }
    f = API(kernel32, CreateFileA)(WP_FILE, 0x40000000u, 0, 0, 2, 0x80, 0); n = 12 + (DWORD)W * H * 4;
    if(f == (HANDLE)-1) err = "The picture can't be saved."; else { if(!API(kernel32, WriteFile)(f, o, n, &got, 0) || got != n) err = "The picture can't be saved: the disk is full."; API(kernel32, CloseHandle)(f); }
    free(o);
  }
  img_free(im); if(!err){ pic_thumb(); set_opt(O_THEME, 100); } return err;       /* lang: end */
}
static void choose_picture(void){
  char name[300] = ""; unsigned char ofn[160]; memset(ofn, 0, sizeof ofn); *(DWORD*)ofn = 152; *(HANDLE*)(ofn + 8) = hwnd; *(char**)(ofn + 48) = name; *(DWORD*)(ofn + 56) = sizeof name; *(const char**)(ofn + 88) = T("Choose a picture");
  if(!API(comdlg32, GetOpenFileNameA)(ofn)) return;
  note = T("Loading the picture..."); invalidate(); API(user32, UpdateWindow)(hwnd); note = use_picture(name); invalidate();
}

/* ---- pages ---- */
#define V(...) (const int[]){__VA_ARGS__}
#define N(...) (const char *const[]){__VA_ARGS__}
static void p_look(void){
  head("Wallpaper"); int cols = (cwid + 14) / (TW + 14), rows; if(cols < 1) cols = 1;
  for(int t = 0; t <= NTHEME; t++){
    int x = cx + t % cols * (TW + 14), yy = y + t / cols * (TH + 36), v = t == NTHEME ? 100 : t, on = opt[O_THEME].val == v, own = t == NTHEME && !have_pic;
    int hot = hit(x, yy, TW, TH + 26, own ? H_PICTURE : H_VALUE, O_THEME, v);
    if(on) rr(x - 4, yy - 4, TW + 8, TH + 8, 12, accent), rr(x - 2, yy - 2, TW + 4, TH + 4, 10, C_SIDE); else if(hot) rr(x - 2, yy - 2, TW + 4, TH + 4, 10, 0xC3C9D4);
    if(own){ rr(x, yy, TW, TH, 8, 0xE3E7ED); seg(x + TW / 2 - 9, yy + TH / 2, x + TW / 2 + 9, yy + TH / 2, 2.4f, C_MUTED); seg(x + TW / 2, yy + TH / 2 - 9, x + TW / 2, yy + TH / 2 + 9, 2.4f, C_MUTED); }
    else blit(x, yy, TW, TH, 8, thumb[t]);
    txt_mid(x + TW / 2, yy + TH + 14, TW, f_small, T(t == NTHEME ? "Your picture" : themes[t].name), on ? C_TEXT : C_MUTED);
  }
  rows = (NTHEME + cols) / cols; y += rows * (TH + 36);
  { int m = row("Your own picture", note ? note : "A PNG, JPEG or GIF from your files", 130); button(cx + cwid - 14, m, "Choose...", H_PICTURE, 0); }
  head("Colours and effects");
  swatches("Accent colour", "Buttons, switches and what is selected", O_ACCENT, accents, NACCENT);
  toggle("See-through panels", "Menus and panels let the wallpaper shine through", O_GLASS);
  toggle("Shadows", "Soft shadows around windows; off is a little faster", O_SHADOWS);
  toggle("Animations", "Windows and menus fade in", O_ANIM);
  head("Console window");
  toggle("Program messages", "Say when a program starts or closes", O_NOTES);
}
static void p_bar(void){                                   /* (src/bar.inc) */
  static const u32 col[] = {0x0C101C, 0xF3F5FB, 0x000000, 0x1E40AF, 0x6D28D9, 0xBE185D, 0xB91C1C, 0x9A3412, 0x166534, 0x0F766E};      /* (bar_colors there) */
  head("Place and shape");
  choice("Where it is", 0, O_BPOS, 4, N("Bottom", "Top", "Left side", "Right side"), V(0, 1, 2, 3));
  choice("Shape", 0, O_BFULL, 2, N("Floating", "Edge to edge"), V(0, 1));
  choice("Programs", 0, O_BALIGN, 2, N("In the middle", "Next to Start"), V(0, 1));
  choice("Thickness", 0, O_BSIZE, 3, N("Small", "Medium", "Large"), V(0, 1, 2));
  if(!opt[O_BFULL].val) slider("Round corners", 0, O_BROUND, "");
  head("Colour and glass");
  swatches("Colour", 0, O_BCOLOR, col, 10);
  slider("See-through", "0 %: a solid colour", O_BGLASS, " %");
  toggle("Frosted glass", "Blurs the wallpaper behind it; off is clear glass", O_BFROST);
}
static void p_display(void){
  char b[80]; int r = API(kernel32, WillowsGetResolution)();
  head("Screen");
  if(has_bright) slider("Brightness", 0, O_BRIGHT, " %"); else row("Brightness", "This screen's brightness can't be set from Willows", 0);
  if(screen_now >= 0){
    snprintf(b, sizeof b, T("Now %d x %d"),r >> 16, r & 0xFFFF);                      /* (in the order of the boot menu: tools/gencfg.sh) */
    choice("Resolution", b, O_SCREEN, 4, N("1024 x 768", "1280 x 720", "1600 x 900", "1920 x 1080"), V(3, 0, 2, 1));
    if(opt[O_SCREEN].val != screen_now){ int m = row("Restart to use this", "If the screen stays black then, turn the PC off and on: the old one is back", 150); button(cx + cwid - 14, m, "Restart now", H_RESTART, 1); }
    else para("If the graphics card does not have the one you choose, the PC takes another that is close.");
  } else { snprintf(b, sizeof b, "%d x %d", r >> 16, r & 0xFFFF); int m = row("Resolution", "Set when the PC starts; another one can be chosen in the boot menu", 130); txtc(cx + cwid - 18 - tw(f_reg, b, -1), m, 0, f_reg, b, C_TEXT); }
  head("Text");
  choice("Smoothing", "Sharp uses the red, green and blue parts of each pixel", O_SHARP, 2, N("Sharp", "Soft"), V(1, 0));
  para("If letters have coloured edges on your screen, choose Soft.");
}
static void p_sound(void){
  head("Volume"); if(!has_sound) para("No sound card was found: programs run, but nothing is heard.");
  slider("Volume", "Also in the panel beside the clock", O_VOLUME, " %");
  { int m = row("Test", "Plays a short beep", 130); button(cx + cwid - 14, m, "Play", H_BEEP, 0); }
}
static void p_mouse(void){
  static const char *const wh[] = /* lang: wheel */ { "Normal", "Reversed" };      /* lang: end */
  head("Mouse");
  slider("Pointer speed", 0, O_MSPEED, " %");
  choice("Pointer size", 0, O_PSIZE, 3, N("Medium", "Large", "Extra large"), V(1, 2, 3));
  choice("Main button", 0, O_SWAP, 2, N("Left", "Right"), V(0, 1));
  choice("Wheel direction", 0, O_MREV, 2, wh, V(0, 1));
  head("Touchpad"); if(!has_pad) para("No touchpad was found on this PC. These settings are kept for one.");
  slider("Touchpad speed", 0, O_TSPEED, " %");
  toggle("Tap to click", "A light tap counts as a click", O_TAP);
  choice("Scrolling with two fingers", "Reversed: the page follows your fingers, as on a phone", O_TREV, 2, wh, V(0, 1));
}
static void p_keys(void){
  head("Language");
  choice("Language of Willows", "Programs that know it use it too, the next time they start", O_LANG, 2, N("English", "Русский"), V(0, 1));
  static const char *const ln[3] = /* lang: layouts */ {"English (US)", "French (AZERTY)", "Russian"};      /* lang: end */
  head("Keyboard layouts");
  for(int k = 0; k < 3; k++) switch_row(ln[k], k == 1 ? "AltGr and accented letters work" : 0, lay_has(k), H_LAYOUT, 0, k);
  if(nlay > 1){ const char *nm[3]; int v[3], n = 0; for(int k = 0; k < 3; k++) if(lay_has(k)){ nm[n] = ln[k]; v[n++] = k; }
    choice("When the PC starts", 0, O_FIRST, n, nm, v); para("Alt + Shift, or a click on the letters beside the clock, changes between them."); }
  else para("With a second one turned on, a button beside the clock changes between them.");
  head("Holding a key down");
  slider("Wait before it repeats", 0, O_KDELAY, " ms");
  slider("Repeats", 0, O_KRATE, " a second");
  head("Try it here");
  rbox(cx, y, cwid, 44, 8, C_BG, accent, 1.6f);
  { int w = cwid - 36, s = 0; while(tw(f_reg, try_ + s, -1) > w && try_[s]){ s++; while((try_[s] & 0xC0) == 0x80) s++; }        /* the end of a long line */
    int e = cx + 18 + tw(f_reg, try_ + s, -1); if(try_len) txtc(cx + 18, y + 22, 0, f_reg, try_ + s, C_TEXT); else txtc(cx + 22, y + 22, w, f_reg, T("Type something, or hold a key"), C_FAINT); rect(e + 1, y + 13, 1, 18, C_TEXT); }
  y += 54;
}
static void p_clock(void){
  char b[80]; SYSTEMTIME t; API(kernel32, GetLocalTime)(&t);
  int h12 = opt[O_CLOCK].val == 12, h = h12 ? (t.h + 11) % 12 + 1 : t.h;
  snprintf(b, sizeof b, h12 ? "%d:%02d %s" : "%02d:%02d%s", h, t.mi, h12 ? t.h < 12 ? "AM" : "PM" : ""); y += 10; txt(cx + 2, y, f_title, b, -1, C_TEXT); y += 36;
  b[0] = 0; API(kernel32, GetDateFormatA)(0x400, 0, &t, "dddd, d MMMM yyyy", b, sizeof b); para(b);
  head("Clock");
  choice("Hours", 0, O_CLOCK, 2, N("24-hour", "12-hour"), V(24, 12));
  int a = opt[O_ADJUST].val, aa = a < 0 ? -a : a; if(!a) snprintf(b, sizeof b, "%s", T("Off")); else snprintf(b, sizeof b, T("%s%d h %02d"), a < 0 ? "-" : "+", aa / 60, aa % 60);
  { int m = row("Correct the time", "If the PC's clock is in another time zone", 220), x = cx + cwid - 14, w = 36;
    int hot = hit(x - w, m - 16, w, 32, H_VALUE, O_ADJUST, a + 30); rbox(x - w, m - 16, w, 32, 7, hot ? C_HOT : C_BG, 0xCDD2DB, 1); seg(x - w / 2 - 5, m, x - w / 2 + 5, m, 1.8f, C_TEXT); seg(x - w / 2, m - 5, x - w / 2, m + 5, 1.8f, C_TEXT);
    txt_mid(x - w - 50, m, 100, f_reg, b, C_TEXT); x -= w + 100;
    hot = hit(x - w, m - 16, w, 32, H_VALUE, O_ADJUST, a - 30); rbox(x - w, m - 16, w, 32, 7, hot ? C_HOT : C_BG, 0xCDD2DB, 1); seg(x - w / 2 - 5, m, x - w / 2 + 5, m, 1.8f, C_TEXT); }
}
static void p_power(void){
  char b[120]; const char *s;
  head("Power"); if((s = query("battery"))){ int m = row("Battery", 0, 200); txtc(cx + cwid - 18 - tw(f_reg, s, -1), m, 0, f_reg, s, C_TEXT); }
  if(!query("power_button")) row("Power button", "Works without Willows on this PC: better use Start > Shut down", 0);
  else choice("Power button", 0, O_POWER, 3, N("Press twice", "Turn off at once", "Do nothing"), V(0, 1, 2));
  head("Processor");
  if(cores_found < 2) row("CPU cores", "This PC has one core", 0);
  else {
    char all[24]; snprintf(all, sizeof all, T("All %d"), cores_found); snprintf(b, sizeof b, T("Using %d of %d now"), cores_used, cores_found);
    choice("CPU cores", b, O_CORES, 2, N("One", all), V(0, 1)); para("All cores: programs run at the same time instead of taking turns. This is new and may still have bugs.");
    if(opt[O_CORES].val != (cores_used > 1)){ int m = row("Restart to use this", "Save your work first", 150); button(cx + cwid - 14, m, "Restart now", H_RESTART, 1); }
  }
}
static void p_about(void){
  char b[128]; const char *s; head("This PC");
  s = query("version"); snprintf(b, sizeof b, "Willows %s", s ? s : ""); info("System", b);
  API(kernel32, WillowsGetGpuName)(b, sizeof b); info("Graphics", b);
  u64 tot = API(kernel32, WillowsGetMemory)(0), fr = API(kernel32, WillowsGetMemory)(1); snprintf(b, sizeof b, T("%llu MB, %llu MB free"), tot >> 20, fr >> 20); info("Memory", b);
  u64 av = 0, all = 0, f2 = 0; if(API(kernel32, GetDiskFreeSpaceExA)("C:\\", &av, &all, &f2) && all){ snprintf(b, sizeof b, T("%llu MB, %llu MB free"), all >> 20, f2 >> 20); info("Disk", b); }
  snprintf(b, sizeof b, T("%d, %d in use"), cores_found, cores_used); info("CPU cores", b);
  if((s = query("network"))) info("Network", s); if((s = query("battery"))) info("Battery", s); if((s = query("touchpad"))) info("Touchpad", s);
  s = query("sound"); info("Sound", s ? s : T("No sound card found"));
  u64 t = API(kernel32, GetTickCount64)() / 60000; if(t < 60) snprintf(b, sizeof b, T("%llu min"), t); else snprintf(b, sizeof b, T("%llu h %llu min"), t / 60, t % 60); info("On for", b);
  info("Programs", T("Windows programs (they see Windows 10)"));
}
static void p_update(void){                                /* (apps/update.h; the kernel checks and writes it: src/update.c) */
  char b[120]; const char *s = query("version"); int st = up.state, right = cx + cwid - 14;
  head("This version"); snprintf(b, sizeof b, "Willows %s", s ? s : ""); info("Installed", b);
  head("Updates");
  if(st == UP_CHECKING) row("Looking for a newer version...", 0, 0);
  else if(st == UP_WORKING){
    snprintf(b, sizeof b, "%d %%", up.percent); int m = row(up.step, 0, 290), w = 200, x = right - 4 - w, d = w * up.percent / 100;
    txtc(x - 14 - tw(f_reg, b, -1), m, 0, f_reg, b, C_MUTED); rr(x, m - 3, w, 6, 3, 0xD5D9E0); if(d > 5) rr(x, m - 3, d, 6, 3, accent);
  }
  else if(st == UP_DONE){ int m = row("The new version is installed", "It starts when the PC is restarted", 150); button(right, m, "Restart now", H_RESTART, 1); }
  else if(st == UP_NEWER){
    snprintf(b, sizeof b, T("%s, %d MB to download"), up.info.version, (int)((up.info.packed + 999999) / 1000000)); int m = row("There is a newer version", b, 170); button(right, m, "Update now", H_UPDATE, 1);
    para("Your files, programs and settings stay. Do not turn the PC off while it installs.");
    if(up.info.notes[0]){ head("What is new"); char t[300]; for(const char *p = up.info.notes; *p;){ int n = 0; while(p[n] && p[n] != '\n') n++; snprintf(t, sizeof t, "%.*s", n < 299 ? n : 299, p); if(n) para(t); p += n + (p[n] != 0); } }
  }
  else { int m = row(st == UP_NONE ? "Willows is up to date" : st == UP_FAILED ? "That did not work" : "Updates from the internet", st == UP_NONE || st == UP_FAILED ? 0 : "Willows only looks when you press this", 210); button(right, m, "Check for updates", H_CHECK, st != UP_NONE);
    if(st == UP_FAILED) para(up.why); }
}
#define NPAGE 10
#define P_KEYS 5
#define P_UPDATE 8
static const struct { const char *name; u32 col; void (*draw)(void); } pages[NPAGE] = {      /* lang: pages */
  {"Appearance", 0x8B5CF6, p_look}, {"Taskbar", 0x0EA5E9, p_bar}, {"Display", 0x3B82F6, p_display}, {"Sound", 0xEC4899, p_sound}, {"Mouse & touchpad", 0x0D9488, p_mouse},
  {"Keyboard, language", 0x64748B, p_keys}, {"Date & time", 0xF97316, p_clock}, {"Power & speed", 0x16A34A, p_power}, {"Updates", 0x2563EB, p_update}, {"About", 0x475569, p_about} };      /* lang: end */
static void page_icon(int i, float x, float y0){           /* a 24 x 24 tile */
  u32 w = 0xFFFFFF, c = pages[i].col; rrg(x, y0, 24, 24, 6.5f, mix(c, 0xFFFFFF, 30), c, 255); float a = x + 12, b = y0 + 12;
  switch(i){
    case 0: disc(a, b, 7, w, 255); disc(a - 3, b - 2.5f, 1.5f, 0xEF4444, 255); disc(a + 2.2f, b - 3.4f, 1.5f, 0xF59E0B, 255); disc(a - 2.6f, b + 2.6f, 1.5f, 0x3B82F6, 255); disc(a + 3.4f, b + 2.6f, 2.4f, c, 255); break;
    case 1: rbox(a - 7.5f, b - 6.5f, 15, 13, 2.5f, c, w, 1.6f); rr(a - 4.5f, b + 1, 9, 3, 1.4f, w); break;
    case 2: rbox(a - 7.5f, b - 6, 15, 10.5f, 2, c, w, 1.6f); seg(a - 3, b + 7, a + 3, b + 7, 1.6f, w); break;
    case 3: rr(a - 7, b - 2.5f, 4, 5, 1, w); for(int k = 0; k < 9; k++) seg(a - 4 + k * 0.45f, b - 2 - k * 0.4f, a - 4 + k * 0.45f, b + 2 + k * 0.4f, 1, w); seg(a + 3, b - 2.2f, a + 3.8f, b, 1.5f, w); seg(a + 3.8f, b, a + 3, b + 2.2f, 1.5f, w); seg(a + 5.5f, b - 4.5f, a + 7, b, 1.5f, w); seg(a + 7, b, a + 5.5f, b + 4.5f, 1.5f, w); break;
    case 4: rbox(a - 5, b - 7.5f, 10, 15, 5, c, w, 1.6f); seg(a, b - 4, a, b - 1.5f, 1.6f, w); break;
    case P_KEYS: rbox(a - 8, b - 5.5f, 16, 11, 2.5f, c, w, 1.5f); for(int k = 0; k < 4; k++) disc(a - 4.5f + k * 3, b - 1.6f, 0.9f, w, 255); seg(a - 3, b + 2.2f, a + 3, b + 2.2f, 1.5f, w); break;
    case 6: ring(a, b, 6.7f, 1.6f, w); seg(a, b - 3.6f, a, b, 1.6f, w); seg(a, b, a + 2.8f, b + 1.4f, 1.6f, w); break;
    case 7: ring(a, b + 0.6f, 6, 1.6f, w); rect((int)a - 2, (int)b - 7, 4, 4, mix(c, 0xFFFFFF, 20)); seg(a, b - 7, a, b - 0.5f, 1.6f, w); break;
    case P_UPDATE: seg(a, b - 6.5f, a, b + 2, 1.8f, w); seg(a - 3.6f, b - 1.4f, a, b + 2.2f, 1.8f, w); seg(a + 3.6f, b - 1.4f, a, b + 2.2f, 1.8f, w); seg(a - 5.5f, b + 6, a + 5.5f, b + 6, 1.8f, w); break;
    case 9: ring(a, b, 7, 1.6f, w); disc(a, b - 3.2f, 1.1f, w, 255); seg(a, b, a, b + 3.4f, 1.8f, w); break;
  }
}
static void render(void){
  nhits = 0; noclip(); rect(0, 0, cw, ch, C_SIDE);
  cx = SIDE + 28; cwid = cw - cx - 28; if(cwid > 760) cwid = 760; if(cwid < 300) cwid = 300;
  y = 22 - scroll; txt(cx, y, f_title, T(pages[page].name), -1, C_TEXT); y += 34; pages[page].draw(); content_h = y + scroll + 20;
  if(content_h > ch){ float th = (float)ch * ch / content_h, at = (float)scroll / (content_h - ch) * (ch - 8 - th); rr(cw - 9, 4 + at, 5, th, 2.5f, 0xC3C9D4); }
  rect(0, 0, SIDE, ch, 0xECEEF2); rect(SIDE - 1, 0, 1, ch, 0xDFE2E8); txt(20, 22, f_title, T("Settings"), -1, C_TEXT);
  for(int i = 0; i < NPAGE; i++){ int yy = 68 + i * 42, hot = hit(10, yy, SIDE - 20, 38, H_PAGE, 0, i); if(i == page) rr(10, yy, SIDE - 20, 38, 8, 0xFFFFFF); else if(hot) rr(10, yy, SIDE - 20, 38, 8, 0xE1E4EA);
    page_icon(i, 20, yy + 7); txtc(54, yy + 19, SIDE - 70, i == page ? f_semi : f_reg, T(pages[i].name), C_TEXT); }
}
static void clamp_scroll(void){ if(scroll > content_h - ch) scroll = content_h - ch; if(scroll < 0) scroll = 0; }
static void go(int p){ if(p < 0 || p >= NPAGE) return; page = p; scroll = 0; note = 0; refresh(); invalidate(); }
static void slide(void){                                   /* the slider follows the mouse, in its steps */
  int o = drag.o, w = drag.w - 20, r = opt[o].max - opt[o].min, d = mx - drag.v; d = d < 0 ? 0 : d > w ? w : d;
  int v = (d * r + w / 2) / w, s = opt[o].step; set_opt(o, opt[o].min + (v + s / 2) / s * s); invalidate();
}
static void click(void){
  for(int i = nhits - 1; i >= 0; i--){                     /* the last one drawn is on top */
    struct hit h = hits[i]; if(mx < h.x || mx >= h.x + h.w || my < h.y || my >= h.y + h.h || (mx < SIDE && h.id != H_PAGE)) continue;
    switch(h.id){
      case H_PAGE: go(h.v); break;
      case H_TOGGLE: set_opt(h.o, !opt[h.o].val); break;
      case H_VALUE: set_opt(h.o, h.v); break;
      case H_LAYOUT: lay_set(h.v, !lay_has(h.v), 0); ru_added = 0; break;
      case H_SLIDER: drag = h; API(user32, SetCapture)(hwnd); slide(); break;
      case H_PICTURE: choose_picture(); break;
      case H_BEEP: API(user32, MessageBeep)(0); break;
      case H_RESTART: API(user32, ExitWindowsEx)(2, 0); break;
      case H_CHECK: case H_UPDATE: up_start(h.id == H_UPDATE); API(user32, SetTimer)(hwnd, 2, 150, 0); break;      /* (the bar moves) */
    }
    invalidate(); return;
  }
}
static LRESULT WINAPI wndproc(HANDLE h, UINT m, WPARAM wp, LPARAM lp){
  switch(m){
    case 0x14: return 1;      /* WM_ERASEBKGND: everything is painted from the buffer */
    case WM_PAINT: { PAINTSTRUCT ps; HANDLE dc = API(user32, BeginPaint)(h, &ps); if(dc && px){ render(); int s = scroll; clamp_scroll(); if(s != scroll) render(); API(gdi32, BitBlt)(dc, 0, 0, cw, ch, mdc, 0, 0, 0x00CC0020); } API(user32, EndPaint)(h, &ps); return 0; }
    case WM_SIZE: cw = (int)(lp & 0xFFFF); ch = (int)((lp >> 16) & 0xFFFF); ensure_buf(cw, ch); invalidate(); return 0;
    case WM_MOUSEWHEEL: scroll -= (short)((wp >> 16) & 0xFFFF) * 60 / 120; clamp_scroll(); invalidate(); return 0;
    case WM_MOUSEMOVE: {
      static struct hit was; struct hit now = {0}; mx = (short)(lp & 0xFFFF); my = (short)((lp >> 16) & 0xFFFF); if(drag.id){ slide(); return 0; }
      for(int i = nhits - 1; i >= 0; i--) if(mx >= hits[i].x && mx < hits[i].x + hits[i].w && my >= hits[i].y && my < hits[i].y + hits[i].h){ now = hits[i]; break; }
      if(memcmp(&now, &was, sizeof now)){ was = now; invalidate(); } return 0; }
    case WM_LBUTTONDOWN: mx = (short)(lp & 0xFFFF); my = (short)((lp >> 16) & 0xFFFF); click(); return 0;
    case WM_LBUTTONUP: if(drag.id){ if(drag.o == O_VOLUME) API(user32, MessageBeep)(0); drag.id = 0; API(user32, ReleaseCapture)(); invalidate(); } return 0;
    case 0x113: if(wp == 2){ if(up.state != UP_CHECKING && up.state != UP_WORKING) API(user32, KillTimer)(h, 2); if(page == P_UPDATE) invalidate(); return 0; }
      if(!drag.id && page > 1 && page != 4 && page != P_KEYS){ refresh(); invalidate(); } return 0;                /* WM_TIMER: the clock, the volume keys, the battery */
    case WM_KEYDOWN: {
      if(wp == 0x26) go(page - 1); else if(wp == 0x28) go(page + 1); else if(wp == 0x21 || wp == 0x22){ scroll += wp == 0x22 ? ch - 80 : 80 - ch; clamp_scroll(); invalidate(); }
      return 0; }
    case WM_CHAR: {
      int c = (int)wp; if(page != P_KEYS) return 0;
      if(c == 8) try_len = u8_back(try_, try_len); else if(u8_types(c) && try_len < 300) try_len += u8_put(try_ + try_len, c);
      try_[try_len] = 0; invalidate(); return 0;
    }
    case WM_DESTROY: API(user32, PostQuitMessage)(0); return 0;
  }
  return API(user32, DefWindowProcA)(h, m, wp, lp);
}
int main(int argc, char **argv){
  HANDLE hi = API(kernel32, GetModuleHandleA)(0); load_all(); draw_init(cw, ch); f_title = mkfont(22, 700); make_thumbs();
  if(argc > 1) for(int i = 0; i < NPAGE; i++) if((argv[1][0] | 32) == (pages[i].name[0] | 32) && (argv[1][1] | 32) == (pages[i].name[1] | 32)) page = i;
  if(argc > 2 && page == P_UPDATE) up.url = argv[2];       /* updates from somewhere else (tests); they have to be signed just the same */
  WNDCLASSA wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = wndproc; wc.hInstance = hi; wc.lpszClassName = "WSETTINGS"; wc.hCursor = API(user32, LoadCursorA)(0, (const char*)32512ull);
  API(user32, RegisterClassA)(&wc);
  hwnd = API(user32, CreateWindowExA)(0, "WSETTINGS", T("Settings"), WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, cw, ch, 0, 0, hi, 0);
  API(user32, SetTimer)(hwnd, 1, 1000, 0);
  MSG m; while(API(user32, GetMessageA)(&m, 0, 0, 0)){ API(user32, TranslateMessage)(&m); API(user32, DispatchMessageA)(&m); }
  return 0;
}
