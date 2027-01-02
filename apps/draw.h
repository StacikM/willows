/* Drawing for the built-in programs that paint their whole window themselves (Files, Settings): an off-screen 32-bit picture, shapes with
   smooth edges and GDI text in it, and the accent colour chosen in Settings. Copy it to the window with one BitBlt from `mdc`, so that it
   never flickers. Include after winui.h. */
#include "u8.h"
typedef unsigned int u32; typedef unsigned long long u64;

/* ---- colours, 0xRRGGBB ---- */
#define C_BG     0xFFFFFF
#define C_SIDE   0xF5F6F8
#define C_LINE   0xE6E8ED
#define C_TEXT   0x1C2230
#define C_MUTED  0x6B7385
#define C_FAINT  0xA6ADBA
#define C_ACCENT accent
#define C_SEL    mix(0xFFFFFF, accent, 42)
#define C_SELHOT mix(0xFFFFFF, accent, 60)
#define C_HOT    0xEFF1F5
#define C_FIELD  0xF0F2F5
static const u32 accents[] = { 0x3B82F6, 0x8B5CF6, 0xEC4899, 0xEF4444, 0xF97316, 0x16A34A, 0x0D9488, 0x64748B };    /* (src/wm.c has the same list) */
#define NACCENT 8
static u32 accent = 0x3B82F6;
static void accent_load(void){ char v[16]; int i = 0; if(API(kernel32, WillowsGetSetting)("accent", v, sizeof v)) i = atoi(v); accent = accents[i >= 0 && i < NACCENT ? i : 0]; }

/* ---- shapes ---- */
static u32 *px; static int BW, BH; static HANDLE mdc, mbmp;
static int clx0, cly0, clx1, cly1;
static void noclip(void){ clx0 = 0; cly0 = 0; clx1 = BW; cly1 = BH; }
static void setclip(int x, int y, int w, int h){ clx0 = x < 0 ? 0 : x; cly0 = y < 0 ? 0 : y; clx1 = x + w > BW ? BW : x + w; cly1 = y + h > BH ? BH : y + h; }
static float fsqrt(float v){ float r; __asm__("sqrtss %1, %0" : "=x"(r) : "x"(v)); return r; }
static float fabs_(float v){ return v < 0 ? -v : v; }
static float fmax_(float a, float b){ return a > b ? a : b; }
static float fmin_(float a, float b){ return a < b ? a : b; }
static u32 mix(u32 a, u32 b, int t){        /* t = 0..255 of b */
  int r = ((a >> 16 & 255) * (255 - t) + (b >> 16 & 255) * t) / 255, g = ((a >> 8 & 255) * (255 - t) + (b >> 8 & 255) * t) / 255, bl = ((a & 255) * (255 - t) + (b & 255) * t) / 255;
  return (u32)(r << 16 | g << 8 | bl);
}
static void put(int x, int y, u32 c, int a){
  if(a <= 0 || x < clx0 || y < cly0 || x >= clx1 || y >= cly1) return;
  u32 *p = &px[y * BW + x]; *p = 0xFF000000u | (a >= 255 ? c : mix(*p & 0xFFFFFF, c, a));
}
static void rect(int x, int y, int w, int h, u32 c){
  int x0 = x < clx0 ? clx0 : x, y0 = y < cly0 ? cly0 : y, x1 = x + w > clx1 ? clx1 : x + w, y1 = y + h > cly1 ? cly1 : y + h;
  for(int j = y0; j < y1; j++){ u32 *p = &px[j * BW]; for(int i = x0; i < x1; i++) p[i] = 0xFF000000u | c; }
}
/* rounded box with a vertical gradient (c1 top, c2 bottom), anti-aliased on every edge */
static void rrg(float x, float y, float w, float h, float r, u32 c1, u32 c2, int alpha){
  if(w <= 0 || h <= 0) return; if(r > w / 2) r = w / 2; if(r > h / 2) r = h / 2;
  float cx = x + w / 2, cy = y + h / 2, hx = w / 2 - r, hy = h / 2 - r;
  int x0 = (int)x, y0 = (int)y, x1 = (int)(x + w + 1), y1 = (int)(y + h + 1);
  if(x0 < clx0) x0 = clx0; if(y0 < cly0) y0 = cly0; if(x1 > clx1) x1 = clx1; if(y1 > cly1) y1 = cly1;
  for(int j = y0; j < y1; j++){
    float qy = fabs_(j + 0.5f - cy) - hy; u32 c = c1 == c2 ? c1 : mix(c1, c2, (int)((j - y) * 255 / h) < 0 ? 0 : (int)((j - y) * 255 / h) > 255 ? 255 : (int)((j - y) * 255 / h));
    for(int i = x0; i < x1; i++){
      float qx = fabs_(i + 0.5f - cx) - hx, d;
      if(qx > 0 && qy > 0) d = fsqrt(qx * qx + qy * qy) - r; else d = fmax_(qx, qy) - r;
      float cov = 0.5f - d; if(cov <= 0) continue; if(cov > 1) cov = 1;
      put(i, j, c, (int)(cov * alpha));
    }
  }
}
static void rr(float x, float y, float w, float h, float r, u32 c){ rrg(x, y, w, h, r, c, c, 255); }
static void rra(float x, float y, float w, float h, float r, u32 c, int a){ rrg(x, y, w, h, r, c, c, a); }
/* filled box with a border */
static void rbox(float x, float y, float w, float h, float r, u32 fill, u32 border, float bw){ rr(x, y, w, h, r, border); rr(x + bw, y + bw, w - 2 * bw, h - 2 * bw, r - bw > 0 ? r - bw : 0, fill); }
static void disc(float cx, float cy, float rad, u32 c, int a){
  for(int j = (int)(cy - rad - 1); j <= (int)(cy + rad + 1); j++) for(int i = (int)(cx - rad - 1); i <= (int)(cx + rad + 1); i++){
    float dx = i + 0.5f - cx, dy = j + 0.5f - cy, cov = rad + 0.5f - fsqrt(dx * dx + dy * dy); if(cov <= 0) continue; if(cov > 1) cov = 1; put(i, j, c, (int)(cov * a)); }
}
static void ring(float cx, float cy, float rad, float t, u32 c){
  for(int j = (int)(cy - rad - t); j <= (int)(cy + rad + t); j++) for(int i = (int)(cx - rad - t); i <= (int)(cx + rad + t); i++){
    float dx = i + 0.5f - cx, dy = j + 0.5f - cy, cov = t / 2 + 0.5f - fabs_(fsqrt(dx * dx + dy * dy) - rad); if(cov <= 0) continue; if(cov > 1) cov = 1; put(i, j, c, (int)(cov * 255)); }
}
/* a line with round ends, thickness t */
static void seg(float ax, float ay, float bx, float by, float t, u32 c){
  float vx = bx - ax, vy = by - ay, ll = vx * vx + vy * vy;
  for(int j = (int)(fmin_(ay, by) - t - 1); j <= (int)(fmax_(ay, by) + t + 1); j++) for(int i = (int)(fmin_(ax, bx) - t - 1); i <= (int)(fmax_(ax, bx) + t + 1); i++){
    float px_ = i + 0.5f - ax, py_ = j + 0.5f - ay, k = ll > 0 ? (px_ * vx + py_ * vy) / ll : 0; if(k < 0) k = 0; if(k > 1) k = 1;
    float dx = px_ - k * vx, dy = py_ - k * vy, cov = t / 2 + 0.5f - fsqrt(dx * dx + dy * dy); if(cov <= 0) continue; if(cov > 1) cov = 1; put(i, j, c, (int)(cov * 255)); }
}
static void shadow(float x, float y, float w, float h, float r){ for(int i = 10; i >= 1; i--) rra(x - i, y - i + 4, w + 2 * i, h + 2 * i, r + i, 0x0B1220, 5); }

/* ---- text (GDI into the buffer's DC) ---- */
static HANDLE f_reg, f_semi, f_small, f_badge, f_big; static int h_reg, h_semi, h_small, h_badge, h_big;
static HANDLE mkfont(int px_, int weight){ return API(gdi32, CreateFontA)(-px_, 0, 0, 0, weight, 0, 0, 0, 0, 0, 0, 5, 0, "Open Sans"); }
static int fheight(HANDLE f){ TEXTMETRICA tm; API(gdi32, SelectObject)(mdc, f); API(gdi32, GetTextMetricsA)(mdc, &tm); return tm.tmHeight; }
static int tw(HANDLE f, const char *s, int n){ SIZE z; if(n < 0) n = (int)strlen(s); if(!n) return 0; API(gdi32, SelectObject)(mdc, f); API(gdi32, GetTextExtentPoint32A)(mdc, s, n, &z); return z.cx; }
static int fh(HANDLE f){ return f == f_reg ? h_reg : f == f_semi ? h_semi : f == f_small ? h_small : f == f_badge ? h_badge : h_big; }
static void txt(int x, int y, HANDLE f, const char *s, int n, u32 c){ if(n < 0) n = (int)strlen(s); if(!n) return; API(gdi32, SelectObject)(mdc, f); API(gdi32, SetTextColor)(mdc, RGB(c >> 16 & 255, c >> 8 & 255, c & 255)); API(gdi32, TextOutA)(mdc, x, y, s, n); }
/* text vertically centred on cy, cut with "..." to fit maxw; returns the width drawn */
static int txtc(int x, int cy, int maxw, HANDLE f, const char *s, u32 c){
  int n = (int)strlen(s), w = tw(f, s, n), y = cy - fh(f) / 2;
  if(maxw > 0 && w > maxw){ char b[300]; int dots = tw(f, "...", 3); if(n > 290) n = u8_cut(s, 290); while(n > 0 && tw(f, s, n) + dots > maxw) n = u8_back(s, n); memcpy(b, s, n); memcpy(b + n, "...", 4); txt(x, y, f, b, -1, c); return tw(f, b, -1); }
  txt(x, y, f, s, n, c); return w;
}
static void txt_mid(int cx, int cy, int maxw, HANDLE f, const char *s, u32 c){ int w = tw(f, s, -1); if(w > maxw) w = maxw; txtc(cx - w / 2, cy, maxw, f, s, c); }

/* ---- the buffer ---- */
static void ensure_buf(int w, int h){
  if(w < 1) w = 1; if(h < 1) h = 1; if(px && w == BW && h == BH) return;
  struct { DWORD size; int w, h; unsigned short planes, bpp; DWORD comp, img; int xp, yp; DWORD used, imp; } bi = {40, w, -h, 1, 32, 0, 0, 0, 0, 0, 0};
  void *bits = 0; HANDLE b = API(gdi32, CreateDIBSection)(mdc, &bi, 0, &bits, 0, 0); if(!b || !bits) return;
  API(gdi32, SelectObject)(mdc, b); if(mbmp) API(gdi32, DeleteObject)(mbmp); mbmp = b; px = bits; BW = w; BH = h; noclip();
}
static void draw_init(int w, int h){
  mdc = API(gdi32, CreateCompatibleDC)(0); API(gdi32, SetBkMode)(mdc, 1); accent_load();
  f_reg = mkfont(14, 400); f_semi = mkfont(14, 600); f_small = mkfont(13, 400); f_badge = mkfont(10, 700); f_big = mkfont(18, 600);
  h_reg = fheight(f_reg); h_semi = fheight(f_semi); h_small = fheight(f_small); h_badge = fheight(f_badge); h_big = fheight(f_big);
  ensure_buf(w, h);
}
