// tlstest: Windows' own encryption (Schannel through SSPI), certificates (crypt32), and the socket events that curl waits with. Built with MinGW-w64,
// so with the Windows headers' own idea of every structure. `tlstest` needs the internet for github.com; `tlstest local` also talks to
// tools/dev/tls_server.py on the PC that runs the VM: every cipher, both directions, and a certificate that nobody vouches for.
#define _WIN32_WINNT 0x0A00
#define SECURITY_WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <security.h>
#include <schannel.h>
#include <wincrypt.h>
#include <fcntl.h>
#include <io.h>
#include <cstdio>
#include <cstring>
#include <string>

static int fails, total;
static void check(const char *what, bool ok){ total++; if(!ok) fails++; std::printf("%s  %s\n", ok ? "PASS" : "FAIL", what); std::fflush(stdout); }

// ---- a connection, the way curl does it ----
struct Tls {
  SOCKET s = INVALID_SOCKET; CredHandle cred{}; CtxtHandle ctx{}; bool have = false; SecPkgContext_StreamSizes sz{}; std::string in, plain; bool over = false; SECURITY_STATUS st = SEC_E_OK;
  bool dial(const char *host, int port){
    addrinfo hint{}, *ai = nullptr; hint.ai_family = AF_INET; hint.ai_socktype = SOCK_STREAM; if(getaddrinfo(host, std::to_string(port).c_str(), &hint, &ai)) return false;
    s = socket(AF_INET, SOCK_STREAM, 0); bool ok = connect(s, ai->ai_addr, (int)ai->ai_addrlen) == 0; freeaddrinfo(ai); return ok;
  }
  bool put(const void *p, size_t n){ const char *c = (const char *)p; while(n){ int k = send(s, c, (int)n, 0); if(k <= 0) return false; c += k; n -= k; } return true; }
  bool more(){ char b[16384]; int k = recv(s, b, sizeof b, 0); if(k <= 0) return false; in.append(b, k); return true; }
  SECURITY_STATUS shake(const wchar_t *name, DWORD flags, bool alpn){
    SCHANNEL_CRED sc{}; sc.dwVersion = SCHANNEL_CRED_VERSION; sc.grbitEnabledProtocols = SP_PROT_TLS1_2_CLIENT; sc.dwFlags = flags; TimeStamp ts;
    st = AcquireCredentialsHandleW(nullptr, (LPWSTR)UNISP_NAME_W, SECPKG_CRED_OUTBOUND, nullptr, &sc, nullptr, nullptr, &cred, &ts); if(st != SEC_E_OK) return st;
    unsigned char protos[] = { 18, 0, 0, 0, 2, 0, 0, 0, 12, 0, 2, 'h', '2', 8, 'h', 't', 't', 'p', '/', '1', '.', '1' }; protos[0] = sizeof protos - 4;
    SecBuffer first{ sizeof protos, SECBUFFER_APPLICATION_PROTOCOLS, protos }; SecBufferDesc firstd{ SECBUFFER_VERSION, 1, &first };
    DWORD req = ISC_REQ_SEQUENCE_DETECT | ISC_REQ_REPLAY_DETECT | ISC_REQ_CONFIDENTIALITY | ISC_REQ_ALLOCATE_MEMORY | ISC_REQ_STREAM, attr = 0;
    SecBuffer o{ 0, SECBUFFER_EMPTY, nullptr }; SecBufferDesc od{ SECBUFFER_VERSION, 1, &o };
    st = InitializeSecurityContextW(&cred, nullptr, (LPWSTR)name, req, 0, 0, alpn ? &firstd : nullptr, 0, &ctx, &od, &attr, &ts); have = st == SEC_I_CONTINUE_NEEDED; if(!have) return st;
    if(!put(o.pvBuffer, o.cbBuffer)) return st = -1; FreeContextBuffer(o.pvBuffer); bool read = true;
    for(;;){
      if(read && !more()) return st = -1;
      SecBuffer ib[2] = { { (unsigned long)in.size(), SECBUFFER_TOKEN, &in[0] }, { 0, SECBUFFER_EMPTY, nullptr } }; SecBufferDesc id{ SECBUFFER_VERSION, 2, ib };
      SecBuffer ob[3] = { { 0, SECBUFFER_TOKEN, nullptr }, { 0, SECBUFFER_ALERT, nullptr }, { 0, SECBUFFER_EMPTY, nullptr } }; SecBufferDesc obd{ SECBUFFER_VERSION, 3, ob };
      st = InitializeSecurityContextW(&cred, &ctx, (LPWSTR)name, req, 0, 0, &id, 0, nullptr, &obd, &attr, &ts);
      if(st == SEC_E_INCOMPLETE_MESSAGE){ read = true; continue; }
      if(st != SEC_E_OK && st != SEC_I_CONTINUE_NEEDED) return st;
      if(ob[0].cbBuffer){ if(!put(ob[0].pvBuffer, ob[0].cbBuffer)) return st = -1; FreeContextBuffer(ob[0].pvBuffer); }
      if(ib[1].BufferType == SECBUFFER_EXTRA && ib[1].cbBuffer){ in.erase(0, in.size() - ib[1].cbBuffer); read = false; } else { in.clear(); read = true; }
      if(st == SEC_E_OK) return st = QueryContextAttributesW(&ctx, SECPKG_ATTR_STREAM_SIZES, &sz);
    }
  }
  bool write(const std::string &d){
    std::string b; for(size_t at = 0; at < d.size();){ size_t n = d.size() - at; if(n > sz.cbMaximumMessage) n = sz.cbMaximumMessage;
      b.assign(sz.cbHeader + n + sz.cbTrailer, 0); memcpy(&b[sz.cbHeader], &d[at], n); at += n;
      SecBuffer v[4] = { { sz.cbHeader, SECBUFFER_STREAM_HEADER, &b[0] }, { (unsigned long)n, SECBUFFER_DATA, &b[sz.cbHeader] }, { sz.cbTrailer, SECBUFFER_STREAM_TRAILER, &b[sz.cbHeader + n] }, { 0, SECBUFFER_EMPTY, nullptr } };
      SecBufferDesc m{ SECBUFFER_VERSION, 4, v }; if((st = EncryptMessage(&ctx, 0, &m, 0)) != SEC_E_OK || !put(&b[0], v[0].cbBuffer + v[1].cbBuffer + v[2].cbBuffer)) return false; }
    return true;
  }
  bool read(){                                             // one record into `plain`; false at the end or after an error (then `over` says which)
    for(;;){
      if(!in.empty()){
        SecBuffer v[4] = { { (unsigned long)in.size(), SECBUFFER_DATA, &in[0] }, { 0, SECBUFFER_EMPTY, nullptr }, { 0, SECBUFFER_EMPTY, nullptr }, { 0, SECBUFFER_EMPTY, nullptr } }; SecBufferDesc m{ SECBUFFER_VERSION, 4, v };
        st = DecryptMessage(&ctx, &m, 0, nullptr);
        if(st == SEC_E_OK || st == SEC_I_CONTEXT_EXPIRED){ std::string rest; for(SecBuffer &x : v){ if(x.BufferType == SECBUFFER_DATA) plain.append((char *)x.pvBuffer, x.cbBuffer); if(x.BufferType == SECBUFFER_EXTRA) rest.assign((char *)x.pvBuffer, x.cbBuffer); } in = rest; over = st == SEC_I_CONTEXT_EXPIRED; return !over; }
        if(st != SEC_E_INCOMPLETE_MESSAGE) return false;
      }
      if(!more()) return false;
    }
  }
  bool bye(){                                              // close_notify
    DWORD t = SCHANNEL_SHUTDOWN, attr; TimeStamp ts; SecBuffer b{ sizeof t, SECBUFFER_TOKEN, &t }; SecBufferDesc d{ SECBUFFER_VERSION, 1, &b }; if(ApplyControlToken(&ctx, &d) != SEC_E_OK) return false;
    SecBuffer o{ 0, SECBUFFER_EMPTY, nullptr }; SecBufferDesc od{ SECBUFFER_VERSION, 1, &o }; SECURITY_STATUS r = InitializeSecurityContextW(&cred, &ctx, nullptr, ISC_REQ_ALLOCATE_MEMORY | ISC_REQ_STREAM, 0, 0, nullptr, 0, &ctx, &od, &attr, &ts);
    bool ok = (r == SEC_E_OK || r == SEC_I_CONTEXT_EXPIRED) && o.cbBuffer && put(o.pvBuffer, o.cbBuffer); if(o.pvBuffer) FreeContextBuffer(o.pvBuffer); return ok;
  }
  ~Tls(){ if(have) DeleteSecurityContext(&ctx); if(cred.dwLower || cred.dwUpper) FreeCredentialsHandle(&cred); if(s != INVALID_SOCKET) closesocket(s); }
};

// ---- certificates: two made for this test (their keys are gone), one of them expired ----
static const char good[] = "-----BEGIN CERTIFICATE-----\n"
"MIIBmjCCAT+gAwIBAgIGEjRWeJCrMAoGCCqGSM49BAMCMCUxEDAOBgNVBAoMB1dpbGxvd3MxETAPBgNVBAMMCHRscy50ZXN0MCAX\n"
"DTIwMDEwMTAwMDAwMFoYDzIxMjAwMTAxMDAwMDAwWjAlMRAwDgYDVQQKDAdXaWxsb3dzMREwDwYDVQQDDAh0bHMudGVzdDBZMBMG\n"
"ByqGSM49AgEGCCqGSM49AwEHA0IABOrmOmZYRCzHQ/IvxI1j67MlbRnm9OKTCI4ctvLcpdNutCoY+CQEXJlhU0B9cpiugToUS8uj\n"
"pFDX0PPjGTurHDajWTBXMB0GA1UdDgQWBBTqOxm6jrB5jcspw+cZw6dQutjh4zAPBgNVHRMBAf8EBTADAQH/MCUGA1UdEQQeMByC\n"
"CHRscy50ZXN0ggoqLnRscy50ZXN0hwQKAAICMAoGCCqGSM49BAMCA0kAMEYCIQCcGMthLkQ7GrduvrLWXWuxq18DTwAqOSHsLpmQ\n"
"mBhbIAIhALCgcM5bA884G1PhwtZjguEBMU5W/KXRSekNGjOfdvQQ\n-----END CERTIFICATE-----\n";
static const char old[] = "-----BEGIN CERTIFICATE-----\n"
"MIIBfzCCASSgAwIBAgIUWnmepTdT8F3Npyo5y4OgAT4Qw4EwCgYIKoZIzj0EAwIwJTEQMA4GA1UECgwHV2lsbG93czERMA8GA1UE\n"
"AwwIb2xkLnRlc3QwHhcNMjAwMTAxMDAwMDAwWhcNMjEwMTAxMDAwMDAwWjAlMRAwDgYDVQQKDAdXaWxsb3dzMREwDwYDVQQDDAhv\n"
"bGQudGVzdDBZMBMGByqGSM49AgEGCCqGSM49AwEHA0IABCTJhebDjhs+w0bRuiu4rlXOH9dAulj9yGZ0TP/mGS5JVCodAkE2yju3\n"
"lvAVYcUmyik+0D7cW4haNEoq9Vh3bNKjMjAwMB0GA1UdDgQWBBRLpUppwLzFDxLzPRiF1TnYxaZ30jAPBgNVHRMBAf8EBTADAQH/\n"
"MAoGCCqGSM49BAMCA0kAMEYCIQCM8u3DC4q9+hOMAo9As2qdArTAFlZLbkREl9NESWYmfwIhAJbzjtGhdg2O6WoEpx4nY1CbG27M\n"
"URsehjUgYKG4R1ry\n-----END CERTIFICATE-----\n";
static PCCERT_CONTEXT load(const char *pem){ CERT_BLOB b{ (DWORD)strlen(pem), (BYTE *)pem }; const void *c = nullptr;
  return CryptQueryObject(CERT_QUERY_OBJECT_BLOB, &b, CERT_QUERY_CONTENT_FLAG_CERT, CERT_QUERY_FORMAT_FLAG_ALL, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &c) ? (PCCERT_CONTEXT)c : nullptr; }
// what Windows would say of this certificate: the chain's error, or the policy's for that name
static DWORD verdict(PCCERT_CONTEXT c, HCERTSTORE roots, const wchar_t *name){
  CERT_CHAIN_ENGINE_CONFIG cfg{}; cfg.cbSize = sizeof cfg; cfg.hExclusiveRoot = roots; HCERTCHAINENGINE eng = nullptr; if(roots && !CertCreateCertificateChainEngine(&cfg, &eng)) return 1111;
  CERT_CHAIN_PARA para{}; para.cbSize = sizeof para; PCCERT_CHAIN_CONTEXT ch = nullptr; if(!CertGetCertificateChain(eng, c, nullptr, nullptr, &para, 0, nullptr, &ch)) return 2222;
  DWORD r = ch->TrustStatus.dwErrorStatus; if(ch->cChain != 1 || ch->rgpChain[0]->cElement != 1 || ch->rgpChain[0]->rgpElement[0]->pCertContext->cbCertEncoded != c->cbCertEncoded) r = 3333;
  if(name && !r){ SSL_EXTRA_CERT_CHAIN_POLICY_PARA x{}; x.cbSize = sizeof x; x.dwAuthType = AUTHTYPE_SERVER; x.pwszServerName = (WCHAR *)name; CERT_CHAIN_POLICY_PARA p{}; p.cbSize = sizeof p; p.pvExtraPolicyPara = &x; CERT_CHAIN_POLICY_STATUS s{}; s.cbSize = sizeof s;
    r = CertVerifyCertificateChainPolicy(CERT_CHAIN_POLICY_SSL, ch, &p, &s) ? s.dwError : 4444; }
  CertFreeCertificateChain(ch); if(eng) CertFreeCertificateChainEngine(eng); return r;
}
static void cert_checks(){
  PCCERT_CONTEXT c = load(good), o = load(old); check("certificates can be read", c && o); if(!c || !o) return; PCERT_INFO i = c->pCertInfo; char t[64] = ""; SYSTEMTIME st{}; FileTimeToSystemTime(&i->NotBefore, &st);
  static const BYTE serial[] = { 0xAB, 0x90, 0x78, 0x56, 0x34, 0x12 };
  check("what it says: number, dates, key", i->SerialNumber.cbData == 6 && !memcmp(i->SerialNumber.pbData, serial, 6) && st.wYear == 2020 && st.wMonth == 1 && st.wDay == 1 && i->dwVersion == CERT_V3 && !strcmp(i->SubjectPublicKeyInfo.Algorithm.pszObjId, szOID_ECC_PUBLIC_KEY) && i->SubjectPublicKeyInfo.PublicKey.cbData == 65 && !strcmp(i->SignatureAlgorithm.pszObjId, szOID_ECDSA_SHA256));
  check("its name", CertGetNameStringA(c, CERT_NAME_SIMPLE_DISPLAY_TYPE, 0, nullptr, t, sizeof t) == 9 && !strcmp(t, "tls.test"));
  PCERT_EXTENSION e = CertFindExtension(szOID_SUBJECT_ALT_NAME2, i->cExtension, i->rgExtension); CERT_ALT_NAME_INFO *a = nullptr; DWORD n = 0;
  bool ok = e && i->cExtension == 3 && CryptDecodeObjectEx(X509_ASN_ENCODING, X509_ALTERNATE_NAME, e->Value.pbData, e->Value.cbData, CRYPT_DECODE_ALLOC_FLAG, nullptr, &a, &n);
  check("its other names", ok && a->cAltEntry == 3 && a->rgAltEntry[1].dwAltNameChoice == CERT_ALT_NAME_DNS_NAME && !wcscmp(a->rgAltEntry[1].pwszDNSName, L"*.tls.test") && a->rgAltEntry[2].dwAltNameChoice == CERT_ALT_NAME_IP_ADDRESS && a->rgAltEntry[2].IPAddress.cbData == 4 && a->rgAltEntry[2].IPAddress.pbData[0] == 10); if(a) LocalFree(a);
  HCERTSTORE s = CertOpenStore(CERT_STORE_PROV_MEMORY, 0, 0, 0, nullptr); ok = s && CertAddCertificateContextToStore(s, c, CERT_STORE_ADD_ALWAYS, nullptr) && CertAddCertificateContextToStore(s, o, CERT_STORE_ADD_ALWAYS, nullptr);
  int k = 0; for(PCCERT_CONTEXT p = nullptr; (p = CertEnumCertificatesInStore(s, p));) k++; PCCERT_CONTEXT f = CertFindCertificateInStore(s, X509_ASN_ENCODING, 0, CERT_FIND_SUBJECT_STR_W, L"OLD.test", nullptr);
  check("a store keeps and finds them", ok && k == 2 && f && f->cbCertEncoded == o->cbCertEncoded); if(f) CertFreeCertificateContext(f);
  check("nobody vouches for it: not trusted", verdict(c, nullptr, nullptr) == CERT_TRUST_IS_UNTRUSTED_ROOT);
  check("trusted when the program says so", verdict(c, s, L"tls.test") == 0 && verdict(c, s, L"www.tls.test") == 0);
  check("but not for another name", verdict(c, s, L"tls.example") == (DWORD)CERT_E_CN_NO_MATCH);
  check("and not after its last day", verdict(o, s, nullptr) & CERT_TRUST_IS_NOT_TIME_VALID);
  CertCloseStore(s, 0); CertFreeCertificateContext(c); CertFreeCertificateContext(o);
  BYTE raw[200], back[200]; char txt[400]; for(int j = 0; j < 200; j++) raw[j] = (BYTE)(j * 37); DWORD tn = sizeof txt, bn = sizeof back;
  check("bytes to base64 and back", CryptBinaryToStringA(raw, 200, CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, txt, &tn) && tn == 268 && CryptStringToBinaryA(txt, 0, CRYPT_STRING_BASE64, back, &bn, nullptr, nullptr) && bn == 200 && !memcmp(raw, back, 200) && !CryptStringToBinaryA("a*b=", 0, CRYPT_STRING_BASE64, nullptr, &bn, nullptr, nullptr));
}

// ---- WSAEventSelect ----
static long wait(SOCKET s, WSAEVENT ev, long want){ for(long got = 0;;){ if(WSAWaitForMultipleEvents(1, &ev, FALSE, 3000, FALSE) != WSA_WAIT_EVENT_0) return got; WSANETWORKEVENTS n; if(WSAEnumNetworkEvents(s, ev, &n)) return -1; got |= n.lNetworkEvents; if((got & want) == want) return got; } }
static void event_checks(){
  sockaddr_in a{}; int n = sizeof a; WSAEVENT le = WSACreateEvent(), ce = WSACreateEvent(), se = WSACreateEvent(); check("text to an address", !WSAStringToAddressW((LPWSTR)L"127.0.0.1:0", AF_INET, nullptr, (sockaddr *)&a, &n) && a.sin_addr.s_addr == htonl(INADDR_LOOPBACK) && WSAStringToAddressW((LPWSTR)L"127.0.0.x", AF_INET, nullptr, (sockaddr *)&a, &n) == SOCKET_ERROR);
  SOCKET l = socket(AF_INET, SOCK_STREAM, 0), c = socket(AF_INET, SOCK_STREAM, 0); a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); bind(l, (sockaddr *)&a, sizeof a); listen(l, 5); n = sizeof a; getsockname(l, (sockaddr *)&a, &n);
  WSAEventSelect(l, le, FD_ACCEPT); WSAEventSelect(c, ce, FD_CONNECT | FD_READ | FD_WRITE | FD_CLOSE); check("nothing has happened yet", WSAWaitForMultipleEvents(1, &le, FALSE, 50, FALSE) == WSA_WAIT_TIMEOUT);
  int r = connect(c, (sockaddr *)&a, sizeof a); check("an event for a connection, on both sides", (r == 0 || WSAGetLastError() == WSAEWOULDBLOCK) && wait(l, le, FD_ACCEPT) == FD_ACCEPT && (wait(c, ce, FD_WRITE) & FD_WRITE));
  SOCKET s = accept(l, nullptr, nullptr); WSAEventSelect(s, se, FD_READ | FD_CLOSE); char b[64]; send(c, "hello", 5, 0); bool got = wait(s, se, FD_READ) == FD_READ, once = WSAWaitForMultipleEvents(1, &se, FALSE, 50, FALSE) == WSA_WAIT_TIMEOUT; int k = recv(s, b, 2, 0);
  check("one for data, told again after recv", got && once && k == 2 && wait(s, se, FD_READ) == FD_READ && recv(s, b, 64, 0) == 3);
  closesocket(s); check("one for the end", (wait(c, ce, FD_CLOSE) & FD_CLOSE) != 0); closesocket(c); closesocket(l); WSACloseEvent(le); WSACloseEvent(ce); WSACloseEvent(se);
}

// ---- what git's helpers need ----
static int count_bytes(const wchar_t *self, const char *text){                   // what `tlstest count` finds in its standard input (its handle stays open: every run gets a slot of its own)
  SECURITY_ATTRIBUTES sa{ sizeof sa, nullptr, TRUE }; HANDLE r, w; CreatePipe(&r, &w, &sa, 0); SetHandleInformation(w, HANDLE_FLAG_INHERIT, 0);
  std::wstring cmd = L"\"" + std::wstring(self) + L"\" count"; STARTUPINFOW si{}; si.cb = sizeof si; si.dwFlags = STARTF_USESTDHANDLES; si.hStdInput = r; si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE); si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
  PROCESS_INFORMATION pi{}; if(!CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, 0, nullptr, nullptr, &si, &pi)) return -1;
  DWORD n, code = 0; CloseHandle(r); WriteFile(w, text, (DWORD)strlen(text), &n, nullptr); CloseHandle(w); if(WaitForSingleObject(pi.hProcess, 10000) != WAIT_OBJECT_0) return -2;
  GetExitCodeProcess(pi.hProcess, &code); return (int)code;
}
static DWORD WINAPI read_all(void *h){ char b[64]; DWORD n, all = 0; while(ReadFile(h, b, sizeof b, &n, nullptr) && n) all += n; return all; }
static void process_checks(const wchar_t *self){
  std::wstring cmd = L"\"" + std::wstring(self) + L"\" end"; STARTUPINFOW si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{}, p2{}; bool ok = CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi) && WaitForSingleObject(pi.hProcess, 10000) == WAIT_OBJECT_0;
  cmd = L"\"" + std::wstring(self) + L"\" end"; ok = ok && CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &p2); HANDLE h = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_INFORMATION, FALSE, pi.dwProcessId); DWORD code = 0;
  check("a program that has ended can still be asked", ok && h && p2.dwProcessId != pi.dwProcessId && WaitForSingleObject(h, 0) == WAIT_OBJECT_0 && GetExitCodeProcess(h, &code) && code == 42); WaitForSingleObject(p2.hProcess, 10000);
  if(h) CloseHandle(h); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); CloseHandle(p2.hProcess); CloseHandle(p2.hThread); h = OpenProcess(SYNCHRONIZE, FALSE, pi.dwProcessId); check("until its handles are closed", !h); if(h) CloseHandle(h);
  HANDLE r, w; CreatePipe(&r, &w, nullptr, 0); int fd = _open_osfhandle((intptr_t)w, 0); char b[8]; DWORD n = 0; ok = fd >= 0 && _write(fd, "a\nb\n", 4) == 4 && ReadFile(r, b, 8, &n, nullptr); check("an adopted handle is not text", ok && n == 4); _close(fd); CloseHandle(r);
  int a = count_bytes(self, "first"), c = count_bytes(self, "abc"); check("one program's end of input is not the next one's", a == 5 && c == 3);
  HANDLE srv = CreateNamedPipeW(L"\\\\.\\pipe\\tlstest", PIPE_ACCESS_OUTBOUND, PIPE_TYPE_BYTE | PIPE_WAIT, 1, 4096, 0, 0, nullptr), cl = CreateFileW(L"\\\\.\\pipe\\tlstest", GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
  ok = srv != INVALID_HANDLE_VALUE && cl != INVALID_HANDLE_VALUE; HANDLE t = CreateThread(nullptr, 0, read_all, cl, 0, nullptr); Sleep(50);
  ok = ok && WriteFile(srv, "colour", 6, &n, nullptr) && FlushFileBuffers(srv) && DisconnectNamedPipe(srv); check("a disconnected pipe ends its reader, which got everything", ok && WaitForSingleObject(t, 5000) == WAIT_OBJECT_0 && GetExitCodeThread(t, &code) && code == 6);
  CloseHandle(t); CloseHandle(cl); CloseHandle(srv);
}

static bool whole_chain(PCCERT_CONTEXT c){                   // the server's own store holds the certificates between it and the root
  CERT_CHAIN_PARA para{}; para.cbSize = sizeof para; PCCERT_CHAIN_CONTEXT ch = nullptr; if(!CertGetCertificateChain(nullptr, c, nullptr, c->hCertStore, &para, 0, nullptr, &ch)) return false;
  bool ok = !ch->TrustStatus.dwErrorStatus && ch->rgpChain[0]->cElement > 1; CertFreeCertificateChain(ch); return ok;
}
static void net_checks(){
  { Tls t; check("github.com: a connection", t.dial("github.com", 443) && t.shake(L"github.com", SCH_CRED_NO_DEFAULT_CREDS, true) == SEC_E_OK); std::printf("      (status %08lx)\n", (unsigned long)t.st); if(t.st != SEC_E_OK) return;
    SecPkgContext_ApplicationProtocol ap{}; check("it speaks HTTP/2", QueryContextAttributesW(&t.ctx, SECPKG_ATTR_APPLICATION_PROTOCOL, &ap) == SEC_E_OK && ap.ProtoNegoStatus == SecApplicationProtocolNegotiationStatus_Success && ap.ProtocolIdSize == 2 && !memcmp(ap.ProtocolId, "h2", 2));
    PCCERT_CONTEXT c = nullptr; char n[64] = ""; check("its certificate", QueryContextAttributesW(&t.ctx, SECPKG_ATTR_REMOTE_CERT_CONTEXT, &c) == SEC_E_OK && CertGetNameStringA(c, CERT_NAME_DNS_TYPE, 0, nullptr, n, sizeof n) && !strcmp(n, "github.com") && whole_chain(c)); if(c) CertFreeCertificateContext(c); }
  { Tls t; check("the same server under another name is refused", t.dial("github.com", 443) && t.shake(L"example.com", SCH_CRED_NO_DEFAULT_CREDS, false) == SEC_E_WRONG_PRINCIPAL); }
  { Tls t; bool ok = t.dial("github.com", 443) && t.shake(L"github.com", 0, false) == SEC_E_OK && t.write("GET / HTTP/1.1\r\nHost: github.com\r\nUser-Agent: tlstest\r\nConnection: close\r\n\r\n"); while(ok && t.read()); check("a page", ok && t.plain.size() > 10000 && !t.plain.compare(0, 12, "HTTP/1.1 200")); }
}
static void local_checks(){
  { Tls t; check("a made-up certificate is refused", t.dial("10.0.2.2", 8443) && t.shake(L"tls.test", SCH_CRED_NO_DEFAULT_CREDS, false) == SEC_E_UNTRUSTED_ROOT); }
  static const char *const names[] = { "AES-128-GCM", "AES-256-GCM", "ChaCha20", "AES-128-CBC", "AES-256-CBC" };
  for(int i = 0; i < 5; i++){ Tls t; std::string d(700001 + i * 13, 0), what = std::string(names[i]) + ": 700 KB there and back"; for(size_t k = 0; k < d.size(); k++) d[k] = (char)(k * 7 + (k >> 8)); DWORD n = (DWORD)d.size();
    bool ok = t.dial("10.0.2.2", 8443 + i) && t.shake(L"tls.test", SCH_CRED_MANUAL_CRED_VALIDATION, true) == SEC_E_OK && t.write(std::string((char *)&n, 4)) && t.write(d); while(ok && t.plain.size() < d.size() && t.read());
    ok = ok && t.plain.size() == d.size(); for(size_t k = 0; ok && k < d.size(); k++) ok = (char)(t.plain[k] ^ 0x5A) == d[k];
    bool end = ok && !t.read() && t.over; check(what.c_str(), ok && end && t.bye()); if(!ok || !end) std::printf("      (status %08lx, %u bytes)\n", (unsigned long)t.st, (unsigned)t.plain.size()); }
}
int main(int argc, char **argv){
  if(argc > 1 && !strcmp(argv[1], "end")) return 42;
  if(argc > 1 && !strcmp(argv[1], "count")){ int n = 0; while(!std::feof(stdin) && std::getchar() != EOF) n++; return n; }
  WSADATA w; WSAStartup(0x0202, &w); wchar_t self[MAX_PATH]; GetModuleFileNameW(nullptr, self, MAX_PATH);
  cert_checks(); event_checks(); process_checks(self); net_checks(); if(argc > 1 && !strcmp(argv[1], "local")) local_checks();
  std::printf("\n%s: %d of %d checks passed\n", fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED", total - fails, total); return fails != 0;
}
