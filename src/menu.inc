/* Included into wm.c. Menu bars of windows, menus from resources, keyboard shortcuts (accelerators), and the small functions of user32 and
   gdi32 that classic programs use: rectangles, window properties, brushes and pens from structures. Popup menus: TrackPopupMenu in gdi.inc. */
#define MB_X 4                                                           /* where the bar's first item begins */
#define MB_PAD 8

/* ---- the menu bar ---- */
static int mb_width(const struct menu_item *it){ char t[MENU_TEXT]; int n = strip_amp(it->text, t, sizeof t); return ui_width(ui(FS_REGULAR, 13), t, n) + 2 * MB_PAD; }
static int menubar_at(struct wnd *w, int mx){                                 /* the item at this place on the screen, or -1 */
  struct menu *m = w ? menu_get(w->menu) : 0; int x = w ? w->x + FRAME + MB_X : 0; if(!m) return -1;
  for(int i = 0; i < m->n; i++){ int wd = mb_width(&m->it[i]); if(mx >= x && mx < x + wd) return i; x += wd; } return -1;
}
static void menubar_draw(struct wnd *w, int ox, int oy){
  const struct menu *m = menu_get(w->menu); const struct font *f = ui(FS_REGULAR, 13); gfx_rect(ox, oy, w->w - 2 * FRAME, MENU_H, 0xFFFFFF); if(!m) return;
  int x = ox + MB_X, end = ox + w->w - 2 * FRAME;
  for(int i = 0; i < m->n; i++){ char t[MENU_TEXT]; int n = strip_amp(m->it[i].text, t, sizeof t), wd = mb_width(&m->it[i]); if(x + wd > end) break;
    int open = w->menu_hot == i + 1, hov = hover_win == hof(w) && hover_part == 16 + i; if(open || hov) gfx_round_rect(x, oy + 1, wd, MENU_H - 2, 4, open ? 0xDCE3EE : 0xEEF1F6);
    ui_text(f, x + MB_PAD, oy + (MENU_H - ui_lineh(f)) / 2, t, n, m->it[i].flags & (MF_GRAYED | MF_DISABLED) ? 0x9CA3AF : TXT_DARK); x += wd; }
}
static void menu_close(void){ u64 p = g_menu_win; if(get(p)){ g_menu_done = 1; destroy(p); } }
/* while one of the bar's menus is open: left and right go to its neighbour, and so does the pointer when it moves over another item */
static int bar_step(int d){
  struct wnd *w = get(bar_win); struct menu *m = w ? menu_get(w->menu) : 0; if(!m || !w->menu_hot || !m->n) return 0;
  bar_next = (w->menu_hot - 1 + d + m->n) % m->n; g_menu_done = 1; return 1;
}
static void menubar_hover(struct wnd *w, int i){ if(i >= 0 && w->menu_hot && bar_win == hof(w) && i + 1 != w->menu_hot && get(g_menu_win)){ bar_next = i; menu_close(); } }
/* open the bar's menu number i and stay until one is chosen or closed (in the thread of the window: DefWindowProc, WM_SYSCOMMAND) */
static void menubar_open(struct wnd *w, int i){
  u64 h = hof(w), focus = g_focus; struct menu *m = menu_get(w->menu); if(!m || i < 0 || i >= m->n) return;
  bar_win = h; send(h, 0x211, 0, 0); send(h, 0x116, w->menu, 0);                     /* WM_ENTERMENULOOP, WM_INITMENU: programs set check marks now */
  while(get(h) && (m = menu_get(w->menu)) && i >= 0 && i < m->n){
    struct menu_item it = m->it[i]; if(it.flags & (MF_GRAYED | MF_DISABLED)) break;
    if(!(it.flags & MF_POPUP)){ if(it.id) post(h, WM_COMMAND, (u64)(u32)it.id, 0); break; }
    int x = w->x + FRAME + MB_X; for(int k = 0; k < i; k++) x += mb_width(&m->it[k]);
    w->menu_hot = i + 1; bar_next = -1; dirty = 1; w_TrackPopupMenu(it.id, 0, x, w->y + FRAME + TITLE_H + MENU_H, 0, h, 0);
    if(!get(h)) return; w->menu_hot = 0; dirty = 1; i = bar_next; bar_next = -1;
  }
  if(!get(h)) return; if(bar_win == h) bar_win = 0;
  if(get(focus) && g_focus != focus && (g_focus == h || !g_focus)) set_focus(focus); send(h, 0x212, 0, 0);                   /* WM_EXITMENULOOP */
}
static int menu_syskey(struct wnd *w, u32 ch){                                  /* Alt and a letter (0 or a space: the first menu) */
  struct menu *m = menu_get(w->menu); if(!m || !menu_h(w)) return 0; int k = key_of_letter(ch);
  for(int i = 0; i < m->n; i++) if(menu_letter(m->it[i].text) == k){ menubar_open(w, i); return 1; } return 0;
}
static u64 WINAPI w_GetMenu(u64 h){ struct wnd *w = get(h); return !w ? 0 : w->style & WS_CHILD ? w->id : w->menu; }
static i32 WINAPI w_SetMenu(u64 h, u64 menu){
  struct wnd *w = get(h); if(!w || (w->style & WS_CHILD) || (menu && !menu_get(menu))){ win32_set_last_error(w ? 1401 : 1400); return 0; }
  int was = menu_h(w); w->menu = menu; dirty = 1; if(was != menu_h(w)){ if(w->sized) pos_changed(w, 2 | 4); invalidate(w); } return 1;    /* the client area changed: WM_SIZE */
}
static i32 WINAPI w_DrawMenuBar(u64 h){ dirty = 1; return get(h) != 0; }
static i32 WINAPI w_GetMenuItemRect(u64 h, u64 menu, u32 i, i32 *r){
  struct wnd *w = get(h); struct menu *m = menu_get(menu); if(!m || i >= (u32)m->n) return 0;
  if(w && w->menu == menu && menu_h(w)){ r[0] = w->x + FRAME + MB_X; for(u32 k = 0; k < i; k++) r[0] += mb_width(&m->it[k]); r[2] = r[0] + mb_width(&m->it[i]); r[1] = w->y + FRAME + TITLE_H; r[3] = r[1] + MENU_H; return 1; }
  struct wnd *p = get(g_menu_win); if(!p || &menus[p->check] != m) return 0; r[0] = p->x; r[2] = p->x + p->w; r[1] = p->y + 2 + (i32)i * row_h(); r[3] = r[1] + row_h(); return 1;
}
static i32 WINAPI w_AdjustWindowRectEx(i32 *r, u32 style, i32 menu, u32 ex){ (void)ex;
  if(!r) return 0; if(!(style & WS_CHILD) && (style & WS_CAPTION) == WS_CAPTION){ r[0] -= FRAME; r[1] -= FRAME + TITLE_H + (menu ? MENU_H : 0); r[2] += FRAME; r[3] += FRAME; } return 1; }
static i32 WINAPI w_AdjustWindowRect(i32 *r, u32 style, i32 menu){ return w_AdjustWindowRectEx(r, style, menu, 0); }
static i32 WINAPI w_AdjustWindowRectExForDpi(i32 *r, u32 style, i32 menu, u32 ex, u32 dpi){ (void)dpi; return w_AdjustWindowRectEx(r, style, menu, ex); }

/* ---- menus from resources ---- */
struct mres { const u8 *p, *e; };
static u32 mr_get(struct mres *r, int n){ u32 v = 0; if(r->p + n > r->e){ r->p = r->e; return 0; } memcpy(&v, r->p, (u64)n); r->p += n; return v; }
static void mr_text(struct mres *r, char *out, int max){ int k = 0; while(r->p < r->e){ u32 c = mr_get(r, 2); if(!c) break; char t[4]; int l = u8put(t, c); if(k + l < max) for(int j = 0; j < l; j++) out[k++] = t[j]; } out[k] = 0; }
static void mr_menu(struct mres *r, u64 h, int ex, const u8 *base, int depth){
  for(u32 end = 0; !end && r->p < r->e; ){
    char t[MENU_TEXT]; u32 fl, id = 0, sub, type = 0;
    if(ex){ type = mr_get(r, 4); fl = mr_get(r, 4) & (MF_GRAYED | MF_DISABLED | MF_CHECKED); id = mr_get(r, 4); u32 b = mr_get(r, 2); sub = b & 1; end = b & 0x80; mr_text(r, t, sizeof t); while((r->p - base) & 3 && r->p < r->e) r->p++;
      if(sub) mr_get(r, 4); if(type & MF_SEPARATOR) fl |= MF_SEPARATOR; }                                       /* (the help number of the submenu) */
    else { fl = mr_get(r, 2); sub = fl & MF_POPUP; end = fl & 0x80; if(!sub) id = mr_get(r, 2); mr_text(r, t, sizeof t); fl &= MF_GRAYED | MF_DISABLED | MF_CHECKED | MF_SEPARATOR; if(!sub && !id && !t[0]) fl |= MF_SEPARATOR; }
    if(sub){ if(depth > 6) return; u64 s = w_CreateMenu(); if(!s) return; mr_menu(r, s, ex, base, depth + 1); menu_insert(h, -1, fl | MF_POPUP, s, t); struct menu *m = menu_get(h); if(m && m->n) m->it[m->n - 1].wid = id; }
    else menu_insert(h, -1, fl, id, t);
  }
}
static u64 menu_from(const u8 *p, u32 n){
  struct mres r = {p, p + n}; u32 ver = mr_get(&r, 2), off = mr_get(&r, 2); if(ver > 1 || off > n) return 0; r.p = p + 4 + off; u64 h = w_CreateMenu(); if(h) mr_menu(&r, h, ver == 1, p, 0); return h;
}
static u64 menu_res(u64 inst, u64 name){ u32 n; const u8 *p = res_find(inst ? inst : cur->imagebase, name, 4, &n); if(!p){ win32_set_last_error(1814); return 0; } return menu_from(p, n); }
static u64 load_menu(u64 inst, const char *name){ u16 b[96]; return menu_res(inst, name_arg_a(name, b, 96)); }
static u64 WINAPI w_LoadMenuA(u64 inst, const char *name){ return load_menu(inst, name); }
static u64 WINAPI w_LoadMenuW(u64 inst, const u16 *name){ return menu_res(inst, (u64)name); }
static u64 WINAPI w_LoadMenuIndirectA(const u8 *p){ return p ? menu_from(p, 0x10000) : 0; }

/* ---- items: MENUITEMINFO is { size, mask 4, type 8, state 12, id 16, submenu 24, two check bitmaps, data 48, text 56, length 64, bitmap 72 } ---- */
static void mi_apply(struct menu_item *it, const u8 *mi, int wide){
  u32 mask = *(const u32 *)(mi + 4), type = *(const u32 *)(mi + 8), st = *(const u32 *)(mi + 12); u64 text = *(const u64 *)(mi + 56);
  if(mask & 0x110) it->flags = (it->flags & ~(u32)MF_SEPARATOR) | (type & MF_SEPARATOR);                 /* MIIM_TYPE, MIIM_FTYPE */
  if(mask & 1) it->flags = (it->flags & ~11u) | (st & 11u);                                               /* MIIM_STATE: grayed, disabled, checked */
  if(mask & 2){ if(it->flags & MF_POPUP) it->wid = *(const u32 *)(mi + 16); else it->id = *(const u32 *)(mi + 16); }
  if(mask & 4){ u64 s = *(const u64 *)(mi + 24); if(s){ if(!(it->flags & MF_POPUP)) it->wid = (u32)it->id; it->flags |= MF_POPUP; it->id = s; } else if(it->flags & MF_POPUP){ it->flags &= ~(u32)MF_POPUP; it->id = it->wid; } }
  if(mask & 0x20) it->data = *(const u64 *)(mi + 48);
  if((mask & 0x40 || (mask & 0x10 && !(type & 0x904))) && text >= 0x10000){ if(wide) wd_to_a((const u16 *)text, it->text, sizeof it->text); else cpy(it->text, (const char *)text, sizeof it->text); }
  dirty = 1;
}
static i32 set_mii(u64 h, u32 key, i32 bypos, const u8 *mi, int wide){ struct menu *m = menu_get(h); int i = m ? menu_find(&m, key, bypos ? MF_BYPOSITION : 0) : -1; if(i < 0){ win32_set_last_error(1456); return 0; } mi_apply(&m->it[i], mi, wide); return 1; }
static i32 ins_mii(u64 h, u32 key, i32 bypos, const u8 *mi, int wide){
  struct menu *m = menu_get(h); if(!m) return 0; int i = menu_find(&m, key, bypos ? MF_BYPOSITION : 0); if(i < 0) i = m->n; if(!menu_insert(mh((int)(m - menus)), i, 0, 0, "")) return 0; mi_apply(&m->it[i], mi, wide); return 1;
}
static i32 get_mii(u64 h, u32 key, i32 bypos, u8 *mi, int wide){
  struct menu *m = menu_get(h); int i = m ? menu_find(&m, key, bypos ? MF_BYPOSITION : 0) : -1; if(i < 0){ win32_set_last_error(1456); return 0; }
  const struct menu_item *it = &m->it[i]; u32 mask = *(u32 *)(mi + 4); int pop = (it->flags & MF_POPUP) != 0, n = wide ? u8len16(it->text) : (int)strlen(it->text);
  if(mask & 0x110) *(u32 *)(mi + 8) = it->flags & MF_SEPARATOR; if(mask & 1) *(u32 *)(mi + 12) = it->flags & 11u; if(mask & 2) *(u32 *)(mi + 16) = pop ? it->wid : (u32)it->id;
  if(mask & 4) *(u64 *)(mi + 24) = pop ? it->id : 0; if(mask & 8) *(u64 *)(mi + 32) = *(u64 *)(mi + 40) = 0; if(mask & 0x20) *(u64 *)(mi + 48) = it->data;
  if(mask & 0x50){ u64 b = *(u64 *)(mi + 56); u32 max = *(u32 *)(mi + 64); if(b >= 0x10000 && max){ if(wide) a_to_wd(it->text, (u16 *)b, (int)max); else cpy((char *)b, it->text, (int)max); if(n > (int)max - 1) n = (int)max - 1; } *(u32 *)(mi + 64) = (u32)n; }
  return 1;
}
static i32 WINAPI w_SetMenuItemInfoA(u64 h, u32 k, i32 pos, const u8 *mi){ return set_mii(h, k, pos, mi, 0); }
static i32 WINAPI w_SetMenuItemInfoW(u64 h, u32 k, i32 pos, const u8 *mi){ return set_mii(h, k, pos, mi, 1); }
static i32 WINAPI w_InsertMenuItemA(u64 h, u32 k, i32 pos, const u8 *mi){ return ins_mii(h, k, pos, mi, 0); }
static i32 WINAPI w_InsertMenuItemW(u64 h, u32 k, i32 pos, const u8 *mi){ return ins_mii(h, k, pos, mi, 1); }
static i32 WINAPI w_GetMenuItemInfoA(u64 h, u32 k, i32 pos, u8 *mi){ return get_mii(h, k, pos, mi, 0); }
static i32 WINAPI w_GetMenuItemInfoW(u64 h, u32 k, i32 pos, u8 *mi){ return get_mii(h, k, pos, mi, 1); }
static const char *menu_text(u32 fl, const u16 *t, char *b, int n){ if((fl & MF_SEPARATOR) || (u64)t < 0x10000) b[0] = 0; else wd_to_a(t, b, n); return b; }
static i32 WINAPI w_InsertMenuW(u64 h, u32 pos, u32 fl, u64 id, const u16 *t){ char b[MENU_TEXT]; return w_InsertMenuA(h, pos, fl, id, menu_text(fl, t, b, sizeof b)); }
static i32 WINAPI w_ModifyMenuA(u64 h, u32 pos, u32 fl, u64 id, const char *t){
  struct menu *m = menu_get(h); int i = m ? menu_find(&m, pos, fl) : -1; if(i < 0) return 0; u64 mm = mh((int)(m - menus)); w_RemoveMenu(mm, (u32)i, MF_BYPOSITION); dirty = 1; return menu_insert(mm, i, fl & ~(u32)MF_BYPOSITION, id, t);
}
static i32 WINAPI w_ModifyMenuW(u64 h, u32 pos, u32 fl, u64 id, const u16 *t){ char b[MENU_TEXT]; return w_ModifyMenuA(h, pos, fl, id, menu_text(fl, t, b, sizeof b)); }
static u32 WINAPI w_GetMenuState(u64 h, u32 k, u32 fl){
  struct menu *m = menu_get(h); int i = m ? menu_find(&m, k, fl) : -1; if(i < 0) return ~0u; u32 f = m->it[i].flags; struct menu *s = f & MF_POPUP ? menu_get(m->it[i].id) : 0; return (f & 0x81B) | (s ? (u32)s->n << 8 : 0);
}
static i32 WINAPI w_GetMenuStringA(u64 h, u32 k, char *b, i32 n, u32 fl){ struct menu *m = menu_get(h); int i = m ? menu_find(&m, k, fl) : -1; if(i < 0) return 0; int l = (int)strlen(m->it[i].text); if(!b || n <= 0) return l; cpy(b, m->it[i].text, n); return l < n ? l : n - 1; }
static i32 WINAPI w_GetMenuStringW(u64 h, u32 k, u16 *b, i32 n, u32 fl){ char t[MENU_TEXT]; i32 l = w_GetMenuStringA(h, k, t, sizeof t, fl); if(!l) return 0; if(!b || n <= 0) return u8len16(t); return a_to_wd(t, b, n); }
static i32 WINAPI w_CheckMenuRadioItem(u64 h, u32 first, u32 last, u32 check, u32 fl){ if(!menu_get(h)) return 0; for(u32 i = first; i <= last && i - first < 256; i++) w_CheckMenuItem(h, i, fl | (i == check ? MF_CHECKED : 0)); return 1; }
static i32 WINAPI w_HiliteMenuItem(u64 h, u64 m, u32 k, u32 fl){ (void)h; (void)k; (void)fl; return menu_get(m) != 0; }
static i32 WINAPI w_IsMenu(u64 h){ return menu_get(h) != 0; }
static i32 WINAPI w_SetMenuInfo(u64 h, const void *p){ (void)p; return menu_get(h) != 0; }

/* ---- keyboard shortcuts: a table is { count, then ACCEL { u8 flags, pad, u16 key, u16 command } } in the program's memory ---- */
static u64 accel_from(const u8 *p, int n, int stride){
  u8 *t = heap_alloc_prog(8 + 6 * (u64)n); if(!t) return 0; *(u32 *)t = (u32)n; ((u32 *)t)[1] = 0x4C434341; for(int i = 0; i < n; i++) memcpy(t + 8 + 6 * i, p + stride * i, 6); return (u64)t;
}
static u64 accel_res(u64 inst, u64 name){
  u32 n; const u8 *p = res_find(inst ? inst : cur->imagebase, name, 9, &n); if(!p){ win32_set_last_error(1814); return 0; }
  int k = 0; while((u32)(8 * k + 8) <= n){ k++; if(p[8 * (k - 1)] & 0x80) break; } return accel_from(p, k, 8);       /* in the resource each entry takes 8 bytes */
}
static u64 WINAPI w_LoadAcceleratorsA(u64 inst, const char *name){ u16 b[96]; return accel_res(inst, name_arg_a(name, b, 96)); }
static u64 WINAPI w_LoadAcceleratorsW(u64 inst, const u16 *name){ return accel_res(inst, (u64)name); }
static u64 WINAPI w_CreateAcceleratorTableA(const u8 *a, i32 n){ return a && n > 0 && n < 4096 ? accel_from(a, n, 6) : 0; }
static int is_accel(u64 t){ return t >= 0x10000 && !(t & 7) && ((u32 *)t)[1] == 0x4C434341; }
static i32 WINAPI w_DestroyAcceleratorTable(u64 t){ if(!is_accel(t)) return 0; ((u32 *)t)[1] = 0; heap_free((void *)t); return 1; }
static i32 WINAPI w_CopyAcceleratorTableA(u64 t, u8 *out, i32 n){ if(!is_accel(t)) return 0; i32 c = *(i32 *)t; if(!out) return c; if(n > c) n = c; memcpy(out, (u8 *)t + 8, 6 * (u64)n); return n; }
static i32 WINAPI w_TranslateAcceleratorA(u64 h, u64 t, const u8 *msg){
  u32 m = *(const u32 *)(msg + 8), key = (u32)*(const u64 *)(msg + 16) & 0xFFFF; struct wnd *w = get(h); if(!w || !is_accel(t) || (m != WM_KEYDOWN && m != 0x104 && m != WM_CHAR && m != 0x106)) return 0;
  int down = m == WM_KEYDOWN || m == 0x104; u32 mod = (wm_key_state(0x10) ? 4u : 0) | (wm_key_state(0x11) ? 8u : 0) | (wm_key_state(0x12) ? 16u : 0);
  for(u32 i = 0; i < *(u32 *)t; i++){ const u8 *a = (const u8 *)t + 8 + 6 * i; u32 k = *(const u16 *)(a + 2), id = *(const u16 *)(a + 4);
    if(a[0] & 1 ? !(down && k == key && (a[0] & 28u) == mod) : !(!down && k == key && ((a[0] & 16u) != 0) == (m == 0x106))) continue;       /* FVIRTKEY: a key; otherwise a character */
    struct menu *mm = menu_get(w->menu); int at = -1; if(mm){ send(h, 0x116, w->menu, 0); at = menu_find(&mm, id, 0); }                   /* a shortcut of a grayed menu item does nothing */
    if(at < 0 || !(mm->it[at].flags & (MF_GRAYED | MF_DISABLED))) send(h, WM_COMMAND, id | 0x10000u, 0); return 1; }
  return 0;
}

/* ---- rectangles ---- */
static i32 WINAPI w_SetRect(i32 *r, i32 a, i32 b, i32 c, i32 d){ if(!r) return 0; r[0] = a; r[1] = b; r[2] = c; r[3] = d; return 1; }
static i32 WINAPI w_SetRectEmpty(i32 *r){ return w_SetRect(r, 0, 0, 0, 0); }
static i32 WINAPI w_IsRectEmpty(const i32 *r){ return !r || r[2] <= r[0] || r[3] <= r[1]; }
static i32 WINAPI w_EqualRect(const i32 *a, const i32 *b){ return a && b && !memcmp(a, b, 16); }
static i32 WINAPI w_PtInRect(const i32 *r, u64 pt){ i32 x = (i32)(u32)pt, y = (i32)(u32)(pt >> 32); return r && x >= r[0] && x < r[2] && y >= r[1] && y < r[3]; }
static i32 WINAPI w_UnionRect(i32 *o, const i32 *a, const i32 *b){
  if(w_IsRectEmpty(a)){ if(w_IsRectEmpty(b)) return w_SetRectEmpty(o), 0; memmove(o, b, 16); return 1; } if(w_IsRectEmpty(b)){ memmove(o, a, 16); return 1; }
  return w_SetRect(o, a[0] < b[0] ? a[0] : b[0], a[1] < b[1] ? a[1] : b[1], a[2] > b[2] ? a[2] : b[2], a[3] > b[3] ? a[3] : b[3]);
}
static i32 WINAPI w_SubtractRect(i32 *o, const i32 *a, const i32 *b){                /* what is left of a, when that is still a rectangle */
  i32 r[4]; memcpy(r, a, 16); int x = b[0] <= r[0] && b[2] >= r[2], y = b[1] <= r[1] && b[3] >= r[3], hit = b[0] < r[2] && b[2] > r[0] && b[1] < r[3] && b[3] > r[1];
  if(hit && x && y) memset(r, 0, 16); else if(hit && x){ if(b[1] <= r[1]) r[1] = b[3]; else if(b[3] >= r[3]) r[3] = b[1]; } else if(hit && y){ if(b[0] <= r[0]) r[0] = b[2]; else if(b[2] >= r[2]) r[2] = b[0]; }
  memcpy(o, r, 16); return !w_IsRectEmpty(r);
}

/* ---- properties: named values that a program hangs on a window. The window's number (seq) tells it from a later one with the same handle ---- */
static struct prop { u64 h, val; u32 seq; char name[40]; } props[1024];
static struct prop *prop_at(u64 h, const char *name, int make){
  struct wnd *w = get(h); if(!w || !name) return 0; char b[40]; if((u64)name < 0x10000) ksnprintf(b, sizeof b, "#%u", (u32)(u64)name); else cpy(b, name, sizeof b); struct prop *fr = 0;
  for(int i = 0; i < 1024; i++){ struct prop *p = &props[i]; struct wnd *o = p->h ? get(p->h) : 0; if(!o || o->seq != p->seq){ p->h = 0; if(!fr) fr = p; continue; } if(p->h == h && !stricmp(p->name, b)) return p; }
  if(!make || !fr) return 0; fr->h = h; fr->seq = w->seq; cpy(fr->name, b, sizeof fr->name); return fr;
}
static i32 WINAPI w_SetPropA(u64 h, const char *n, u64 v){ struct prop *p = prop_at(h, n, 1); if(!p) return 0; p->val = v; return 1; }
static u64 WINAPI w_GetPropA(u64 h, const char *n){ struct prop *p = prop_at(h, n, 0); return p ? p->val : 0; }
static u64 WINAPI w_RemovePropA(u64 h, const char *n){ struct prop *p = prop_at(h, n, 0); if(!p) return 0; p->h = 0; return p->val; }
static i32 WINAPI w_SetPropW(u64 h, const u16 *n, u64 v){ char b[40]; return w_SetPropA(h, class_arg(n, b, sizeof b), v); }
static u64 WINAPI w_GetPropW(u64 h, const u16 *n){ char b[40]; return w_GetPropA(h, class_arg(n, b, sizeof b)); }
static u64 WINAPI w_RemovePropW(u64 h, const u16 *n){ char b[40]; return w_RemovePropA(h, class_arg(n, b, sizeof b)); }

/* ---- windows ---- */
static u64 WINAPI w_FindWindowExA(u64 parent, u64 after, const char *cls, const char *title){          /* among the program's own windows: a message for another program's could not be delivered */
  int seen = !after; struct cls *c = (u64)cls && (u64)cls < 0x10000 ? find_class(cls) : 0; if((u64)cls && (u64)cls < 0x10000 && !c) return 0; if(c) cls = c->name;
  if(parent == DESKTOP_H) parent = 0;
  for(int i = 0; i < MAXW; i++){ struct wnd *w = &W[i]; if(!w->used || w->owner != cur->pid || w->parent != parent) continue; u64 h = HW(i); if(!seen){ seen = h == after; continue; }
    if((!cls || !stricmp(w->cls, cls)) && (!title || !strcmp(w->text ? w->text : "", title))) return h; }
  return 0;
}
static u64 WINAPI w_FindWindowExW(u64 parent, u64 after, const u16 *cls, const u16 *title){ char c[64], t[300]; if(title) wd_to_a(title, t, sizeof t); return w_FindWindowExA(parent, after, class_arg(cls, c, sizeof c), title ? t : 0); }
static i32 enum_kids(u64 parent, i32 (WINAPI *cb)(u64, i64), i64 lp, int depth){
  for(int i = 0; i < MAXW; i++) if(W[i].used && W[i].parent == parent){ u64 h = HW(i); if(!PROG(cb, cb(h, lp))) return 0; if(depth < 16 && get(h) && !enum_kids(h, cb, lp, depth + 1)) return 0; } return 1;
}
static i32 WINAPI w_EnumChildWindows(u64 parent, i32 (WINAPI *cb)(u64, i64), i64 lp){ if(!cb || !get(parent)) return 0; return enum_kids(parent, cb, lp, 0); }
static u64 WINAPI w_ChildWindowFromPoint(u64 h, u64 pt){
  i32 x = (i32)(u32)pt, y = (i32)(u32)(pt >> 32); struct wnd *w = get(h); int cw, ch; if(!w) return 0; client_size(w, &cw, &ch); if(x < 0 || y < 0 || x >= cw || y >= ch) return 0;
  for(int i = MAXW - 1; i >= 0; i--) if(W[i].used && W[i].parent == h && x >= W[i].x && y >= W[i].y && x < W[i].x + W[i].w && y < W[i].y + W[i].h) return HW(i); return h;
}
static i64 WINAPI w_SendMessageTimeoutA(u64 h, u32 m, u64 wp, i64 lp, u32 fl, u32 ms, u64 *res){ (void)fl; if(!get(h) && h != 0xFFFF) return 0; sent_late = 0; i64 r = get(h) ? send_to(h, m, wp, lp, ms ? ms : 1) : 0; if(sent_late){ sent_late = 0; if(res) *res = 0; win32_set_last_error(1460); return 0; }   /* ERROR_TIMEOUT */
  if(res) *res = (u64)r; return 1; }
static i64 WINAPI w_SendMessageTimeoutW(u64 h, u32 m, u64 wp, i64 lp, u32 fl, u32 ms, u64 *res){ (void)fl; (void)ms; if(!get(h) && h != 0xFFFF) return 0; i64 r = get(h) ? w_SendMessageW(h, m, wp, lp) : 0; if(res) *res = (u64)r; return 1; }
static u32 WINAPI w_SetClassLongA(u64 h, i32 i, i32 v){ return (u32)w_SetClassLongPtrA(h, i, (u64)(i64)v); }
static i32 WINAPI w_WinHelpA(u64 h, const void *file, u32 cmd, u64 data){ (void)h; (void)file; (void)cmd; (void)data; return 0; }      /* .hlp files: Windows itself has no reader for them since Vista */
static i32 WINAPI w_ShellAboutA(u64 h, const char *app, const char *more, u64 icon){
  (void)icon; char a[100], t[700], cap[120]; cpy(a, app ? app : "", sizeof a); char *name = a; for(char *p = a; *p; p++) if(*p == '#'){ *p = 0; name = p + 1; break; }          /* "title#first line" */
  ksnprintf(cap, sizeof cap, "About %s", name == a ? name : a); ksnprintf(t, sizeof t, "%s\r\n%s%sWillows, a system that runs Windows programs.", name, more ? more : "", more && *more ? "\r\n" : ""); win32_messagebox(h, t, cap, 0x40); return 1;
}
static i32 WINAPI w_ShellAboutW(u64 h, const u16 *app, const u16 *more, u64 icon){ char a[100], m[400]; wd_to_a(app, a, sizeof a); wd_to_a(more, m, sizeof m); return w_ShellAboutA(h, a, more ? m : 0, icon); }

/* WM_ERASEBKGND as DefWindowProc does it: the class's brush (hbrBackground; a small number is a system colour + 1) over the part that needs it */
static i64 class_erase(struct wnd *w, u64 dc){
  u64 *f = cls_field(hof(w), -10), b = f ? *f : 0; if(!b) return 0; u32 c; struct gobj *o = go_get(b);
  if(b <= 32) c = cref(sys_color((int)b - 1)); else if(o && o->type == GT_BRUSH && !o->hollow) c = o->color; else return 1;
  const i32 *e = w->erase; i32 x = e[0] < 0 ? 0 : e[0], y = e[1] < 0 ? 0 : e[1], x2 = e[2] > w->pw ? w->pw : e[2], y2 = e[3] > w->ph ? w->ph : e[3];
  if(e[2] <= e[0]){ x = y = 0; x2 = w->pw; y2 = w->ph; }                       /* (the program sent the message itself) */
  if(x2 > x && y2 > y) wm_gdi_rect(dc, x, y, x2 - x, y2 - y, c); return 1;
}
/* ---- gdi32 ---- */
static u32 WINAPI w_GetObjectType(u64 h){
  struct gobj *o = go_get(h); if(o) switch(o->type){ case GT_PEN: return 1; case GT_BRUSH: return 2; case GT_PALETTE: return 5; case GT_FONT: return 6; case GT_BITMAP: return 7; case GT_RGN: return 8; }
  struct dcst *d = dc_state(h); if(d) return d->mem ? 10 : 3; win32_set_last_error(6); return 0;
}
static u32 WINAPI w_GetLayout(u64 dc){ return dc_state(dc) ? 0 : 0xFFFFFFFFu; }                       /* left to right */
static u32 WINAPI w_SetLayout(u64 dc, u32 l){ (void)l; return w_GetLayout(dc); }
static u64 WINAPI w_CreateBrushIndirect(const u32 *b){ return b ? mk_brush(cref(b[1]), b[0] == 1) : 0; }
static u64 WINAPI w_CreateHatchBrush(i32 st, u32 c){ (void)st; return mk_brush(cref(c), 0); }
static u64 WINAPI w_CreatePatternBrush(u64 bmp){                                                        /* (one colour, the pattern's average: it is mostly used for gray shades) */
  struct gobj *o = go_get(bmp); if(!o || o->type != GT_BITMAP || !o->pix || o->w < 1 || o->h < 1) return 0; if(o->dib) dib_sync(o); u64 r = 0, g = 0, b = 0, n = 0;
  for(int y = 0; y < o->h && y < 64; y++) for(int x = 0; x < o->w && x < 64; x++){ u32 p = o->pix[(u64)y * o->w + x]; r += p >> 16 & 255; g += p >> 8 & 255; b += p & 255; n++; }
  return mk_brush((u32)(r / n) << 16 | (u32)(g / n) << 8 | (u32)(b / n), 0);
}
static u64 WINAPI w_CreatePenIndirect(const u32 *p){ return p ? mk_pen(cref(p[3]), (int)p[1], (int)p[0]) : 0; }
static u64 WINAPI w_ExtCreatePen(u32 st, u32 wd, const u32 *lb, u32 n, const u32 *dash){ (void)n; (void)dash; return lb ? mk_pen(cref(lb[1]), (int)wd, (int)(st & 15)) : 0; }

#define MU(n) {"user32", #n, w_##n}
#define MG(n) {"gdi32", #n, w_##n}
#define MENU_EXPORTS \
  MU(GetMenu), MU(SetMenu), MU(DrawMenuBar), MU(GetMenuItemRect), MU(AdjustWindowRect), MU(AdjustWindowRectEx), MU(AdjustWindowRectExForDpi), MU(LoadMenuA), MU(LoadMenuW), MU(LoadMenuIndirectA), {"user32","LoadMenuIndirectW",w_LoadMenuIndirectA}, \
  MU(SetMenuItemInfoA), MU(SetMenuItemInfoW), MU(InsertMenuItemA), MU(InsertMenuItemW), MU(GetMenuItemInfoA), MU(GetMenuItemInfoW), MU(InsertMenuW), MU(ModifyMenuA), MU(ModifyMenuW), MU(GetMenuState), MU(GetMenuStringA), MU(GetMenuStringW), \
  MU(CheckMenuRadioItem), MU(HiliteMenuItem), MU(IsMenu), MU(SetMenuInfo), MU(LoadAcceleratorsA), MU(LoadAcceleratorsW), MU(CreateAcceleratorTableA), {"user32","CreateAcceleratorTableW",w_CreateAcceleratorTableA}, MU(DestroyAcceleratorTable), \
  MU(CopyAcceleratorTableA), {"user32","CopyAcceleratorTableW",w_CopyAcceleratorTableA}, MU(TranslateAcceleratorA), {"user32","TranslateAcceleratorW",w_TranslateAcceleratorA}, {"user32","TranslateAccelerator",w_TranslateAcceleratorA}, \
  MU(SetRect), MU(SetRectEmpty), MU(IsRectEmpty), MU(EqualRect), MU(PtInRect), MU(UnionRect), MU(SubtractRect), MU(SetPropA), MU(GetPropA), MU(RemovePropA), MU(SetPropW), MU(GetPropW), MU(RemovePropW), \
  MU(FindWindowExA), MU(FindWindowExW), MU(EnumChildWindows), MU(ChildWindowFromPoint), MU(SendMessageTimeoutA), MU(SendMessageTimeoutW), MU(SetClassLongA), {"user32","SetClassLongW",w_SetClassLongA}, {"user32","CallWindowProcW",w_CallWindowProcA}, \
  MU(WinHelpA), {"user32","WinHelpW",w_WinHelpA}, {"shell32","ShellAboutA",w_ShellAboutA}, {"shell32","ShellAboutW",w_ShellAboutW}, \
  MG(GetObjectType), MG(GetLayout), MG(SetLayout), MG(CreateBrushIndirect), MG(CreateHatchBrush), MG(CreatePatternBrush), MG(CreatePenIndirect), MG(ExtCreatePen),
