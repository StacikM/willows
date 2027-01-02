/* Willows' own modal windows (included into wm.c after dialog2.inc): MessageBox and the Open / Save As window. They are ordinary
   dialog windows with a message loop, so everything else goes on while one is open, however long that is. */
struct box { struct dlgst d; };                                   /* d comes first: modal_of and dlg_is_msg look at it through w->ext */

static u64 box_new(u64 owner, const char *title, int cw, int ch, int proc, void *st){
  int idx = -1; for(int i = 0; i < MAXW; i++) if(!W[i].used){ idx = i; break; } if(idx < 0) return 0;
  struct wnd *w = &W[idx]; memset(w, 0, sizeof *w); w->used = 1; w->owner = cur->pid; w->tid = thread_cur_tid(); w->kind = K_DIALOG; w->proc = (u64)proc;
  w->style = WS_CAPTION | WS_VISIBLE; w->seq = ++g_seq; w->ext = st;
  while(get(owner) && (get(owner)->style & WS_CHILD)) owner = get(owner)->parent;
  if(get(owner) && get(owner)->owner == cur->pid) w->ownerw = owner;                     /* stays above the window it belongs to */
  w->w = cw + 2 * FRAME; w->h = ch + FRAME + TITLE_H + FRAME; struct area a = work_area(); w->x = a.x + (a.w - w->w) / 2; w->y = a.y + (a.h - w->h) / 2;
  if(w->x < a.x) w->x = a.x; if(w->y < a.y) w->y = a.y;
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
static const char *const mb_label[12] = /* lang: buttons */ {0, "OK", "Cancel", "Abort", "Retry", "Ignore", "Yes", "No", 0, 0, "Try again", "Continue"};   /* lang: end */ /* by IDOK, IDCANCEL, ... */
static const u8 mb_btns[7][3] = {{1}, {1, 2}, {3, 4, 5}, {6, 7, 2}, {6, 7}, {4, 2}, {2, 10, 11}};                                 /* by MB_OK, MB_OKCANCEL, ... */
/* breaks text into lines of at most w pixels; draws them if draw is set. Returns how many, and the widest in *widest */
static int mb_wrap(const struct font *f, const char *p, int w, int maxl, int draw, int x, int y, int *widest){
  int nl = 0, lh = ui_lineh(f);
  while(*p && nl < maxl){
    int n = 0, sp = 0;
    while(p[n] && p[n] != '\n'){ if(p[n] == ' ') sp = n; int nx = u8fwd(p, n); if(n && ui_width(f, p, nx) > w){ if(sp) n = sp; break; } n = nx; }
    int len = n; while(len > 0 && (p[len - 1] == ' ' || p[len - 1] == '\r')) len--;
    int lw = ui_width(f, p, len); if(widest && lw > *widest) *widest = lw;
    if(draw) ui_text(f, x, y + nl * lh, p, len, TXT_DARK);
    nl++; p += n; if(*p == ' ' || *p == '\n') p++;
  }
  return nl;
}
static int mb_maxlines(const struct font *f){ int n = (work_area().h - 160) / ui_lineh(f); return n < 1 ? 1 : n; }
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
  int nl = mb_wrap(f, text, wmax, mb_maxlines(f), 0, 0, 0, &b->tw), left = b->icon ? 72 : 24, bw = ui_lang ? 112 : 92, need = b->nbtn * (bw + 10) - 10 + 40;
  int cw = left + b->tw + 28, th = nl * ui_lineh(f); if(b->icon && th < 32) th = 32; if(cw < need) cw = need; if(cw < 260) cw = 260;
  int tw = ui_width(ui(FS_REGULAR, 13), caption, (int)strlen(caption)) + 110; if(tw > wmax) tw = wmax; if(cw < tw) cw = tw;      /* the title should fit too */
  b->tw = wmax; int ch = 22 + th + 24 + 32 + 18;
  u64 h = box_new(owner, caption, cw, ch, B_MSGBOX, b); if(!h){ heap_free(b); return 0; }
  u32 def = (type >> 8) & 0xF; if(def >= (u32)b->nbtn) def = 0; b->d.defid = b->id[def]; u64 fh = 0;
  for(int i = 0; i < b->nbtn; i++){
    u64 c = make_ctrl(h, CT_PUSH, tr(mb_label[b->id[i]]), WS_VISIBLE | WS_TABSTOP | (i == (int)def ? 1 : 0), cw - 20 - (b->nbtn - i) * (bw + 10) + 10, ch - 50, bw, 32, b->id[i]);
    if(i == (int)def) fh = c;
  }
  set_focus(fh ? fh : h);
  box_run(h, (struct box *)b);
  int r = b->d.done ? (int)b->d.result : mb_has(b, 2) ? 2 : 0; heap_free(b); return r;
}

/* ---- Open / Save As / choose a folder: places and USB drives on the left, the folders of the filesystem on the right ---- */
#define FD_SB 170                                                 /* the sidebar; the right part's coordinates start behind it */
#define FD_W 610
#define FD_H 446
#define FD_PH 32                                                  /* height of a place */
#define FD_ROWS 10
#define FD_RH 28
#define FD_LIST 56                                                /* y of the first row */
struct filedlg { struct dlgst d; int fresh, saving, folder, nlen,   /* fresh: the suggested name is selected, typing replaces it; folder: a folder is asked for, not a file */
 sel, scroll, ne, up, gen, lastsel; u32 lastclick; char dir[FS_PATH], name[256]; struct ramfile *ents[2000]; };
static const char *const fd_place[4] = /* lang: places */ {"Desktop", "Documents", "Downloads", ""};      /* lang: end */
/* what stands in the sidebar's row i: the folder (canonical), and its label; 0: no such row. When saving, only the USB drives that can be written */
static int fd_side(struct filedlg *d, int i, char *dir, char *label, int max){
  if(i < 4){ cpy(dir, fd_place[i], FS_PATH); ksnprintf(label, (u64)max, "%s", tr(i == 3 ? "This PC (C:)" : fd_place[i])); return 1; }
  for(int l = 'D', k = 4; l <= 'Z'; l++){ const struct vol_drive *v = vol_drive(l); if(!v || (d->saving && !vol_writable(v->id)) || k++ != i) continue;
    dir[0] = (char)l; dir[1] = ':'; dir[2] = 0; ksnprintf(label, (u64)max, "%s (%c:)", v->label[0] ? v->label : tr("USB drive"), l); return 2; }
  return 0;
}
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
  int n = fs_list(adir, d->ents, (int)(sizeof d->ents / sizeof *d->ents));
  if(d->folder){ int k = 0; for(int i = 0; i < n; i++) if(d->ents[i]->isdir) d->ents[k++] = d->ents[i]; n = k; }
  d->ne = n; d->up = d->dir[0] && !(d->dir[1] == ':' && !d->dir[2]); d->gen = fs_gen;                       /* (nothing is above C:\ and D:\) */
  for(int i = 1; i < n; i++){ int j = i; while(j > 0 && fd_cmp(d->ents[j - 1], d->ents[j]) > 0){ struct ramfile *t = d->ents[j]; d->ents[j] = d->ents[j - 1]; d->ents[j - 1] = t; j--; } }
  d->sel = wasup && d->up ? 0 : -1; if(was) for(int i = 0; i < d->ne; i++) if(d->ents[i] == was) d->sel = i + (d->up ? 1 : 0);
  if(d->scroll > fd_nrows(d) - FD_ROWS) d->scroll = fd_nrows(d) - FD_ROWS; if(d->scroll < 0) d->scroll = 0;
}
static void fd_fresh_dir(struct filedlg *d){ d->sel = -1; d->scroll = 0; d->lastsel = -2; d->gen = fs_gen - 1; fd_read(d); }
static void fd_goto(struct filedlg *d, int row){                    /* into the folder of that row, or up */
  struct ramfile *f = fd_at(d, row);
  if(f) cpy(d->dir, f->name, FS_PATH); else { int n = (int)strlen(d->dir); while(n > 0 && d->dir[n - 1] != '/') n--; if(n > 0) n--; d->dir[n] = 0; }
  fd_fresh_dir(d);
}
static void fd_pick(struct filedlg *d, int row){
  d->sel = row; d->fresh = 0; if(row < d->scroll) d->scroll = row; if(row >= d->scroll + FD_ROWS) d->scroll = row - FD_ROWS + 1;
  struct ramfile *f = fd_at(d, row); if(f && !f->isdir){ cpy(d->name, fs_leaf(f), sizeof d->name); d->nlen = (int)strlen(d->name); }
}
static int fd_path(struct filedlg *d, char *out, int max){
  if(d->folder){ struct ramfile *f = d->sel >= 0 ? fd_at(d, d->sel) : 0; return fs_winpath(f ? f->name : d->dir, out, max); }      /* the folder that is selected, else the one that is open */
  int n = fs_winpath(d->dir, out, max); return n + ksnprintf(out + n, (u64)(max - n), "%s%s", n && out[n - 1] != '\\' ? "\\" : "", d->name); }
static void fd_accept(struct filedlg *d){
  if(d->folder){ box_end((struct box *)d, 1); return; }
  if(!d->nlen) return; char full[FS_PATH + 270]; fd_path(d, full, sizeof full); struct ramfile *f = fs_find(full);
  if(f ? !f->isdir : d->saving) box_end((struct box *)d, 1);
}
static void fd_draw(struct wnd *w, int x, int y){
  struct filedlg *d = (struct filedlg *)w->ext; fd_read(d); int rows = fd_nrows(d);
  const struct font *tf = ui(FS_REGULAR, 13), *nf = ui(FS_REGULAR, 14), *sf = ui(FS_REGULAR, 12), *bf = ui(FS_BOLD, 12);
  char pth[FS_PATH + 3], pd[FS_PATH], lab[64]; int k;
  for(int i = 0; FD_LIST + (i + 1) * FD_PH < FD_H && (k = fd_side(d, i, pd, lab, sizeof lab)); i++){ int py = y + 12 + i * FD_PH + (i > 2 ? 10 : 0), ic = py + 6;
    int on = k == 2 ? d->dir[0] == pd[0] && d->dir[1] == ':' : !stricmp(d->dir, pd);
    if(on) gfx_round_rect(x + 12, py, FD_SB - 14, FD_PH - 2, 6, 0xDDE8FB);
    if(k == 2){ gfx_round_rect(x + 28, ic, 8, 7, 1, 0x9AA3B2); gfx_round_rect(x + 25, ic + 6, 14, 13, 3, ACCENT); }
    else if(i == 3){ gfx_round_rect(x + 22, ic + 3, 20, 13, 3, 0x6B7280); gfx_round_rect(x + 36, ic + 11, 3, 3, 1, 0x4ADE80); }
    else { gfx_round_rect(x + 22, ic + 2, 20, 13, 3, 0xE9A33A); gfx_round_rect(x + 22, ic + 5, 20, 12, 3, 0xFFC857); }
    ui_text(tf, x + 50, py + (FD_PH - 2 - ui_lineh(tf)) / 2, lab, fit(tf, lab, (int)strlen(lab), FD_SB - 56), TXT_DARK); }
  x += FD_SB; int pn = fs_winpath(d->dir, pth, sizeof pth);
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
  if(!rows){ const char *e = tr(d->folder ? "There are no folders in here." : "This folder is empty."); ui_text(nf, x + 36, y + FD_LIST + 8, e, (int)strlen(e), 0x9CA3AF); }
  char full[FS_PATH + 3]; const char *nm = d->name; int nn = d->nlen; if(d->folder){ nn = fd_path(d, full, sizeof full); nm = full; }
  while(nn > 1 && ui_width(nf, nm, nn) > FD_W - 142){ int k2 = u8fwd(nm, 0); nm += k2; nn -= k2; }    /* a long name: its end */
  const char *fl = tr(d->folder ? "Folder:" : "File name:"); ui_text(tf, x + 16, y + FD_H - 88, fl, (int)strlen(fl), TXT_DARK);
  if(!d->folder){ gfx_round_rect(x + 100, y + FD_H - 96 + 2, FD_W - 120, 30, 6, 0x9CA3AF); gfx_round_rect(x + 101, y + FD_H - 95 + 2, FD_W - 122, 28, 5, 0xFFFFFF); }
  if(d->fresh) gfx_rect(x + 109, y + FD_H - 88, ui_width(nf, nm, nn) + 2, 19, 0xBFD7FF);
  ui_text(nf, x + 110, y + FD_H - 88, nm, nn, TXT_DARK); if(!d->folder) gfx_rect(x + 110 + ui_width(nf, nm, nn), y + FD_H - 88, 1, 18, ACCENT);
  int by = y + FD_H - 48; const char *go = tr(d->saving ? "Save" : d->folder ? "Choose" : "Open"), *no = tr("Cancel"); int gn = (int)strlen(go), cn = (int)strlen(no);
  gfx_round_rect(x + FD_W - 232, by, 100, 34, 7, ACCENT); ui_text(bf, x + FD_W - 182 - ui_width(bf, go, gn) / 2, by + 8, go, gn, 0xFFFFFF);
  gfx_round_rect(x + FD_W - 120, by, 100, 34, 7, 0xD1D5DB); ui_text(bf, x + FD_W - 70 - ui_width(bf, no, cn) / 2, by + 8, no, cn, TXT_DARK);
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
      if(d->folder) return 0;
      if(d->fresh && (wp == 8 || (wp >= 32 && wp != 127))){ d->fresh = 0; d->nlen = 0; d->name[0] = 0; dirty = 1; }
      if(wp == 8){ d->nlen = u8back(d->name, d->nlen); d->name[d->nlen] = 0; dirty = 1; }
      else if(wp >= 32 && wp != 127 && d->nlen < (int)sizeof d->name - 5){ d->nlen += u8put(d->name + d->nlen, (u32)wp); d->name[d->nlen] = 0; d->sel = -1; dirty = 1; }
      return 0;
    case WM_LBUTTONUP: {
      int x = (short)(lp & 0xFFFF), y = (short)((lp >> 16) & 0xFFFF), by = FD_H - 48; dirty = 1;
      if(x < FD_SB){ int i = y - 12 >= 3 * FD_PH + 10 ? (y - 22) / FD_PH : y >= 12 && y < 12 + 3 * FD_PH ? (y - 12) / FD_PH : -1; char pd[FS_PATH], lab[64];
        if(i >= 0 && FD_LIST + (i + 1) * FD_PH < FD_H && fd_side(d, i, pd, lab, sizeof lab)){ cpy(d->dir, pd, FS_PATH); fd_fresh_dir(d); } return 0; }
      x -= FD_SB;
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
  if(!gfx_ok || *(u32 *)ofn < 136) return 0;                            /* (a 32-bit program's structure is smaller and laid out differently: not done yet) */
  char *out = *(char **)(ofn + 48); u32 maxn = *(u32 *)(ofn + 56); const char *title = *(const char **)(ofn + 88), *idir = *(const char **)(ofn + 80);
  struct filedlg *d = heap_alloc_for(cur->pid, sizeof *d); if(!d) return 0; memset(d, 0, sizeof *d); d->saving = saving; d->folder = *(u32 *)(ofn + 144) == OFN_FOLDER; d->sel = -1; d->lastsel = -2; d->gen = fs_gen - 1;
  if(idir && idir[0] && fs_isdir(idir)) fs_canon(idir, d->dir, sizeof d->dir); else fs_canon(".", d->dir, sizeof d->dir);    /* lpstrInitialDir (e.g. Downloads for a download), else the current folder */
  if(!d->dir[0] && !(idir && idir[0])) cpy(d->dir, "Documents", 128);
  if(out && out[0]){ const char *b = out; for(const char *q = out; *q; q++) if(*q == '\\' || *q == '/') b = q + 1; cpy(d->name, b, sizeof d->name); d->nlen = (int)strlen(d->name); d->fresh = d->nlen > 0; }
  u64 h = box_new(*(u64 *)(ofn + 8), title ? title : tr(saving ? "Save As" : d->folder ? "Choose a folder" : "Open"), FD_SB + FD_W, FD_H, B_FILEDLG, d); if(!h){ heap_free(d); return 0; }
  set_focus(h); box_run(h, (struct box *)d);
  int ok = d->d.done && d->d.result == 1;
  if(ok){ char full[FS_PATH + 270]; int n = fd_path(d, full, sizeof full); if(out && maxn > (u32)n) memcpy(out, full, (u64)n + 1); else ok = 0; }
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
    for(int i = 0; i < b->nbtn; i++){ const char *lb = tr(mb_label[b->id[i]]); if(vk != (u64)key_of_letter(u8next(&lb))) continue; post(h, WM_COMMAND, b->id[i], 0); return 1; }
  }
  return dlg_is_msg(h, msg);
}
