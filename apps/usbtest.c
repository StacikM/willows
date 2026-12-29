/* usbtest: USB drives as D:, E:, ... (TESTS.sh plugs pretend ones in; tools/dev/fatimages.sh makes them).
     usbtest list D: [file]     every file on it, "path size fnv1a", like the lists fatimages.sh writes (into a file: a long list is too much for the Terminal's >)
     usbtest copy D: C:\Temp\x  copies the files in D:\ (not its folders) and lists the copies the same way
     usbtest check D:           what Windows programs are told about a drive that can only be read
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
  DWORD flags = 0; b[0] = 0; check("GetVolumeInformation", API(kernel32, GetVolumeInformationA)(root, b, sizeof b, 0, 0, &flags, 0, 0) && (flags & 0x80000)); printf("label: %s\n", b);
  U64 total = 0; check("GetDiskFreeSpaceEx", API(kernel32, GetDiskFreeSpaceExA)(root, 0, &total, 0) && total);
  snprintf(p, sizeof p, "%s*", root); HANDLE h = API(kernel32, FindFirstFileA)(p, &fd); check("FindFirstFile", h != NONE);
  if(h != NONE){ check("the root lists no .", strcmp(fd.name, ".")); do if(!(fd.attr & 0x10)) snprintf(first, sizeof first, "%s", fd.name); while(API(kernel32, FindNextFileA)(h, &fd)); API(kernel32, FindClose)(h); }
  snprintf(p, sizeof p, "%s%s", root, first); check("an existing file is read-only", API(kernel32, GetFileAttributesA)(p) == 1);
  h = API(kernel32, CreateFileA)(p, 0xC0000000u, 0, 0, 3, 0, 0); check("opening it to write", h == NONE && API(kernel32, GetLastError)() == 19);
  check("DeleteFile", refused(API(kernel32, DeleteFileA)(p))); snprintf(b, sizeof b, "%snew", root); check("MoveFile", refused(API(kernel32, MoveFileA)(p, b)));
  check("CopyFile to it", refused(API(kernel32, CopyFileA)("C:\\System\\kernel.sym", b, 0))); check("CreateDirectory", refused(API(kernel32, CreateDirectoryA)(b, 0)));
  h = API(kernel32, CreateFileA)(b, 0x40000000u, 0, 0, 2, 0, 0); check("a new file", h == NONE && API(kernel32, GetLastError)() == 19);
  check("it is still there", API(kernel32, GetFileAttributesA)(p) == 1);
  check("a drive that is not there", API(kernel32, GetFileAttributesA)("Y:\\x") == 0xFFFFFFFF); check("C: has no such file", API(kernel32, GetFileAttributesA)(first) == 0xFFFFFFFF);
  check("SetCurrentDirectory", API(kernel32, SetCurrentDirectoryA)(root)); check("GetCurrentDirectory", API(kernel32, GetCurrentDirectoryA)(sizeof b, b) == 3 && !strcmp(b, root));
  check("a relative name", API(kernel32, GetFileAttributesA)(first) == 1); check("GetFullPathName", API(kernel32, GetFullPathNameA)("..\\a/b\\..\\c", sizeof b, b, 0) && b[0] == d[0] && !strcmp(b + 1, ":\\a\\c"));
  check("back to C:", API(kernel32, SetCurrentDirectoryA)("C:\\Documents") && API(kernel32, GetCurrentDirectoryA)(sizeof b, b) && !strcmp(b, "C:\\Documents"));
  printf("%d passed, %d failed: %s\n", passed, failed, failed ? "FAIL" : "ALL TESTS PASSED");
}
int main(int argc, char **argv){
  if(argc < 3){ printf("usage: usbtest list|check D:   copy D: folder   wait D: 1|0 seconds   pull D: file\n"); return 2; }
  const char *d = argv[2];
  if(!strcmp(argv[1], "list")){ if(argc > 3) list = API(kernel32, CreateFileA)(argv[3], 0x40000000u, 0, 0, 2, 0, 0); walk(d, (int)strlen(d), 0); if(list != NONE) API(kernel32, CloseHandle)(list); }
  else if(!strcmp(argv[1], "copy") && argc > 3) copy(d, argv[3]);
  else if(!strcmp(argv[1], "check")) checks(d);
  else if(!strcmp(argv[1], "wait") && argc > 4){ int want = atoi(argv[3]), t = atoi(argv[4]) * 10; while(t-- > 0 && (int)(API(kernel32, GetLogicalDrives)() >> (d[0] - 'A') & 1) != want) API(kernel32, Sleep)(100); printf("%s %s\n", d, t > 0 ? "as wanted" : "FAIL: timed out"); }
  else if(!strcmp(argv[1], "pull") && argc > 3){
    char p[300]; snprintf(p, sizeof p, "%s\\%s", d, argv[3]); HANDLE h = API(kernel32, CreateFileA)(p, 0x80000000u, 1, 0, 3, 0, 0); check("open", h != NONE); printf("open\n"); fflush(stdout);
    for(int t = 0; t < 600 && API(kernel32, GetLogicalDrives)() >> (d[0] - 'A') & 1; t++) API(kernel32, Sleep)(100);
    DWORD n = 0; check("reading fails once it is pulled out", !API(kernel32, ReadFile)(h, buf, 4096, &n, 0) && !n); API(kernel32, CloseHandle)(h);
    check("the file is gone", API(kernel32, GetFileAttributesA)(p) == 0xFFFFFFFF); check("C: works", API(kernel32, GetFileAttributesA)("C:\\Documents") == 0x10);
    printf("%d passed, %d failed: %s\n", passed, failed, failed ? "FAIL" : "ALL TESTS PASSED"); }
  return failed != 0;
}
