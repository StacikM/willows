#pragma once
/* sshlib.h: the SSH protocol (RFC 4253/4252/4254) shared by the client (apps/ssh.c) and the server (apps/sshd.c), on BearSSL.
   One set of algorithms, the ones every current OpenSSH accepts by default:
     key exchange   curve25519-sha256 (and its old name curve25519-sha256@libssh.org)
     host keys      ecdsa-sha2-nistp256 (ours); the client also verifies rsa-sha2-256/512 (most servers have one)
     cipher, MAC    aes128-ctr with hmac-sha2-256
     user keys      ecdsa-sha2-nistp256 (C:\Documents\.ssh\id_ecdsa), and passwords
   Not supported: ed25519 keys (BearSSL has no Ed25519), compression, port forwarding, agent forwarding.
   Built with tools/buildssh.sh. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "winui.h"
#include "bearssl.h"

typedef unsigned long long SOCKET;
struct sockaddr_in_ { short family; unsigned short port; unsigned int addr; char zero[8]; };
typedef struct { unsigned int count; SOCKET fd[64]; } fd_set_;
struct timeval_ { long sec, usec; };
IMP(ws2_32, SOCKET, socket, (int, int, int))
IMP(ws2_32, int, connect, (SOCKET, const void*, int))
IMP(ws2_32, int, bind, (SOCKET, const void*, int))
IMP(ws2_32, int, listen, (SOCKET, int))
IMP(ws2_32, SOCKET, accept, (SOCKET, void*, int*))
IMP(ws2_32, int, send, (SOCKET, const char*, int, int))
IMP(ws2_32, int, recv, (SOCKET, char*, int, int))
IMP(ws2_32, int, closesocket, (SOCKET))
IMP(ws2_32, int, select, (int, fd_set_*, fd_set_*, fd_set_*, const struct timeval_*))
IMP(ws2_32, int, setsockopt, (SOCKET, int, int, const char*, int))
IMP(ws2_32, unsigned short, htons, (unsigned short))
IMP(ws2_32, int, WSAGetLastError, (void))
IMP(bcrypt, long, BCryptGenRandom, (void*, unsigned char*, DWORD, DWORD))
IMP(kernel32, HANDLE, GetStdHandle, (DWORD))

#define SSH_VERSION "SSH-2.0-Willows_1.0"
enum { MSG_DISCONNECT = 1, MSG_IGNORE = 2, MSG_UNIMPLEMENTED = 3, MSG_DEBUG = 4, MSG_SERVICE_REQUEST = 5, MSG_SERVICE_ACCEPT = 6, MSG_EXT_INFO = 7,
       MSG_KEXINIT = 20, MSG_NEWKEYS = 21, MSG_KEX_ECDH_INIT = 30, MSG_KEX_ECDH_REPLY = 31,
       MSG_USERAUTH_REQUEST = 50, MSG_USERAUTH_FAILURE = 51, MSG_USERAUTH_SUCCESS = 52, MSG_USERAUTH_BANNER = 53, MSG_USERAUTH_PK_OK = 60,
       MSG_GLOBAL_REQUEST = 80, MSG_REQUEST_SUCCESS = 81, MSG_REQUEST_FAILURE = 82,
       MSG_CHANNEL_OPEN = 90, MSG_CHANNEL_OPEN_CONFIRMATION = 91, MSG_CHANNEL_OPEN_FAILURE = 92, MSG_CHANNEL_WINDOW_ADJUST = 93,
       MSG_CHANNEL_DATA = 94, MSG_CHANNEL_EXTENDED_DATA = 95, MSG_CHANNEL_EOF = 96, MSG_CHANNEL_CLOSE = 97,
       MSG_CHANNEL_REQUEST = 98, MSG_CHANNEL_SUCCESS = 99, MSG_CHANNEL_FAILURE = 100 };

/* ---- random numbers: the kernel's (BCryptGenRandom), stirred through HMAC-DRBG for BearSSL's key generation ---- */
static void ssh_random(void *p, size_t n){ API(bcrypt, BCryptGenRandom)(0, p, (DWORD)n, 2); }
static br_hmac_drbg_context ssh_drbg; static int ssh_drbg_ok;
static const br_prng_class **ssh_prng(void){
  if(!ssh_drbg_ok){ unsigned char seed[48]; ssh_random(seed, sizeof seed); br_hmac_drbg_init(&ssh_drbg, &br_sha256_vtable, seed, sizeof seed); ssh_drbg_ok = 1; }
  return &ssh_drbg.vtable;
}

/* ---- growable byte buffers, and SSH's encodings (uint32, string, mpint, name-list) ---- */
struct buf { unsigned char *p; size_t n, cap, rd; };
static void b_need(struct buf *b, size_t k){ if(b->n + k > b->cap){ b->cap = (b->n + k) * 2 + 64; b->p = realloc(b->p, b->cap); } }
static void b_put(struct buf *b, const void *d, size_t k){ b_need(b, k); memcpy(b->p + b->n, d, k); b->n += k; }
static void b_u8(struct buf *b, unsigned v){ unsigned char c = (unsigned char)v; b_put(b, &c, 1); }
static void b_u32(struct buf *b, uint32_t v){ unsigned char t[4] = {v >> 24, v >> 16, v >> 8, v}; b_put(b, t, 4); }
static void b_str(struct buf *b, const void *d, size_t k){ b_u32(b, (uint32_t)k); b_put(b, d, k); }
static void b_cstr(struct buf *b, const char *s){ b_str(b, s, strlen(s)); }
static void b_mpint(struct buf *b, const unsigned char *d, size_t k){                /* unsigned big-endian number */
  while(k && !*d){ d++; k--; }
  if(k && (*d & 0x80)){ b_u32(b, (uint32_t)k + 1); b_u8(b, 0); b_put(b, d, k); } else b_str(b, d, k);
}
static void b_free(struct buf *b){ free(b->p); memset(b, 0, sizeof *b); }
static int g_u8(struct buf *b, unsigned *v){ if(b->rd + 1 > b->n) return -1; *v = b->p[b->rd++]; return 0; }
static int g_u32(struct buf *b, uint32_t *v){ if(b->rd + 4 > b->n) return -1; unsigned char *q = b->p + b->rd; *v = (uint32_t)q[0] << 24 | q[1] << 16 | q[2] << 8 | q[3]; b->rd += 4; return 0; }
static int g_str(struct buf *b, const unsigned char **d, uint32_t *k){ if(g_u32(b, k) || b->rd + *k > b->n) return -1; *d = b->p + b->rd; b->rd += *k; return 0; }
static int g_cstr(struct buf *b, char *out, size_t max){                              /* a string as C text (cut at max-1) */
  const unsigned char *d; uint32_t k; if(g_str(b, &d, &k)) return -1;
  size_t m = k < max - 1 ? k : max - 1; memcpy(out, d, m); out[m] = 0; return 0;
}
static int in_list(const char *list, const char *name){                               /* is name in the comma-separated list? */
  size_t l = strlen(name);
  for(const char *p = list; *p; ){ const char *e = strchr(p, ','); size_t k = e ? (size_t)(e - p) : strlen(p); if(k == l && !memcmp(p, name, l)) return 1; if(!e) break; p = e + 1; }
  return 0;
}
static int pick(const char *ours, const char *theirs, int we_are_client, char *out, size_t max){   /* the client's first choice the server has */
  const char *c = we_are_client ? ours : theirs, *s = we_are_client ? theirs : ours;
  for(const char *p = c; *p; ){ const char *e = strchr(p, ','); size_t k = e ? (size_t)(e - p) : strlen(p); char n[64];
    if(k < sizeof n){ memcpy(n, p, k); n[k] = 0; if(in_list(s, n) && k < max){ strcpy(out, n); return 0; } }
    if(!e) break; p = e + 1; }
  return -1;
}

/* ---- the connection: packets, encryption (aes128-ctr), integrity (hmac-sha2-256) ---- */
struct dir { int on; br_aes_ct64_ctr_keys aes; unsigned char iv[16]; br_hmac_key_context mac; };
struct ssh {
  SOCKET s; int client; uint32_t seq_in, seq_out; struct dir in, out;
  char v_c[256], v_s[256];                                  /* version lines (without CR LF) */
  unsigned char session_id[32]; int have_sid;
  struct buf in_raw;                                         /* bytes received and not yet used */
  char err[160];
};
static int ssh_fail(struct ssh *c, const char *m){ snprintf(c->err, sizeof c->err, "%s", m); return -1; }
static int sock_send(struct ssh *c, const void *d, size_t n){
  const char *p = d; while(n){ int r = API(ws2_32, send)(c->s, p, n > 65536 ? 65536 : (int)n, 0); if(r <= 0) return ssh_fail(c, "connection lost (send)"); p += r; n -= r; } return 0;
}
static int sock_fill(struct ssh *c, size_t need){                                   /* have at least need unread bytes in in_raw */
  while(c->in_raw.n - c->in_raw.rd < need){
    if(c->in_raw.rd && c->in_raw.rd == c->in_raw.n){ c->in_raw.n = c->in_raw.rd = 0; }
    b_need(&c->in_raw, 16384);
    int r = API(ws2_32, recv)(c->s, (char*)c->in_raw.p + c->in_raw.n, 16384, 0);
    if(r <= 0) return ssh_fail(c, "connection closed by the other side");
    c->in_raw.n += r;
  }
  return 0;
}
static int sock_readable(struct ssh *c, int ms){                                     /* data waiting (or the connection closed)? */
  if(c->in_raw.n > c->in_raw.rd) return 1;
  fd_set_ f = {1, {c->s}}; struct timeval_ t = {0, ms * 1000L};
  return API(ws2_32, select)(0, &f, 0, 0, &t) > 0;
}
static void ctr_xor(struct dir *d, unsigned char *p, size_t n){                      /* AES-CTR with SSH's 128-bit big-endian counter */
  while(n){
    uint32_t cc = (uint32_t)d->iv[12] << 24 | d->iv[13] << 16 | d->iv[14] << 8 | d->iv[15];
    size_t blocks = n / 16, room = (size_t)(0x100000000ull - cc); if(blocks > room) blocks = room;   /* (BearSSL counts the low 32 bits only) */
    uint32_t nc = br_aes_ct64_ctr_run(&d->aes, d->iv, cc, p, blocks * 16);
    d->iv[12] = nc >> 24; d->iv[13] = nc >> 16; d->iv[14] = nc >> 8; d->iv[15] = nc;
    if(!nc) for(int i = 11; i >= 0 && !++d->iv[i]; i--);                              /* carry into the upper 96 bits */
    p += blocks * 16; n -= blocks * 16;
  }
}
static void mac_of(struct dir *d, uint32_t seq, const unsigned char *pkt, size_t n, unsigned char out[32]){
  br_hmac_context h; unsigned char s[4] = {seq >> 24, seq >> 16, seq >> 8, seq};
  br_hmac_init(&h, &d->mac, 0); br_hmac_update(&h, s, 4); br_hmac_update(&h, pkt, n); br_hmac_out(&h, out);
}
static int ssh_send(struct ssh *c, struct buf *payload){
  size_t bs = c->out.on ? 16 : 8, len = 4 + 1 + payload->n, pad = bs - len % bs; if(pad < 4) pad += bs;
  struct buf p = {0}; b_u32(&p, (uint32_t)(1 + payload->n + pad)); b_u8(&p, (unsigned)pad); b_put(&p, payload->p, payload->n);
  unsigned char r[32]; ssh_random(r, pad); b_put(&p, r, pad);
  int rc;
  if(c->out.on){ unsigned char m[32]; mac_of(&c->out, c->seq_out, p.p, p.n, m); ctr_xor(&c->out, p.p, p.n); b_put(&p, m, 32); }
  rc = sock_send(c, p.p, p.n); c->seq_out++; b_free(&p); return rc;
}
static int ssh_recv(struct ssh *c, struct buf *payload){                             /* the next packet's payload (message type first) */
  for(;;){
    size_t bs = c->in.on ? 16 : 8;
    if(sock_fill(c, bs)) return -1;
    unsigned char *h = c->in_raw.p + c->in_raw.rd;
    if(c->in.on) ctr_xor(&c->in, h, bs);
    uint32_t len = (uint32_t)h[0] << 24 | h[1] << 16 | h[2] << 8 | h[3];
    if(len < 5 || len > 300000 || (len + 4) % bs) return ssh_fail(c, "bad packet from the other side (wrong key or corrupted)");
    size_t total = 4 + len, maclen = c->in.on ? 32 : 0;
    if(sock_fill(c, total + maclen)) return -1;
    h = c->in_raw.p + c->in_raw.rd;
    if(c->in.on){ ctr_xor(&c->in, h + bs, total - bs); unsigned char m[32]; mac_of(&c->in, c->seq_in, h, total, m);
      if(memcmp(m, h + total, 32)) return ssh_fail(c, "message authentication failed: the connection was tampered with"); }
    c->seq_in++;
    unsigned pad = h[4]; if(pad + 1 > len) return ssh_fail(c, "bad padding");
    payload->n = payload->rd = 0; b_put(payload, h + 5, len - 1 - pad);
    c->in_raw.rd += total + maclen;
    unsigned t = payload->p[0];
    if(t == MSG_IGNORE || t == MSG_DEBUG || t == MSG_UNIMPLEMENTED) continue;
    if(t == MSG_DISCONNECT){ payload->rd = 1; uint32_t code; char why[120] = ""; g_u32(payload, &code); g_cstr(payload, why, sizeof why);
      snprintf(c->err, sizeof c->err, "the other side disconnected: %s", why[0] ? why : "no reason given"); return -1; }
    payload->rd = 1; return 0;
  }
}
static void ssh_disconnect(struct ssh *c, unsigned code, const char *why){
  struct buf p = {0}; b_u8(&p, MSG_DISCONNECT); b_u32(&p, code); b_cstr(&p, why); b_cstr(&p, ""); ssh_send(c, &p); b_free(&p);
}

/* ---- version exchange ---- */
static int ssh_versions(struct ssh *c){
  char line[300]; snprintf(line, sizeof line, "%s\r\n", SSH_VERSION);
  if(sock_send(c, line, strlen(line))) return -1;
  for(int tries = 0; tries < 50; tries++){                    /* servers may send other lines first */
    size_t k = 0;
    for(;;){ if(sock_fill(c, 1)) return -1; char ch = (char)c->in_raw.p[c->in_raw.rd++]; if(ch == '\n') break; if(ch != '\r' && k < sizeof line - 1) line[k++] = ch; }
    line[k] = 0;
    if(!strncmp(line, "SSH-", 4)){
      if(strncmp(line, "SSH-2.0-", 8) && strncmp(line, "SSH-1.99-", 9)) return ssh_fail(c, "the other side does not speak SSH 2");
      snprintf(c->client ? c->v_s : c->v_c, 256, "%s", line); snprintf(c->client ? c->v_c : c->v_s, 256, "%s", SSH_VERSION); return 0;
    }
  }
  return ssh_fail(c, "no SSH version line received");
}

/* ---- host and user keys: ecdsa-sha2-nistp256 ---- */
struct eckey { unsigned char sk[32]; unsigned char pub[65]; };              /* private scalar, public point (uncompressed) */
static int eckey_generate(struct eckey *k){
  br_ec_private_key sk; unsigned char kb[BR_EC_KBUF_PRIV_MAX_SIZE];
  if(!br_ec_keygen(ssh_prng(), &br_ec_p256_m31, &sk, kb, BR_EC_secp256r1) || sk.xlen != 32) return -1;
  memcpy(k->sk, sk.x, 32);
  br_ec_public_key pk; unsigned char pb[BR_EC_KBUF_PUB_MAX_SIZE];
  if(br_ec_compute_pub(&br_ec_p256_m31, &pk, pb, &sk) != 65) return -1;
  memcpy(k->pub, pk.q, 65); return 0;
}
static void eckey_blob(const struct eckey *k, struct buf *b){ b_cstr(b, "ecdsa-sha2-nistp256"); b_cstr(b, "nistp256"); b_str(b, k->pub, 65); }
static void eckey_sign(const struct eckey *k, const void *data, size_t n, struct buf *sigblob){   /* string(alg) string(mpint r, mpint s) */
  unsigned char h[32], sig[64]; br_sha256_context s; br_sha256_init(&s); br_sha256_update(&s, data, n); br_sha256_out(&s, h);
  br_ec_private_key sk = {BR_EC_secp256r1, (unsigned char*)k->sk, 32};
  br_ecdsa_i31_sign_raw(&br_ec_p256_m31, &br_sha256_vtable, h, &sk, sig);
  struct buf rs = {0}; b_mpint(&rs, sig, 32); b_mpint(&rs, sig + 32, 32);
  b_cstr(sigblob, "ecdsa-sha2-nistp256"); b_str(sigblob, rs.p, rs.n); b_free(&rs);
}
/* checks a signature blob over data, made by the key in keyblob (ecdsa-sha2-nistp256, rsa-sha2-256/512 with an ssh-rsa key) */
static int verify_sig(const unsigned char *keyblob, uint32_t kn, const unsigned char *sigblob, uint32_t sn, const void *data, size_t dn){
  struct buf kb = {(unsigned char*)keyblob, kn, kn, 0}, sb = {(unsigned char*)sigblob, sn, sn, 0};
  char kt[40], st[40]; if(g_cstr(&kb, kt, sizeof kt) || g_cstr(&sb, st, sizeof st)) return 0;
  const unsigned char *sig; uint32_t sl; if(g_str(&sb, &sig, &sl)) return 0;
  if(!strcmp(kt, "ecdsa-sha2-nistp256") && !strcmp(st, kt)){
    const unsigned char *q, *cv; uint32_t ql, cl; if(g_str(&kb, &cv, &cl) || g_str(&kb, &q, &ql) || ql != 65) return 0;
    struct buf rs = {(unsigned char*)sig, sl, sl, 0}; const unsigned char *r, *s; uint32_t rl, sl2;
    if(g_str(&rs, &r, &rl) || g_str(&rs, &s, &sl2)) return 0;
    while(rl > 32 && !*r){ r++; rl--; } while(sl2 > 32 && !*s){ s++; sl2--; } if(rl > 32 || sl2 > 32) return 0;
    unsigned char raw[64] = {0}; memcpy(raw + 32 - rl, r, rl); memcpy(raw + 64 - sl2, s, sl2);
    unsigned char h[32]; br_sha256_context c; br_sha256_init(&c); br_sha256_update(&c, data, dn); br_sha256_out(&c, h);
    br_ec_public_key pk = {BR_EC_secp256r1, (unsigned char*)q, 65};
    return br_ecdsa_i31_vrfy_raw(&br_ec_p256_m31, h, 32, &pk, raw, 64) == 1;
  }
  if(!strcmp(kt, "ssh-rsa") && (!strcmp(st, "rsa-sha2-256") || !strcmp(st, "rsa-sha2-512"))){
    const unsigned char *e, *n; uint32_t el, nl; if(g_str(&kb, &e, &el) || g_str(&kb, &n, &nl)) return 0;
    while(el && !*e){ e++; el--; } while(nl && !*n){ n++; nl--; }
    br_rsa_public_key pk = {(unsigned char*)n, nl, (unsigned char*)e, el};
    int big = !strcmp(st, "rsa-sha2-512"); unsigned char h[64], got[64];
    if(big){ br_sha512_context c; br_sha512_init(&c); br_sha512_update(&c, data, dn); br_sha512_out(&c, h); }
    else { br_sha256_context c; br_sha256_init(&c); br_sha256_update(&c, data, dn); br_sha256_out(&c, h); }
    size_t hl = big ? 64 : 32;
    if(!br_rsa_i31_pkcs1_vrfy(sig, sl, big ? BR_HASH_OID_SHA512 : BR_HASH_OID_SHA256, hl, &pk, got)) return 0;
    return !memcmp(got, h, hl);
  }
  return 0;
}
/* the SHA-256 fingerprint of a key blob, as OpenSSH prints it ("SHA256:" + base64 without padding) */
static int b64enc(const unsigned char *d, size_t n, char *out, size_t max);
static void fingerprint(const unsigned char *blob, size_t n, char out[60]){
  unsigned char h[32]; br_sha256_context c; br_sha256_init(&c); br_sha256_update(&c, blob, n); br_sha256_out(&c, h);
  strcpy(out, "SHA256:"); b64enc(h, 32, out + 7, 52); char *e = out + strlen(out); while(e > out && e[-1] == '=') *--e = 0;
}
static int b64enc(const unsigned char *d, size_t n, char *out, size_t max){
  static const char t[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"; size_t o = 0;
  for(size_t i = 0; i < n; i += 3){ uint32_t v = (uint32_t)d[i] << 16 | (i + 1 < n ? d[i + 1] << 8 : 0) | (i + 2 < n ? d[i + 2] : 0);
    if(o + 5 > max) return -1;
    out[o++] = t[v >> 18 & 63]; out[o++] = t[v >> 12 & 63]; out[o++] = i + 1 < n ? t[v >> 6 & 63] : '='; out[o++] = i + 2 < n ? t[v & 63] : '='; }
  out[o] = 0; return (int)o;
}
static int b64dec(const char *s, unsigned char *out, size_t max){
  size_t o = 0; uint32_t v = 0; int bits = 0;
  for(; *s && *s != ' ' && *s != '\r' && *s != '\n'; s++){
    int c = *s; int x = c >= 'A' && c <= 'Z' ? c - 'A' : c >= 'a' && c <= 'z' ? c - 'a' + 26 : c >= '0' && c <= '9' ? c - '0' + 52 : c == '+' ? 62 : c == '/' ? 63 : -1;
    if(c == '=') break; if(x < 0) return -1;
    v = v << 6 | (uint32_t)x; bits += 6; if(bits >= 8){ bits -= 8; if(o >= max) return -1; out[o++] = (unsigned char)(v >> bits); }
  }
  return (int)o;
}

/* ---- files: keys and known hosts live under C:\Documents\.ssh (and C:\System for the server) ---- */
static char *read_all(const char *path, int *len){
  HANDLE h = API(kernel32, CreateFileA)(path, 0x80000000, 1, 0, 3, 0, 0); if(h == (HANDLE)~0ull) return 0;
  DWORD sz = API(kernel32, GetFileSize)(h, 0), got = 0; char *b = malloc(sz + 1); if(sz) API(kernel32, ReadFile)(h, b, sz, &got, 0);
  API(kernel32, CloseHandle)(h); b[got] = 0; if(len) *len = (int)got; return b;
}
static int write_all(const char *path, const void *d, int n, int append){
  HANDLE h = API(kernel32, CreateFileA)(path, 0x40000000, 0, 0, append ? 4 : 2, 0, 0); if(h == (HANDLE)~0ull) return -1;
  if(append) API(kernel32, SetFilePointer)(h, 0, 0, 2);
  DWORD w = 0; API(kernel32, WriteFile)(h, d, n, &w, 0); API(kernel32, CloseHandle)(h); return (int)w == n ? 0 : -1;
}
/* key file: "willows-ecdsa-key-v1\n" + hex private scalar + "\n" + base64 public blob (OpenSSH key files are not read) */
static int eckey_load(const char *path, struct eckey *k){
  int n; char *t = read_all(path, &n); if(!t) return -1;
  int ok = -1;
  if(!strncmp(t, "willows-ecdsa-key-v1\n", 21) && n >= 21 + 64){
    for(int i = 0; i < 32; i++){ unsigned v = 0; for(int j = 0; j < 2; j++){ char c = t[21 + 2 * i + j]; v = v * 16 + (c >= 'a' ? c - 'a' + 10 : c - '0'); } k->sk[i] = (unsigned char)v; }
    br_ec_private_key sk = {BR_EC_secp256r1, k->sk, 32}; br_ec_public_key pk; unsigned char pb[BR_EC_KBUF_PUB_MAX_SIZE];
    if(br_ec_compute_pub(&br_ec_p256_m31, &pk, pb, &sk) == 65){ memcpy(k->pub, pk.q, 65); ok = 0; }
  }
  free(t); return ok;
}
static void eckey_publine(const struct eckey *k, const char *comment, char *out, size_t max){   /* OpenSSH's one-line public key format */
  struct buf b = {0}; eckey_blob(k, &b); char e[200]; b64enc(b.p, b.n, e, sizeof e); b_free(&b);
  snprintf(out, max, "ecdsa-sha2-nistp256 %s %s\n", e, comment);
}
static int eckey_save(const char *path, const struct eckey *k, const char *comment){
  char t[600]; int n = snprintf(t, sizeof t, "willows-ecdsa-key-v1\n"); for(int i = 0; i < 32; i++) n += snprintf(t + n, sizeof t - n, "%02x", k->sk[i]);
  n += snprintf(t + n, sizeof t - n, "\n"); char pl[300]; eckey_publine(k, comment, pl, sizeof pl); n += snprintf(t + n, sizeof t - n, "%s", pl);
  return write_all(path, t, n, 0);
}

/* ---- key exchange: curve25519-sha256; exchange hash H, keys "A".."F" ---- */
#define KEX_ALGS "curve25519-sha256,curve25519-sha256@libssh.org"
#define CIPHERS "aes128-ctr"
#define MACS "hmac-sha2-256"
static void kexinit_payload(struct ssh *c, struct buf *p){
  unsigned char cookie[16]; ssh_random(cookie, 16);
  b_u8(p, MSG_KEXINIT); b_put(p, cookie, 16);
  b_cstr(p, KEX_ALGS);
  b_cstr(p, c->client ? "ecdsa-sha2-nistp256,rsa-sha2-512,rsa-sha2-256" : "ecdsa-sha2-nistp256");
  b_cstr(p, CIPHERS); b_cstr(p, CIPHERS); b_cstr(p, MACS); b_cstr(p, MACS); b_cstr(p, "none"); b_cstr(p, "none");
  b_cstr(p, ""); b_cstr(p, ""); b_u8(p, 0); b_u32(p, 0);
}
static void derive(struct ssh *c, const unsigned char *K, size_t kn, const unsigned char H[32], char letter, unsigned char out[32]){
  struct buf m = {0}; b_mpint(&m, K, kn);
  br_sha256_context s; br_sha256_init(&s); br_sha256_update(&s, m.p, m.n); br_sha256_update(&s, H, 32); br_sha256_update(&s, &letter, 1); br_sha256_update(&s, c->session_id, 32); br_sha256_out(&s, out);
  b_free(&m);
}
/* the new keys for both directions; each one takes effect at its NEWKEYS (ours after we send it, theirs after it arrives: in a
   rekey, packets in flight before it still use the old keys) */
static void new_keys(struct ssh *c, const unsigned char *K, size_t kn, const unsigned char H[32], struct dir *in, struct dir *out){
  unsigned char ivc[32], ivs[32], kc[32], ks[32], mc[32], ms[32];
  derive(c, K, kn, H, 'A', ivc); derive(c, K, kn, H, 'B', ivs); derive(c, K, kn, H, 'C', kc); derive(c, K, kn, H, 'D', ks); derive(c, K, kn, H, 'E', mc); derive(c, K, kn, H, 'F', ms);
  struct dir *cs = c->client ? out : in, *sc = c->client ? in : out;
  memset(cs, 0, sizeof *cs); memset(sc, 0, sizeof *sc); cs->on = sc->on = 1;
  br_aes_ct64_ctr_init(&cs->aes, kc, 16); memcpy(cs->iv, ivc, 16); br_hmac_key_init(&cs->mac, &br_sha256_vtable, mc, 32);
  br_aes_ct64_ctr_init(&sc->aes, ks, 16); memcpy(sc->iv, ivs, 16); br_hmac_key_init(&sc->mac, &br_sha256_vtable, ms, 32);
}
/* Runs a whole key exchange. peer: the other side's KEXINIT if it already arrived (a rekey it started), or NULL.
   The client checks the host key with check_host(blob, len) (0 = accept). The server signs with hostkey. */
static int ssh_kex(struct ssh *c, struct buf *peer, const struct eckey *hostkey, int (*check_host)(const unsigned char*, uint32_t)){
  struct buf mine = {0}, theirs = {0}, p = {0}; int rc = -1;
  kexinit_payload(c, &mine); if(ssh_send(c, &mine)) goto out;
  if(peer){ b_put(&theirs, peer->p, peer->n); }
  else { for(;;){ if(ssh_recv(c, &p)) goto out; if(p.p[0] == MSG_KEXINIT) break; } b_put(&theirs, p.p, p.n); }
  { /* the peer must have our algorithms (we only have one of each, plus host key choices) */
    struct buf t = {theirs.p, theirs.n, theirs.n, 17}; char lists[10][512];
    for(int i = 0; i < 10; i++) if(g_cstr(&t, lists[i], sizeof lists[i])){ ssh_fail(c, "bad KEXINIT"); goto out; }
    char kex[64], hk[64], tmp[64];
    if(pick(KEX_ALGS, lists[0], c->client, kex, sizeof kex)){ ssh_fail(c, "no common key exchange method (Willows has curve25519-sha256)"); goto out; }
    if(pick(c->client ? "ecdsa-sha2-nistp256,rsa-sha2-512,rsa-sha2-256" : "ecdsa-sha2-nistp256", lists[1], c->client, hk, sizeof hk)){ ssh_fail(c, "no common host key type (Willows has ecdsa-sha2-nistp256 and rsa-sha2-256/512)"); goto out; }
    if(pick(CIPHERS, lists[2], c->client, tmp, sizeof tmp) || pick(CIPHERS, lists[3], c->client, tmp, sizeof tmp)){ ssh_fail(c, "no common cipher (Willows has aes128-ctr)"); goto out; }
    if(pick(MACS, lists[4], c->client, tmp, sizeof tmp) || pick(MACS, lists[5], c->client, tmp, sizeof tmp)){ ssh_fail(c, "no common MAC (Willows has hmac-sha2-256)"); goto out; }
    if(pick("none", lists[6], c->client, tmp, sizeof tmp) || pick("none", lists[7], c->client, tmp, sizeof tmp)){ ssh_fail(c, "the other side requires compression"); goto out; }
    unsigned guess; t.rd = theirs.n - 5; g_u8(&t, &guess);
    if(guess && !c->client){ /* a guessed first packet that matches our choice is used; others would have to be skipped (OpenSSH does not guess) */ }
  }
  unsigned char eph[32], Q[32], K[32]; ssh_random(eph, 32);
  br_ec_c25519_m31.mulgen(Q, eph, 32, BR_EC_curve25519);
  const struct buf *ic = c->client ? &mine : &theirs, *is = c->client ? &theirs : &mine;
  const unsigned char *ks, *qs, *qc, *sig; uint32_t ksl, qsl, qcl, sigl;
  struct buf hostblob = {0}, hsig = {0};
  if(c->client){
    p.n = 0; b_u8(&p, MSG_KEX_ECDH_INIT); b_str(&p, Q, 32); if(ssh_send(c, &p)) goto out;
    do { if(ssh_recv(c, &p)) goto out; } while(p.p[0] != MSG_KEX_ECDH_REPLY);
    if(g_str(&p, &ks, &ksl) || g_str(&p, &qs, &qsl) || g_str(&p, &sig, &sigl) || qsl != 32){ ssh_fail(c, "bad key exchange reply"); goto out; }
    memcpy(K, qs, 32); qc = Q; qcl = 32;
  } else {
    do { if(ssh_recv(c, &p)) goto out; } while(p.p[0] != MSG_KEX_ECDH_INIT);
    if(g_str(&p, &qc, &qcl) || qcl != 32){ ssh_fail(c, "bad key exchange request"); goto out; }
    memcpy(K, qc, 32); eckey_blob(hostkey, &hostblob); ks = hostblob.p; ksl = (uint32_t)hostblob.n; qs = Q; qsl = 32;
  }
  if(!br_ec_c25519_m31.mul(K, 32, eph, 32, BR_EC_curve25519)){ ssh_fail(c, "bad public key in the key exchange"); goto out; }
  { unsigned char z = 0; for(int i = 0; i < 32; i++) z |= K[i]; if(!z){ ssh_fail(c, "bad public key in the key exchange"); goto out; } }
  /* H = SHA-256(V_C, V_S, I_C, I_S, K_S, Q_C, Q_S, K) */
  struct buf hb = {0}; b_cstr(&hb, c->v_c); b_cstr(&hb, c->v_s); b_str(&hb, ic->p, ic->n); b_str(&hb, is->p, is->n);
  b_str(&hb, ks, ksl); b_str(&hb, qc, qcl); b_str(&hb, qs, qsl); b_mpint(&hb, K, 32);
  unsigned char H[32]; br_sha256_context s; br_sha256_init(&s); br_sha256_update(&s, hb.p, hb.n); br_sha256_out(&s, H); b_free(&hb);
  if(!c->have_sid){ memcpy(c->session_id, H, 32); c->have_sid = 1; }
  if(c->client){
    if(!verify_sig(ks, ksl, sig, sigl, H, 32)){ ssh_fail(c, "the server's host key signature is wrong: not connecting"); goto out; }
    if(check_host && check_host(ks, ksl)){ ssh_fail(c, "host key not accepted"); goto out; }
  } else {
    eckey_sign(hostkey, H, 32, &hsig);
    p.n = 0; b_u8(&p, MSG_KEX_ECDH_REPLY); b_str(&p, hostblob.p, hostblob.n); b_str(&p, Q, 32); b_str(&p, hsig.p, hsig.n);
    if(ssh_send(c, &p)) goto out;
  }
  { struct dir nin, nout; new_keys(c, K, 32, H, &nin, &nout);
    p.n = 0; b_u8(&p, MSG_NEWKEYS); if(ssh_send(c, &p)) goto out;
    c->out = nout;
    do { if(ssh_recv(c, &p)) goto out; } while(p.p[0] != MSG_NEWKEYS);
    c->in = nin; }
  rc = 0;
  b_free(&hostblob); b_free(&hsig);
out:
  b_free(&mine); b_free(&theirs); b_free(&p); return rc;
}

static int net_start(void){ static int ok; if(!ok){ unsigned char wsa[512]; if(API(ws2_32, WSAStartup)(0x202, wsa)) return -1; ok = 1; } return 0; }
