#!/usr/bin/env python3
"""TLS servers for `tlstest local` (src/schannel.c): python3 tools/dev/tls_server.py [SECONDS]   (ends by itself after SECONDS, 600 if not given)
Ports 8443-8447 on this PC only (the VM sees it as 10.0.2.2), one for each kind of cipher, with a certificate made for this run that nobody vouches for.
A connection sends a length (4 bytes, little-endian) and that many bytes; they come back with every byte xor 0x5A, then the server says goodbye."""
import os, ssl, socket, struct, subprocess, sys, tempfile, threading, time
CIPHERS = ["ECDHE-ECDSA-AES128-GCM-SHA256", "ECDHE-ECDSA-AES256-GCM-SHA384", "ECDHE-ECDSA-CHACHA20-POLY1305", "ECDHE-ECDSA-AES128-SHA", "ECDHE-ECDSA-AES256-SHA384"]
XOR = bytes(i ^ 0x5A for i in range(256))

def read(s, n):
    b = bytearray()
    while len(b) < n:
        d = s.recv(min(65536, n - len(b)))
        if not d: raise ConnectionError("it ended early")
        b += d
    return bytes(b)
def talk(ctx, raw):
    try:
        raw.settimeout(30)
        with ctx.wrap_socket(raw, server_side=True) as s:
            s.sendall(read(s, struct.unpack("<I", read(s, 4))[0]).translate(XOR))
            s.unwrap()                                                 # close_notify, and wait for the other side's
    except OSError as e: print("tls_server:", e, file=sys.stderr)        # (a client that refuses the certificate)
def serve(port, cipher, cert, key):
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER); ctx.load_cert_chain(cert, key); ctx.maximum_version = ssl.TLSVersion.TLSv1_2; ctx.set_ciphers(cipher + ":@SECLEVEL=0"); ctx.set_alpn_protocols(["h2", "http/1.1"])
    l = socket.create_server(("127.0.0.1", port))
    while True: threading.Thread(target=talk, args=(ctx, l.accept()[0]), daemon=True).start()
if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as d:
        c, k = os.path.join(d, "c.pem"), os.path.join(d, "k.pem")
        subprocess.run(["openssl", "req", "-x509", "-newkey", "ec", "-pkeyopt", "ec_paramgen_curve:P-256", "-nodes", "-keyout", k, "-out", c, "-days", "30", "-subj", "/CN=tls.test", "-addext", "subjectAltName=DNS:tls.test"], check=True, stderr=subprocess.DEVNULL)
        for i, n in enumerate(CIPHERS): threading.Thread(target=serve, args=(8443 + i, n, c, k), daemon=True).start()
        time.sleep(float(sys.argv[1]) if len(sys.argv) > 1 else 600)
