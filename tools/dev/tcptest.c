/* Host test of the network code (src/net.c) against the real Linux TCP, over a pretend network that delays, loses, repeats and reorders
   packets like Wi-Fi and the internet do. Everything happens in a network namespace of its own: this PC's network is not touched, and no
   root is needed. It checks that every byte arrives, and in order, and how fast. Run by TESTS.sh, or:
     gcc -O1 -DNET_HOST -fsanitize=address,undefined -o build/dev/tcptest tools/dev/tcptest.c && build/dev/tcptest
   With "speed" it only prints the speeds (to compare two versions of net.c; build those without the sanitizers). */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdarg.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <poll.h>
#include <sched.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <sys/prctl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <linux/if.h>
#include <linux/if_tun.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t i32;
#define SRV 0x0A090001u                                                   /* 10.9.0.1: Linux; 10.9.0.2: Willows */
#define ME  0x0A090002u

/* ---- what net.c needs from the kernel ---- */
static u32 ticks; static int tap=-1, klog_save;
static u64 now_us(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return (u64)t.tv_sec*1000000u+(u64)t.tv_nsec/1000; }
static void kdbg(const char *f, ...){ if(!getenv("VERBOSE")) return; va_list a; va_start(a,f); vprintf(f,a); va_end(a); }
#define kprintf kdbg
#define stricmp strcasecmp
static void wm_console_dirty(void){}
static void *heap_alloc(u64 n){ return malloc(n); }
static void heap_free(void *p){ free(p); }

/* the pretend network: a queue of packets in each direction, each with the time it arrives */
struct net { const char *name; int delay, loss, reorder, dup; u32 bytes; };       /* one way, in ms; the others per 1000 packets */
static struct net W; static u32 sent_n, lost_n;
#define QN 4096
static struct pkt { u64 at; u32 n; u8 d[1600]; } *q[2]; static int qn[2];
static u32 rnd(void){ static u32 s=12345; s^=s<<13; s^=s>>17; s^=s<<5; return s; }
static void q_put(int dir, const u8 *d, u32 n){
  int ip= n>=34 && d[12]==8 && !d[13]; sent_n++;                          /* (ARP always gets through) */
  if(ip && (int)(rnd()%1000)<W.loss){ lost_n++; return; }
  for(int k= ip && (int)(rnd()%1000)<W.dup? 2 : 1;k;k--){ if(qn[dir]==QN) return; struct pkt *p=&q[dir][qn[dir]++]; p->n=n; memcpy(p->d,d,n);
    p->at=now_us()+(u64)W.delay*1000+(ip && (int)(rnd()%1000)<W.reorder? 3000 : 0); }
}
static int q_get(int dir, struct pkt *o){ u64 t=now_us(); int b=-1; for(int i=0;i<qn[dir];i++) if(q[dir][i].at<=t && (b<0 || q[dir][i].at<q[dir][b].at)) b=i;
  if(b<0) return 0; *o=q[dir][b]; memmove(&q[dir][b],&q[dir][b+1],(size_t)(qn[dir]-b-1)*sizeof(struct pkt)); qn[dir]--; return 1; }
static void wire(void){ static struct pkt p; u8 b[1600]; for(;;){ ssize_t n=read(tap,b,sizeof b); if(n<=0) break; q_put(0,b,(u32)n); } while(q_get(1,&p)) if(write(tap,p.d,p.n)<0) break; }

static const u8 mac[6]={2,0,0,0,0,2};
static int nic_init(u8 *m){ memcpy(m,mac,6); return 1; }
static const char *nic_name(void){ return "pretend"; }
static void nic_address(u8 *m){ memcpy(m,mac,6); }
static int nic_link(void){ return 54; }
static int nic_send(const void *f, u32 n){ q_put(1,f,n); return 0; }
static struct pkt rxp; static int have;
static const u8 *nic_rx(u32 *n){ if(!have){ wire(); have=q_get(0,&rxp); } if(!have) return 0; *n=rxp.n; return rxp.d; }
static void nic_rx_done(void){ have=0; }
static void idle_wait(void); void net_poll(void); static int con_quiet;
#include "../../src/net.c"
static void idle_wait(void){ ticks=(u32)(now_us()/1000); net_poll(); wire(); struct pollfd f={tap,POLLIN,0}; poll(&f,1,1); ticks=(u32)(now_us()/1000); }

/* ---- the Linux side: port 8000 sends as many bytes as asked, 8001 takes bytes and answers with their checksum ---- */
static u8 pat(u32 i){ return (u8)(i*31+(i>>8)*17+(i>>16)); }
static void serve_one(int c, int port){
  static u8 b[65536]; u32 n=0; for(u32 k=0;k<4;){ ssize_t r=read(c,(u8*)&n+k,4-k); if(r<=0) return; k+=(u32)r; }
  if(port==8000) for(u32 i=0;i<n;){ u32 k=n-i<sizeof b? n-i : sizeof b; for(u32 j=0;j<k;j++) b[j]=pat(i+j); for(u32 o=0;o<k;){ ssize_t r=write(c,b+o,k-o); if(r<=0) return; o+=(u32)r; } i+=k; }
  else { u32 bad=0; for(u32 i=0;i<n;){ ssize_t r=read(c,b,sizeof b); if(r<=0) return; for(u32 j=0;j<(u32)r;j++) bad+= b[j]!=pat(i+j); i+=(u32)r; } if(write(c,&bad,4)!=4) return; }
}
static void server(int port){
  int l=socket(AF_INET,SOCK_STREAM,0), one=1; setsockopt(l,SOL_SOCKET,SO_REUSEADDR,&one,4); struct sockaddr_in a={.sin_family=AF_INET,.sin_port=htons((u16)port)};
  if(bind(l,(void*)&a,sizeof a) || listen(l,16)) exit(3);
  if(fork()) { close(l); return; }
  prctl(PR_SET_PDEATHSIG,SIGKILL); signal(SIGCHLD,SIG_IGN); for(;;){ int c=accept(l,0,0); if(c<0) continue; if(!fork()){ prctl(PR_SET_PDEATHSIG,SIGKILL); serve_one(c,port); close(c); _exit(0); } close(c); }
}
static void put(const char *f, const char *s){ int d=open(f,O_WRONLY); if(d>=0){ if(write(d,s,strlen(s))<0) perror(f); close(d); } }
static int own_network(void){                                             /* 77: this PC does not allow it */
  char m[64]; int uid=(int)getuid(), gid=(int)getgid(); if(unshare(CLONE_NEWUSER|CLONE_NEWNET)) return 77;
  put("/proc/self/setgroups","deny"); sprintf(m,"0 %d 1",uid); put("/proc/self/uid_map",m); sprintf(m,"0 %d 1",gid); put("/proc/self/gid_map",m);
  tap=open("/dev/net/tun",O_RDWR|O_NONBLOCK); struct ifreq r; memset(&r,0,sizeof r); strcpy(r.ifr_name,"willows"); r.ifr_flags=IFF_TAP|IFF_NO_PI; if(tap<0 || ioctl(tap,TUNSETIFF,&r)) return 77;
  int s=socket(AF_INET,SOCK_DGRAM,0); struct sockaddr_in *a=(void*)&r.ifr_addr; memset(a,0,sizeof *a); a->sin_family=AF_INET; a->sin_addr.s_addr=htonl(SRV); if(ioctl(s,SIOCSIFADDR,&r)) return 77;
  a->sin_addr.s_addr=htonl(0xFFFFFF00u); if(ioctl(s,SIOCSIFNETMASK,&r)) return 77;
  if(ioctl(s,SIOCGIFFLAGS,&r)) return 77; r.ifr_flags|=IFF_UP; if(ioctl(s,SIOCSIFFLAGS,&r)) return 77; close(s); return 0;
}

static double download(u32 n, int slow, int *ok){                         /* Mbit/s. slow: a program that reads little by little, so that the window fills up */
  static u8 b[16384]; u64 t0=now_us(); int s=tcp_connect(SRV,8000); *ok=0; if(s<0){ printf("  %s: cannot connect (%d)\n",W.name,s); return 0; }
  tcp_write(s,&n,4); u32 got=0, bad=0; u64 end=t0+25000000u; int r=0;
  while(got<n && now_us()<end){ idle_wait(); r=tcp_read(s,b,slow? 700 : sizeof b,1); if(r==-3) continue; if(r<=0) break; for(int i=0;i<r;i++) bad+= b[i]!=pat(got+(u32)i); got+=(u32)r; if(slow && got%7==0) usleep(2000); }
  double us=(double)(now_us()-t0); if(got==n) for(end=now_us()+8000000u; (r=tcp_read(s,b,1,1))==-3 && now_us()<end; ) idle_wait();
  *ok= got==n && !bad && r==0; if(!*ok) printf("  %s: %u of %u bytes, %u wrong, end %d\n",W.name,got,n,bad,r);
  tcp_close(s); return got*8.0/us;
}
static double upload(u32 n, int *ok){
  static u8 b[16384]; u64 t0=now_us(); int s=tcp_connect(SRV,8001); *ok=0; if(s<0){ printf("  %s: cannot connect (%d)\n",W.name,s); return 0; }
  tcp_write(s,&n,4); u32 i=0, bad=9; u64 end=t0+25000000u;
  while(i<n && now_us()<end){ u32 k=n-i<sizeof b? n-i : sizeof b; for(u32 j=0;j<k;j++) b[j]=pat(i+j); int r=tcp_write_nb(s,b,k,1); if(r==-3){ idle_wait(); continue; } if(r<=0) break; i+=(u32)r; }
  int k=0; while(k<4 && now_us()<end){ int r=tcp_read(s,(u8*)&bad+k,(u32)(4-k),1); if(r==-3){ idle_wait(); continue; } if(r<=0) break; k+=r; }
  *ok= k==4 && !bad; if(!*ok) printf("  %s: sent %u of %u bytes, answer %d bytes, %u wrong\n",W.name,i,n,k,bad);
  tcp_close(s); return n*8.0/(double)(now_us()-t0);
}
static int incoming(void){                                                /* a Linux program connects to us, sends bytes and wants a checksum */
  enum { N=300000 }; int l=tcp_listen(9000), p=fork(); if(l<0) return 0;
  if(!p){ prctl(PR_SET_PDEATHSIG,SIGKILL); static u8 b[N]; for(u32 i=0;i<N;i++) b[i]=pat(i); int s=socket(AF_INET,SOCK_STREAM,0); struct sockaddr_in a={.sin_family=AF_INET,.sin_port=htons(9000)}; a.sin_addr.s_addr=htonl(ME);
    u32 bad=9; if(connect(s,(void*)&a,sizeof a)) _exit(1); for(u32 o=0;o<N;){ ssize_t r=write(s,b+o,N-o); if(r<=0) _exit(1); o+=(u32)r; } _exit(read(s,&bad,4)==4 && !bad? 0 : 1); }
  u64 end=now_us()+20000000u; int c; while((c=tcp_accept(l,1,0,0))<0 && now_us()<end) idle_wait();
  u32 got=0, bad=0; static u8 b[8192]; while(c>=0 && got<N && now_us()<end){ int r=tcp_read(c,b,sizeof b,1); if(r==-3){ idle_wait(); continue; } if(r<=0) break; for(int i=0;i<r;i++) bad+= b[i]!=pat(got+(u32)i); got+=(u32)r; }
  if(c>=0){ tcp_write(c,&bad,4); tcp_close(c); } tcp_close(l); int st=0; while(waitpid(p,&st,WNOHANG)==0 && now_us()<end) idle_wait();
  int ok= got==N && !bad && WIFEXITED(st) && !WEXITSTATUS(st); if(!ok) printf("  %s: incoming connection: %u of %d bytes, %u wrong\n",W.name,got,N,bad); return ok;
}
static int run(const struct net *w, int speed){                         /* in a process of its own */
  W=*w; signal(SIGPIPE,SIG_IGN); if(own_network()) return 77;
  server(8000); server(8001); for(int i=0;i<2;i++) if(!(q[i]=malloc(QN*sizeof **q))) return 1;
  ticks=(u32)(now_us()/1000); net_init(); myip=ME; netmask=0xFFFFFF00u; have_ip=1; dhcp_state=0;
  int ok1, ok2, ok3=1, ok4=1; double d=download(w->bytes,0,&ok1), u=upload(w->bytes/4,&ok2); if(!speed){ download(150000,1,&ok3); for(int i=0;i<12 && ok4;i++) download((u32)(i*1459),0,&ok4); if(ok4) ok4=incoming(); }
  printf("%s %-44s down %6.1f Mbit/s, up %6.1f Mbit/s (%u of %u packets lost)\n",ok1&&ok2&&ok3&&ok4? "ok  " : "FAIL",w->name,d,u,lost_n,sent_n); fflush(stdout);
  return ok1&&ok2&&ok3&&ok4? 0 : 1;
}
int main(int argc, char **argv){
  static const struct net all[]={ {"cable, nearby server",1,0,0,0,6000000}, {"20 ms away",10,0,0,0,6000000}, {"20 ms away, 1 in 1000 lost",10,1,0,0,6000000},
    {"20 ms away, 1 in 100 lost",10,10,0,0,3000000}, {"40 ms away, 3 in 100 lost",20,30,0,0,1000000}, {"20 ms away, some reordered and repeated",10,0,50,20,3000000}, {"everything wrong at once",10,30,100,50,1000000} };
  int n=(int)(sizeof all/sizeof *all), speed= argc>1 && !strcmp(argv[1],"speed"), bad=0, skipped=0; fflush(stdout);
  for(int i=0;i<n;i++) if(!fork()) exit(run(&all[i],speed));
  for(int i=0;i<n;i++){ int st; wait(&st); int r= WIFEXITED(st)? WEXITSTATUS(st) : 1; if(r==77) skipped++; else bad+= r!=0; }
  if(skipped){ printf("SKIPPED: this PC does not allow a private network namespace\n"); return bad? 1 : 77; }
  printf(bad? "%d TESTS FAILED\n" : "ALL TESTS PASSED\n",bad); return bad!=0;
}
