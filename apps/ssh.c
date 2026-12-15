/* ssh.c: an SSH client for the Willows Terminal (protocol in sshlib.h).
     ssh [-p port] [-i keyfile] user@host [command]
     ssh -keygen        make a key pair: C:\Documents\.ssh\id_ecdsa and id_ecdsa.pub (put the .pub line in the server's
                        ~/.ssh/authorized_keys to log in without a password)
   Host keys are remembered in C:\Documents\.ssh\known_hosts (asked the first time, refused if one ever changes). Logs in with the
   key if there is one, then with a password (or keyboard-interactive, which servers use for passwords too). Keys go to the
   remote side as a terminal sends them (arrows, Home/End, function keys as VT100 sequences). */
#include "sshlib.h"

IMP(kernel32, BOOL, ReadConsoleInputA, (HANDLE, void*, DWORD, DWORD*))
IMP(kernel32, BOOL, GetNumberOfConsoleInputEvents, (HANDLE, DWORD*))
IMP(kernel32, BOOL, GetConsoleScreenBufferInfo, (HANDLE, void*))

static HANDLE hin, hout;
static void out(const void *d, size_t n){ DWORD w; API(kernel32, WriteFile)(hout, d, (DWORD)n, &w, 0); }
static void outs(const char *s){ out(s, strlen(s)); }
#define KEYDIR "/Documents/.ssh"

/* one key press from the console: its character (or 0) and virtual-key code; blocks when wait is set */
static int key(int wait, int *vk, int *ch){
  for(;;){
    DWORD n = 0; API(kernel32, GetNumberOfConsoleInputEvents)(hin, &n);
    if(n){ unsigned char rec[20]; DWORD got = 0; API(kernel32, ReadConsoleInputA)(hin, rec, 1, &got);
      if(got && rec[0] == 1 && *(DWORD*)(rec + 4)){ *vk = *(unsigned short*)(rec + 10); *ch = *(unsigned short*)(rec + 14) & 0xFF; return 1; }
      continue; }
    if(!wait) return 0;
    API(kernel32, Sleep)(10);
  }
}
static int read_line(char *buf, int max, int echo){                /* a line typed in the console (Enter ends it) */
  int n = 0; for(;;){ int vk, ch; key(1, &vk, &ch);
    if(ch == 13 || ch == 10){ outs("\n"); buf[n] = 0; return n; }
    if(ch == 8){ if(n){ n--; if(echo) outs("\b \b"); } continue; }
    if(ch >= 32 && n < max - 1){ buf[n++] = (char)ch; if(echo) out(&buf[n - 1], 1); }
  }
}

/* ---- host keys ---- */
static int sscanf_3(const char *s, char *a, char *b, char *c){       /* the first three space-separated words of a known_hosts line */
  char *o[3] = {a, b, c}; size_t lim[3] = {299, 39, 1199}; int n = 0;
  while(n < 3){ while(*s == ' ' || *s == '\t' || *s == '\r') s++; if(!*s || *s == '#') break; size_t k = 0;
    while(*s && *s != ' ' && *s != '\t' && *s != '\r'){ if(k < lim[n]) o[n][k++] = *s; s++; } o[n][k] = 0; n++; }
  return n;
}
static char host_id[300];                                           /* "host" or "[host]:port", as OpenSSH writes it */
static int check_host(const unsigned char *blob, uint32_t n){
  char b64[1200]; b64enc(blob, n, b64, sizeof b64);
  struct buf kb = {(unsigned char*)blob, n, n, 0}; char type[40]; g_cstr(&kb, type, sizeof type);
  int len; char *kh = read_all(KEYDIR "/known_hosts", &len);
  for(char *p = kh; p && *p; ){ char *e = strchr(p, '\n'); if(e) *e = 0;
    char h[300], t[40], k[1200]; if(sscanf_3(p, h, t, k) == 3 && !strcmp(h, host_id)){
      if(!strcmp(t, type) && !strcmp(k, b64)){ free(kh); return 0; }
      if(!strcmp(t, type)){ free(kh); char fp[60]; fingerprint(blob, n, fp);
        printf("\x1b[31m@@@ WARNING: THE HOST KEY OF %s HAS CHANGED! @@@\x1b[0m\nSomeone could be listening in (or the server was reinstalled).\n"
               "The %s key is now %s.\nIf you trust the change, delete the %s line from C:\\Documents\\.ssh\\known_hosts.\n", host_id, type, fp, host_id);
        return -1; } }
    if(!e) break; p = e + 1; }
  free(kh);
  char fp[60]; fingerprint(blob, n, fp);
  printf("The authenticity of host '%s' can't be established.\n%s key fingerprint is %s.\nAre you sure you want to continue connecting (yes/no)? ", host_id, type, fp);
  char a[16]; read_line(a, sizeof a, 1);
  if(strcmp(a, "yes")){ printf("Host key not accepted.\n"); return -1; }
  API(kernel32, CreateDirectoryA)(KEYDIR, 0);
  char line[1600]; int l = snprintf(line, sizeof line, "%s %s %s\n", host_id, type, b64); write_all(KEYDIR "/known_hosts", line, l, 1);
  printf("Warning: Permanently added '%s' (%s) to the list of known hosts.\n", host_id, type);
  return 0;
}

/* ---- user authentication ---- */
static int auth(struct ssh *c, const char *user, const char *keyfile, const char *host){
  struct buf p = {0}; int rc = -1;
  b_u8(&p, MSG_SERVICE_REQUEST); b_cstr(&p, "ssh-userauth"); if(ssh_send(c, &p)) goto out;
  do { if(ssh_recv(c, &p)) goto out; } while(p.p[0] == MSG_EXT_INFO);
  if(p.p[0] != MSG_SERVICE_ACCEPT){ ssh_fail(c, "the server refused user authentication"); goto out; }
  char methods[300] = "publickey,password";
  struct eckey k; int have_key = !eckey_load(keyfile, &k), tried_key = 0, pw_tries = 0, kbd_tries = 0;
  for(;;){
    p.n = 0; b_u8(&p, MSG_USERAUTH_REQUEST); b_cstr(&p, user); b_cstr(&p, "ssh-connection");
    if(have_key && !tried_key && in_list(methods, "publickey")){
      tried_key = 1;
      struct buf blob = {0}, sd = {0}, sig = {0}; eckey_blob(&k, &blob);
      b_str(&sd, c->session_id, 32); b_u8(&sd, MSG_USERAUTH_REQUEST); b_cstr(&sd, user); b_cstr(&sd, "ssh-connection"); b_cstr(&sd, "publickey"); b_u8(&sd, 1);
      b_cstr(&sd, "ecdsa-sha2-nistp256"); b_str(&sd, blob.p, blob.n);
      eckey_sign(&k, sd.p, sd.n, &sig);
      b_cstr(&p, "publickey"); b_u8(&p, 1); b_cstr(&p, "ecdsa-sha2-nistp256"); b_str(&p, blob.p, blob.n); b_str(&p, sig.p, sig.n);
      b_free(&blob); b_free(&sd); b_free(&sig);
    } else if(in_list(methods, "password") && pw_tries < 3){
      pw_tries++; char pw[200]; printf("%s@%s's password: ", user, host); read_line(pw, sizeof pw, 0);
      b_cstr(&p, "password"); b_u8(&p, 0); b_cstr(&p, pw); memset(pw, 0, sizeof pw);
    } else if(in_list(methods, "keyboard-interactive") && kbd_tries < 3){
      kbd_tries++; b_cstr(&p, "keyboard-interactive"); b_cstr(&p, ""); b_cstr(&p, "");
    } else { ssh_fail(c, "Permission denied (no more authentication methods to try)"); goto out; }
    if(ssh_send(c, &p)) goto out;
    for(;;){
      if(ssh_recv(c, &p)) goto out;
      unsigned t = p.p[0];
      if(t == MSG_USERAUTH_SUCCESS){ rc = 0; goto out; }
      if(t == MSG_USERAUTH_BANNER){ char b[2000]; g_cstr(&p, b, sizeof b); outs(b); continue; }
      if(t == MSG_USERAUTH_FAILURE){ g_cstr(&p, methods, sizeof methods); if(pw_tries || kbd_tries) printf("Permission denied, please try again.\n"); break; }
      if(t == 60 && kbd_tries){                                    /* keyboard-interactive: the server's questions */
        char name[200], instr[400], lang[40]; uint32_t np; g_cstr(&p, name, sizeof name); g_cstr(&p, instr, sizeof instr); g_cstr(&p, lang, sizeof lang); g_u32(&p, &np);
        if(name[0]) printf("%s\n", name); if(instr[0]) printf("%s\n", instr);
        struct buf r = {0}; b_u8(&r, 61); b_u32(&r, np);
        for(uint32_t i = 0; i < np && i < 8; i++){ char q[300]; unsigned echo; g_cstr(&p, q, sizeof q); g_u8(&p, &echo); outs(q); char a[200]; read_line(a, sizeof a, echo); b_cstr(&r, a); memset(a, 0, sizeof a); }
        if(ssh_send(c, &r)){ b_free(&r); goto out; } b_free(&r); continue;
      }
    }
  }
out:
  b_free(&p); return rc;
}

/* ---- the session: a terminal on the server ---- */
static int vt_key(int vk, const char **seq){                       /* keys without a character: VT100/xterm sequences */
  switch(vk){ case 0x26: *seq = "\x1b[A"; return 1; case 0x28: *seq = "\x1b[B"; return 1; case 0x27: *seq = "\x1b[C"; return 1; case 0x25: *seq = "\x1b[D"; return 1;
    case 0x24: *seq = "\x1b[H"; return 1; case 0x23: *seq = "\x1b[F"; return 1; case 0x2E: *seq = "\x1b[3~"; return 1; case 0x2D: *seq = "\x1b[2~"; return 1;
    case 0x21: *seq = "\x1b[5~"; return 1; case 0x22: *seq = "\x1b[6~"; return 1;
    case 0x70: *seq = "\x1bOP"; return 1; case 0x71: *seq = "\x1bOQ"; return 1; case 0x72: *seq = "\x1bOR"; return 1; case 0x73: *seq = "\x1bOS"; return 1; }
  return 0;
}
static int session(struct ssh *c, const char *command){
  struct buf p = {0}; int rc = -1; uint32_t remote = 0, local_window = 1 << 20, consumed = 0; int exit_code = -1;
  b_u8(&p, MSG_CHANNEL_OPEN); b_cstr(&p, "session"); b_u32(&p, 0); b_u32(&p, local_window); b_u32(&p, 32768); if(ssh_send(c, &p)) goto out;
  for(;;){ if(ssh_recv(c, &p)) goto out; if(p.p[0] == MSG_CHANNEL_OPEN_CONFIRMATION) break;
    if(p.p[0] == MSG_CHANNEL_OPEN_FAILURE){ ssh_fail(c, "the server refused to open a session"); goto out; }
    if(p.p[0] == MSG_GLOBAL_REQUEST){ char n[80]; unsigned w; g_cstr(&p, n, sizeof n); g_u8(&p, &w); if(w){ struct buf r = {0}; b_u8(&r, MSG_REQUEST_FAILURE); ssh_send(c, &r); b_free(&r); } } }
  { uint32_t me; g_u32(&p, &me); g_u32(&p, &remote); }
  int cols = 80, rows = 24; { unsigned char sb[22]; if(API(kernel32, GetConsoleScreenBufferInfo)(hout, sb)){ int w = *(short*)(sb + 18) - *(short*)(sb + 14) + 1, h = *(short*)(sb + 20) - *(short*)(sb + 16) + 1; if(w > 20) cols = w; if(h > 5) rows = h; } }
  p.n = 0; b_u8(&p, MSG_CHANNEL_REQUEST); b_u32(&p, remote); b_cstr(&p, "pty-req"); b_u8(&p, 1); b_cstr(&p, "xterm");
  b_u32(&p, cols); b_u32(&p, rows); b_u32(&p, 0); b_u32(&p, 0); b_str(&p, "\0", 1); if(ssh_send(c, &p)) goto out;
  p.n = 0; b_u8(&p, MSG_CHANNEL_REQUEST); b_u32(&p, remote); b_cstr(&p, command ? "exec" : "shell"); b_u8(&p, 1); if(command) b_cstr(&p, command);
  if(ssh_send(c, &p)) goto out;
  for(;;){
    int vk, ch;
    while(key(0, &vk, &ch)){                                        /* the keyboard -> the server */
      char k[8]; const char *seq = 0; size_t kn = 0;
      if(ch){ k[0] = ch == 8 ? 0x7F : (char)ch; kn = 1; } else if(vt_key(vk, &seq)){ kn = strlen(seq); memcpy(k, seq, kn); }
      if(!kn) continue;
      p.n = 0; b_u8(&p, MSG_CHANNEL_DATA); b_u32(&p, remote); b_str(&p, k, kn); if(ssh_send(c, &p)) goto out;
    }
    if(!sock_readable(c, 15)) continue;
    if(ssh_recv(c, &p)) goto out;
    switch(p.p[0]){
      case MSG_CHANNEL_DATA: case MSG_CHANNEL_EXTENDED_DATA: {
        uint32_t ch_, type; const unsigned char *d; uint32_t n; g_u32(&p, &ch_); if(p.p[0] == MSG_CHANNEL_EXTENDED_DATA) g_u32(&p, &type);
        if(!g_str(&p, &d, &n)){ out(d, n); consumed += n; }
        if(consumed > local_window / 2){ struct buf r = {0}; b_u8(&r, MSG_CHANNEL_WINDOW_ADJUST); b_u32(&r, remote); b_u32(&r, consumed); ssh_send(c, &r); b_free(&r); consumed = 0; }
        break; }
      case MSG_CHANNEL_REQUEST: { uint32_t ch_; char name[40]; unsigned want; g_u32(&p, &ch_); g_cstr(&p, name, sizeof name); g_u8(&p, &want);
        if(!strcmp(name, "exit-status")){ uint32_t v; g_u32(&p, &v); exit_code = (int)v; }
        if(want){ struct buf r = {0}; b_u8(&r, MSG_CHANNEL_FAILURE); b_u32(&r, remote); ssh_send(c, &r); b_free(&r); } break; }
      case MSG_CHANNEL_FAILURE: ssh_fail(c, "the server refused the terminal or the command"); goto out;
      case MSG_CHANNEL_EOF: break;
      case MSG_CHANNEL_CLOSE: { struct buf r = {0}; b_u8(&r, MSG_CHANNEL_CLOSE); b_u32(&r, remote); ssh_send(c, &r); b_free(&r); rc = exit_code < 0 ? 0 : exit_code; goto out; }
      case MSG_GLOBAL_REQUEST: { char n[80]; unsigned w; g_cstr(&p, n, sizeof n); g_u8(&p, &w); if(w){ struct buf r = {0}; b_u8(&r, MSG_REQUEST_FAILURE); ssh_send(c, &r); b_free(&r); } break; }
      case MSG_KEXINIT: if(ssh_kex(c, &p, 0, 0)) goto out; break;        /* the server renews the keys */
      default: break;
    }
  }
out:
  b_free(&p); return rc;
}

static int keygen(void){
  struct eckey k; if(eckey_generate(&k)){ printf("ssh: could not make a key\n"); return 1; }
  API(kernel32, CreateDirectoryA)(KEYDIR, 0);
  if(API(kernel32, GetFileAttributesA)(KEYDIR "/id_ecdsa") != 0xFFFFFFFFu){ printf("C:\\Documents\\.ssh\\id_ecdsa exists already: delete it first to make a new one.\n"); return 1; }
  char pl[300]; eckey_publine(&k, "user@willows", pl, sizeof pl);
  if(eckey_save(KEYDIR "/id_ecdsa", &k, "user@willows") || write_all(KEYDIR "/id_ecdsa.pub", pl, (int)strlen(pl), 0)){ printf("ssh: cannot write the key files\n"); return 1; }
  struct buf b = {0}; eckey_blob(&k, &b); char fp[60]; fingerprint(b.p, b.n, fp); b_free(&b);
  printf("Your key is in C:\\Documents\\.ssh\\id_ecdsa, the public part in id_ecdsa.pub:\n%s", pl);
  printf("Fingerprint: %s\nAdd that line to ~/.ssh/authorized_keys on a server to log in there without a password.\n", fp);
  return 0;
}

int main(int argc, char **argv){
  hin = API(kernel32, GetStdHandle)((DWORD)-10); hout = API(kernel32, GetStdHandle)((DWORD)-11);
  if(argc == 2 && (!strcmp(argv[1], "-keygen") || !strcmp(argv[1], "keygen"))) return keygen();
  int port = 22; const char *target = 0, *keyfile = KEYDIR "/id_ecdsa"; char cmd[1000] = ""; int cn = 0;
  for(int i = 1; i < argc; i++){
    if(!target && !strcmp(argv[i], "-p") && i + 1 < argc){ port = atoi(argv[++i]); continue; }
    if(!target && !strcmp(argv[i], "-i") && i + 1 < argc){ keyfile = argv[++i]; continue; }
    if(!target){ target = argv[i]; continue; }
    cn += snprintf(cmd + cn, sizeof cmd - cn, "%s%s", cn ? " " : "", argv[i]);
  }
  if(!target){ printf("usage: ssh [-p port] [-i keyfile] user@host [command]\n       ssh -keygen   (make a key pair in C:\\Documents\\.ssh)\n"); return 255; }
  char user[100] = "user", host[200]; const char *at = strchr(target, '@');
  if(at){ size_t l = (size_t)(at - target); if(l >= sizeof user) l = sizeof user - 1; memcpy(user, target, l); user[l] = 0; snprintf(host, sizeof host, "%s", at + 1); }
  else snprintf(host, sizeof host, "%s", target);
  if(port == 22) snprintf(host_id, sizeof host_id, "%s", host); else snprintf(host_id, sizeof host_id, "[%s]:%d", host, port);
  if(net_start()){ printf("ssh: no network\n"); return 255; }
  struct hostent_ *he = API(ws2_32, gethostbyname)(host);
  if(!he || !he->h_addr_list || !he->h_addr_list[0]){ printf("ssh: Could not resolve hostname %s\n", host); return 255; }
  struct ssh c; memset(&c, 0, sizeof c); c.client = 1;
  c.s = API(ws2_32, socket)(2, 1, 6);
  struct sockaddr_in_ a = {2, API(ws2_32, htons)((unsigned short)port), *(unsigned int*)he->h_addr_list[0], {0}};
  if(API(ws2_32, connect)(c.s, &a, sizeof a)){ int e = API(ws2_32, WSAGetLastError)();
    printf("ssh: connect to host %s port %d: %s\n", host, port, e == 10061 ? "Connection refused" : e == 10060 ? "Connection timed out" : e == 10050 ? "Network is down (no address yet?)" : "Network is unreachable");
    return 255; }
  int rc = 255;
  if(ssh_versions(&c) || ssh_kex(&c, 0, 0, check_host) || auth(&c, user, keyfile, host)) printf("ssh: %s\n", c.err);
  else { rc = session(&c, cmd[0] ? cmd : 0); if(rc < 0){ printf("\nssh: %s\n", c.err); rc = 255; } else printf("Connection to %s closed.\n", host); }
  API(ws2_32, closesocket)(c.s);
  return rc;
}
