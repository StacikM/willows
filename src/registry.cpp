#include "cxx.h"
/* The Windows registry (advapi32 Reg* and the ntdll Nt*Key functions). Keys form a tree; values hold typed data. Strings are
   stored as UTF-16 so that the A and W functions see the same data.

   Each boot starts from seed values that programs commonly read (Windows version, computer name, CPU name ...). What programs
   create or change on top of that is saved in C:\System\registry.dat and loaded at the next boot, as on Windows: a program that
   stores its settings, or an installer that registers something, finds them again after a restart. Not saved: volatile keys
   (REG_OPTION_VOLATILE) and HKLM\HARDWARE, which Windows also rebuilds at every boot. Seed values come first and saved ones are
   applied over them, so a value a program changed keeps its new data while the seed (a newer Windows version string, say) still
   updates what nobody changed. Deleting a seed value lasts until the next boot.

   registry.dat: "WREG", u32 version 1, then records: 'K' u8 root, u16 n, path (the key the following values go in, created if
   missing), 'V' u16 n, name, u32 type, u32 len, data; 'E' ends the file. The file is checked as it is read: a damaged one is
   skipped from the bad record on (and replaced at the next save), never trusted. */

namespace {
typedef u32 DWORD; typedef i32 BOOL; typedef u64 HANDLE;
constexpr int MAXK = 1024, MAXV = 4096, NAMEMAX = 64, NROOT = 6;
constexpr HANDLE HK_BASE = 0x7200;
constexpr long ERR_FILE_NOT_FOUND = 2, ERR_ACCESS_DENIED = 5, ERR_INVALID_HANDLE = 6, ERR_NOT_ENOUGH_MEMORY = 8, ERR_OUTOFMEMORY = 14,
               ERR_MORE_DATA = 234, ERR_NO_MORE_ITEMS = 259, ERR_UNSUPPORTED_TYPE = 1630;
constexpr u32 REG_SZ = 1, REG_EXPAND_SZ = 2, REG_DWORD = 4, REG_MULTI_SZ = 7;
constexpr const char *SAVE_PATH = "/System/registry.dat";   /* absolute: the hive is loaded in whichever program first asks, in its current folder */

struct Key {
  char name[NAMEMAX]; int parent, child, sibling, vfirst;
  bool used, saved, volat;                  /* saved: made by a program (goes to registry.dat); volat: REG_OPTION_VOLATILE */
};
struct Value {
  char name[NAMEMAX]; u32 type, len; u8 *data; int next;
  bool used, saved;
};

void w2a(const u16 *w, char *a, int n){ u16to8(w, a, n); }
/* text values are kept as UTF-16; for the ...A functions as UTF-8, with every 0 in them (a list of texts has several). out null: only the length */
DWORD text_a(const u8 *data, DWORD len, u8 *out){
  const u16 *w = reinterpret_cast<const u16 *>(data); DWORD n = len / 2, k = 0;
  for(DWORD i = 0; i < n; i++){ u32 c = w[i]; if(c >= 0xD800 && c < 0xDC00 && i + 1 < n && w[i + 1] >= 0xDC00 && w[i + 1] < 0xE000) c = 0x10000 + ((c - 0xD800) << 10) + (w[++i] - 0xDC00);
    char t[4]; int l = u8put(t, c); if(out) memcpy(out + k, t, (u64)l); k += (DWORD)l; }
  return k;
}
bool is_str(u32 t){ return t == REG_SZ || t == REG_EXPAND_SZ || t == REG_MULTI_SZ; }
void copy_name(char *dst, const char *src){ unsigned n = 0; for(; src[n] && n < NAMEMAX - 1; n++) dst[n] = src[n]; dst[n] = 0; }

/* the whole hive; key handles are HK_BASE + key index (the six roots are the predefined HKEY_* values) */
class Hive {
  Key K[MAXK]; Value V[MAXV];
  bool seeded = false, seeding = false, dirty = false;
  u32 changed_at = 0;
public:
  void ensure(){
    if(seeded) return;
    seeded = true; seeding = true; init_roots(); seed(); seeding = false;
    load();
  }

  /* ---- handles and paths ---- */
  int key_of(HANDLE h){
    if((h >> 31) == 0x1FFFFFFFFull) h &= 0xFFFFFFFFull;                   /* the headers define HKEY_CURRENT_USER and the others as (LONG)0x80000001, sign-extended to 64 bits */
    if(h >= 0x80000000ull && h <= 0x80000005ull){ int i = (int)(h & 7); return i == 4 ? -1 : i; }
    if(h >= HK_BASE && h < HK_BASE + MAXK){ int i = (int)(h - HK_BASE); return K[i].used ? i : -1; }
    return -1;
  }
  static HANDLE handle(int idx){ return idx < NROOT ? 0x80000000ull + idx : HK_BASE + idx; }
  Key &key(int k){ return K[k]; }
  Value &value(int v){ return V[v]; }

  /* follow a backslash separated path below key k; create missing keys when asked */
  int walk(int k, const char *path, bool create, bool *created = nullptr, bool volat = false){
    if(created) *created = false;
    while(k >= 0 && path && *path){
      while(*path == '\\' || *path == '/') path++;
      if(!*path) break;
      char comp[NAMEMAX]; int n = 0;
      while(*path && *path != '\\' && *path != '/'){ if(n < NAMEMAX - 1) comp[n++] = *path; path++; }
      comp[n] = 0;
      int c = K[k].child; while(c >= 0 && stricmp(K[c].name, comp)) c = K[c].sibling;
      if(c < 0){
        if(!create) return -1;
        c = key_new(comp, k, volat || K[k].volat); if(c < 0) return -1;
        if(created) *created = true;
      }
      k = c;
    }
    return k;
  }

  /* ---- values ---- */
  Value *val_find(int k, const char *name){
    for(int v = K[k].vfirst; v >= 0; v = V[v].next) if(!stricmp(V[v].name, name)) return &V[v];
    return nullptr;
  }
  long val_set(int k, const char *name, u32 type, const void *data, u32 len){
    Value *v = val_find(k, name);
    if(!v){
      int i = 0; for(; i < MAXV; i++) if(!V[i].used) break;
      if(i == MAXV) return ERR_NOT_ENOUGH_MEMORY;
      v = &V[i]; memset(v, 0, sizeof *v); v->used = true; v->next = -1; copy_name(v->name, name);
      if(K[k].vfirst < 0) K[k].vfirst = i;
      else { int s = K[k].vfirst; while(V[s].next >= 0) s = V[s].next; V[s].next = i; }
    }
    u8 *nd = nullptr;
    if(len){ nd = static_cast<u8 *>(heap_alloc(len + 2)); if(!nd) return ERR_OUTOFMEMORY; memcpy(nd, data, len); }   /* (zeroed: two NULs after the data) */
    heap_free(v->data); v->data = nd; v->type = type; v->len = len;
    if(!seeding){ v->saved = true; changed(k); }
    return 0;
  }
  void val_drop(int k, Value *v){
    int idx = (int)(v - V);
    if(K[k].vfirst == idx) K[k].vfirst = v->next;
    else for(int s = K[k].vfirst; s >= 0; s = V[s].next) if(V[s].next == idx){ V[s].next = v->next; break; }
    heap_free(v->data); memset(v, 0, sizeof *v);
    changed(k);
  }

  /* ---- keys ---- */
  void key_clear(int k){                                                /* values and all subkeys */
    while(K[k].vfirst >= 0) val_drop(k, &V[K[k].vfirst]);
    while(K[k].child >= 0) key_drop(K[k].child);
  }
  void key_drop(int k){
    key_clear(k); int p = K[k].parent;
    if(p >= 0){
      if(K[p].child == k) K[p].child = K[k].sibling;
      else for(int s = K[p].child; s >= 0; s = K[s].sibling) if(K[s].sibling == k){ K[s].sibling = K[k].sibling; break; }
    }
    changed(k); memset(&K[k], 0, sizeof K[k]);
  }

  /* ---- saving: called from the main loop; writes at most once a second, a moment after the last change ---- */
  void service(){ if(dirty && (u32)(ticks - changed_at) >= 1000) save(); }
  void flush(){ if(dirty) save(); }

  /* ---- seed data ---- */
  void set_s(const char *path, const char *name, const char *val){
    int k = walk(2, path, true); if(k < 0) return;
    u16 w[160]; int n = u8to16(val, w, 160);
    val_set(k, name, REG_SZ, w, (u32)(n + 1) * 2);
  }
  void set_d(const char *path, const char *name, u32 v){ int k = walk(2, path, true); if(k >= 0) val_set(k, name, REG_DWORD, &v, 4); }

private:
  void init_roots(){
    static const char *const rn[NROOT] = {"HKEY_CLASSES_ROOT", "HKEY_CURRENT_USER", "HKEY_LOCAL_MACHINE", "HKEY_USERS", "", "HKEY_CURRENT_CONFIG"};
    for(int i = 0; i < NROOT; i++){ Key &k = K[i]; memset(&k, 0, sizeof k); k.used = true; k.parent = -1; k.child = k.sibling = k.vfirst = -1; copy_name(k.name, rn[i]); }
  }
  int key_new(const char *name, int parent, bool volat){
    for(int i = NROOT; i < MAXK; i++) if(!K[i].used){
      Key &k = K[i]; memset(&k, 0, sizeof k);
      k.used = true; k.parent = parent; k.child = k.sibling = k.vfirst = -1; k.volat = volat; copy_name(k.name, name);
      if(K[parent].child < 0) K[parent].child = i;
      else { int s = K[parent].child; while(K[s].sibling >= 0) s = K[s].sibling; K[s].sibling = i; }
      if(!seeding){ k.saved = true; changed(i); }
      return i;
    }
    return -1;
  }
  bool persistent(int k){                                                /* not volatile, not HKLM\HARDWARE */
    if(K[k].volat) return false;
    for(int p = k; p >= 0; p = K[p].parent) if(K[p].parent == 2 && !stricmp(K[p].name, "HARDWARE")) return false;
    return true;
  }
  void changed(int k){ if(seeding || !persistent(k)) return; dirty = true; changed_at = ticks; }
  void seed();

  /* ---- registry.dat ---- */
  class Writer {
    kern::vec<u8> &b;
  public:
    bool ok = true;
    explicit Writer(kern::vec<u8> &out) : b(out) {}
    void bytes(const void *p, u64 n){ const u8 *s = static_cast<const u8 *>(p); for(u64 i = 0; i < n && ok; i++) ok = b.push(s[i]); }
    void u8_(u8 v){ bytes(&v, 1); }
    void u16_(u16 v){ bytes(&v, 2); }
    void u32_(u32 v){ bytes(&v, 4); }
    void str(const char *s){ u16 n = (u16)strlen(s); u16_(n); bytes(s, n); }
  };
  class Reader {
    const u8 *p, *e;
  public:
    bool ok = true;
    Reader(const u8 *d, u64 n) : p(d), e(d + n) {}
    bool take(void *out, u64 n){ if(!ok || (u64)(e - p) < n){ ok = false; return false; } memcpy(out, p, n); p += n; return true; }
    u8 u8_(){ u8 v = 0; take(&v, 1); return v; }
    u16 u16_(){ u16 v = 0; take(&v, 2); return v; }
    u32 u32_(){ u32 v = 0; take(&v, 4); return v; }
    const u8 *span(u64 n){ if(!ok || (u64)(e - p) < n){ ok = false; return nullptr; } const u8 *s = p; p += n; return s; }
    bool str(char *out, u64 max){                                       /* a name: no NUL inside, shorter than max */
      u16 n = u16_(); const u8 *s = span(n); if(!s || n >= max){ ok = false; return false; }
      for(u16 i = 0; i < n; i++) if(!s[i]){ ok = false; return false; }
      memcpy(out, s, n); out[n] = 0; return true;
    }
  };

  bool subtree_saved(int k){                                             /* anything below k (k included) to save? */
    if(K[k].saved) return true;
    for(int v = K[k].vfirst; v >= 0; v = V[v].next) if(V[v].saved) return true;
    for(int c = K[k].child; c >= 0; c = K[c].sibling) if(!K[c].volat && subtree_saved(c)) return true;
    return false;
  }
  void save_key(Writer &w, int root, int k, char *path, int plen){
    if(!persistent(k) || !subtree_saved(k)) return;
    bool own = K[k].saved; for(int v = K[k].vfirst; v >= 0 && !own; v = V[v].next) own = V[v].saved;
    if(own && k >= NROOT){ w.u8_('K'); w.u8_((u8)root); w.u16_((u16)plen); w.bytes(path, (u64)plen); }
    if(own) for(int v = K[k].vfirst; v >= 0; v = V[v].next) if(V[v].saved){
      if(k < NROOT){ w.u8_('K'); w.u8_((u8)root); w.u16_(0); }
      w.u8_('V'); w.str(V[v].name); w.u32_(V[v].type); w.u32_(V[v].len); w.bytes(V[v].data, V[v].len);
    }
    for(int c = K[k].child; c >= 0; c = K[c].sibling){
      int n = (int)strlen(K[c].name), q = plen;
      if(q + 1 + n >= 512) continue;                                     /* (walk keeps paths shorter than this) */
      if(q) path[q++] = '\\';
      memcpy(path + q, K[c].name, (u64)n); path[q + n] = 0;
      save_key(w, root, c, path, q + n);
      path[plen] = 0;
    }
  }
  void save(){
    dirty = false;
    kern::vec<u8> out; Writer w(out);
    w.bytes("WREG", 4); w.u32_(1);
    char path[512];
    for(int r = 0; r < NROOT; r++) if(r != 4){ path[0] = 0; save_key(w, r, r, path, 0); }
    w.u8_('E');
    if(!w.ok){ kdbg("  [reg!] cannot save the registry: out of memory\n"); return; }
    ramfile *f = fs_create(SAVE_PATH);
    if(!f || fs_append(f, out.begin(), out.size())){ kdbg("  [reg!] cannot write %s\n", SAVE_PATH); return; }
    fs_commit(f);
  }
  void load(){
    ramfile *f = fs_find(SAVE_PATH); if(!f || f->isdir || !f->size){ kdbg("  [reg] no %s yet (pid %d)\n", SAVE_PATH, cur ? cur->pid : -1); return; }
    if(!fs_load(f)){ kdbg("  [reg!] %s cannot be read\n", SAVE_PATH); return; }
    Reader r(f->data, f->size);
    char magic[4]; r.take(magic, 4);
    if(!r.ok || memcmp(magic, "WREG", 4) || r.u32_() != 1){ kdbg("  [reg!] %s: not a registry file, ignored\n", SAVE_PATH); return; }
    int cur = -1, nk = 0, nv = 0;
    for(;;){
      u8 tag = r.u8_(); if(!r.ok || tag == 'E') break;
      if(tag == 'K'){
        u8 root = r.u8_(); u16 n = r.u16_(); const u8 *s = r.span(n);
        if(!r.ok || root >= NROOT || root == 4){ r.ok = false; break; }
        char p[512]; if(n >= sizeof p){ r.ok = false; break; }
        memcpy(p, s, n); p[n] = 0;
        cur = walk(root, p, true); if(cur < 0) break;                    /* (the hive is full) */
        K[cur].saved = true; nk++;
      } else if(tag == 'V'){
        char name[NAMEMAX]; if(!r.str(name, sizeof name)) break;
        u32 type = r.u32_(), len = r.u32_(); const u8 *d = r.span(len);
        if(!r.ok || cur < 0){ r.ok = false; break; }
        if(val_set(cur, name, type, d, len)) break;
        nv++;
      } else { r.ok = false; break; }
    }
    if(!r.ok) kdbg("  [reg!] %s is damaged: loaded %d keys and %d values before the damage\n", SAVE_PATH, nk, nv);
    else kdbg("  [reg] loaded %d keys and %d values from %s\n", nk, nv, SAVE_PATH);
    dirty = false;                                                       /* (loading is not a change) */
  }
};

Hive H;

void cpu_brand(char *out){
  u32 a, b, c, d; __asm__ volatile("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "a"(0x80000000u));
  if(a < 0x80000004u){ const char *s = "Willows virtual CPU"; memcpy(out, s, 20); return; }
  for(u32 i = 0; i < 3; i++){
    __asm__ volatile("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "a"(0x80000002u + i));
    memcpy(out + i * 16, &a, 4); memcpy(out + i * 16 + 4, &b, 4); memcpy(out + i * 16 + 8, &c, 4); memcpy(out + i * 16 + 12, &d, 4);
  }
  out[48] = 0; char *p = out; while(*p == ' ') p++;
  if(p != out){ char *q = out; while((*q++ = *p++)); }
}
void Hive::seed(){
  const char *nt = "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
  set_s(nt, "ProductName", "Windows 10 Pro"); set_s(nt, "EditionID", "Professional"); set_s(nt, "CurrentVersion", "6.3"); set_s(nt, "CurrentBuild", "19045"); set_s(nt, "CurrentBuildNumber", "19045");
  set_s(nt, "DisplayVersion", "22H2"); set_s(nt, "ReleaseId", "2009"); set_s(nt, "BuildLab", "19041.vb_release.191206-1406"); set_s(nt, "RegisteredOwner", "user"); set_s(nt, "SystemRoot", "C:\\Windows");
  set_s(nt, "InstallationType", "Client"); set_s(nt, "BuildBranch", "vb_release");
  set_d(nt, "CurrentMajorVersionNumber", 10); set_d(nt, "CurrentMinorVersionNumber", 0); set_d(nt, "UBR", 3803);
  const char *cv = "SOFTWARE\\Microsoft\\Windows\\CurrentVersion";
  set_s(cv, "ProgramFilesDir", "C:\\Program Files"); set_s(cv, "ProgramFilesDir (x86)", "C:\\Program Files (x86)"); set_s(cv, "CommonFilesDir", "C:\\Program Files\\Common Files"); set_s(cv, "ProgramW6432Dir", "C:\\Program Files");
  set_s("SOFTWARE\\Microsoft\\Cryptography", "MachineGuid", "7b1f6c2e-5d0a-4d3f-9a11-0a2b3c4d5e6f");
  set_s("SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ComputerName", "ComputerName", "WILLOWS");
  set_s("SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ActiveComputerName", "ComputerName", "WILLOWS");
  set_d("SYSTEM\\CurrentControlSet\\Control\\Nls\\CodePage", "ACP", 0); set_s("SYSTEM\\CurrentControlSet\\Control\\Nls\\CodePage", "ACP", "65001"); set_s("SYSTEM\\CurrentControlSet\\Control\\Nls\\CodePage", "OEMCP", "65001");
  set_s("SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Environment", "PROCESSOR_ARCHITECTURE", "AMD64");
  char brand[64]; cpu_brand(brand);
  const char *cp = "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0";
  set_s(cp, "ProcessorNameString", brand); set_s(cp, "Identifier", "Intel64 Family 6 Model 158 Stepping 10"); char vendor[16]; cpu_vendor(vendor); set_s(cp, "VendorIdentifier", vendor); set_d(cp, "~MHz", cpu_mhz());
  const char *bios = "HARDWARE\\DESCRIPTION\\System\\BIOS";
  set_s(bios, "SystemManufacturer", "Willows"); set_s(bios, "SystemProductName", "Willows PC"); set_s(bios, "BIOSVendor", "Willows"); set_s(bios, "BIOSVersion", "1.0");
  set_s("HARDWARE\\DESCRIPTION\\System", "Identifier", "AT/AT COMPATIBLE");
  walk(1, "Environment", true); walk(1, "Control Panel\\Desktop", true); walk(1, "Software", true);
}

/* ---- core operations (names are ASCII; `wide` selects how string data is exchanged) ---- */
long r_open(HANDLE hkey, const char *sub, bool create, HANDLE *out, DWORD *disp, bool volat = false){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  bool made = false; int r = H.walk(k, sub, create, &made, volat);
  if(r < 0){ if(out) *out = 0; return create ? ERR_NOT_ENOUGH_MEMORY : ERR_FILE_NOT_FOUND; }
  if(out) *out = Hive::handle(r);
  if(disp) *disp = made ? 1 : 2;                                        /* REG_CREATED_NEW_KEY / REG_OPENED_EXISTING_KEY */
  return 0;
}
long r_query(HANDLE hkey, const char *name, bool wide, DWORD *type, u8 *buf, DWORD *len){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  Value *v = H.val_find(k, name ? name : ""); if(!v) return ERR_FILE_NOT_FOUND;
  if(type) *type = v->type;
  DWORD need = (is_str(v->type) && !wide) ? text_a(v->data, v->len, nullptr) : v->len;
  if(!len) return 0;
  if(!buf){ *len = need; return 0; }
  if(*len < need){ *len = need; return ERR_MORE_DATA; }
  if(is_str(v->type) && !wide) text_a(v->data, v->len, buf);
  else if(need) memcpy(buf, v->data, need);
  *len = need; return 0;
}
long r_set(HANDLE hkey, const char *name, bool wide, DWORD type, const u8 *data, DWORD len){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  if(is_str(type) && !wide){
    u16 *w = static_cast<u16 *>(heap_alloc((len + 1) * 2)); if(!w) return ERR_OUTOFMEMORY;
    char *s = static_cast<char *>(heap_alloc((u64)len + 1)); if(!s){ heap_free(w); return ERR_OUTOFMEMORY; }
    memcpy(s, data, len); s[len] = 0; DWORD n = 0;                       /* (a copy with an end, which the data need not have) */
    for(const char *p = s; p < s + len; ){ u32 c = u8next(&p); if(c >= 0x10000){ c -= 0x10000; w[n++] = (u16)(0xD800 | c >> 10); w[n++] = (u16)(0xDC00 | (c & 0x3FF)); } else w[n++] = (u16)c; }
    long r = H.val_set(k, name ? name : "", type, w, n * 2); heap_free(s); heap_free(w); return r;
  }
  return H.val_set(k, name ? name : "", type, data, len);
}
void put_name(void *dst, bool wide, const char *src, DWORD *nlen){
  int n = wide ? u8len16(src) : (int)strlen(src);
  if(wide) u8to16(src, static_cast<u16 *>(dst), n + 1);
  else memcpy(dst, src, (u64)n + 1);
  *nlen = (DWORD)n;
}
long r_enum_key(HANDLE hkey, DWORD idx, bool wide, void *name, DWORD *nlen){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  int c = H.key(k).child; while(c >= 0 && idx--) c = H.key(c).sibling;
  if(c < 0) return ERR_NO_MORE_ITEMS;
  DWORD n = wide ? (DWORD)u8len16(H.key(c).name) : (DWORD)strlen(H.key(c).name);
  if(!nlen || !name || *nlen <= n){ if(nlen) *nlen = n + 1; return ERR_MORE_DATA; }
  put_name(name, wide, H.key(c).name, nlen); return 0;
}
long r_enum_val(HANDLE hkey, DWORD idx, bool wide, void *name, DWORD *nlen, DWORD *type, u8 *data, DWORD *dlen){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  int vi = H.key(k).vfirst; while(vi >= 0 && idx--) vi = H.value(vi).next;
  if(vi < 0) return ERR_NO_MORE_ITEMS;
  Value &v = H.value(vi);
  DWORD n = wide ? (DWORD)u8len16(v.name) : (DWORD)strlen(v.name);
  if(!nlen || !name || *nlen <= n){ if(nlen) *nlen = n + 1; return ERR_MORE_DATA; }
  if(type) *type = v.type;
  if(dlen){
    DWORD need = (is_str(v.type) && !wide) ? text_a(v.data, v.len, nullptr) : v.len;
    if(data){
      if(*dlen < need){ *dlen = need; return ERR_MORE_DATA; }
      if(is_str(v.type) && !wide) text_a(v.data, v.len, data);
      else if(need) memcpy(data, v.data, need);
    }
    *dlen = need;
  }
  put_name(name, wide, v.name, nlen); return 0;
}
long r_info(HANDLE hkey, DWORD *nsub, DWORD *maxsub, DWORD *nval, DWORD *maxvn, DWORD *maxvd){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  DWORD cs = 0, ms = 0, cv = 0, mn = 0, md = 0;
  for(int c = H.key(k).child; c >= 0; c = H.key(c).sibling){ cs++; ms = kern::max(ms, (DWORD)strlen(H.key(c).name)); }
  for(int v = H.key(k).vfirst; v >= 0; v = H.value(v).next){ cv++; mn = kern::max(mn, (DWORD)strlen(H.value(v).name)); md = kern::max(md, H.value(v).len); }
  if(nsub) *nsub = cs;
  if(maxsub) *maxsub = ms;
  if(nval) *nval = cv;
  if(maxvn) *maxvn = mn;
  if(maxvd) *maxvd = md;
  return 0;
}
long r_delkey(HANDLE hkey, const char *sub){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  int t = H.walk(k, sub, false); if(t < NROOT) return ERR_FILE_NOT_FOUND;
  if(H.key(t).child >= 0) return ERR_ACCESS_DENIED;                     /* RegDeleteKey refuses keys that have subkeys */
  H.key_drop(t); return 0;
}
long r_deltree(HANDLE hkey, const char *sub){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  int t = sub && *sub ? H.walk(k, sub, false) : k; if(t < 0) return ERR_FILE_NOT_FOUND;
  if(t == k){ H.key_clear(t); return 0; }
  if(t < NROOT) return ERR_ACCESS_DENIED;
  H.key_drop(t); return 0;
}
long r_getvalue(HANDLE hkey, const char *sub, const char *name, DWORD flags, bool wide, DWORD *type, u8 *data, DWORD *len){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  if(sub && *sub){ k = H.walk(k, sub, false); if(k < 0) return ERR_FILE_NOT_FOUND; }
  Value *v = H.val_find(k, name ? name : ""); if(!v) return ERR_FILE_NOT_FOUND;
  static const u32 bit[12] = {1, 2, 4, 8, 0x10, 0, 0, 0x20, 0, 0, 0, 0x40};
  u32 want = flags & 0xFFFF, have = v->type < 12 ? bit[v->type] : 0;
  if(want && have && !(want & have)) return ERR_UNSUPPORTED_TYPE;
  return r_query(Hive::handle(k), name, wide, type, data, len);
}
long r_delvalue(HANDLE hkey, const char *name){
  H.ensure(); int k = H.key_of(hkey); if(k < 0) return ERR_INVALID_HANDLE;
  Value *v = H.val_find(k, name ? name : ""); if(!v) return ERR_FILE_NOT_FOUND;
  H.val_drop(k, v); return 0;
}

/* ---- exported wrappers ---- */
#define L __attribute__((ms_abi)) long
#define W2A(w, a) char a[260]; w2a(w, a, 260)
constexpr DWORD REG_OPTION_VOLATILE = 1;
L r_RegOpenKeyExA(HANDLE k, const char *s, DWORD, DWORD, HANDLE *r){ return r_open(k, s, false, r, nullptr); }
L r_RegOpenKeyExW(HANDLE k, const u16 *s, DWORD, DWORD, HANDLE *r){ W2A(s, t); return r_open(k, t, false, r, nullptr); }
L r_RegOpenKeyA(HANDLE k, const char *s, HANDLE *r){ return r_open(k, s, false, r, nullptr); }
L r_RegOpenKeyW(HANDLE k, const u16 *s, HANDLE *r){ W2A(s, t); return r_open(k, t, false, r, nullptr); }
L r_RegCreateKeyExA(HANDLE k, const char *s, DWORD, char *, DWORD o, DWORD, void *, HANDLE *res, DWORD *d){ return r_open(k, s, true, res, d, o & REG_OPTION_VOLATILE); }
L r_RegCreateKeyExW(HANDLE k, const u16 *s, DWORD, u16 *, DWORD o, DWORD, void *, HANDLE *res, DWORD *d){ W2A(s, t); return r_open(k, t, true, res, d, o & REG_OPTION_VOLATILE); }
L r_RegCreateKeyA(HANDLE k, const char *s, HANDLE *r){ return r_open(k, s, true, r, nullptr); }
L r_RegCreateKeyW(HANDLE k, const u16 *s, HANDLE *r){ W2A(s, t); return r_open(k, t, true, r, nullptr); }
L r_RegCloseKey(HANDLE){ return 0; }
L r_RegFlushKey(HANDLE){ H.flush(); return 0; }
L r_RegQueryValueExA(HANDLE k, const char *n, DWORD *, DWORD *t, u8 *d, DWORD *l){ return r_query(k, n, false, t, d, l); }
L r_RegQueryValueExW(HANDLE k, const u16 *n, DWORD *, DWORD *t, u8 *d, DWORD *l){ W2A(n, a); return r_query(k, a, true, t, d, l); }
L r_RegSetValueExA(HANDLE k, const char *n, DWORD, DWORD t, const u8 *d, DWORD l){ return r_set(k, n, false, t, d, l); }
L r_RegSetValueExW(HANDLE k, const u16 *n, DWORD, DWORD t, const u8 *d, DWORD l){ W2A(n, a); return r_set(k, a, true, t, d, l); }
L r_RegSetKeyValueA(HANDLE k, const char *sub, const char *n, DWORD t, const u8 *d, DWORD l){ HANDLE h; long e = r_open(k, sub, true, &h, nullptr); return e ? e : r_set(h, n, false, t, d, l); }
L r_RegSetKeyValueW(HANDLE k, const u16 *sub, const u16 *n, DWORD t, const u8 *d, DWORD l){ W2A(sub, s); W2A(n, a); HANDLE h; long e = r_open(k, s, true, &h, nullptr); return e ? e : r_set(h, a, true, t, d, l); }
L r_RegGetValueA(HANDLE k, const char *s, const char *n, DWORD f, DWORD *t, u8 *d, DWORD *l){ return r_getvalue(k, s, n, f, false, t, d, l); }
L r_RegGetValueW(HANDLE k, const u16 *s, const u16 *n, DWORD f, DWORD *t, u8 *d, DWORD *l){ W2A(s, a); W2A(n, b); return r_getvalue(k, a, b, f, true, t, d, l); }
L r_RegDeleteValueA(HANDLE k, const char *n){ return r_delvalue(k, n); }
L r_RegDeleteValueW(HANDLE k, const u16 *n){ W2A(n, a); return r_delvalue(k, a); }
L r_RegDeleteKeyA(HANDLE k, const char *s){ return r_delkey(k, s); }
L r_RegDeleteKeyW(HANDLE k, const u16 *s){ W2A(s, a); return r_delkey(k, a); }
L r_RegDeleteKeyExA(HANDLE k, const char *s, DWORD, DWORD){ return r_delkey(k, s); }
L r_RegDeleteKeyExW(HANDLE k, const u16 *s, DWORD, DWORD){ W2A(s, a); return r_delkey(k, a); }
L r_RegDeleteTreeA(HANDLE k, const char *s){ return r_deltree(k, s); }
L r_RegDeleteTreeW(HANDLE k, const u16 *s){ W2A(s, a); return r_deltree(k, a); }
L r_RegEnumKeyExA(HANDLE k, DWORD i, char *n, DWORD *nl, DWORD *, char *, DWORD *cl, void *){ if(cl) *cl = 0; return r_enum_key(k, i, false, n, nl); }
L r_RegEnumKeyExW(HANDLE k, DWORD i, u16 *n, DWORD *nl, DWORD *, u16 *, DWORD *cl, void *){ if(cl) *cl = 0; return r_enum_key(k, i, true, n, nl); }
L r_RegEnumKeyA(HANDLE k, DWORD i, char *n, DWORD l){ DWORD nl = l; return r_enum_key(k, i, false, n, &nl); }
L r_RegEnumKeyW(HANDLE k, DWORD i, u16 *n, DWORD l){ DWORD nl = l; return r_enum_key(k, i, true, n, &nl); }
L r_RegEnumValueA(HANDLE k, DWORD i, char *n, DWORD *nl, DWORD *, DWORD *t, u8 *d, DWORD *dl){ return r_enum_val(k, i, false, n, nl, t, d, dl); }
L r_RegEnumValueW(HANDLE k, DWORD i, u16 *n, DWORD *nl, DWORD *, DWORD *t, u8 *d, DWORD *dl){ return r_enum_val(k, i, true, n, nl, t, d, dl); }
L r_RegQueryInfoKeyA(HANDLE k, char *, DWORD *cl, DWORD *, DWORD *ns, DWORD *ms, DWORD *mc, DWORD *nv, DWORD *mvn, DWORD *mvd, DWORD *, void *){ if(cl) *cl = 0; if(mc) *mc = 0; return r_info(k, ns, ms, nv, mvn, mvd); }
L r_RegQueryInfoKeyW(HANDLE k, u16 *, DWORD *cl, DWORD *, DWORD *ns, DWORD *ms, DWORD *mc, DWORD *nv, DWORD *mvn, DWORD *mvd, DWORD *, void *){ if(cl) *cl = 0; if(mc) *mc = 0; return r_info(k, ns, ms, nv, mvn, mvd); }
L r_RegNotifyChangeKeyValue(HANDLE, BOOL, DWORD, HANDLE, BOOL){ return 0; }
L r_RegOverridePredefKey(HANDLE, HANDLE){ return 0; }
L r_RegQueryValueA(HANDLE k, const char *sub, char *d, i32 *l){
  HANDLE h; long e = r_open(k, sub, false, &h, nullptr); if(e) return e;
  DWORD n = l ? (DWORD)*l : 0; e = r_query(h, "", false, nullptr, reinterpret_cast<u8 *>(d), &n); if(l) *l = (i32)n; return e;
}

/* ---- the native (ntdll) registry API: NtOpenKey, NtQueryValueKey, ... Programs such as fastfetch use it instead of advapi32 ---- */
constexpr u32 ST_OK = 0, ST_OVERFLOW = 0x80000005, ST_NO_MORE = 0x8000001A, ST_INVALID_HANDLE = 0xC0000008, ST_NOT_FOUND = 0xC0000034,
              ST_PATH_NOT_FOUND = 0xC000003A, ST_INVALID_CLASS = 0xC0000003, ST_NO_MEMORY = 0xC0000017;
void us2a(const u8 *us, char *out, int n){                              /* UNICODE_STRING -> UTF-8 */
  u16nto8(us ? *reinterpret_cast<const u16 *const *>(us + 8) : nullptr, us ? *reinterpret_cast<const u16 *>(us) / 2 : 0, out, n);
}
bool starts_ci(const char *s, const char *p){ while(*p){ if((*s | 32) != (*p | 32)) return false; s++; p++; } return true; }
void copy_rest(const char *p, char *rest, int rmax){ while(*p == '\\') p++; int n = 0; for(; p[n] && n < rmax - 1; n++) rest[n] = p[n]; rest[n] = 0; }
u32 nt_resolve(const u8 *oa, int *base, char *rest, int rmax){          /* OBJECT_ATTRIBUTES -> (key index, relative path) */
  u64 root = *reinterpret_cast<const u64 *>(oa + 8);
  char t[400]; us2a(*reinterpret_cast<const u8 *const *>(oa + 16), t, sizeof t); const char *p = t;
  if(root){ int k = H.key_of(root); if(k < 0) return ST_INVALID_HANDLE; *base = k; copy_rest(p, rest, rmax); return ST_OK; }
  if(!starts_ci(p, "\\Registry\\")) return ST_PATH_NOT_FOUND;
  p += 10;
  if(starts_ci(p, "Machine")){ *base = 2; p += 7; }
  else if(starts_ci(p, "User")){ *base = 1; p += 4; if(*p == '\\'){ p++; while(*p && *p != '\\') p++; } }   /* \Registry\User\<sid> is the current user */
  else return ST_PATH_NOT_FOUND;
  copy_rest(p, rest, rmax); return ST_OK;
}
#define NT __attribute__((ms_abi)) long
NT nt_NtOpenKey(u64 *out, DWORD, const u8 *oa){
  H.ensure(); int base; char rest[400]; u32 s = nt_resolve(oa, &base, rest, sizeof rest); if(s) return (long)s;
  int k = H.walk(base, rest, false); if(k < 0) return (long)ST_NOT_FOUND;
  *out = Hive::handle(k); return 0;
}
NT nt_NtCreateKey(u64 *out, DWORD, const u8 *oa, DWORD, void *, DWORD opt, DWORD *disp){
  H.ensure(); int base; char rest[400]; u32 s = nt_resolve(oa, &base, rest, sizeof rest); if(s) return (long)s;
  bool made = false; int k = H.walk(base, rest, true, &made, opt & REG_OPTION_VOLATILE); if(k < 0) return (long)ST_NO_MEMORY;
  *out = Hive::handle(k); if(disp) *disp = made ? 1 : 2; return 0;
}
NT nt_RtlOpenCurrentUser(DWORD, u64 *out){ H.ensure(); *out = 0x80000001ull; return 0; }
u32 build_value(const Value &v, int cls, u8 *buf, u32 len, u32 *res){
  u16 wname[NAMEMAX]; u32 nb = (u32)u8to16(v.name, wname, NAMEMAX) * 2, need, off = 0;
  if(cls == 0) need = 12 + nb;
  else if(cls == 1){ off = (20 + nb + 7) & ~7u; need = off + v.len; }
  else if(cls == 2) need = 12 + v.len;
  else return ST_INVALID_CLASS;
  if(res) *res = need;
  if(!buf || len < need) return ST_OVERFLOW;
  auto u32at = [buf](u32 o) -> u32 & { return *reinterpret_cast<u32 *>(buf + o); };
  auto name_at = [&](u32 o){ memcpy(buf + o, wname, nb); };
  u32at(0) = 0; u32at(4) = v.type;
  if(cls == 0){ u32at(8) = nb; name_at(12); }
  else if(cls == 1){ u32at(8) = off; u32at(12) = v.len; u32at(16) = nb; name_at(20); if(v.len) memcpy(buf + off, v.data, v.len); }
  else { u32at(8) = v.len; if(v.len) memcpy(buf + 12, v.data, v.len); }
  return ST_OK;
}
NT nt_NtQueryValueKey(u64 h, const u8 *name, int cls, u8 *buf, u32 len, u32 *res){
  H.ensure(); int k = H.key_of(h); if(k < 0) return (long)ST_INVALID_HANDLE;
  char n[200]; us2a(name, n, sizeof n); Value *v = H.val_find(k, n); if(!v) return (long)ST_NOT_FOUND;
  return (long)build_value(*v, cls, buf, len, res);
}
/* several values at once: KEY_VALUE_ENTRY = name, data length, offset in buf, type. *size: how much of buf there is, then how much was used */
NT nt_NtQueryMultipleValueKey(u64 h, u8 *ents, u32 n, u8 *buf, u32 *size, u32 *need){
  H.ensure(); int k = H.key_of(h); if(k < 0) return (long)ST_INVALID_HANDLE;
  u32 at = 0, have = size ? *size : 0;
  for(u32 i = 0; i < n; i++, ents += 24){
    char name[200]; us2a(*reinterpret_cast<const u8 *const *>(ents), name, sizeof name); Value *v = H.val_find(k, name); if(!v) return (long)ST_NOT_FOUND;
    at = (at + 3) & ~3u; u32 *e = reinterpret_cast<u32 *>(ents + 8); e[0] = v->len; e[1] = at; e[2] = v->type;
    if(buf && at + v->len <= have && v->len) memcpy(buf + at, v->data, v->len);
    at += v->len;
  }
  if(need) *need = at;
  if(size) *size = at < have ? at : have;
  return at <= have ? 0 : (long)ST_OVERFLOW;
}
NT nt_NtEnumerateValueKey(u64 h, u32 idx, int cls, u8 *buf, u32 len, u32 *res){
  H.ensure(); int k = H.key_of(h); if(k < 0) return (long)ST_INVALID_HANDLE;
  int v = H.key(k).vfirst; while(v >= 0 && idx--) v = H.value(v).next;
  if(v < 0) return (long)ST_NO_MORE;
  return (long)build_value(H.value(v), cls, buf, len, res);
}
NT nt_NtEnumerateKey(u64 h, u32 idx, int cls, u8 *buf, u32 len, u32 *res){
  H.ensure(); int k = H.key_of(h); if(k < 0) return (long)ST_INVALID_HANDLE;
  int c = H.key(k).child; while(c >= 0 && idx--) c = H.key(c).sibling;
  if(c < 0) return (long)ST_NO_MORE;
  u32 nl = (u32)strlen(H.key(c).name), nb = nl * 2, hdr = cls == 0 ? 16 : cls == 1 ? 24 : cls == 3 ? 4 : 0;
  if(!hdr) return (long)ST_INVALID_CLASS;
  if(res) *res = hdr + nb;
  if(!buf || len < hdr + nb) return (long)ST_OVERFLOW;
  memset(buf, 0, hdr); u16 *w;
  if(cls == 0){ *reinterpret_cast<u32 *>(buf + 12) = nb; w = reinterpret_cast<u16 *>(buf + 16); }
  else if(cls == 1){ *reinterpret_cast<u32 *>(buf + 12) = 24; *reinterpret_cast<u32 *>(buf + 20) = nb; w = reinterpret_cast<u16 *>(buf + 24); }
  else { *reinterpret_cast<u32 *>(buf) = nb; w = reinterpret_cast<u16 *>(buf + 4); }
  for(u32 i = 0; i < nl; i++) w[i] = (u8)H.key(c).name[i];
  return 0;
}
NT nt_NtQueryKey(u64 h, int cls, u8 *buf, u32 len, u32 *res){
  H.ensure(); int k = H.key_of(h); if(k < 0) return (long)ST_INVALID_HANDLE;
  if(cls == 2){                                                          /* KeyFullInformation */
    u32 need = 48; if(res) *res = need;
    if(!buf || len < need) return (long)ST_OVERFLOW;
    memset(buf, 0, 48); DWORD ns, ms, nv, mvn, mvd; r_info(h, &ns, &ms, &nv, &mvn, &mvd);
    u32 *f = reinterpret_cast<u32 *>(buf); f[5] = ns; f[6] = ms * 2; f[8] = nv; f[9] = mvn * 2; f[10] = mvd;
    return 0;
  }
  if(cls == 0){                                                          /* KeyBasicInformation */
    u32 nl = (u32)strlen(H.key(k).name), need = 16 + nl * 2; if(res) *res = need;
    if(!buf || len < need) return (long)ST_OVERFLOW;
    memset(buf, 0, 16); *reinterpret_cast<u32 *>(buf + 12) = nl * 2;
    u16 *w = reinterpret_cast<u16 *>(buf + 16); for(u32 i = 0; i < nl; i++) w[i] = (u8)H.key(k).name[i];
    return 0;
  }
  return (long)ST_INVALID_CLASS;
}
NT nt_NtSetValueKey(u64 h, const u8 *name, DWORD, DWORD type, const u8 *data, DWORD size){ char n[200]; us2a(name, n, sizeof n); return r_set(h, n, true, type, data, size) ? (long)ST_INVALID_HANDLE : 0; }
NT nt_NtDeleteValueKey(u64 h, const u8 *name){ char n[200]; us2a(name, n, sizeof n); return r_delvalue(h, n) ? (long)ST_NOT_FOUND : 0; }
NT nt_NtDeleteKey(u64 h){ H.ensure(); int k = H.key_of(h); if(k < NROOT) return (long)ST_INVALID_HANDLE; H.key_drop(k); return 0; }
NT nt_NtFlushKey(u64){ H.flush(); return 0; }
NT nt_NtClose(u64 h){
  auto cl = reinterpret_cast<BOOL (__attribute__((ms_abi)) *)(u64)>(win32_resolve("kernel32", "CloseHandle"));
  if(H.key_of(h) >= 0) return 0;
  if(cl) cl(h);
  return 0;
}
} // namespace

extern "C" void reg_service(void){ H.service(); }                        /* main loop: save changes (a second after the last one) */
extern "C" void reg_flush(void){ H.flush(); }                            /* shutdown, restart */

#define RG(n) {"advapi32", #n, reinterpret_cast<void *>(r_##n)}
#define NTR(n) {"ntdll", #n, reinterpret_cast<void *>(nt_##n)}
const kexport reg_exports[] = {
  RG(RegOpenKeyExA), RG(RegOpenKeyExW), RG(RegOpenKeyA), RG(RegOpenKeyW), RG(RegCreateKeyExA), RG(RegCreateKeyExW), RG(RegCreateKeyA), RG(RegCreateKeyW),
  RG(RegCloseKey), RG(RegFlushKey), RG(RegQueryValueExA), RG(RegQueryValueExW), RG(RegSetValueExA), RG(RegSetValueExW), RG(RegSetKeyValueA), RG(RegSetKeyValueW),
  RG(RegGetValueA), RG(RegGetValueW), RG(RegDeleteValueA), RG(RegDeleteValueW), RG(RegDeleteKeyA), RG(RegDeleteKeyW), RG(RegDeleteKeyExA), RG(RegDeleteKeyExW),
  RG(RegDeleteTreeA), RG(RegDeleteTreeW), RG(RegEnumKeyExA), RG(RegEnumKeyExW), RG(RegEnumKeyA), RG(RegEnumKeyW), RG(RegEnumValueA), RG(RegEnumValueW),
  RG(RegQueryInfoKeyA), RG(RegQueryInfoKeyW), RG(RegNotifyChangeKeyValue), RG(RegOverridePredefKey), RG(RegQueryValueA),
  NTR(NtOpenKey), NTR(NtCreateKey), NTR(RtlOpenCurrentUser), NTR(NtQueryValueKey), NTR(NtQueryMultipleValueKey), NTR(NtEnumerateValueKey), NTR(NtEnumerateKey), NTR(NtQueryKey), NTR(NtSetValueKey), NTR(NtDeleteValueKey), NTR(NtDeleteKey), NTR(NtFlushKey), NTR(NtClose),
  {"ntdll", "ZwClose", reinterpret_cast<void *>(nt_NtClose)}, {"ntdll", "ZwOpenKey", reinterpret_cast<void *>(nt_NtOpenKey)}, {"ntdll", "ZwQueryValueKey", reinterpret_cast<void *>(nt_NtQueryValueKey)},
};
const unsigned reg_nexports = sizeof reg_exports / sizeof *reg_exports;
