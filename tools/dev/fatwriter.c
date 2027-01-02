/* The only program in the small Linux that tools/dev/fatimages.sh boots: loads the modules in /m, mounts the two pretend sticks and writes
   files to them with Linux's own FAT and exFAT drivers, then prints what is there ("fat32: path size fnv1a"). The names are
   printed in UTF-8, as Willows keeps them. */
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>
static const char *fs; static char base[] = "/mnt";
static unsigned long long rnd(void){ static unsigned long long r = 88172645463325252ull; r ^= r << 13; r ^= r >> 7; r ^= r << 17; return r; }
static void put(const char *name, const char *shown, long size){
  char p[600]; snprintf(p, sizeof p, "%s/%s", base, name); int f = open(p, O_CREAT | O_TRUNC | O_WRONLY, 0644); if(f < 0){ printf("cannot write %s\n", p); return; }
  unsigned long long h = 0xcbf29ce484222325ull; static unsigned char b[4096];
  for(long at = 0; at < size;){ long k = size - at < 4096 ? size - at : 4096; for(long i = 0; i < k; i++){ b[i] = (unsigned char)rnd(); h = (h ^ b[i]) * 0x100000001b3ull; } if(write(f, b, k) != k) printf("disk full\n"); at += k; }
  close(f); printf("%s: /%s %ld %llx\n", fs, shown, size, h);
}
/* two files written in turns, a cluster or so at a time, end up in pieces */
static void two(const char *n1, const char *n2, long size){
  char p[2][600]; int f[2]; unsigned long long h[2]; static unsigned char b[40960]; const char *n[2] = {n1, n2};
  for(int k = 0; k < 2; k++){ snprintf(p[k], 600, "%s/%s", base, n[k]); f[k] = open(p[k], O_CREAT | O_TRUNC | O_WRONLY, 0644); h[k] = 0xcbf29ce484222325ull; }
  for(long at = 0; at < size; at += sizeof b) for(int k = 0; k < 2; k++){ for(unsigned i = 0; i < sizeof b; i++){ b[i] = (unsigned char)rnd(); h[k] = (h[k] ^ b[i]) * 0x100000001b3ull; } if(write(f[k], b, sizeof b) != sizeof b) printf("disk full\n"); fsync(f[k]); }
  for(int k = 0; k < 2; k++){ close(f[k]); printf("%s: /%s %ld %llx\n", fs, n[k], (size + (long)sizeof b - 1) / (long)sizeof b * (long)sizeof b, h[k]); }
}
static void dir(const char *n){ char p[600]; snprintf(p, sizeof p, "%s/%s", base, n); mkdir(p, 0755); }
static void one(const char *type, const char *dev, const char *opt){
  fs = type[0] == 'v' ? "fat32" : "exfat"; if(mount(dev, base, type, 0, opt)){ printf("%s: mount failed\n", type); perror(dev); return; }
  put("NOTES.TXT", "NOTES.TXT", 1234); put("hello.txt", "hello.txt", 21); put("Photo d'\xC3\xA9t\xC3\xA9 \xC3\xA0 No\xC3\xABl.jpg", "Photo d'\xC3\xA9t\xC3\xA9 \xC3\xA0 No\xC3\xABl.jpg", 150000);
  dir("Фотографии"); put("Фотографии/Бабушка и Ёлка №1.jpg", "Фотографии/Бабушка и Ёлка №1.jpg", 90000); put("ПИСЬМО.TXT", "ПИСЬМО.TXT", 321);
  dir("Folder"); dir("Folder/Deeper still"); put("Folder/empty", "Folder/empty", 0); put("Folder/Deeper still/x.bin", "Folder/Deeper still/x.bin", 65536);
  put("A name that is really rather long, longer than anybody would type by hand, to need many pieces.txt", "A name that is really rather long, longer than anybody would type by hand, to need many pieces.txt", 77);
  two("part one.bin", "part two.bin", 3000000);
  dir("Many"); for(int i = 0; i < 700; i++){ char n[64]; snprintf(n, sizeof n, "Many/picture number %03d.jpg", i); put(n, n, 100 + i); }
  for(int i = 0; i < 40; i++){ char p[600]; snprintf(p, sizeof p, "%s/gone%d.tmp", base, i); int f = open(p, O_CREAT | O_WRONLY, 0644); close(f); unlink(p); }      /* deleted entries */
  put("last.txt", "last.txt", 5000);
  sync(); if(umount(base)) perror("umount"); else printf("%s done\n", fs);
}
int main(void){
  mount("dev", "/dev", "devtmpfs", 0, 0); int c = open("/dev/console", O_RDWR); if(c >= 0){ dup2(c, 1); dup2(c, 2); } setvbuf(stdout, 0, _IOLBF, 0);
  for(int i = 10; i < 60; i++){ char p[32]; snprintf(p, sizeof p, "/m/%d.ko", i); int f = open(p, O_RDONLY); if(f < 0) continue; if(syscall(SYS_finit_module, f, "", 0)) perror(p); close(f); }
  for(int i = 0; i < 50 && access("/dev/vdb", F_OK); i++) usleep(100000);
  one("vfat", "/dev/vda", "iocharset=iso8859-1,utf8"); one("exfat", "/dev/vdb", "iocharset=utf8");
  fflush(stdout); sleep(1); reboot(RB_AUTOBOOT); return 0;
}
