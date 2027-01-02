#include <bearssl.h>
#include "kernel.h"
#include "updatekey.h"
/* Updates from the internet: what may become this PC's system. Settings (or "update" in the Terminal, apps/update.h) downloads two files, made by
   tools/release.sh, and install.c writes them to the disk.

   The first is small, the "head": what the update is (version, date, what is new), the SHA-256 of the second one's contents, and the list of its
   programs and files, all signed with a key that only Willows' maker has (ECDSA, P-256). The signature is what counts, not where it was
   downloaded from: a server that was broken into, or somebody in between, cannot make one. An older update than the system in use is refused
   too, or somebody could bring back a mistake that was already mended.

   Head: "WUPDATE1", length up to the signature (u32), length of the system (u32), when it was built (u64), length packed (u32), 0 (u32), SHA-256 of
   the system (32), version (64), then two texts that end with a 0: what is new, and the names, one per line. Then the signature (64). */
#define HEAD 128
static int text_end(const u8 *h, u32 n, u32 at){ while(at<n && h[at]) at++; return at<n? (int)at : -1; }
int update_head(const u8 *h, u64 n, struct update_head *o){                /* 1, or 0: not a head, or not signed by us */
  memset(o,0,sizeof *o); if(n<HEAD+2+64 || n>65536 || memcmp(h,"WUPDATE1",8)) return 0;
  u32 len=*(const u32*)(h+8); if(len<HEAD+2 || (u64)len+64>n) return 0;
  u8 sum[32]; br_sha256_context c; br_sha256_init(&c); br_sha256_update(&c,h,len); br_sha256_out(&c,sum);
  br_ec_public_key k={BR_EC_secp256r1,(unsigned char*)update_key,sizeof update_key};
  if(!br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,sum,32,&k,h+len,64)) return 0;
  int a=text_end(h,len,HEAD), b= a<0? -1 : text_end(h,len,(u32)a+1); if(b<0) return 0;
  o->raw=*(const u32*)(h+12); o->built=*(const u64*)(h+16); o->packed=*(const u32*)(h+24); memcpy(o->sum,h+32,32); memcpy(o->version,h+64,63);
  o->notes=(const char*)h+HEAD; o->names=(const char*)h+a+1; return o->raw==DATA_LBA*512u;
}
static br_sha256_context sum_c;
void update_sum(const u8 *p, u64 n){ if(!p) br_sha256_init(&sum_c); else br_sha256_update(&sum_c,p,n); }
int update_sum_is(const u8 *want){ u8 s[32]; br_sha256_out(&sum_c,s); return !memcmp(s,want,32); }

/* The disk also has what the update cannot bring, because it is not Willows' to give away: programs from the folder user/ and the Wi-Fi
   card's firmware. They are on the system partition, which the update replaces; so they move to the saved files first. */
#define KEPT "/System/Kept"
static int listed(const char *names, const char *n){
  for(const char *p=names;*p;){ const char *a=p, *b=n; while(*a && *a!='\n' && (*a|32)==(*b|32)) a++, b++; if((!*a || *a=='\n') && !*b) return 1; while(*p && *p!='\n') p++; if(*p) p++; }
  return 0;
}
int update_keep(const char *names){                                        /* 1: everything is on the disk */
  char p[FS_PATH]; int n=0; fs_mkdir(KEPT);
  for(int i=0;i<app_count();i++){ u64 size; const void *d=app_data(app_name(i),&size); if(!d || listed(names,app_name(i))) continue;
    ksnprintf(p,sizeof p,KEPT "/%s",app_name(i)); struct ramfile *f=fs_find(p); if(f && f->size==size && f->disk) continue;
    if(!(f=fs_create(p)) || fs_append(f,d,size)) return 0;
    n++; }
  n+=fs_keep_boot(names,listed); fs_flush();
  for(int i=0;i<app_count();i++) if(!listed(names,app_name(i))){ ksnprintf(p,sizeof p,KEPT "/%s",app_name(i)); struct ramfile *f=fs_find(p); if(!f || !f->disk || f->dirty) return 0; }
  kdbg("  [update] %d programs and files that are not in the update stay, as saved files\n",n); return !fs_keep_boot(names,listed);
}
void update_kept(void){                                                    /* at the start: programs that were kept are programs like before */
  static struct ramfile *l[64]; int n=fs_list(KEPT,l,64);
  for(int i=0;i<n;i++){ const char *nm=fs_leaf(l[i]); u64 k=strlen(nm), s; if(l[i]->isdir || k<5 || stricmp(nm+k-4,".exe")) continue;
    if(app_data(nm,&s)) continue;                                          /* (updated from a stick that has it) */
    u8 *d=fs_data(l[i]); if(d) app_register(nm,d,l[i]->size,0); }
}
/* WillowsUpdateInfo(head, length, out): -1 not genuine, 0 not newer than the system in use, 1 newer */
static int WINAPI p_WillowsUpdateInfo(const u8 *h, u64 n, struct update_info *o){
  struct update_head u; struct disk_info di; if(!update_head(h,n,&u)) return -1;
  if(o){ memset(o,0,sizeof *o); o->built=u.built; o->packed=u.packed; o->raw=u.raw; ksnprintf(o->version,sizeof o->version,"%s",u.version); ksnprintf(o->notes,sizeof o->notes,"%s",u.notes); }
  int d=fs_disk(); return d>=0 && disk_info(d,&di)? u.built>di.built : 0;
}
const struct export update_exports[]={ {"kernel32","WillowsUpdateInfo",(void*)p_WillowsUpdateInfo} };
const unsigned update_nexports=1;
