#!/usr/bin/env python3
"""Writes src/wowsig.h: how 32-bit programs call each Windows function that Willows has (used by src/wow.c).

  tools/dev/mkwow.py            after adding exports to the kernel, or a line to EXTRA below: make all, this, make all again

Needs python-clang and the MinGW-w64 headers for both i686 and x86_64. The names come from the export tables in kernel64.elf, the
signatures from the headers, which are parsed once for 32 and once for 64 bits: a structure whose layout differs gets a list of its fields'
offsets in both, so that wow.c can convert it. A function that the headers do not have needs a line in EXTRA, or 32-bit programs do not get it
(the names left out are listed). Functions that need more than their signature says are written by hand in wow.c."""
import collections, os, re, struct, subprocess, sys
import clang.cindex as ci
from clang.cindex import CursorKind as K, TypeKind as T
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HEADERS = """winsock2 ws2tcpip windows winternl shellapi shlobj shlwapi commctrl commdlg mmsystem wininet psapi iphlpapi setupapi imm avrt tlhelp32
urlmon security uxtheme dwmapi bcrypt winver pathcch shellscalingapi stdio stdlib string math time io direct process wchar locale fcntl signal conio
sys/stat sys/utime mbstring userenv wincrypt sddl aclapi float fenv inttypes sys/timeb icmpapi""".split()
# name: signature, as in the output: "s" (stdcall) or "c" (cdecl), what it returns, then the parameters (see KINDS)
EXTRA = {
    "GetEnvironmentStringsA": "sN", "RtlGetVersion": "sIN", "RtlGetNtVersionNumbers": "svNNN", "RtlUnicodeToUTF8N": "sINININ", "RtlUTF8ToUnicodeN": "sINININ",
    "ProcessPrng": "sINN", "InetNtopA": "sNINNN", "InetPtonA": "sIINN", "IcmpCreateFile": "sN", "IcmpCloseHandle": "sIN", "SHGetPathFromIDList": "sINN", "SHCloneSpecialIDList": "sNNII",
    "NtClose": "sIN", "ZwClose": "sIN", "NtYieldExecution": "sI", "NtDelayExecution": "sIIN", "ZwDelayExecution": "sIIN", "GetUserNameExW": "sIINN",
    "RoInitialize": "sII", "RoUninitialize": "sv", "BrandingFormatString": "sNN", "IsThreadDesktopComposited": "sI", "PlaySound": "sINNI",
    "InterlockedIncrement": "sIN", "InterlockedDecrement": "sIN", "InterlockedExchange": "sINI", "InterlockedExchangeAdd": "sINI", "InterlockedCompareExchange": "sINII",
    "InterlockedCompareExchange64": "sLNLL", "GetModuleBaseNameA": "sINNNI", "GetModuleBaseNameW": "sINNNI", "GetModuleFileNameExA": "sINNNI", "GetModuleFileNameExW": "sINNNI",
    "EnumProcesses": "sININ", "_control87": "cIII", "_controlfp": "cIII", "_controlfp_s": "cINII", "_clearfp": "cI", "_statusfp": "cI", "_fpreset": "cv", "_wtoll": "cLN",
    "__set_app_type": "cvI", "__p__commode": "cN", "__p___wargc": "cN", "_amsg_exit": "cvI", "_set_new_mode": "cII", "_query_new_handler": "cN", "terminate": "cv", "rand_s": "cIN",
    "_lock": "cvI", "_unlock": "cvI", "_malloc_base": "cNN", "_free_base": "cvN", "_calloc_base": "cNNN", "_realloc_base": "cNNN", "_msize_base": "cNN", "_dclass": "cID", "_fdclass": "cIF",
    "_dsign": "cID", "_fdsign": "cIF", "_hypotf": "cFFF", "_wassert": "cvNNI", "_assert": "cvNNI", "__fpe_flt_rounds": "cI", "strtoimax": "cLNPI", "strtoumax": "cLNPI", "imaxabs": "cLL",
    "_open": "cINII", "_wopen": "cINII", "_sopen": "cINIII", "_wsopen": "cINIII", "WaitOnAddress": "sINNNI", "FlsSetValue": "sIIN", "SysAllocStringLen": "sNNI",
    "waveOutPrepareHeader": "sINNI", "waveOutUnprepareHeader": "sINNI", "waveOutWrite": "sINNI",
    "_findfirst": "cNNN", "_findnext": "cINN", "_wfindfirst": "cNNN", "_wfindnext": "cINN", "_findfirsti64": "cNNN", "_findnexti64": "cINN", "_wfindfirsti64": "cNNN", "_wfindnexti64": "cINN",
    "_callnewh": "cIN", "_seh_filter_exe": "cIIN", "_seh_filter_dll": "cIIN", "GetProcessMemoryInfo": "sINNI",
}
# DLLs whose other functions fail politely for a 32-bit program (pops)
LIBS = """kernel32 user32 gdi32 advapi32 shell32 ole32 oleaut32 comctl32 comdlg32 shlwapi winmm version ws2_32 wininet psapi uxtheme dwmapi imm32 setupapi
iphlpapi userenv crypt32 winspool urlmon msimg32 netapi32 mpr wtsapi32 powrprof secur32 oleacc bcrypt avrt winhttp gdiplus""".split()
# structures that no function names, but messages and wow.c's own functions need
STRUCTS = "CREATESTRUCTW WINDOWPOS NCCALCSIZE_PARAMS DRAWITEMSTRUCT MEASUREITEMSTRUCT DELETEITEMSTRUCT COMPAREITEMSTRUCT COPYDATASTRUCT NMHDR MENUITEMINFOW MDICREATESTRUCTW".split()
SKIP = {"RtlAddFunctionTable", "RtlUnwind", "RtlUnwindEx", "RtlVirtualUnwind", "RtlLookupFunctionEntry", "RtlCaptureContext"}
# DLLs with structures inside structures, which only 64-bit programs get (schannel.c, crypt32.c), except for these functions
ONLY64 = {"crypt32", "secur32"}; BUT = {"CryptStringToBinaryA", "CryptStringToBinaryW", "CryptBinaryToStringA", "CryptBinaryToStringW", "GetUserNameExW", "LsaGetUserName", "LsaFreeMemory"}
KINDS = dict(v=0, I=1, N=2, L=3, F=4, D=5, P=6, S=7, s=8, C=9, E=10, W=11, V=12, X=13, f=14, A=15)
"""v nothing; I 32 bits; N a number, handle or pointer as wide as an address (sign-extended: programs' memory is below 2 GB); L 64 bits, two words;
F float, D double; P points at one N; S points at a structure to convert there and back; s the same, only there (const); C a function of the
program; E, W the rest of the arguments follow a printf format of char, wchar_t; V, X a va_list for such a format; f a FILE*; A an array of N,
its length is the argument before."""

def kernel_exports(elf):
    d = open(elf, "rb").read(); sh = struct.unpack_from("<Q", d, 40)[0]
    secs = [struct.unpack_from("<IIQQQQ", d, sh + 64 * i) for i in range(struct.unpack_from("<H", d, 60)[0])]
    def off(a):
        for s in secs:
            if s[1] == 1 and s[3] <= a < s[3] + s[5]: return a - s[3] + s[4]
    def text(a): o = off(a); return d[o:d.index(b"\0", o)].decode()
    out = {}
    for l in subprocess.run(["nm", "-S", elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) != 4 or not p[3].endswith("exports") or p[3].endswith("nexports"): continue
        for i in range(int(p[1], 16) // 24):
            dl, nm, _ = struct.unpack_from("<QQQ", d, off(int(p[0], 16)) + 24 * i)
            if dl and nm: out.setdefault(text(nm), text(dl).lower())
    return out

def parse(target):
    inc = f"/usr/{target}/include"; cv = sorted(os.listdir("/usr/lib/clang"), key=lambda v: [int(x) for x in v.split(".") if x.isdigit()])[-1]
    src = "#define UNICODE\n#define _WIN32_WINNT 0x0A00\n#define SECURITY_WIN32\n" + "".join(f"#include <{h}.h>\n" for h in HEADERS)
    tu = ci.Index.create().parse("x.c", args=["-target", target.replace("-mingw32", "-windows-gnu"), "-w", "-fms-extensions", "-nostdinc", "-isystem", f"/usr/lib/clang/{cv}/include", "-isystem", inc], unsaved_files=[("x.c", src)])
    bad = [str(d) for d in tu.diagnostics if d.severity >= 3]
    if bad: print("\n".join(bad[:10]), file=sys.stderr)
    return {c.spelling: c for c in tu.cursor.get_children() if c.kind == K.FUNCTION_DECL}, tu

def pops(known):
    """the functions that Willows lacks: how many words of arguments each takes, from the import libraries (stdcall names say it: _Sleep@4)"""
    n = {}
    for l in LIBS:
        o = subprocess.run(["i686-w64-mingw32-nm", f"/usr/i686-w64-mingw32/lib/lib{l}.a"], capture_output=True, text=True).stdout
        for m in re.finditer(r" [TI] _(?:_imp__)?([A-Za-z]\w*)@(\d+)$", o, re.M):
            if m[1] not in known: n[m[1]] = int(m[2]) // 4
    by = collections.defaultdict(list)
    for k in sorted(n): by[n[k]].append(k)
    return by

def same(a, b):
    a, b = a.get_canonical(), b.get_canonical()
    if a.get_size() != b.get_size(): return False
    if a.kind == T.RECORD:
        x, y = list(a.get_fields()), list(b.get_fields())
        return len(x) == len(y) and all(p.get_field_offsetof() == q.get_field_offsetof() and same(p.type, q.type) for p, q in zip(x, y))
    if a.kind == T.CONSTANTARRAY: return same(a.element_type, b.element_type)
    return a.kind != T.POINTER

class Out:
    def __init__(s): s.structs = {}; s.slist = []; s.cbs = {}; s.clist = []
    def callback(s, a, b):
        """a, b: the function's type for 32 and 64 bits"""
        sig = s.func(a, b); key = tuple(sig)
        if key not in s.cbs: s.cbs[key] = len(s.clist); s.clist.append((sig, a.spelling))
        return s.cbs[key]
    def struct(s, a, b):
        a, b = a.get_canonical(), b.get_canonical(); name = a.spelling.replace("const ", "")
        if name in s.structs: return s.structs[name]
        ops = []
        try: s.fields(a, b, 0, 0, ops, True)
        except (ValueError, IndexError): s.structs[name] = None; print("not converted:", name); return None       # (other fields: CONTEXT ...)
        n = s.structs[name] = len(s.slist); s.slist.append(None)
        merged = []
        for o in ops:
            m = merged[-1] if merged else None
            if m and o[0] == m[0] == "copy" and o[1] == m[1] + m[3] and o[2] == m[2] + m[3]: m[3] += o[3]
            else: merged.append(list(o))
        s.slist[n] = (name, a.get_size(), b.get_size(), merged); return n
    def fields(s, a, b, o32, o64, ops, top=False):
        x = list(a.get_fields()); y = {f.spelling: f for f in b.get_fields()} if all(f.spelling for f in x) else None
        ys = list(b.get_fields())
        if a.get_declaration().kind == K.UNION_DECL:                                     # the member that takes the most room decides
            i = max(range(len(x)), key=lambda i: (ys[i].type.get_size(), x[i].type.get_size())); s.one(x[i], ys[i], x[i].type, ys[i].type, o32, o64, ops, False); return
        for i, f in enumerate(x):
            g = y[f.spelling] if y and f.spelling in y else ys[i]
            if f.is_bitfield():
                u = f.type.get_size(); o1 = o32 + f.get_field_offsetof() // 8 // u * u; o2 = o64 + g.get_field_offsetof() // 8 // u * u
                if ("copy", o1, o2, u) not in ops: ops.append(("copy", o1, o2, u))
                continue
            s.one(f, g, f.type, g.type, o32 + f.get_field_offsetof() // 8, o64 + g.get_field_offsetof() // 8, ops, top and i == 0)
    def one(s, f, g, p, q, o1, o2, ops, first):
        p, q = p.get_canonical(), q.get_canonical()
        if first and f.spelling in ("cbSize", "lStructSize", "dwSize", "cb", "nLength", "StructSize") and p.get_size() == 4: ops.append(("size", o1, o2, 4))
        elif p.kind == T.POINTER and p.get_pointee().get_canonical().kind == T.FUNCTIONPROTO: ops.append(("call", o1, o2, s.callback(p.get_pointee().get_canonical(), q.get_pointee().get_canonical())))
        elif p.kind == T.RECORD and not same(p, q): s.fields(p, q, o1, o2, ops)
        elif p.kind == T.CONSTANTARRAY and not same(p, q):
            e1, e2 = p.element_type.get_canonical(), q.element_type.get_canonical()
            if e1.kind != T.RECORD: ops.append(("wide", o1, o2, p.element_count))
            else:
                for i in range(p.element_count): s.fields(e1, e2, o1 + i * e1.get_size(), o2 + i * e2.get_size(), ops)
        elif p.get_size() == 4 and q.get_size() == 8: ops.append(("wide", o1, o2, 1))
        elif p.get_size() == q.get_size() > 0: ops.append(("copy", o1, o2, p.get_size()))
        elif p.get_size() > 0: raise ValueError(f"field {f.spelling}: {p.spelling}")
    def kind(s, p, q, prev_int):
        p, q = p.get_canonical(), q.get_canonical()
        if p.kind == T.VOID: return ["v"]
        if p.kind in (T.POINTER, T.INCOMPLETEARRAY, T.CONSTANTARRAY):
            if p.kind != T.POINTER: a, b = p.element_type, q.element_type
            else: a, b = p.get_pointee(), q.get_pointee()
            a, b = a.get_canonical(), b.get_canonical()
            if a.kind == T.FUNCTIONPROTO: return ["C", s.callback(a, b)]
            if a.kind == T.RECORD:
                nm = a.spelling.replace("const ", "")
                if nm == "struct _iobuf": return ["f"]
                if a.get_size() <= 0 or same(a, b) or nm.startswith("struct I") and nm[8:9].isupper(): return ["N"]
                n = s.struct(a, b); return ["N"] if n is None else ["s" if a.is_const_qualified() else "S", n]
            if a.kind not in (T.VOID, T.FUNCTIONNOPROTO) and a.get_size() == 4 and b.get_size() == 8: return ["A" if a.is_const_qualified() and prev_int else "P"]
            return ["N"]
        if p.kind == T.FLOAT: return ["F"]
        if p.kind in (T.DOUBLE, T.LONGDOUBLE): return ["D"]
        n, m = p.get_size(), q.get_size()
        if n == 4 and m == 8: return ["N"]
        if n == 8: return ["L"]
        if n in (1, 2, 4): return ["I"]
        raise ValueError(p.spelling)
    def func(s, a, b, lists=()):
        """lists: which parameters are a va_list (the canonical type only says char *, so the declaration has to be asked)"""
        sig = ["s" if "stdcall" in a.spelling else "c"] + s.kind(a.get_result(), b.get_result(), False); A, B = list(a.argument_types()), list(b.argument_types())
        for i, (p, q) in enumerate(zip(A, B)):
            if i in lists:
                fmt = next((t for t in reversed(A[:i]) if t.get_canonical().kind == T.POINTER and t.get_canonical().get_pointee().is_const_qualified()), None)
                sig.append("X" if fmt and fmt.get_canonical().get_pointee().get_size() == 2 else "V"); continue
            sig += s.kind(p, q, i > 0 and A[i - 1].get_canonical().kind in (T.ULONG, T.UINT, T.INT))
        if a.kind == T.FUNCTIONPROTO and a.is_function_variadic():
            f = A[-1].get_canonical(); sig.append("W" if f.kind == T.POINTER and f.get_pointee().get_size() == 2 else "E")
        return sig

def main():
    names = kernel_exports(os.path.join(ROOT, "kernel64.elf")); f32, _t1 = parse("i686-w64-mingw32"); f64, _t2 = parse("x86_64-w64-mingw32"); out = Out(); funcs = {}; left = []
    for n in sorted(names):
        if n in SKIP or n.startswith("Willows") or (names[n] in ONLY64 and n not in BUT): continue
        a, b = f32.get(n), f64.get(n)
        if n in EXTRA: funcs[n] = list(EXTRA[n]); continue
        try:
            if a is None or b is None: raise ValueError("not in the headers")
            funcs[n] = out.func(a.type.get_canonical(), b.type.get_canonical(), [i for i, p in enumerate(b.get_arguments()) if p.type.spelling in ("va_list", "__builtin_va_list", "__gnuc_va_list", "__ms_va_list")])
        except ValueError as e: left.append(f"{n}" if "headers" in str(e) else f"{n} ({e})")
    def types(tu): return {c.spelling: c.underlying_typedef_type for c in tu.cursor.get_children() if c.kind == K.TYPEDEF_DECL and c.spelling in STRUCTS}
    a, b = types(_t1), types(_t2)
    for n in STRUCTS: out.struct(a[n], b[n])
    pool = []; at = {}
    def put(sig):                                                                          # flags, result, number of parameters, parameters
        by, n, i = [], 0, 2
        r = [KINDS[sig[1]]]
        if sig[1] in "SsC": i = 3; r = [KINDS["N"]]                                   # (a pointer that comes back is only a pointer)
        while i < len(sig):
            by.append(KINDS[sig[i]]); n += 1
            if sig[i] in "SsC": i += 1; by.append(sig[i])
            i += 1
        t = tuple([1 if sig[0] == "c" else 0] + r + [n] + by)
        if t not in at: at[t] = len(pool); pool.extend(t)
        return at[t]
    cb = [(put(sig), sp) for sig, sp in out.clist]; rows = [(n, put(s)) for n, s in funcs.items()]
    assert len(out.slist) < 256 and len(cb) < 256
    w = ["/* written by tools/dev/mkwow.py from the MinGW-w64 headers: how 32-bit programs call Windows functions (wow.c). Do not edit. */"]
    w.append("static const u8 wow_pool[]={"); w += ["  " + ",".join(map(str, pool[i:i + 60])) + "," for i in range(0, len(pool), 60)]; w.append("};")
    w.append("static const struct { const char *name; u16 sig; } wow_sigs[]={      /* sorted */")
    line = ""
    for n, p in sorted(rows, key=lambda r: r[0].encode()):
        e = f'{{"{n}",{p}}},'
        if len(line) + len(e) > 160: w.append("  " + line); line = ""
        line += e
    w += ["  " + line, "};", "static const u16 wow_cbs[]={      /* functions of programs that Windows calls */"]
    for i, (p, sp) in enumerate(cb): w.append(f"  {p},{'':4}/* {i}: {sp.replace('__attribute__((stdcall))', '').strip()} */")
    w.append("};"); kinds = {"copy": 0, "wide": 1, "call": 2, "size": 3}; ops = []; rows = []
    for i, (n, a, b, o) in enumerate(out.slist):
        rows.append(f'  {{{a},{b},{len(ops)},{len(o)}}},{"":4}/* {i}: {n} */'); ops += [(kinds[k], *r) for k, *r in o]
    w.append("static const struct wow_field { u8 kind; u16 o32, o64, n; } wow_fields[]={      /* kind: 0 n bytes, 1 n numbers as wide as an address, 2 a function (wow_cbs[n]), 3 the structure's size */")
    for i in range(0, len(ops), 12): w.append("  " + "".join("{%d,%d,%d,%d}," % x for x in ops[i:i + 12]))
    w += ["};", "static const struct { u16 s32, s64, first, n; } wow_structs[]={"] + rows + ["};"]
    w.append("enum {" + ",".join("WS_" + s[0].replace("struct ", "").replace("union ", "").replace(" ", "_").strip("_") + f"={i}" for i, s in enumerate(out.slist) if "(" not in s[0]) + "};")
    by = pops(set(funcs)); w.append("static const struct { u8 n; const char *names; } wow_pops[]={      /* functions that Willows does not have: words of arguments, names */")
    for n in sorted(by):
        w.append(f"  {{{n},"); line = " "
        for k in by[n]:
            if len(line) + len(k) > 170: w.append(f'   "{line}"'); line = ""
            line += k + " "
        w.append(f'   "{line}"}},')
    w.append("};")
    open(os.path.join(ROOT, "src", "wowsig.h"), "w").write("\n".join(w) + "\n")
    print(f"src/wowsig.h: {len(funcs)} functions, {len(cb)} callback types, {len(out.slist)} structures, {len(pool)} bytes of signatures")
    print("left out:", " ".join(left))
main()
