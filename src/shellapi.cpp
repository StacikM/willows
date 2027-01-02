/* shellapi.cpp: how programs get into the Start menu, onto the desktop and into the dock, as they do on Windows: shortcut objects (CoCreateInstance of
   CLSID_ShellLink, saved as .lnk files: src/rust/src/shell.rs has the format, launch.inc shows them), the taskbar (ITaskbarList: progress bars,
   small pictures on a button, hidden buttons; src/notify.inc), and the item id lists installers ask for folders with. */
#include "com.h"

namespace {                                                          /* (its class names must not meet those of wasapi.cpp) */
const GUID CLSID_ShellLink={0x00021401,0x0000,0x0000,{0xC0,0,0,0,0,0,0,0x46}};
const GUID IID_IShellLinkW={0x000214F9,0x0000,0x0000,{0xC0,0,0,0,0,0,0,0x46}};
const GUID IID_IShellLinkA={0x000214EE,0x0000,0x0000,{0xC0,0,0,0,0,0,0,0x46}};
const GUID IID_IPersist={0x0000010C,0x0000,0x0000,{0xC0,0,0,0,0,0,0,0x46}};
const GUID IID_IPersistFile={0x0000010B,0x0000,0x0000,{0xC0,0,0,0,0,0,0,0x46}};
const GUID CLSID_TaskbarList={0x56FDF344,0xFD6D,0x11D0,{0x95,0x8A,0x00,0x60,0x97,0xC9,0xA0,0x90}};
const GUID IID_ITaskbarList={0x56FDF342,0xFD6D,0x11D0,{0x95,0x8A,0x00,0x60,0x97,0xC9,0xA0,0x90}};
const GUID IID_ITaskbarList2={0x602D4995,0xB13A,0x429B,{0xA6,0x6E,0x19,0x35,0xE4,0x4F,0x43,0x17}};
const GUID IID_ITaskbarList3={0xEA1AFB91,0x9E28,0x4B86,{0x90,0xE9,0x9E,0x9F,0x8A,0x5E,0xEF,0xAF}};
const GUID IID_ITaskbarList4={0xC43DC798,0x95D1,0x4BEA,{0x90,0x30,0xBB,0x99,0xE2,0x98,0x3A,0x1A}};
#define E_FILE_NOT_FOUND ((HRESULT)0x80070002)
#define E_PATH_NOT_FOUND ((HRESULT)0x80070003)

/* text in either width: C is char or u16 */
template<class C, class D> bool put(D *out, int max, const C *s){          /* false: it did not fit */
  if(!out || max<=0) return false;
  if constexpr(sizeof(C)==sizeof(D)){ int i=0; for(;s && s[i] && i<max-1;i++) out[i]=(D)s[i]; out[i]=0; return !s || !s[i]; }
  else if constexpr(sizeof(C)==1) return !s? (out[0]=0,true) : u8to16((const char*)s,(u16*)out,max)==u8len16((const char*)s);
  else { int k=u16to8((const u16*)s,(char*)out,max); int n=0, m=0; for(;s && s[n];n++); const char *p=(const char*)out; while(*p) m+= u8next(&p)>=0x10000? 2 : 1; (void)k; return m>=n; }
}

/* ---- item id lists: here one item with the path in it ---- */
template<class C> u8 *pidl_of(const C *path){                        /* cb (2 bytes), "WP", the path; then an empty item */
  int n=0; while(path[n]) n++; u32 cb=(u32)(4+(n+1)*2); u8 *p= n<1024? (u8*)task_alloc(cb+2) : nullptr; if(!p) return nullptr;
  *(u16*)p=(u16)cb; p[2]='W'; p[3]='P'; put((u16*)(p+4),n+1,path); *(u16*)(p+cb)=0; return p;
}
const u16 *pidl_path(const u8 *p){ return p && *(const u16*)p>6 && p[2]=='W' && p[3]=='P'? (const u16*)(p+4) : nullptr; }

/* ---- shortcuts ---- */
struct IPropertyStore : IUnk {
  virtual HRESULT COMCALL GetCount(u32 *n)=0; virtual HRESULT COMCALL GetAt(u32 i, u8 *key)=0; virtual HRESULT COMCALL GetValue(const u8 *key, u8 *pv)=0;
  virtual HRESULT COMCALL SetValue(const u8 *key, const u8 *pv)=0; virtual HRESULT COMCALL Commit()=0;
};
/* properties of a shortcut or a window (the program's "app id", how its button is started again): taken, not used, not told back */
#define NO_PROPERTIES \
  HRESULT COMCALL GetCount(u32 *n) override { if(!n) return E_POINTER; *n=0; return S_OK; } \
  HRESULT COMCALL GetAt(u32, u8 *) override { return E_INVALIDARG; } \
  HRESULT COMCALL GetValue(const u8 *, u8 *pv) override { if(!pv) return E_POINTER; memset(pv,0,24); return S_OK; }      /* VT_EMPTY */ \
  HRESULT COMCALL SetValue(const u8 *, const u8 *) override { return S_OK; } \
  HRESULT COMCALL Commit() override { return S_OK; }
struct WindowProps final : IPropertyStore {
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return answer(this,iid,out,IID_IPropertyStore); }
  REFCOUNT(WindowProps)
  NO_PROPERTIES
  void gone(){}
};
template<class C> struct IShellLink : IUnk {                          /* the order of the functions is Windows' */
  virtual HRESULT COMCALL GetPath(C *out, i32 max, u8 *find, u32 fl)=0;
  virtual HRESULT COMCALL GetIDList(u8 **out)=0; virtual HRESULT COMCALL SetIDList(const u8 *p)=0;
  virtual HRESULT COMCALL GetDescription(C *out, i32 max)=0; virtual HRESULT COMCALL SetDescription(const C *s)=0;
  virtual HRESULT COMCALL GetWorkingDirectory(C *out, i32 max)=0; virtual HRESULT COMCALL SetWorkingDirectory(const C *s)=0;
  virtual HRESULT COMCALL GetArguments(C *out, i32 max)=0; virtual HRESULT COMCALL SetArguments(const C *s)=0;
  virtual HRESULT COMCALL GetHotkey(u16 *k)=0; virtual HRESULT COMCALL SetHotkey(u16 k)=0;
  virtual HRESULT COMCALL GetShowCmd(i32 *c)=0; virtual HRESULT COMCALL SetShowCmd(i32 c)=0;
  virtual HRESULT COMCALL GetIconLocation(C *out, i32 max, i32 *index)=0; virtual HRESULT COMCALL SetIconLocation(const C *s, i32 index)=0;
  virtual HRESULT COMCALL SetRelativePath(const C *s, u32 r)=0; virtual HRESULT COMCALL Resolve(u64 hwnd, u32 fl)=0; virtual HRESULT COMCALL SetPath(const C *s)=0;
};
struct IPersistFile : IUnk {
  virtual HRESULT COMCALL GetClassID(GUID *g)=0; virtual HRESULT COMCALL IsDirty()=0; virtual HRESULT COMCALL Load(const u16 *file, u32 mode)=0;
  virtual HRESULT COMCALL Save(const u16 *file, i32 remember)=0; virtual HRESULT COMCALL SaveCompleted(const u16 *file)=0; virtual HRESULT COMCALL GetCurFile(u16 **out)=0;
};
struct ShellLink final : IShellLink<u16>, IShellLink<char>, IPersistFile, IPropertyStore {
  struct lnk l; char file[FS_PATH+4]; bool changed;
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override {
    if(!out) return E_POINTER; void *p=nullptr;
    if(eq(iid,IID_IUnknown) || eq(iid,IID_IShellLinkW)) p=static_cast<IShellLink<u16>*>(this); else if(eq(iid,IID_IShellLinkA)) p=static_cast<IShellLink<char>*>(this);
    else if(eq(iid,IID_IPersistFile) || eq(iid,IID_IPersist)) p=static_cast<IPersistFile*>(this); else if(eq(iid,IID_IPropertyStore)) p=static_cast<IPropertyStore*>(this);
    *out=p; if(!p) return E_NOINTERFACE; ++refs; return S_OK;
  }
  REFCOUNT(ShellLink)
  NO_PROPERTIES
  void gone(){}
  template<class C> HRESULT set(u16 *to, int max, const C *s){ put(to,max,s); changed=true; return S_OK; }
  template<class C> HRESULT get(C *out, i32 max, const u16 *s){ if(!out || max<=0) return E_INVALIDARG; put(out,max,s); return S_OK; }
  template<class C> HRESULT path(C *out, i32 max, u8 *find){ if(find) memset(find,0,sizeof(C)==1? 320 : 592); if(out && max>0) put(out,max,l.target); return l.target[0]? S_OK : S_FALSE; }
  template<class C> HRESULT target(const C *s){                      /* (some programs pass it in quotes) */
    if(!s) return E_INVALIDARG; int q= s[0]=='"'; set(l.target,260,s+q); if(q) for(int i=0;l.target[i];i++) if(l.target[i]=='"') l.target[i]=0; return S_OK; }

#define BOTH(C) \
  HRESULT COMCALL GetPath(C *out, i32 max, u8 *find, u32) override { return path(out,max,find); } \
  HRESULT COMCALL GetDescription(C *out, i32 max) override { return get(out,max,l.note); } \
  HRESULT COMCALL SetDescription(const C *s) override { return set(l.note,260,s); } \
  HRESULT COMCALL GetWorkingDirectory(C *out, i32 max) override { return get(out,max,l.dir); } \
  HRESULT COMCALL SetWorkingDirectory(const C *s) override { return set(l.dir,260,s); } \
  HRESULT COMCALL GetArguments(C *out, i32 max) override { return get(out,max,l.args); } \
  HRESULT COMCALL SetArguments(const C *s) override { return set(l.args,1040,s); } \
  HRESULT COMCALL GetIconLocation(C *out, i32 max, i32 *index) override { if(index) *index=l.icon_index; return get(out,max,l.icon); } \
  HRESULT COMCALL SetIconLocation(const C *s, i32 index) override { l.icon_index=index; return set(l.icon,260,s); } \
  HRESULT COMCALL SetRelativePath(const C *, u32) override { return S_OK; } \
  HRESULT COMCALL SetPath(const C *s) override { return target(s); }
  BOTH(u16)
  BOTH(char)
#undef BOTH
  HRESULT COMCALL GetIDList(u8 **out) override { if(!out) return E_POINTER; *out= l.target[0]? pidl_of(l.target) : nullptr; return *out? S_OK : S_FALSE; }
  HRESULT COMCALL SetIDList(const u8 *p) override { const u16 *s=pidl_path(p); return s? target(s) : E_INVALIDARG; }
  HRESULT COMCALL GetHotkey(u16 *k) override { if(!k) return E_POINTER; *k=(u16)l.hotkey; return S_OK; }
  HRESULT COMCALL SetHotkey(u16 k) override { l.hotkey=k; changed=true; return S_OK; }
  HRESULT COMCALL GetShowCmd(i32 *c) override { if(!c) return E_POINTER; *c= l.show? (i32)l.show : 1; return S_OK; }
  HRESULT COMCALL SetShowCmd(i32 c) override { l.show=(u32)c; changed=true; return S_OK; }
  HRESULT COMCALL Resolve(u64, u32) override { char t[FS_PATH+4]; put(t,(int)sizeof t,l.target); return fs_find(t) || fs_isdir(t)? S_OK : S_FALSE; }

  HRESULT COMCALL GetClassID(GUID *g) override { if(!g) return E_POINTER; *g=CLSID_ShellLink; return S_OK; }
  HRESULT COMCALL IsDirty() override { return changed? S_OK : S_FALSE; }
  HRESULT COMCALL Load(const u16 *name, u32) override {
    if(!name) return E_INVALIDARG; char t[FS_PATH+4]; if(!put(t,(int)sizeof t,name)) return E_FILE_NOT_FOUND;
    struct ramfile *f=fs_find(t); if(!f || f->isdir) return E_FILE_NOT_FOUND; if(f->size>1u<<20 || !fs_load(f) || !lnk_read(f->data,f->size,&l)){ memset(&l,0,sizeof l); return E_FAIL; }
    memcpy(file,t,sizeof file); changed=false; return S_OK;
  }
  HRESULT COMCALL Save(const u16 *name, i32 remember) override {
    char t[FS_PATH+4]; if(name){ if(!put(t,(int)sizeof t,name)) return E_PATH_NOT_FOUND; } else memcpy(t,file,sizeof t); if(!t[0]) return E_INVALIDARG;
    kern::unique<u8> room(static_cast<u8*>(heap_alloc(16384))); if(!room) return E_OUTOFMEMORY;
    u64 n=lnk_write(&l,room.get(),16384); if(!n) return E_FAIL;
    struct ramfile *f=fs_create(t); if(!f){ kdbg("  [shell!] cannot save the shortcut %s\n",t); return E_PATH_NOT_FOUND; }
    if(fs_append(f,room.get(),n)) return (HRESULT)0x80070070; fs_flush();                      /* ERROR_DISK_FULL */
    if(!name || remember){ memcpy(file,t,sizeof file); changed=false; } return S_OK;
  }
  HRESULT COMCALL SaveCompleted(const u16 *) override { return S_OK; }
  HRESULT COMCALL GetCurFile(u16 **out) override {
    if(!out) return E_POINTER; const char *s= file[0]? file : "*.lnk"; int n=(int)strlen(s)+1; *out=(u16*)task_alloc((u64)n*2); if(!*out) return E_OUTOFMEMORY; put(*out,n,s); return file[0]? S_OK : S_FALSE; }
};

/* ---- ITaskbarList 1 to 4 ---- */
struct TaskbarList final : IUnk {
  HRESULT COMCALL QueryInterface(const GUID *iid, void **out) override { return eq(iid,IID_ITaskbarList4)? answer(this,iid,out,IID_ITaskbarList4) : answer(this,iid,out,IID_ITaskbarList,&IID_ITaskbarList2,&IID_ITaskbarList3); }
  REFCOUNT(TaskbarList)
  void gone(){}
  static HRESULT was(int ok){ return ok? S_OK : E_INVALIDARG; }
  virtual HRESULT COMCALL HrInit(){ return S_OK; }
  virtual HRESULT COMCALL AddTab(u64 h){ return was(wm_tab(h,1)); }
  virtual HRESULT COMCALL DeleteTab(u64 h){ return was(wm_tab(h,0)); }
  virtual HRESULT COMCALL ActivateTab(u64 h){ return was(wm_activate(h)); }
  virtual HRESULT COMCALL SetActiveAlt(u64){ return S_OK; }
  virtual HRESULT COMCALL MarkFullscreenWindow(u64, i32){ return S_OK; }
  virtual HRESULT COMCALL SetProgressValue(u64 h, u64 done, u64 total){ return was(wm_progress(h,-1,done,total)); }
  virtual HRESULT COMCALL SetProgressState(u64 h, u32 state){ return was(wm_progress(h,(int)(state&15),0,0)); }
  virtual HRESULT COMCALL RegisterTab(u64, u64){ return S_OK; }          /* a button for every document of a window: not here */
  virtual HRESULT COMCALL UnregisterTab(u64){ return S_OK; }
  virtual HRESULT COMCALL SetTabOrder(u64, u64){ return S_OK; }
  virtual HRESULT COMCALL SetTabActive(u64, u64, u32){ return S_OK; }
  virtual HRESULT COMCALL ThumbBarAddButtons(u64, u32, const u8 *){ return S_OK; }        /* buttons in the preview, which the dock does not have */
  virtual HRESULT COMCALL ThumbBarUpdateButtons(u64, u32, const u8 *){ return S_OK; }
  virtual HRESULT COMCALL ThumbBarSetImageList(u64, u64){ return S_OK; }
  virtual HRESULT COMCALL SetOverlayIcon(u64 h, u64 icon, const u16 *){ return was(wm_overlay(h,icon)); }
  virtual HRESULT COMCALL SetThumbnailTooltip(u64, const u16 *){ return S_OK; }
  virtual HRESULT COMCALL SetThumbnailClip(u64, const i32 *){ return S_OK; }
  virtual HRESULT COMCALL SetTabProperties(u64, u32){ return S_OK; }
};
template<class T> HRESULT create(const u8 *iid, void **out){ T *o=make<T>(); if(!o) return E_OUTOFMEMORY; HRESULT r=o->QueryInterface((const GUID*)iid,out); o->Release(); return r; }

/* ---- plain functions ---- */
u16 app_ids[MAXPROC][130];                                           /* SetCurrentProcessExplicitAppUserModelID: told back, nothing else depends on it */
HRESULT COMCALL sh_SetAppId(const u16 *id){ if(!id) return E_INVALIDARG; return put(app_ids[cur->pid],130,id)? S_OK : E_INVALIDARG; }
HRESULT COMCALL sh_GetAppId(u16 **out){ if(!out) return E_POINTER; *out=nullptr; const u16 *s=app_ids[cur->pid]; if(!s[0]) return E_FAIL; *out=(u16*)task_alloc(260); if(!*out) return E_OUTOFMEMORY; put(*out,130,s); return S_OK; }
void COMCALL sh_ChangeNotify(i32, u32, const void *, const void *){}   /* "files changed": the Start menu and the desktop notice by themselves */
void COMCALL sh_AddToRecentDocs(u32, const void *){}
HRESULT COMCALL sh_StoreForWindow(u64, const u8 *iid, void **out){ if(!out) return E_POINTER; return create<WindowProps>(iid,out); }
i32 COMCALL sh_PathFromIDListW(const u8 *p, u16 *out){ const u16 *s=pidl_path(p); if(!s || !out) return 0; return put(out,260,s); }
i32 COMCALL sh_PathFromIDListA(const u8 *p, char *out){ const u16 *s=pidl_path(p); if(!s || !out) return 0; return put(out,260,s); }
HRESULT COMCALL sh_SpecialFolderLocation(u64, i32 csidl, u8 **out){
  if(!out) return E_POINTER; *out=nullptr; char t[260]; HRESULT r=((HRESULT (COMCALL *)(u64,i32,u64,u32,char*))win32_resolve("shell32","SHGetFolderPathA"))(0,csidl,0,0,t); if(r) return r;
  *out=pidl_of(t); return *out? S_OK : E_OUTOFMEMORY; }
u8 *COMCALL sh_CloneSpecialIDList(u64, i32 csidl, i32){ u8 *p; return sh_SpecialFolderLocation(0,csidl,&p)? nullptr : p; }      /* ordinal 89 (NSIS) */
HRESULT COMCALL sh_FolderLocation(u64, i32 csidl, u64, u32, u8 **out){ return sh_SpecialFolderLocation(0,csidl,out); }
u8 *COMCALL sh_ILCreateFromPathW(const u16 *s){ return s? pidl_of(s) : nullptr; }
u8 *COMCALL sh_ILCreateFromPathA(const char *s){ return s? pidl_of(s) : nullptr; }
void COMCALL sh_ILFree(u8 *p){ if(p) ((void (COMCALL *)(void*))win32_resolve("ole32","CoTaskMemFree"))(p); }
}

extern "C" void shellapi_cleanup(int pid){ if(pid>=0 && pid<MAXPROC) app_ids[pid][0]=0; }       /* (wm_cleanup: the program is gone) */
extern "C" long shellapi_create(const u8 *clsid, const u8 *iid, void **out){   /* CoCreateInstance (win32y.c) */
  if(eq(clsid,CLSID_ShellLink)) return create<ShellLink>(iid,out);
  if(eq(clsid,CLSID_TaskbarList)) return create<TaskbarList>(iid,out);
  return REGDB_E_CLASSNOTREG;
}
extern "C" const kexport shellapi_exports[]; extern "C" const unsigned shellapi_nexports;
const kexport shellapi_exports[] = {
  {"shell32","SetCurrentProcessExplicitAppUserModelID",(void*)sh_SetAppId}, {"shell32","GetCurrentProcessExplicitAppUserModelID",(void*)sh_GetAppId},
  {"shell32","SHChangeNotify",(void*)sh_ChangeNotify}, {"shell32","SHAddToRecentDocs",(void*)sh_AddToRecentDocs}, {"shell32","SHGetPropertyStoreForWindow",(void*)sh_StoreForWindow},
  {"shell32","SHGetPathFromIDListW",(void*)sh_PathFromIDListW}, {"shell32","SHGetPathFromIDListA",(void*)sh_PathFromIDListA}, {"shell32","SHGetPathFromIDList",(void*)sh_PathFromIDListA},
  {"shell32","SHGetSpecialFolderLocation",(void*)sh_SpecialFolderLocation}, {"shell32","SHGetFolderLocation",(void*)sh_FolderLocation}, {"shell32","SHCloneSpecialIDList",(void*)sh_CloneSpecialIDList},
  {"shell32","ILCreateFromPathW",(void*)sh_ILCreateFromPathW}, {"shell32","ILCreateFromPathA",(void*)sh_ILCreateFromPathA}, {"shell32","ILFree",(void*)sh_ILFree},
};
const unsigned shellapi_nexports = sizeof shellapi_exports / sizeof *shellapi_exports;
