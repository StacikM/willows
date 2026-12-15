/* sshd.c: an SSH server for Willows (protocol in sshlib.h). Log in from another computer with  ssh user@<Willows' address>.
     sshd -password     set the login password (stored as a salted hash in C:\System\sshd.cfg)
     sshd [-p port]     run the server (port 22); in the Terminal: run sshd  keeps it running in the background
   Logins: the password, or a key listed in C:\Documents\.ssh\authorized_keys (ecdsa-sha2-nistp256 lines, as ssh -keygen or
   OpenSSH's ssh-keygen -t ecdsa make them). Any user name is accepted: Willows has one user. The shell is the Willows Terminal
   without its window (terminal --stdio); the server does the line editing (echo, backspace) for it. One connection at a time;
   others wait their turn. The host key is made on the first start: C:\System\ssh_host_ecdsa_key. */
#include "sshlib.h"

IMP(kernel32, BOOL, CreatePipe, (HANDLE*, HANDLE*, void*, DWORD))
IMP(kernel32, BOOL, PeekNamedPipe, (HANDLE, void*, DWORD, DWORD*, DWORD*, DWORD*))
IMP(kernel32, BOOL, ReadConsoleInputA, (HANDLE, void*, DWORD, DWORD*))
IMP(kernel32, BOOL, GetNumberOfConsoleInputEvents, (HANDLE, DWORD*))

#define CFG "/System/sshd.cfg"
#define HOSTKEY "/System/ssh_host_ecdsa_key"
#define AUTHKEYS "/Documents/.ssh/authorized_keys"
static struct eckey hostkey;

/* ---- the password: salt + SHA-256 iterated, so the file does not give it away ---- */
static void pw_hash(const unsigned char salt[16], const char *pw, unsigned char out[32]){
  br_sha256_context s; br_sha256_init(&s); br_sha256_update(&s, salt, 16); br_sha256_update(&s, pw, strlen(pw)); br_sha256_out(&s, out);
  for(int i = 0; i < 20000; i++){ br_sha256_init(&s); br_sha256_update(&s, out, 32); br_sha256_update(&s, salt, 16); br_sha256_out(&s, out); }
}
static void hex(const unsigned char *d, int n, char *o){ for(int i = 0; i < n; i++) snprintf(o + 2 * i, 3, "%02x", d[i]); }
static int unhex(const char *s, unsigned char *d, int n){
  for(int i = 0; i < n; i++){ int v = 0; for(int j = 0; j < 2; j++){ char c = s[2 * i + j]; v = v * 16 + (c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -100); } if(v < 0) return -1; d[i] = (unsigned char)v; }
  return 0;
}
static int pw_check(const char *pw){
  char *t = read_all(CFG, 0); if(!t) return 0;
  char *p = strstr(t, "password="); int ok = 0;
  if(p){ unsigned char salt[16], want[32], got[32]; p += 9;
    if(!unhex(p, salt, 16) && p[32] == ':' && !unhex(p + 33, want, 32)){ pw_hash(salt, pw, got); unsigned char d = 0; for(int i = 0; i < 32; i++) d |= got[i] ^ want[i]; ok = !d; } }
  free(t); return ok;
}
static int have_password(void){ char *t = read_all(CFG, 0); int r = t && strstr(t, "password="); free(t); return r; }

static HANDLE hin;
static int read_line(char *buf, int max){                          /* typed in the local console, not echoed */
  int n = 0; for(;;){ DWORD k = 0; API(kernel32, GetNumberOfConsoleInputEvents)(hin, &k);
    if(!k){ API(kernel32, Sleep)(10); continue; }
    unsigned char rec[20]; DWORD got; API(kernel32, ReadConsoleInputA)(hin, rec, 1, &got);
    if(!got || rec[0] != 1 || !*(DWORD*)(rec + 4)) continue;
    int ch = rec[14];
    if(ch == 13){ printf("\n"); buf[n] = 0; return n; }
    if(ch == 8){ if(n) n--; continue; }
    if(ch >= 32 && n < max - 1) buf[n++] = (char)ch;
  }
}
static int set_password(void){
  char a[200], b[200];
  printf("New SSH password: "); read_line(a, sizeof a);
  if(strlen(a) < 6){ printf("Use at least 6 characters.\n"); return 1; }
  printf("Again: "); read_line(b, sizeof b);
  if(strcmp(a, b)){ printf("The two passwords differ: nothing changed.\n"); return 1; }
  unsigned char salt[16], h[32]; ssh_random(salt, 16); pw_hash(salt, a, h); memset(a, 0, sizeof a); memset(b, 0, sizeof b);
  char line[120] = "password="; hex(salt, 16, line + 9); line[41] = ':'; hex(h, 32, line + 42); strcat(line, "\n");
  if(write_all(CFG, line, (int)strlen(line), 0)){ printf("sshd: cannot write C:\\System\\sshd.cfg\n"); return 1; }
  printf("Password set. Start the server with: run sshd\n"); return 0;
}

/* ---- is this key in authorized_keys? ---- */
static int key_allowed(const unsigned char *blob, uint32_t n){
  char *t = read_all(AUTHKEYS, 0); if(!t) return 0; int ok = 0;
  for(char *p = t; *p && !ok; ){ char *e = strchr(p, '\n'); if(e) *e = 0;
    while(*p == ' ') p++;
    if(!strncmp(p, "ecdsa-sha2-nistp256 ", 20)){ unsigned char b[300]; int k = b64dec(p + 20, b, sizeof b); if(k == (int)n && !memcmp(b, blob, n)) ok = 1; }
    if(!e) break; p = e + 1; }
  free(t); return ok;
}

/* ---- one client ---- */
static int send_pkt(struct ssh *c, struct buf *p){ return ssh_send(c, p); }
static int userauth(struct ssh *c, char *user){
  struct buf p = {0}; int rc = -1, fails = 0;
  do { if(ssh_recv(c, &p)) goto out; } while(p.p[0] != MSG_SERVICE_REQUEST);
  { char svc[40]; g_cstr(&p, svc, sizeof svc); if(strcmp(svc, "ssh-userauth")){ ssh_disconnect(c, 7, "service not available"); goto out; } }
  p.n = 0; b_u8(&p, MSG_SERVICE_ACCEPT); b_cstr(&p, "ssh-userauth"); if(send_pkt(c, &p)) goto out;
  for(;;){
    if(ssh_recv(c, &p)) goto out;
    if(p.p[0] != MSG_USERAUTH_REQUEST) continue;
    char u[64], svc[40], method[40]; g_cstr(&p, u, sizeof u); g_cstr(&p, svc, sizeof svc); g_cstr(&p, method, sizeof method);
    int ok = 0;
    if(!strcmp(method, "password")){ unsigned chg; char pw[200]; g_u8(&p, &chg); g_cstr(&p, pw, sizeof pw); ok = have_password() && pw_check(pw); memset(pw, 0, sizeof pw); if(!ok) fails++; }
    else if(!strcmp(method, "publickey")){
      unsigned has_sig; char alg[40]; const unsigned char *blob, *sig; uint32_t bn, sn;
      g_u8(&p, &has_sig); g_cstr(&p, alg, sizeof alg);
      if(!g_str(&p, &blob, &bn) && !strcmp(alg, "ecdsa-sha2-nistp256") && key_allowed(blob, bn)){
        if(!has_sig){ struct buf r = {0}; b_u8(&r, MSG_USERAUTH_PK_OK); b_cstr(&r, alg); b_str(&r, blob, bn); int e = send_pkt(c, &r); b_free(&r); if(e) goto out; continue; }
        if(!g_str(&p, &sig, &sn)){
          struct buf sd = {0}; b_str(&sd, c->session_id, 32); b_u8(&sd, MSG_USERAUTH_REQUEST); b_cstr(&sd, u); b_cstr(&sd, svc); b_cstr(&sd, "publickey"); b_u8(&sd, 1); b_cstr(&sd, alg); b_str(&sd, blob, bn);
          ok = verify_sig(blob, bn, sig, sn, sd.p, sd.n); b_free(&sd); if(!ok) fails++; }
      }
    }
    if(ok && !strcmp(svc, "ssh-connection")){ p.n = 0; b_u8(&p, MSG_USERAUTH_SUCCESS); if(send_pkt(c, &p)) goto out; snprintf(user, 64, "%s", u); rc = 0; goto out; }
    if(fails >= 6){ ssh_disconnect(c, 2, "too many authentication failures"); ssh_fail(c, "too many authentication failures"); goto out; }
    if(fails) API(kernel32, Sleep)(1000);                           /* slows down password guessing */
    p.n = 0; b_u8(&p, MSG_USERAUTH_FAILURE); b_cstr(&p, have_password() ? "publickey,password" : "publickey"); b_u8(&p, 0); if(send_pkt(c, &p)) goto out;
  }
out:
  b_free(&p); return rc;
}

static int session(struct ssh *c){
  struct buf p = {0}; int rc = -1, open = 0, pty = 0, started = 0;
  uint32_t remote = 0; long long rwin = 0; uint32_t rmax = 32768, consumed = 0;
  HANDLE in_r = 0, in_w = 0, out_r = 0, out_w = 0; PROCESS_INFORMATION pi; memset(&pi, 0, sizeof pi);
  char line[1000]; int ln = 0, esc = 0, exited = 0;
  for(;;){
    /* the shell's output -> the client */
    if(started && rwin > 0){
      DWORD avail = 0;
      if(API(kernel32, PeekNamedPipe)(out_r, 0, 0, 0, &avail, 0) && avail){
        char raw[8192]; DWORD want = avail > 4000 ? 4000 : avail, got = 0;
        if(want > rwin / 2) want = (DWORD)(rwin / 2 ? rwin / 2 : 1);
        API(kernel32, ReadFile)(out_r, raw, want, &got, 0);
        char o[8200]; int on = 0; for(DWORD i = 0; i < got; i++){ if(pty && raw[i] == '\n' && (i == 0 || raw[i - 1] != '\r')) o[on++] = '\r'; o[on++] = raw[i]; }
        if(on){ p.n = 0; b_u8(&p, MSG_CHANNEL_DATA); b_u32(&p, remote); b_str(&p, o, on); if(send_pkt(c, &p)) goto out; rwin -= on; }
        continue;
      }
      if(!(API(kernel32, WillowsProcessRunning)(pi.pid) & 1) && !exited){             /* the shell ended (exit, or the connection's last command) */
        if(API(kernel32, PeekNamedPipe)(out_r, 0, 0, 0, &avail, 0) && avail) continue;
        exited = 1;
        p.n = 0; b_u8(&p, MSG_CHANNEL_REQUEST); b_u32(&p, remote); b_cstr(&p, "exit-status"); b_u8(&p, 0); b_u32(&p, 0); send_pkt(c, &p);
        p.n = 0; b_u8(&p, MSG_CHANNEL_EOF); b_u32(&p, remote); send_pkt(c, &p);
        p.n = 0; b_u8(&p, MSG_CHANNEL_CLOSE); b_u32(&p, remote); if(send_pkt(c, &p)) goto out;
      }
    }
    if(!sock_readable(c, 15)) continue;
    if(ssh_recv(c, &p)) goto out;
    switch(p.p[0]){
      case MSG_CHANNEL_OPEN: { char type[40]; uint32_t sender, win, maxp; g_cstr(&p, type, sizeof type); g_u32(&p, &sender); g_u32(&p, &win); g_u32(&p, &maxp);
        struct buf r = {0};
        if(strcmp(type, "session") || open){ b_u8(&r, MSG_CHANNEL_OPEN_FAILURE); b_u32(&r, sender); b_u32(&r, 1); b_cstr(&r, "only one session is supported"); b_cstr(&r, ""); }
        else { open = 1; remote = sender; rwin = win; rmax = maxp; b_u8(&r, MSG_CHANNEL_OPEN_CONFIRMATION); b_u32(&r, sender); b_u32(&r, 0); b_u32(&r, 1 << 20); b_u32(&r, 32768); }
        int e = send_pkt(c, &r); b_free(&r); if(e) goto out; (void)rmax; break; }
      case MSG_CHANNEL_REQUEST: { uint32_t ch; char name[40]; unsigned want; g_u32(&p, &ch); g_cstr(&p, name, sizeof name); g_u8(&p, &want);
        int ok = 0;
        if(!strcmp(name, "pty-req")){ pty = 1; ok = 1; }
        else if(!strcmp(name, "env") || !strcmp(name, "window-change")) ok = 1;
        else if((!strcmp(name, "shell") || !strcmp(name, "exec")) && !started){
          char cmd[1100] = "terminal --stdio";
          if(!strcmp(name, "exec")){ char e[1000]; g_cstr(&p, e, sizeof e); snprintf(cmd, sizeof cmd, "terminal --stdio -c %s", e); }
          DWORD sa[6] = {24, 0, 0, 0, 1, 0};                           /* SECURITY_ATTRIBUTES: inheritable */
          if(API(kernel32, CreatePipe)(&in_r, &in_w, sa, 0) && API(kernel32, CreatePipe)(&out_r, &out_w, sa, 0)){
            unsigned char si[104]; memset(si, 0, sizeof si); *(DWORD*)si = 104; *(DWORD*)(si + 60) = 0x100;
            *(HANDLE*)(si + 80) = in_r; *(HANDLE*)(si + 88) = out_w; *(HANDLE*)(si + 96) = out_w;
            if(API(kernel32, CreateProcessA)(0, cmd, 0, 0, 1, 0, 0, 0, si, &pi)){ ok = started = 1; API(kernel32, CloseHandle)(in_r); API(kernel32, CloseHandle)(out_w); }
          }
          if(!ok) printf("sshd: could not start the shell\n");
        }
        if(want){ struct buf r = {0}; b_u8(&r, ok ? MSG_CHANNEL_SUCCESS : MSG_CHANNEL_FAILURE); b_u32(&r, remote); int e = send_pkt(c, &r); b_free(&r); if(e) goto out; }
        break; }
      case MSG_CHANNEL_DATA: { uint32_t ch; const unsigned char *d; uint32_t n; g_u32(&p, &ch); if(g_str(&p, &d, &n) || !started) break;
        consumed += n;
        if(consumed > (1 << 19)){ struct buf r = {0}; b_u8(&r, MSG_CHANNEL_WINDOW_ADJUST); b_u32(&r, remote); b_u32(&r, consumed); send_pkt(c, &r); b_free(&r); consumed = 0; }
        DWORD w;
        if(!pty){ API(kernel32, WriteFile)(in_w, d, n, &w, 0); break; }
        /* line editing for the shell, as a terminal driver does: echo, backspace, Enter sends the line */
        char echo[3000]; int en = 0;
        for(uint32_t i = 0; i < n; i++){ unsigned char k = d[i];
          if(esc){ if(esc == 1 && (k == '[' || k == 'O')){ esc = 2; continue; } if(esc == 2 && (k < '@' || k > '~')) continue; esc = 0; continue; }   /* arrows etc.: ignored */
          if(k == 27){ esc = 1; continue; }
          if(k == '\r' || k == '\n'){ if(k == '\n' && i && d[i - 1] == '\r') continue; echo[en++] = '\r'; echo[en++] = '\n'; line[ln++] = '\n'; API(kernel32, WriteFile)(in_w, line, ln, &w, 0); ln = 0; }
          else if(k == 127 || k == 8){ if(ln){ ln--; memcpy(echo + en, "\b \b", 3); en += 3; } }
          else if(k == 3){ memcpy(echo + en, "^C\r\n", 4); en += 4; ln = 0; char x = 3; API(kernel32, WriteFile)(in_w, &x, 1, &w, 0); }
          else if(k == 4){ if(!ln){ API(kernel32, WriteFile)(in_w, "exit\n", 5, &w, 0); } }
          else if(k == 21){ while(ln){ ln--; memcpy(echo + en, "\b \b", 3); en += 3; } }
          else if(k >= 32 && ln < (int)sizeof line - 2){ line[ln++] = (char)k; echo[en++] = (char)k; }
          if(en > (int)sizeof echo - 8){ break; }
        }
        if(en){ p.n = 0; b_u8(&p, MSG_CHANNEL_DATA); b_u32(&p, remote); b_str(&p, echo, en); if(send_pkt(c, &p)) goto out; rwin -= en; }
        break; }
      case MSG_CHANNEL_WINDOW_ADJUST: { uint32_t ch, n; g_u32(&p, &ch); g_u32(&p, &n); rwin += n; break; }
      case MSG_CHANNEL_EOF: if(in_w){ API(kernel32, CloseHandle)(in_w); in_w = 0; } break;
      case MSG_CHANNEL_CLOSE: if(!exited){ p.n = 0; b_u8(&p, MSG_CHANNEL_CLOSE); b_u32(&p, remote); send_pkt(c, &p); } rc = 0; goto out;
      case MSG_GLOBAL_REQUEST: { char n[80]; unsigned w; g_cstr(&p, n, sizeof n); g_u8(&p, &w); if(w){ struct buf r = {0}; b_u8(&r, MSG_REQUEST_FAILURE); send_pkt(c, &r); b_free(&r); } break; }
      case MSG_KEXINIT: if(ssh_kex(c, &p, &hostkey, 0)) goto out; break;
      default: break;
    }
  }
out:
  if(started && (API(kernel32, WillowsProcessRunning)(pi.pid) & 1)) API(kernel32, TerminateProcess)(pi.hProcess, 1);
  if(in_w) API(kernel32, CloseHandle)(in_w); if(out_r) API(kernel32, CloseHandle)(out_r);
  b_free(&p); return rc;
}

int main(int argc, char **argv){
  hin = API(kernel32, GetStdHandle)((DWORD)-10);
  if(argc == 2 && (!strcmp(argv[1], "-password") || !strcmp(argv[1], "password"))) return set_password();
  int port = 22; for(int i = 1; i + 1 < argc; i++) if(!strcmp(argv[i], "-p")) port = atoi(argv[i + 1]);
  if(!have_password() && API(kernel32, GetFileAttributesA)(AUTHKEYS) == 0xFFFFFFFFu){
    printf("sshd: no way to log in yet. Set a password first:  sshd -password\n(or put public keys in C:\\Documents\\.ssh\\authorized_keys)\n"); return 1; }
  if(eckey_load(HOSTKEY, &hostkey)){
    printf("Making the server's host key ...\n");
    if(eckey_generate(&hostkey) || eckey_save(HOSTKEY, &hostkey, "willows")){ printf("sshd: cannot make the host key\n"); return 1; }
  }
  { struct buf b = {0}; eckey_blob(&hostkey, &b); char fp[60]; fingerprint(b.p, b.n, fp); b_free(&b);
    printf("Host key: ECDSA %s\n", fp); }
  if(net_start()){ printf("sshd: no network\n"); return 1; }
  SOCKET ls = API(ws2_32, socket)(2, 1, 6);
  struct sockaddr_in_ a = {2, API(ws2_32, htons)((unsigned short)port), 0, {0}};
  if(API(ws2_32, bind)(ls, &a, sizeof a) || API(ws2_32, listen)(ls, 4)){ printf("sshd: cannot listen on port %d\n", port); return 1; }
  printf("Listening on port %d. Log in from another computer with:  ssh user@<this computer's address>%s\n", port, port == 22 ? "" : " -p <port>");
  for(;;){
    struct sockaddr_in_ from; int fl = sizeof from;
    SOCKET s = API(ws2_32, accept)(ls, &from, &fl); if(s == (SOCKET)~0ull){ API(kernel32, Sleep)(100); continue; }
    unsigned ip = from.addr; char who[40]; snprintf(who, sizeof who, "%u.%u.%u.%u", ip & 255, ip >> 8 & 255, ip >> 16 & 255, ip >> 24);
    struct ssh c; memset(&c, 0, sizeof c); c.s = s; char user[64] = "";
    if(ssh_versions(&c) || ssh_kex(&c, 0, &hostkey, 0) || userauth(&c, user)) printf("sshd: %s: %s\n", who, c.err);
    else { printf("sshd: %s logged in from %s\n", user, who); session(&c); printf("sshd: %s from %s logged out\n", user, who); }
    API(ws2_32, closesocket)(s); b_free(&c.in_raw);
  }
}
