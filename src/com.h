#pragma once
/* COM objects in C++ (wasapi.cpp, shellapi.cpp): classes whose virtual functions (ms_abi) line up with the COM interfaces' vtables. They live
   in the program's heap, so they go when it exits. A new file with such classes must be named in linker.ld: programs call through the vtables,
   which get gates when several CPU cores run (gate_tables in smp.c). */
#include "cxx.h"

#define COMCALL __attribute__((ms_abi))
typedef long HRESULT;
struct GUID { u32 a; u16 b, c; u8 d[8]; };
static inline bool eq(const void *x, const GUID &g){ return x && !memcmp(x,&g,16); }
#define S_OK 0
#define S_FALSE 1
#define E_NOINTERFACE ((HRESULT)0x80004002)
#define E_POINTER ((HRESULT)0x80004003)
#define E_NOTIMPL ((HRESULT)0x80004001)
#define E_FAIL ((HRESULT)0x80004005)
#define E_INVALIDARG ((HRESULT)0x80070057)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_NOTFOUND ((HRESULT)0x80070490)
#define REGDB_E_CLASSNOTREG ((HRESULT)0x80040154)
static const GUID IID_IUnknown={0x00000000,0x0000,0x0000,{0xC0,0,0,0,0,0,0,0x46}};
static const GUID IID_IPropertyStore={0x886D8EEB,0x8CF2,0x4446,{0x8D,0x02,0xCD,0xBA,0x1D,0xBD,0xCF,0x99}};

static inline void *task_alloc(u64 n){ return ((void *(COMCALL *)(u64))win32_resolve("ole32","CoTaskMemAlloc"))(n); }

/* objects in the program's heap: freed by Release, or with the program */
template<class T> static T *make(){ void *p=heap_alloc_prog(sizeof(T)); if(!p) return nullptr; memset(p,0,sizeof(T)); return new(p) T(); }
#define REFCOUNT(T) u32 refs=1; \
  u32 COMCALL AddRef() override { return ++refs; } \
  u32 COMCALL Release() override { u32 r=--refs; if(!r){ gone(); heap_free(this); } return r; }

struct IUnk { virtual HRESULT COMCALL QueryInterface(const GUID *iid, void **out)=0; virtual u32 COMCALL AddRef()=0; virtual u32 COMCALL Release()=0; };
template<class I> static HRESULT answer(I *self, const GUID *iid, void **out, const GUID &mine, const GUID *also=nullptr, const GUID *also2=nullptr){
  if(!out) return E_POINTER;
  if(eq(iid,IID_IUnknown) || eq(iid,mine) || (also && eq(iid,*also)) || (also2 && eq(iid,*also2))){ self->AddRef(); *out=self; return S_OK; }
  *out=nullptr; return E_NOINTERFACE;
}
