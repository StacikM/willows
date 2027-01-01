#pragma once
#include <bearssl.h>
#include "kernel.h"
/* What tls.c (our own HTTPS), crypt32.c (certificates) and schannel.c (TLS for Windows programs) share */

/* tls.c */
const br_x509_trust_anchor *tls_anchors(size_t *n);                       /* Mozilla's root certificates */
void tls_set_time(br_x509_minimal_context *xc);
const char *tls_errtxt(int e);

/* cert.rs: where the parts of a certificate are (positions from its start) */
struct span { u32 at, len; };
struct cert_parts { u64 not_before, not_after; u32 size, version; struct span serial, sig_oid, sig_params, issuer, subject, key_oid, key_params, key; u32 key_unused, nexts; struct span exts; };
struct cert_ext { struct span oid; u32 critical; struct span value; };
int cert_read(const u8 *p, u32 n, struct cert_parts *out); int cert_ext(const u8 *p, u32 n, const struct span *exts, u32 index, struct cert_ext *out);
int cert_alt_name(const u8 *p, u32 n, u32 index, struct span *out);      /* of a subjectAltName extension: the kind, -1 after the last */
int cert_attribute(const u8 *p, u32 n, u32 kind, struct span *out);      /* of a name: 3 the common name, 10 the organisation */
u32 cert_oid_text(const u8 *p, u32 n, char *out, u32 max);

/* crypt32.c: the certificates that a server sent, as Windows gives them: the first one, in a store that holds them all. 0: no memory, or not a certificate */
void *cert_context_of_chain(u8 *const *der, const u32 *len, int n);
