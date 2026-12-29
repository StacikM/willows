/* Willows' own modal windows (included into wm.c after dialog2.inc): MessageBox and the Open / Save As window. They are ordinary
   dialog windows with a message loop, so everything else goes on while one is open, however long that is. */
struct box { struct dlgst d; };                                   /* d comes first: modal_of and dlg_is_msg look at it through w->ext */

static u64 box_new(u64 owner, const char *title, int cw, int ch, int proc, void *st){
  int idx = -1; for(int i = 0; i < MAXW; i++) if(!W[i].used){ idx = i; break; } if(idx < 0) return 0;
  struct wnd *w = &W[idx]; memset(w, 0, sizeof *w); w->used = 1; w->owner = cur->pid; w->tid = thread_cur_tid(); w->kind = K_DIALOG; w->proc = (u64)proc;
  w->style = WS_CAPTION | WS_VISIBLE; w->seq = ++g_seq; w->ext = st;
  while(get(owner) && (get(owner)->style & WS_CHILD)) owner = get(owner)->parent;
  if(get(owner) && get(owner)->owner == cur->pid) w->ownerw = owner;                     /* stays above the window it belongs to */
  w->w = cw + 2 * FRAME; w->h = ch + FRAME + TITLE_H + FRAME; w->x = ((int)gfx_w - w->w) / 2; w->y = ((int)gfx_h - TB_H - w->h) / 2;
  if(w->x < 0) w->x = 0; if(w->y < 0) w->y = 0;
  settext(w, title); ((struct box *)st)->d.modal = 1; w->visible = 1;
  u64 h = hof(w); Z[nz++] = h; raise_top(h); created = 1; dirty = 1; return h;
}
static struct wnd *box_get(u64 h, const void *st){ struct wnd *w = get(h); return w && w->ext == st ? w : 0; }     /* (the slot may belong to another window by now) */
static void box_end(struct box *b, i64 result){ if(!b->d.done){ b->d.result = result; b->d.done = 1; } }
static int box_key(u64 h, const u8 *msg);
static void box_run(u64 h, struct box *b){                          /* until box_end, or the program is asked to quit */
  while(!b->d.done && box_get(h, b)){
    u8 msg[48]; if(!w_GetMessageA(msg, 0, 0, 0)){ cur->quit = 1; break; }
    if(box_key(h, msg)) continue;
    w_TranslateMessage(msg); w_DispatchMessageA(msg);
  }
  if(box_get(h, b)) destroy(h);
}

/* ---- MessageBox ---- */
struct msgbox { struct dlgst d; const char *text; int icon, tw, nbtn; u8 id[3]; };
static const char *const mb_label[12] = {0, "OK", "Cancel", "Abort", "Retry", "Ignore", "Yes", "No", 0, 0, "Try again", "Continue"};   /* by IDOK, IDCANCEL, ... */
static const u8 mb_btns[7][3] = {{1}, {1, 2}, {3, 4, 5}, {6, 7, 2}, {6, 7}, {4, 2}, {2, 10, 11}};                                 /* by MB_OK, MB_OKCANCEL, ... */
/* breaks text into lines of at most w pixels; draws them if draw is set. Returns how many, and the widest in *widest */
static int mb_wrap(const struct font *f, const char *p, int w, int maxl, int draw, int x, int y, int *widest){
  int nl = 0, lh = ui_lineh(f);
  while(*p && nl < maxl){
    int n = 0, sp = 0;
    while(p[n] && p[n] != '\n'){ if(p[n] == ' ') sp = n; if(n && ui_width(f, p, n + 1) > w){ if(sp) n = sp; break; } n++; }
    int len = n; while(len > 0 && (p[len - 1] == ' ' || p[len - 1] == '\r')) len--;
    int lw = ui_width(f, p, len); if(widest && lw > *widest) *widest = lw;
    if(draw) ui_text(f, x, y + nl * lh, p, len, TXT_DARK);
    nl++; p += n; if(*p == ' ' || *p == '\n') p++;
  }
  return nl;
}
static int mb_maxlines(const struct font *f){ int n = ((int)gfx_h - TB_H - 160) / ui_lineh(f); return n < 1 ? 1 : n; }
static void mb_draw(struct wnd *w, int cx, int cy){
  struct msgbox *b = (struct msgbox *)w->ext; const struct font *f = ui(FS_REGULAR, 14); int x = cx + 24, y = cy + 22;
  if(b->icon){
    static const u32 col[5] = {0, 0xDC2626, 0x3B82F6, 0xF59E0B, 0x3B82F6}; static const char *const sign[5] = {"", "", "?", "!", "i"};
    gfx_round_rect(x, y, 32, 32, 16, col[b->icon]);
    if(b->icon == 1){ gfx_line_aa(x + 11, y + 11, x + 21, y + 21, 40, 0xFFFFFF); gfx_line_aa(x + 21, y + 11, x + 11, y + 21, 40, 0xFFFFFF); }
    else { const struct font *bf = ui(FS_BOLD, 20); ui_text(bf, x + 16 - ui_width(bf, sign[b->icon], 1) / 2, y + 16 - ui_lineh(bf) / 2, sign[b->icon], 1, 0xFFFFFF); }
    x += 48;
  }
  mb_wrap(f, b->text, b->tw, mb_maxlines(f), 1, x, y + (b->icon ? 6 : 0), 0);
}
static int mb_has(struct msgbox *b, int id){ for(int i = 0; i < b->nbtn; i++) if(b->id[i] == id) return 1; return 0; }
static i64 mb_proc(u64 h, u32 m, u64 wp, i64 lp){
  struct wnd *w = get(h); if(!w) return 0; struct msgbox *b = (struct msgbox *)w->ext;
  if(m == WM_CLOSE){ wp = 2; m = WM_COMMAND; }
  if(m == WM_COMMAND){                                              /* Esc and the close button are Cancel; with only OK they are OK; "Yes / No" has to be answered */
    int id = (int)(wp & 0xFFFF); if(id == 2 && !mb_has(b, 2) && b->nbtn == 1) id = b->id[0];
    if(mb_has(b, id)) box_end((struct box *)b, id);
    return 0;
  }
  return def_proc(h, m, wp, lp);
}
int wm_messagebox(u64 owner, const char *text, const char *caption, u32 type){
  if(cur == &procs[0]){ kdbg("  [wm] the kernel cannot wait for a message box: %s\n", text); return 0; }
  u32 k = type & 0xF; if(k > 6) k = 0;
  const struct font *f = ui(FS_REGULAR, 14); struct msgbox *b = heap_alloc_for(cur->pid, sizeof *b); if(!b) return 0; memset(b, 0, sizeof *b);
  while(b->nbtn < 3 && mb_btns[k][b->nbtn]){ b->id[b->nbtn] = mb_btns[k][b->nbtn]; b->nbtn++; }
  u32 ic = (type >> 4) & 0xF; b->icon = ic <= 4 ? (int)ic : 0; b->text = text;
  int wmax = (int)gfx_w - 160; if(wmax > 480) wmax = 480;
  int nl = mb_wrap(f, text, wmax, mb_maxlines(f), 0, 0, 0, &b->tw), left = b->icon ? 72 : 24, bw = 92, need = b->nbtn * (bw + 10) - 10 + 40;
  int cw = left + b->tw + 28, th = nl * ui_lineh(f); if(b->icon && th < 32) th = 32; if(cw < need) cw = need; if(cw < 260) cw = 260;
  int tw = ui_width(ui(FS_REGULAR, 13), caption, (int)strlen(caption)) + 110; if(tw > wmax) tw = wmax; if(cw < tw) cw = tw;      /* the title should fit too */
  b->tw = wmax; int ch = 22 + th + 24 + 32 + 18;
  u64 h = box_new(owner, caption, cw, ch, B_MSGBOX, b); if(!h){ heap_free(b); return 0; }
  u32 def = (type >> 8) & 0xF; if(def >= (u32)b->nbtn) def = 0; b->d.defid = b->id[def]; u64 fh = 0;
  for(int i = 0; i < b->nbtn; i++){
    u64 c = make_ctrl(h, CT_PUSH, mb_label[b->id[i]], WS_VISIBLE | WS_TABSTOP | (i == (int)def ? 1 : 0), cw - 20 - (b->nbtn - i) * (bw + 10) + 10, ch - 50, bw, 32, b->id[i]);
    if(i == (int)def) fh = c;
  }
  set_focus(fh ? fh : h);
  box_run(h, (struct box *)b);
  int r = b->d.done ? (int)b->d.result : mb_has(b, 2) ? 2 : 0; heap_free(b); return r;
}

/* ---- Open / Save As: browses the folders of the filesystem ---- */
#define FD_W 640
#define FD_H 446
#define FD_ROWS 10
#define FD_RH 28
#define FD_LIST 56                                                /* y of the first row */
struct filedlg { struct dlgst d; int fresh, saving, nlen,           /* fresh: the suggested name is selected, typing replaces it */
 sel, scroll, ne, up, gen, lastsel; u32 lastclick; char dir[FS_PATH], name[64]; struct ramfile *ents[2000]; };
static int fd_cmp(struct ramfile *a, struct ramfile *b){ if(a->isdir != b->isdir) return b->isdir - a->isdir; return stricmp(fs_leaf(a), fs_leaf(b)); }
static int fd_size(char *o, u64 v){ int kb = v >= 1024; if(kb) v /= 1024; char t[24]; int n = 0; do { t[n++] = (char)('0' + v % 10); v /= 10; } while(v); int k = 0; while(n) o[k++] = t[--n]; o[k++] = ' '; if(kb) o[k++] = 'K'; o[k++] = 'B'; o[k] = 0; return k; }
static int fd_nrows(struct filedlg *d){ return d->ne + (d->up ? 1 : 0); }
static struct ramfile *fd_at(struct filedlg *d, int row){ int i = row - (d->up ? 1 : 0); return i >= 0 && i < d->ne ? d->ents[i] : 0; }   /* 0: the ".." row */
/* Other programs go on while the window is open, and may delete a file whose entry we hold: the folder is read again whenever
   anything on the disk changed, before an entry is used. The selection stays on its file. */
static void fd_read(struct filedlg *d){
  if(d->gen == fs_gen) return;
  struct ramfile *was = d->sel >= 0 ? fd_at(d, d->sel) : 0; int wasup = d->sel == 0 && d->up;
  if(d->dir[0]){ char t[FS_PATH + 1]; ksnprintf(t, sizeof t, "/%s", d->dir); if(!fs_isdir(t)) d->dir[0] = 0; }      /* the folder itself was deleted */
  char adir[FS_PATH + 1];ksnprintf(adir, sizeof adir, "/%s", d->dir);                                          /* dir is canonical: list it from the root, not the program's current folder */
  int n = 0, max = (int)(sizeof d->ents / sizeof *d->ents);
  if(!d->dir[0] && !d->saving) for(int l = 'D'; l <= 'Z'; l++){ char t[4] = {(char)l, ':', 0}; struct ramfile *v = vol_drive(l) ? fs_find(t) : 0; if(v) d->ents[n++] = v; }      /* USB drives, next to C:'s folders (they can only be read) */
  n += fs_list(adir, d->ents + n, max - n); d->ne = n; d->up = d->dir[0] != 0; d->gen = fs_gen;
  for(int i = 1; i < n; i++){ int j = i; while(j > 0 && fd_cmp(d->ents[j - 1], d->ents[j]) > 0){ struct ramfile *t = d->ents[j]; d->ents[j] = d->ents[j - 1]; d->ents[j - 1] = t; j--; } }
  d->sel = wasup && d->up ? 0 : -1; if(was) for(int i = 0; i < d->ne; i++) if(d->ents[i] == was) d->sel = i + (d->up ? 1 : 0);
  if(d->scroll > fd_nrows(d) - FD_ROWS) d->scroll = fd_nrows(d) - FD_ROWS; if(d->scroll < 0) d->scroll = 0;
}
static void fd_goto(struct filedlg *d, int row){                    /* into the folder of that row, or up */
  struct ramfile *f = fd_at(d, row);
  if(f) cpy(d->dir, f->name, FS_PATH); else { int n = (int)strlen(d->dir); while(n > 0 && d->dir[n - 1] != '/') n--; if(n > 0) n--; d->dir[n] = 0; }
  d->sel = -1; d->scroll = 0; d->lastsel = -2; d->gen = fs_gen - 1; fd_read(d);
}
static void fd_pick(struct filedlg *d, int row){
  d->sel = row; d->fresh = 0; if(row < d->scroll) d->scroll = row; if(row >= d->scroll + FD_ROWS) d->scroll = row - FD_ROWS + 1;
  struct ramfile *f = fd_at(d, row); if(f && !f->isdir){ cpy(d->name, fs_leaf(f), 64); d->nlen = (int)strlen(d->name); }
}
static int fd_path(struct filedlg *d, char *out, int max){ int n = fs_winpath(d->dir, out, max); return n + ksnprintf(out + n, (u64)(max - n), "%s%s", n && out[n - 1] != '\\' ? "\\" : "", d->name); }
static void fd_accept(struct filedlg *d){
  if(!d->nlen) return; char full[340]; fd_path(d, full, sizeof full); struct ramfile *f = fs_find(full);
  if(f ? !f->isdir : d->saving) box_end((struct box *)d, 1);
}
static void fd_draw(struct wnd *w, int x, int y){
  struct filedlg *d = (struct filedlg *)w->ext; fd_read(d); int rows = fd_nrows(d);
  const struct font *tf = ui(FS_REGULAR, 13), *nf = ui(FS_REGULAR, 14), *sf = ui(FS_REGULAR, 12), *bf = ui(FS_BOLD, 12);
  char pth[FS_PATH + 3]; int pn = fs_winpath(d->dir, pth, sizeof pth);
  gfx_round_rect(x + 16, y + 12, FD_W - 32, 30, 6, 0xE9ECF0); ui_text(tf, x + 26, y + 18, pth, pn, TXT_DARK);
  gfx_round_rect(x + 16, y + FD_LIST - 4, FD_W - 32, FD_ROWS * FD_RH + 6, 6, 0xD8DCE2); gfx_round_rect(x + 17, y + FD_LIST - 3, FD_W - 34, FD_ROWS * FD_RH + 4, 5, 0xFFFFFF);
  for(int r = 0; r < FD_ROWS && r + d->scroll < rows; r++){
    int ry = y + FD_LIST + r * FD_RH; struct ramfile *f = fd_at(d, r + d->scroll);
    if(r + d->scroll == d->sel) gfx_round_rect(x + 22, ry, FD_W - 44, FD_RH - 2, 6, 0xDDE8FB);
    if(!f || f->isdir){ gfx_round_rect(x + 32, ry + 8, 20, 13, 3, 0xE9A33A); gfx_round_rect(x + 32, ry + 11, 20, 12, 3, 0xFFC857); }
    else { gfx_round_rect(x + 36, ry + 5, 14, 18, 3, 0xC9CED6); gfx_round_rect(x + 37, ry + 6, 12, 16, 2, 0xFAFAFB); }
    const char *nm = f ? fs_leaf(f) : ".."; ui_text(nf, x + 64, ry + (FD_RH - ui_lineh(nf)) / 2, nm, fit(nf, nm, (int)strlen(nm), FD_W - 210), TXT_DARK);
    if(f && !f->isdir){ char sz[24]; int k = fd_size(sz, f->size); ui_text(sf, x + FD_W - 130, ry + (FD_RH - ui_lineh(sf)) / 2, sz, k, TXT_MUTED); }
  }
  if(rows > FD_ROWS) draw_scroll_thumb(x + FD_W - 28, y + FD_LIST, FD_ROWS * FD_RH, rows, FD_ROWS, d->scroll);
  if(!rows) ui_text(nf, x + 36, y + FD_LIST + 8, "This folder is empty.", 21, 0x9CA3AF);
  ui_text(tf, x + 16, y + FD_H - 88, "File name:", 10, TXT_DARK);
  gfx_round_rect(x + 100, y + FD_H - 96 + 2, FD_W - 120, 30, 6, 0x9CA3AF); gfx_round_rect(x + 101, y + FD_H - 95 + 2, FD_W - 122, 28, 5, 0xFFFFFF);
  if(d->fresh) gfx_rect(x + 109, y + FD_H - 88, ui_width(nf, d->name, d->nlen) + 2, 19, 0xBFD7FF);
  ui_text(nf, x + 110, y + FD_H - 88, d->name, d->nlen, TXT_DARK); gfx_rect(x + 110 + ui_width(nf, d->name, d->nlen), y + FD_H - 88, 1, 18, ACCENT);
  int by = y + FD_H - 48; const char *go = d->saving ? "Save" : "Open"; int gn = (int)strlen(go);
  gfx_round_rect(x + FD_W - 232, by, 100, 34, 7, ACCENT); ui_text(bf, x + FD_W - 182 - ui_width(bf, go, gn) / 2, by + 8, go, gn, 0xFFFFFF);
  gfx_round_rect(x + FD_W - 120, by, 100, 34, 7, 0xD1D5DB); ui_text(bf, x + FD_W - 70 - ui_width(bf, "Cancel", 6) / 2, by + 8, "Cancel", 6, TXT_DARK);
}
static i64 fd_proc(u64 h, u32 m, u64 wp, i64 lp){
  struct wnd *w = get(h); if(!w) return 0; struct filedlg *d = (struct filedlg *)w->ext; fd_read(d); int rows = fd_nrows(d);
  switch(m){
    case WM_CLOSE: box_end((struct box *)d, 0); return 0;
    case WM_MOUSEWHEEL: { int top = d->scroll - (int)(short)((wp >> 16) & 0xFFFF) / 120 * 3; if(top > rows - FD_ROWS) top = rows - FD_ROWS; if(top < 0) top = 0; d->scroll = top; dirty = 1; return 0; }
    case WM_KEYDOWN:
      dirty = 1;
      if(wp == 0x1B) box_end((struct box *)d, 0);
      else if(wp == 0x0D){ struct ramfile *f = d->sel >= 0 ? fd_at(d, d->sel) : 0; if(d->sel >= 0 && (!f || f->isdir)) fd_goto(d, d->sel); else fd_accept(d); }
      else if(wp == 0x26 && rows) fd_pick(d, d->sel <= 0 ? 0 : d->sel - 1);
      else if(wp == 0x28 && rows) fd_pick(d, d->sel + 1 < rows ? d->sel + 1 : rows - 1);
      return 0;
    case WM_CHAR:
      if(d->fresh && (wp == 8 || (wp >= 32 && wp < 127))){ d->fresh = 0; d->nlen = 0; d->name[0] = 0; dirty = 1; }
      if(wp == 8){ if(d->nlen) d->name[--d->nlen] = 0; dirty = 1; }
      else if(wp >= 32 && wp < 127 && d->nlen < 62){ d->name[d->nlen++] = (char)wp; d->name[d->nlen] = 0; d->sel = -1; dirty = 1; }
      return 0;
    case WM_LBUTTONUP: {
      int x = (short)(lp & 0xFFFF), y = (short)((lp >> 16) & 0xFFFF), by = FD_H - 48; dirty = 1;
      if(y >= by && y < by + 34){ if(x >= FD_W - 232 && x < FD_W - 132) fd_accept(d); else if(x >= FD_W - 120 && x < FD_W - 20) box_end((struct box *)d, 0); }
      else if(x >= 22 && x < FD_W - 22 && y >= FD_LIST && y < FD_LIST + FD_ROWS * FD_RH){
        int row = (y - FD_LIST) / FD_RH + d->scroll; if(row >= rows) return 0;
        int twice = row == d->lastsel && (u32)(ticks - d->lastclick) < 500; fd_pick(d, row); d->lastsel = row; d->lastclick = ticks;
        if(twice){ struct ramfile *f = fd_at(d, row); if(!f || f->isdir) fd_goto(d, row); else fd_accept(d); }
      }
      return 0; }
  }
  return def_proc(h, m, wp, lp);
}
static i32 file_dialog(u8 *ofn, int saving){
  if(!gfx_ok) return 0;
  char *out = *(char **)(ofn + 48); u32 maxn = *(u32 *)(ofn + 56); const char *title = *(const char **)(ofn + 88), *idir = *(const char **)(ofn + 80);
  struct filedlg *d = heap_alloc_for(cur->pid, sizeof *d); if(!d) return 0; memset(d, 0, sizeof *d); d->saving = saving; d->sel = -1; d->lastsel = -2; d->gen = fs_gen - 1;
  if(idir && idir[0] && fs_isdir(idir)) fs_canon(idir, d->dir, sizeof d->dir); else fs_canon(".", d->dir, sizeof d->dir);    /* lpstrInitialDir (e.g. Downloads for a download), else the current folder */
  if(!d->dir[0] && !(idir && idir[0])) cpy(d->dir, "Documents", 128);
  if(out && out[0]){ const char *b = out; for(const char *q = out; *q; q++) if(*q == '\\' || *q == '/') b = q + 1; cpy(d->name, b, 64); d->nlen = (int)strlen(d->name); d->fresh = d->nlen > 0; }
  u64 h = box_new(*(u64 *)(ofn + 8), title ? title : saving ? "Save As" : "Open", FD_W, FD_H, B_FILEDLG, d); if(!h){ heap_free(d); return 0; }
  set_focus(h); box_run(h, (struct box *)d);
  int ok = d->d.done && d->d.result == 1;
  if(ok){ char full[340]; int n = fd_path(d, full, sizeof full); if(out && maxn > (u32)n) memcpy(out, full, (u64)n + 1); else ok = 0; }
  heap_free(d); return ok;
}
static i32 WINAPI cd_GetOpenFileNameA(u8 *ofn){ return file_dialog(ofn, 0); }
static i32 WINAPI cd_GetSaveFileNameA(u8 *ofn){ return file_dialog(ofn, 1); }

/* ---- shared ---- */
static void box_draw(struct wnd *w, int cx, int cy){ if(w->proc == B_MSGBOX) mb_draw(w, cx, cy); else fd_draw(w, cx, cy); }
static i64 box_proc(int id, u64 h, u32 m, u64 wp, i64 lp){ return id == B_MSGBOX ? mb_proc(h, m, wp, lp) : fd_proc(h, m, wp, lp); }
/* keys of a message box: Tab, Enter and Esc as in any dialog, the arrows, and a button's first letter (Y, N, ...) */
static int box_key(u64 h, const u8 *msg){
  struct wnd *w = get(h); if(!w || w->proc != B_MSGBOX) return 0;
  struct wnd *t = get(*(const u64 *)msg); if(!t || (t != w && t->parent != h)) return 0;
  if(*(const u32 *)(msg + 8) == WM_KEYDOWN){
    struct msgbox *b = (struct msgbox *)w->ext; u64 vk = *(const u64 *)(msg + 16);
    if(vk >= 0x25 && vk <= 0x28){ struct wnd *n = dlg_next_tab(h, t->kind == K_CTRL ? t : 0, vk <= 0x26 ? -1 : 1); if(n) set_focus(hof(n)); return 1; }
    for(int i = 0; i < b->nbtn; i++) if(vk == (u64)(u8)mb_label[b->id[i]][0]){ post(h, WM_COMMAND, b->id[i], 0); return 1; }
  }
  return dlg_is_msg(h, msg);
}
