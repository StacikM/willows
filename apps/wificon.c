/* wificon: connects to a Wi-Fi network (the driver is src/wifi.c). The Terminal's "wifi connect NAME" runs it:
     wificon NAME      ask for the password and connect; the network is remembered (its key, not the password, in C:\System\wifi.cfg)
     wificon -auto     no window: connect to the remembered network and stay connected. The kernel starts this, at boot too.
     wificon -job      no window: what was asked in the desktop's Wi-Fi list (src/tray.inc): look for networks, connect, disconnect */
#include <stdio.h>
#include <string.h>
#include "winui.h"
IMP(kernel32, BOOL, ReadConsoleInputA, (HANDLE, void*, DWORD, DWORD*))
IMP(kernel32, HANDLE, GetStdHandle, (DWORD))
IMP(kernel32, BOOL, WriteFile, (HANDLE, const void*, DWORD, DWORD*, void*))
IMP(kernel32, int, WillowsWifiConnect, (const char*, const char*))
IMP(kernel32, int, WillowsWifiError, (char*, int))
IMP(kernel32, int, WillowsWifiAuto, (void))
IMP(kernel32, int, WillowsWifiJob, (void))
IMP(kernel32, int, WillowsWifiStatus, (unsigned char*, int*, int*))

static void say(const char *s){ DWORD w; API(kernel32, WriteFile)(API(kernel32, GetStdHandle)((DWORD)-11), s, (DWORD)strlen(s), &w, 0); }
static int read_secret(char *buf, int max){                        /* a typed line, shown as stars; -1: Ctrl+C */
  HANDLE in = API(kernel32, GetStdHandle)((DWORD)-10); int n = 0;
  for(;;){ unsigned char rec[20]; DWORD got = 0;
    if(!API(kernel32, ReadConsoleInputA)(in, rec, 1, &got)) return -1;
    if(!got || rec[0] != 1 || !*(DWORD*)(rec + 4)) continue;       /* only keys going down */
    int c = *(unsigned short*)(rec + 14) & 0xFF;
    if(c == 3) return -1;
    if(c == 13 || c == 10){ buf[n] = 0; say("\n"); return n; }
    if(c == 8){ if(n){ n--; say("\b \b"); } }
    else if(c >= 32 && n < max - 1){ buf[n++] = (char)c; say("*"); }
  }
}
int main(int argc, char **argv){
  if(argc == 2 && !strcmp(argv[1], "-auto")) return !API(kernel32, WillowsWifiAuto)();
  if(argc == 2 && !strcmp(argv[1], "-job")) return !API(kernel32, WillowsWifiJob)();
  if(argc < 2){ say("usage: wifi connect NAME\n"); return 1; }
  char name[100], pass[80]; int n = 0; name[0] = 0;
  for(int i = 1; i < argc && n < 60; i++) n += snprintf(name + n, sizeof name - n, "%s%s", i > 1 ? " " : "", argv[i]);     /* (a name may have spaces) */
  say("Password for "); say(name); say(" (just Enter if it has none): ");
  if(read_secret(pass, sizeof pass) < 0){ say("\n"); return 1; }
  say("Connecting (up to half a minute the first time)...\n");
  int ok = API(kernel32, WillowsWifiConnect)(name, pass); memset(pass, 0, sizeof pass);
  if(!ok){ char e[200]; API(kernel32, WillowsWifiError)(e, sizeof e); say("Could not connect: "); say(e); say("\n"); return 1; }
  say("Connected. Willows will connect to this network by itself from now on (\"wifi forget\" stops that).\n");
  return 0;
}
