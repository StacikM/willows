//! Reads X.509 certificates (DER) for crypt32 (`src/crypt32.c`): which bytes are the subject, the key, the extensions ... Whoever runs a server
//! writes its certificate, so this is Rust: every length is checked, and nonsense gives "not a certificate", never a read outside it.
//! Whether a certificate can be *trusted* is not decided here but by BearSSL. Only `core` is used; the tests at the end run on the host
//! (`rustc --test src/rust/src/cert.rs`, see TESTS.sh).

/// A piece of the certificate (`struct span` in src/tls.h).
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Span { pub at: u32, pub len: u32 }

/// `struct cert_parts` in src/tls.h: keep the two alike.
#[repr(C)]
#[derive(Clone, Debug, Default, PartialEq)]
pub struct Parts {
    pub not_before: u64,
    pub not_after: u64,
    pub size: u32,
    pub version: u32,
    pub serial: Span,
    pub sig_oid: Span,
    pub sig_params: Span,
    pub issuer: Span,
    pub subject: Span,
    pub key_oid: Span,
    pub key_params: Span,
    pub key: Span,
    pub key_unused: u32,
    pub nexts: u32,
    pub exts: Span,
}
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Ext { pub oid: Span, pub critical: u32, pub value: Span }

/// Walks the elements of a DER structure; positions count from the start of the whole certificate.
#[derive(Clone)]
struct Der<'a> { b: &'a [u8], at: usize, end: usize }
struct Item { tag: u8, whole: Span, body: Span }
impl<'a> Der<'a> {
    fn new(b: &'a [u8]) -> Self { Der { b, at: 0, end: b.len().min(u32::MAX as usize) } }
    fn inside(&self, s: Span) -> Self { Der { b: self.b, at: s.at as usize, end: (s.at + s.len) as usize } }
    fn byte(&mut self) -> Option<u8> { if self.at >= self.end { return None; } let c = *self.b.get(self.at)?; self.at += 1; Some(c) }
    fn peek(&self) -> Option<u8> { if self.at < self.end { self.b.get(self.at).copied() } else { None } }
    fn next(&mut self) -> Option<Item> {
        let start = self.at;
        let tag = self.byte()?;
        if tag & 31 == 31 { return None; }
        let first = self.byte()? as usize;
        let len = if first < 128 { first } else {
            let n = first - 128;
            if n == 0 || n > 4 { return None; }
            let mut v = 0usize;
            for _ in 0..n { v = v << 8 | self.byte()? as usize; }
            v
        };
        let end = self.at.checked_add(len)?;
        if end > self.end || end > self.b.len() { return None; }
        let body = Span { at: self.at as u32, len: len as u32 };
        self.at = end;
        Some(Item { tag, whole: Span { at: start as u32, len: (end - start) as u32 }, body })
    }
    fn expect(&mut self, tag: u8) -> Option<Item> { self.next().filter(|i| i.tag == tag) }
    fn text(&self, s: Span) -> &'a [u8] { self.b.get(s.at as usize..(s.at + s.len) as usize).unwrap_or(&[]) }
}

const SEQ: u8 = 0x30;
const SET: u8 = 0x31;
const INT: u8 = 2;
const BITS: u8 = 3;
const OCTETS: u8 = 4;
const OID: u8 = 6;

/// An algorithm: its number and its parameters (the whole element, as Windows gives them).
fn algorithm(d: &Der, s: Span) -> Option<(Span, Span)> {
    let mut a = d.inside(s);
    let oid = a.expect(OID)?.body;
    Some((oid, if a.at < a.end { a.next()?.whole } else { Span::default() }))
}
fn two(t: &[u8], i: usize) -> Option<i64> {
    let (a, b) = (*t.get(i)?, *t.get(i + 1)?);
    if a.is_ascii_digit() && b.is_ascii_digit() { Some((a - b'0') as i64 * 10 + (b - b'0') as i64) } else { None }
}
/// UTCTime or GeneralizedTime as a FILETIME (100 ns since 1601).
fn time(d: &Der, i: &Item) -> Option<u64> {
    let t = d.text(i.body);
    let (year, r) = match i.tag {
        0x17 => { let y = two(t, 0)?; (if y < 50 { 2000 + y } else { 1900 + y }, t.get(2..)?) }
        0x18 => (two(t, 0)? * 100 + two(t, 2)?, t.get(4..)?),
        _ => return None,
    };
    let (mo, day, h, mi, s) = (two(r, 0)?, two(r, 2)?, two(r, 4)?, two(r, 6)?, two(r, 8).unwrap_or(0));
    if !(1..=12).contains(&mo) || !(1..=31).contains(&day) || h > 23 || mi > 59 || s > 60 || year < 1601 { return None; }
    let (y, m) = if mo > 2 { (year, mo - 3) } else { (year - 1, mo + 9) };
    let days = y * 365 + y / 4 - y / 100 + y / 400 + (m * 153 + 2) / 5 + day - 1 - 584_694;          // since 1 January 1601
    if days < 0 { return None; }
    Some(((days * 86400 + h * 3600 + mi * 60 + s) * 10_000_000) as u64)
}

pub fn read(b: &[u8]) -> Option<Parts> {
    let mut p = Parts::default();
    let mut d = Der::new(b);
    let all = d.expect(SEQ)?;
    p.size = all.whole.len;
    let mut c = d.inside(all.body);
    let tbs = c.expect(SEQ)?;
    let mut t = d.inside(tbs.body);
    if t.peek()? == 0xA0 {
        let v = t.next()?.body;
        p.version = match d.text(d.inside(v).expect(INT)?.body) { [n] if *n < 3 => *n as u32, _ => return None };
    }
    p.serial = t.expect(INT)?.body;
    (p.sig_oid, p.sig_params) = algorithm(&d, t.expect(SEQ)?.body)?;
    p.issuer = t.expect(SEQ)?.whole;
    let mut v = d.inside(t.expect(SEQ)?.body);
    p.not_before = time(&d, &v.next()?)?;
    p.not_after = time(&d, &v.next()?)?;
    p.subject = t.expect(SEQ)?.whole;
    let mut k = d.inside(t.expect(SEQ)?.body);
    (p.key_oid, p.key_params) = algorithm(&d, k.expect(SEQ)?.body)?;
    (p.key, p.key_unused) = bits(&d, k.expect(BITS)?.body)?;
    while t.at < t.end {
        let i = t.next()?;
        if i.tag != 0xA3 { continue; }
        p.exts = d.inside(i.body).expect(SEQ)?.body;
        let mut e = d.inside(p.exts);
        while e.at < e.end { extension(&d, e.expect(SEQ)?.body)?; p.nexts += 1; }
    }
    algorithm(&d, c.expect(SEQ)?.body)?;                    // the signature
    bits(&d, c.expect(BITS)?.body)?;
    Some(p)
}
fn bits(d: &Der, s: Span) -> Option<(Span, u32)> {
    let unused = *d.text(s).first()?;
    if unused > 7 { return None; }
    Some((Span { at: s.at + 1, len: s.len - 1 }, unused as u32))
}
fn extension(d: &Der, s: Span) -> Option<Ext> {
    let mut e = d.inside(s);
    let oid = e.expect(OID)?.body;
    let critical = if e.peek()? == 1 { (d.text(e.next()?.body).first()? != &0) as u32 } else { 0 };
    Some(Ext { oid, critical, value: e.expect(OCTETS)?.body })
}
pub fn ext(b: &[u8], exts: Span, index: usize) -> Option<Ext> {
    let d = Der::new(b);
    let mut e = d.inside(exts);
    for _ in 0..index { e.next()?; }
    extension(&d, e.expect(SEQ)?.body)
}
/// Name number `index` in a subjectAltName extension: its kind (2 a DNS name, 7 an IP address ...) and its bytes.
pub fn alt_name(b: &[u8], index: usize) -> Option<(u32, Span)> {
    let mut d = Der::new(b);
    let mut n = d.expect(SEQ).map(|s| d.inside(s.body))?;
    for _ in 0..index { n.next()?; }
    n.next().map(|i| (i.tag as u32 & 31, i.body))
}
/// The last attribute of this kind in a name (an issuer or a subject); `kind` is the last number of 2.5.4.x: 3 the common name, 10 the organisation.
pub fn attribute(b: &[u8], kind: u8) -> Option<Span> {
    let mut d = Der::new(b);
    let mut sets = d.expect(SEQ).map(|s| d.inside(s.body))?;
    let mut found = None;
    while sets.at < sets.end {
        let mut set = d.inside(sets.expect(SET)?.body);
        while set.at < set.end {
            let mut a = d.inside(set.expect(SEQ)?.body);
            let oid = a.expect(OID)?.body;
            let value = a.next()?.body;
            if d.text(oid) == [0x55, 4, kind] { found = Some(value); }
        }
    }
    found
}
/// An object identifier as text ("2.5.29.17"); returns its length, 0 when it is damaged or does not fit. Leaves a 0 at the end.
pub fn oid_text(b: &[u8], out: &mut [u8]) -> usize {
    fn number(mut v: u64, out: &mut [u8], n: &mut usize) -> Option<()> {
        let (mut t, mut k) = ([0u8; 20], 0);
        loop { t[k] = b'0' + (v % 10) as u8; k += 1; v /= 10; if v == 0 { break; } }
        for c in t[..k].iter().rev() { *out.get_mut(*n)? = *c; *n += 1; }
        Some(())
    }
    fn all(b: &[u8], out: &mut [u8]) -> Option<usize> {
        let (mut n, mut v, mut first) = (0, 0u64, true);
        if b.is_empty() || b[b.len() - 1] & 128 != 0 { return None; }
        for c in b {
            if v >> 56 != 0 { return None; }
            v = v << 7 | (c & 127) as u64;
            if c & 128 != 0 { continue; }
            if first { let a = (v / 40).min(2); number(a, out, &mut n)?; v -= a * 40; first = false; }
            *out.get_mut(n)? = b'.'; n += 1;
            number(v, out, &mut n)?;
            v = 0;
        }
        *out.get_mut(n)? = 0;
        Some(n)
    }
    all(b, out).unwrap_or(0)
}

#[cfg(not(test))]
mod c {
    use super::*;
    use core::slice::{from_raw_parts, from_raw_parts_mut};
    /// # Safety
    /// `p` points at `n` bytes, here and below.
    #[no_mangle]
    pub unsafe extern "C" fn cert_read(p: *const u8, n: u32, out: &mut Parts) -> i32 { read(from_raw_parts(p, n as usize)).map(|x| *out = x).is_some() as i32 }
    #[no_mangle]
    pub unsafe extern "C" fn cert_ext(p: *const u8, n: u32, exts: &Span, index: u32, out: &mut Ext) -> i32 {
        ext(from_raw_parts(p, n as usize), *exts, index as usize).map(|x| *out = x).is_some() as i32
    }
    /// Returns the kind of name, -1 after the last one.
    #[no_mangle]
    pub unsafe extern "C" fn cert_alt_name(p: *const u8, n: u32, index: u32, out: &mut Span) -> i32 {
        alt_name(from_raw_parts(p, n as usize), index as usize).map_or(-1, |(k, s)| { *out = s; k as i32 })
    }
    #[no_mangle]
    pub unsafe extern "C" fn cert_attribute(p: *const u8, n: u32, kind: u32, out: &mut Span) -> i32 {
        attribute(from_raw_parts(p, n as usize), kind as u8).map(|x| *out = x).is_some() as i32
    }
    #[no_mangle]
    pub unsafe extern "C" fn cert_oid_text(p: *const u8, n: u32, out: *mut u8, max: u32) -> u32 {
        oid_text(from_raw_parts(p, n as usize), from_raw_parts_mut(out, max as usize)) as u32
    }
}

/// `CERT_FILES="a.der b.der"`: real certificates to read, damage and cut short.
#[cfg(test)]
mod tests {
    use super::*;
    fn text(b: &[u8]) -> String { let mut o = [0; 64]; let n = oid_text(b, &mut o); String::from_utf8(o[..n].to_vec()).unwrap() }
    fn part(b: &[u8], s: Span) -> &[u8] { &b[s.at as usize..(s.at + s.len) as usize] }
    fn files() -> Vec<Vec<u8>> { std::env::var("CERT_FILES").unwrap_or_default().split_whitespace().map(|f| std::fs::read(f).unwrap()).collect() }
    fn everything(b: &[u8]) {
        if let Some(p) = read(b) {
            for s in [p.serial, p.issuer, p.subject, p.key, p.exts, p.sig_oid, p.key_params] { part(b, s); }
            for i in 0..p.nexts { let e = ext(b, p.exts, i as usize).unwrap(); text(part(b, e.oid)); for k in 0..50 { if alt_name(part(b, e.value), k).is_none() { break; } } }
            attribute(part(b, p.subject), 3);
        }
    }

    #[test]
    fn oids() {
        assert_eq!(text(&[0x55, 0x1D, 0x11]), "2.5.29.17");
        assert_eq!(text(&[0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 1, 1, 11]), "1.2.840.113549.1.1.11");
        assert_eq!(text(&[0x55, 0x9D]), "");
        assert_eq!(oid_text(&[0x55, 0x1D, 0x11], &mut [0; 5]), 0);
    }
    #[test]
    fn times() {
        let t = |tag, s: &str| { let b = [&[tag, s.len() as u8], s.as_bytes()].concat(); let mut d = Der::new(&b); let i = d.next().unwrap(); time(&d, &i) };
        assert_eq!(t(0x17, "700101000000Z"), Some(116_444_736_000_000_000));
        assert_eq!(t(0x18, "20270101123015Z"), Some((1_798_806_615 + 11_644_473_600) * 10_000_000));
        assert_eq!(t(0x17, "240229000000Z"), Some((1_709_164_800 + 11_644_473_600) * 10_000_000));
        assert_eq!(t(0x17, "991301000000Z"), None);
        assert_eq!(t(0x17, "9913"), None);
    }
    #[test]
    fn real_ones() {
        for b in files() {
            let p = read(&b).unwrap();
            assert_eq!(p.size as usize, b.len());
            assert!(p.not_before < p.not_after && p.key.len > 32 && p.serial.len > 0);
            assert!(attribute(part(&b, p.subject), 3).is_some());
        }
    }
    #[test]
    fn damaged_ones() {
        for b in files() {
            for n in 0..b.len() { assert!(read(&b[..n]).is_none()); }
            let mut seed = 1u32;
            for _ in 0..20000 {
                let mut c = b.clone();
                for _ in 0..3 { seed = seed.wrapping_mul(1664525).wrapping_add(1013904223); let i = (seed >> 8) as usize % c.len(); c[i] = (seed >> 3) as u8; }
                everything(&c);
            }
        }
        everything(&[0x30, 0x84, 0xFF, 0xFF, 0xFF, 0xFF, 0x30]);
    }
}
