/* usbtest: USB drives as D:, E:, ... (TESTS.sh plugs pretend ones in; tools/dev/fatimages.sh makes them).
     usbtest list D: [file]     every file on it, "path size fnv1a", like the lists fatimages.sh writes (into a file: a long list is too much for the Terminal's >)
     usbtest copy D: C:\Temp\x  copies the files in D:\ (not its folders) and lists the copies the same way
     usbtest check D:           what Windows programs are told about a drive, and that one that can only be read refuses everything; changes nothing
     usbtest write D:           makes, changes, moves and deletes files and folders in D:\usbtest, and leaves some of them there (TESTS.sh has Linux's fsck look at the stick afterwards)
     usbtest big D: 300         a file of 300 MB there and back
     usbtest wait D: 1 60       waits until D: is there (0: gone), at most 60 seconds
     usbtest pull D: big.bin    keeps a file open until the drive is pulled out: reading it must then fail, and nothing worse */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "winui.h"
IMP(kernel32, DWORD, GetLogicalDrives, (void))
IMP(kernel32, UINT, GetDriveTypeA, (const char*))
IMP(kernel32, BOOL, GetVolumeInformationA, (const char*, char*, DWORD, DWORD*, DWORD*, DWORD*, char*, DWORD))
IMP(kernel32, DWORD, GetFullPathNameA, (const char*, DWORD, char*, char**))
IMP(kernel32, DWORD, GetTickCount, (void))
IMP(kernel32, BOOL, MoveFileExA, (const char*, const char*, DWORD))
#define NONE ((HANDLE)~0ull)
typedef unsigned long long U64;
static unsigned char buf[300001];
static int passed, failed; static HANDLE list = NONE;
static void check(const char *what, int ok){ if(ok) passed++; else { failed++; printf("FAIL: %s (error %u)\n", what, API(kernel32, GetLastError)()); } }
static void sum(const char *file, const char *shown){
  HANDLE h = API(kernel32, CreateFileA)(file, 0x80000000u, 1, 0, 3, 0, 0); if(h == NONE){ printf("%s cannot be opened\n", shown); return; }
  U64 s = 0xcbf29ce484222325ull, size = 0; for(;;){ DWORD n = 0; if(!API(kernel32, ReadFile)(h, buf, sizeof buf, &n, 0)){ printf("%s cannot be read\n", shown); break; } if(!n) break;
    for(DWORD i = 0; i < n; i++) s = (s ^ buf[i]) * 0x100000001b3ull; size += n; }
  API(kernel32, CloseHandle)(h); char t[500]; int n = snprintf(t, sizeof t, "%s %llu %llx\n", shown, size, s); DWORD w;
  if(list != NONE) API(kernel32, WriteFile)(list, t, (DWORD)n, &w, 0); else printf("%s", t);
}
static void walk(const char *dir, int skip, int depth){
  char p[400]; WIN32_FIND_DATAA fd; snprintf(p, sizeof p, "%s\\*", dir); HANDLE h = API(kernel32, FindFirstFileA)(p, &fd); if(h == NONE || depth > 12) return;
  do { if(!strcmp(fd.name, ".") || !strcmp(fd.name, "..")) continue; snprintf(p, sizeof p, "%s\\%s", dir, fd.name);
    if(fd.attr & 0x10){ walk(p, skip, depth + 1); continue; }
    char shown[400]; snprintf(shown, sizeof shown, "%s", p + skip); for(char *q = shown; *q; q++) if(*q == '\\') *q = '/'; sum(p, shown);
  } while(API(kernel32, FindNextFileA)(h, &fd)); API(kernel32, FindClose)(h);
}
static void copy(const char *from, const char *to){
  char p[400], q[400]; WIN32_FIND_DATAA fd; API(kernel32, CreateDirectoryA)(to, 0); snprintf(p, sizeof p, "%s\\*", from); HANDLE h = API(kernel32, FindFirstFileA)(p, &fd); if(h == NONE) return;
  do { if(fd.attr & 0x10) continue; snprintf(p, sizeof p, "%s\\%s", from, fd.name); snprintf(q, sizeof q, "%s\\%s", to, fd.name);
    if(!API(kernel32, CopyFileA)(p, q, 1)) printf("%s cannot be copied (error %u)\n", fd.name, API(kernel32, GetLastError)()); } while(API(kernel32, FindNextFileA)(h, &fd));
  API(kernel32, FindClose)(h); walk(to, (int)strlen(to), 0);
}
static int refused(BOOL r){ return !r && API(kernel32, GetLastError)() == 19; }                   /* ERROR_WRITE_PROTECT */
static void checks(const char *d){
  char p[300], b[300], root[8]; snprintf(root, sizeof root, "%s\\", d); WIN32_FIND_DATAA fd; char first[260] = "";
  check("GetLogicalDrives", API(kernel32, GetLogicalDrives)() >> (d[0] - 'A') & 1); check("GetDriveType: removable", API(kernel32, GetDriveTypeA)(root) == 2);
  check("GetDriveType: C: is fixed", API(kernel32, GetDriveTypeA)("C:\\") == 3); check("GetDriveType: Y: is not there", API(kernel32, GetDriveTypeA)("Y:\\") == 1);
  DWORD flags = 0; b[0] = 0; check("GetVolumeInformation", API(kernel32, GetVolumeInformationA)(root, b, sizeof b, 0, 0, &flags, 0, 0)); printf("label: %s\n", b); int ro = (flags & 0x80000) != 0; DWORD attr = ro ? 1 : 0x80;
  U64 total = 0, left = 1; check("GetDiskFreeSpaceEx", API(kernel32, GetDiskFreeSpaceExA)(root, &left, &total, 0) && total && left < total && !left == ro);
  snprintf(p, sizeof p, "%s*", root); HANDLE h = API(kernel32, FindFirstFileA)(p, &fd); check("FindFirstFile", h != NONE);
  if(h != NONE){ check("the root lists no .", strcmp(fd.name, ".")); do if(!(fd.attr & 0x10)) snprintf(first, sizeof first, "%s", fd.name); while(API(kernel32, FindNextFileA)(h, &fd)); API(kernel32, FindClose)(h); }
  snprintf(p, sizeof p, "%s%s", root, first); check("an existing file's attributes", API(kernel32, GetFileAttributesA)(p) == attr);
  if(ro){ h = API(kernel32, CreateFileA)(p, 0xC0000000u, 0, 0, 3, 0, 0); check("opening it to write", h == NONE && API(kernel32, GetLastError)() == 19);
  check("DeleteFile", refused(API(kernel32, DeleteFileA)(p))); snprintf(b, sizeof b, "%snew", root); check("MoveFile", refused(API(kernel32, MoveFileA)(p, b)));
  check("CopyFile to it", refused(API(kernel32, CopyFileA)("C:\\System\\kernel.sym", b, 0))); check("CreateDirectory", refused(API(kernel32, CreateDirectoryA)(b, 0)));
  h = API(kernel32, CreateFileA)(b, 0x40000000u, 0, 0, 2, 0, 0); check("a new file", h == NONE && API(kernel32, GetLastError)() == 19); }
  check("it is still there", API(kernel32, GetFileAttributesA)(p) == attr);
  check("a drive that is not there", API(kernel32, GetFileAttributesA)("Y:\\x") == 0xFFFFFFFF); check("C: has no such file", API(kernel32, GetFileAttributesA)(first) == 0xFFFFFFFF);
  check("SetCurrentDirectory", API(kernel32, SetCurrentDirectoryA)(root)); check("GetCurrentDirectory", API(kernel32, GetCurrentDirectoryA)(sizeof b, b) == 3 && !strcmp(b, root));
  check("a relative name", API(kernel32, GetFileAttributesA)(first) == attr); check("GetFullPathName", API(kernel32, GetFullPathNameA)("..\\a/b\\..\\c", sizeof b, b, 0) && b[0] == d[0] && !strcmp(b + 1, ":\\a\\c"));
  check("back to C:", API(kernel32, SetCurrentDirectoryA)("C:\\Documents") && API(kernel32, GetCurrentDirectoryA)(sizeof b, b) && !strcmp(b, "C:\\Documents"));
  printf("%d passed, %d failed: %s\n", passed, failed, failed ? "FAIL" : "ALL TESTS PASSED");
}
/* ---- writing ---- */
static void fill(U64 pos, unsigned char *b, DWORD n, unsigned seed){ for(DWORD i = 0; i < n; i++){ U64 x = pos + i; b[i] = (unsigned char)(x * 7 + (x >> 9) + seed); } }
static int put(const char *p, U64 size, unsigned seed, DWORD how, DWORD piece){                     /* a file written in pieces */
  HANDLE h = API(kernel32, CreateFileA)(p, 0x40000000u, 0, 0, how, 0, 0); if(h == NONE) return 0; int ok = 1;
  for(U64 at = 0; at < size && ok;){ DWORD n = size - at > piece ? piece : (DWORD)(size - at), w = 0; fill(at, buf, n, seed); ok = API(kernel32, WriteFile)(h, buf, n, &w, 0) && w == n; at += n; }
  return API(kernel32, CloseHandle)(h) && ok;
}
static int same(const char *p, U64 size, unsigned seed){
  static unsigned char want[65536]; HANDLE h = API(kernel32, CreateFileA)(p, 0x80000000u, 1, 0, 3, 0, 0); if(h == NONE) return 0; int ok = 1; U64 at = 0;
  for(;;){ DWORD n = 0; if(!API(kernel32, ReadFile)(h, buf, sizeof want, &n, 0)){ ok = 0; break; } if(!n) break; fill(at, want, n, seed); if(memcmp(buf, want, n)){ ok = 0; break; } at += n; }
  API(kernel32, CloseHandle)(h); return ok && at == size;
}
static int fails(BOOL r, DWORD e){ DWORD g = API(kernel32, GetLastError)(); if(r || g != e) printf("  (returned %d, error %u, expected %u)\n", (int)r, g, e); return !r && g == e; }
#define EXISTS(p) (API(kernel32, GetFileAttributesA)(p) != 0xFFFFFFFF)
static void writes(const char *d){
  char r[40], a[300], b[300]; snprintf(r, sizeof r, "%s\\usbtest", d);
  #define A(s) (snprintf(a, sizeof a, "%s\\%s", r, s), a)
  #define B(s) (snprintf(b, sizeof b, "%s\\%s", r, s), b)
  API(kernel32, CreateDirectoryA)("C:\\Temp", 0);
  check("CreateDirectory", API(kernel32, CreateDirectoryA)(r, 0)); check("it exists already", fails(API(kernel32, CreateDirectoryA)(r, 0), 183));
  check("a small file", put(A("small.txt"), 100, 1, 1, 7)); check("read back at once", same(a, 100, 1)); check("CREATE_NEW: it is there", fails(API(kernel32, CreateFileA)(a, 0x40000000u, 0, 0, 1, 0, 0) != NONE, 80));
  check("a long name", put(A("A name that is much too long for DOS, \xd0\xa4\xd0\xbe\xd1\x82\xd0\xbe \xc3\xa9t\xc3\xa9.data"), 200001, 2, 1, 65536)); check("read back", same(a, 200001, 2));
  check("an empty file", put(A("empty.bin"), 0, 0, 2, 1)); check("new contents", put(A("small.txt"), 5000, 3, 2, 512) && same(a, 5000, 3));
  { HANDLE h = API(kernel32, CreateFileA)(A("grow.bin"), 0xC0000000u, 0, 0, 2, 0, 0); DWORD w; fill(0, buf, 1000, 4); int ok = h != NONE; for(int i = 0; i < 40 && ok; i++){ fill((U64)i * 1000, buf, 1000, 4); ok = API(kernel32, WriteFile)(h, buf, 1000, &w, 0); if(i == 20) API(kernel32, Sleep)(2500); }
    check("a file that goes on growing after it was saved once", ok); API(kernel32, SetFilePointer)(h, 30000, 0, 0); check("SetEndOfFile", API(kernel32, SetEndOfFile)(h)); API(kernel32, CloseHandle)(h); check("read back", same(a, 30000, 4)); }
  check("CopyFile to the drive", API(kernel32, CopyFileA)("C:\\System\\kernel.sym", A("kernel.sym"), 1)); check("CopyFile: it is there", fails(API(kernel32, CopyFileA)("C:\\System\\kernel.sym", a, 1), 80));
  check("CopyFile on the drive", API(kernel32, CopyFileA)(a, B("copy of kernel.sym"), 1)); check("CopyFile back", API(kernel32, CopyFileA)(b, "C:\\Temp\\back.sym", 0));
  { HANDLE x = API(kernel32, CreateFileA)("C:\\System\\kernel.sym", 0x80000000u, 1, 0, 3, 0, 0), y = API(kernel32, CreateFileA)("C:\\Temp\\back.sym", 0x80000000u, 1, 0, 3, 0, 0); static unsigned char o[65536]; int ok = x != NONE && y != NONE; U64 sum = 0;
    while(ok){ DWORD n = 0, m = 0; API(kernel32, ReadFile)(x, buf, 65536, &n, 0); API(kernel32, ReadFile)(y, o, 65536, &m, 0); ok = n == m && !memcmp(buf, o, n); sum += n; if(!n) break; } check("there and back is the same", ok && sum > 1000); API(kernel32, CloseHandle)(x); API(kernel32, CloseHandle)(y); }
  check("a folder in it", API(kernel32, CreateDirectoryA)(A("sub"), 0)); check("MoveFile", API(kernel32, MoveFileA)(A("small.txt"), B("sub\\moved.txt")) && !EXISTS(a) && same(b, 5000, 3));
  check("MoveFile: another name", API(kernel32, MoveFileA)(A("sub\\moved.txt"), B("sub\\Renamed file.txt")) && !EXISTS(a) && same(b, 5000, 3)); check("MoveFile onto another", fails(API(kernel32, MoveFileA)(b, A("empty.bin")), 183));
  check("RemoveDirectory: not empty", fails(API(kernel32, RemoveDirectoryA)(A("sub")), 145));
  check("MoveFile: a folder", API(kernel32, CreateDirectoryA)(A("other"), 0) && API(kernel32, MoveFileA)(A("sub"), B("other\\sub")) && !EXISTS(a) && same(A("other\\sub\\Renamed file.txt"), 5000, 3)); check("a folder into itself", !API(kernel32, MoveFileA)(A("other"), B("other\\sub\\x")));
  put("C:\\Temp\\out.bin", 70000, 5, 2, 65536); check("MoveFile from C:", API(kernel32, MoveFileA)("C:\\Temp\\out.bin", A("out.bin")) && !EXISTS("C:\\Temp\\out.bin") && same(a, 70000, 5));
  check("MoveFile to C:", API(kernel32, MoveFileA)(a, "C:\\Temp\\in.bin") && !EXISTS(a) && same("C:\\Temp\\in.bin", 70000, 5)); API(kernel32, DeleteFileA)("C:\\Temp\\in.bin");
  put(A("new.tmp"), 9000, 6, 2, 512); put(B("doc.txt"), 3000, 7, 2, 512); check("MoveFileEx: replace", API(kernel32, MoveFileExA)(a, b, 1) && !EXISTS(a) && same(b, 9000, 6));
  { HANDLE h = API(kernel32, CreateFileA)(A("empty.bin"), 0x80000000u, 7, 0, 3, 0, 0); check("deleted while open", API(kernel32, DeleteFileA)(a) && !EXISTS(a)); API(kernel32, CloseHandle)(h); }
  int ok = 1; for(int i = 0; i < 150; i++){ char n[80]; snprintf(n, sizeof n, "other\\one of a hundred and fifty files, number %d.txt", i); ok &= put(A(n), (U64)i * 11, (unsigned)i, 1, 4096); } check("150 files", ok);
  ok = 1; for(int i = 0; i < 150; i += 2){ char n[80]; snprintf(n, sizeof n, "other\\one of a hundred and fifty files, number %d.txt", i); ok &= API(kernel32, DeleteFileA)(A(n)); } check("half of them deleted", ok);
  check("a name that cannot be", API(kernel32, CreateFileA)(A("what?.txt"), 0x40000000u, 0, 0, 1, 0, 0) == NONE); check("the drive itself cannot be deleted", !API(kernel32, RemoveDirectoryA)(d));
  U64 left = 0; API(kernel32, GetDiskFreeSpaceExA)(r, &left, 0, 0); { HANDLE h = API(kernel32, CreateFileA)(A("toobig.bin"), 0x40000000u, 0, 0, 2, 0, 0); int hi = (int)((left + (1 << 20)) >> 32); API(kernel32, SetFilePointer)(h, (int)(unsigned)(left + (1 << 20)), &hi, 0);
    BOOL e = API(kernel32, SetEndOfFile)(h); DWORD g = API(kernel32, GetLastError)(); check("no room for that", !e && (g == 112 || g == 223)); API(kernel32, CloseHandle)(h); check("and it goes again", API(kernel32, DeleteFileA)(a)); }
  printf("%d passed, %d failed: %s\n", passed, failed, failed ? "FAIL" : "ALL TESTS PASSED");
}
static void big(const char *d, int mb){
  char p[300], q[300]; snprintf(p, sizeof p, "%s\\big.bin", d); snprintf(q, sizeof q, "%s\\big copy.bin", d); U64 size = (U64)mb << 20; API(kernel32, CreateDirectoryA)("C:\\Temp", 0);
  check("write", put("C:\\Temp\\big.bin", size, 9, 2, 262144)); DWORD t = API(kernel32, GetTickCount)(); check("copy to the drive", API(kernel32, CopyFileA)("C:\\Temp\\big.bin", p, 0)); printf("%d MB in %u ms\n", mb, API(kernel32, GetTickCount)() - t);
  API(kernel32, DeleteFileA)("C:\\Temp\\big.bin"); check("read back", same(p, size, 9)); check("copy on the drive", API(kernel32, CopyFileA)(p, q, 0)); check("and read that", same(q, size, 9)); check("delete", API(kernel32, DeleteFileA)(p));
  printf("%d passed, %d failed: %s\n", passed, failed, failed ? "FAIL" : "ALL TESTS PASSED");
}
int main(int argc, char **argv){
  if(argc < 3){ printf("usage: usbtest list|check|write D:   big D: MB  copy D: folder   wait D: 1|0 seconds   pull D: file\n"); return 2; }
  const char *d = argv[2];
  if(!strcmp(argv[1], "list")){ if(argc > 3) list = API(kernel32, CreateFileA)(argv[3], 0x40000000u, 0, 0, 2, 0, 0); walk(d, (int)strlen(d), 0); if(list != NONE) API(kernel32, CloseHandle)(list); }
  else if(!strcmp(argv[1], "copy") && argc > 3) copy(d, argv[3]);
  else if(!strcmp(argv[1], "check")) checks(d);
  else if(!strcmp(argv[1], "write")) writes(d);
  else if(!strcmp(argv[1], "big") && argc > 3) big(d, atoi(argv[3]));
  else if(!strcmp(argv[1], "wait") && argc > 4){ int want = atoi(argv[3]), t = atoi(argv[4]) * 10; while(t-- > 0 && (int)(API(kernel32, GetLogicalDrives)() >> (d[0] - 'A') & 1) != want) API(kernel32, Sleep)(100); printf("%s %s\n", d, t > 0 ? "as wanted" : "FAIL: timed out"); }
  else if(!strcmp(argv[1], "pull") && argc > 3){
    char p[300]; snprintf(p, sizeof p, "%s\\%s", d, argv[3]); HANDLE h = API(kernel32, CreateFileA)(p, 0x80000000u, 1, 0, 3, 0, 0); check("open", h != NONE); printf("open\n"); fflush(stdout);
    for(int t = 0; t < 600 && API(kernel32, GetLogicalDrives)() >> (d[0] - 'A') & 1; t++) API(kernel32, Sleep)(100);
    DWORD n = 0; check("reading fails once it is pulled out", !API(kernel32, ReadFile)(h, buf, 4096, &n, 0) && !n); API(kernel32, CloseHandle)(h);
    check("the file is gone", API(kernel32, GetFileAttributesA)(p) == 0xFFFFFFFF); check("C: works", API(kernel32, GetFileAttributesA)("C:\\Documents") == 0x10);
    printf("%d passed, %d failed: %s\n", passed, failed, failed ? "FAIL" : "ALL TESTS PASSED"); }
  return failed != 0;
}
