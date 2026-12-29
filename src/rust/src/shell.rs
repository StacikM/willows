//! What the shell reads from strangers' files: shortcuts (`.lnk`) and the icons inside programs and `.ico` files. Any of them may be
//! damaged or made up, so this is Rust: every read is checked, and nonsense gives "nothing found", never a read outside the file.
//! `src/shellapi.cpp` is the C++ side. Only `core` is used; the tests at the end run on the host
//! (`rustc --test src/rust/src/shell.rs`, see TESTS.sh).

fn bytes<const N: usize>(b: &[u8], at: usize) -> Option<[u8; N]> { b.get(at..at.checked_add(N)?)?.try_into().ok() }
fn le16(b: &[u8], at: usize) -> Option<usize> { bytes(b, at).map(|x| u16::from_le_bytes(x) as usize) }
fn le32(b: &[u8], at: usize) -> Option<usize> { bytes(b, at).map(|x| u32::from_le_bytes(x) as usize) }
fn from(b: &[u8], at: usize) -> Option<&[u8]> { b.get(at..) }

// ---- shortcuts ([MS-SHLLINK]) ----

pub const TEXT: usize = 260;
/// A shortcut's contents (`struct lnk` in src/kernel.h: keep the two alike). Texts are UTF-16, ended by a 0.
#[repr(C)]
#[derive(Clone, Debug, PartialEq)]
pub struct Lnk {
    pub target: [u16; TEXT],
    pub args: [u16; TEXT * 4],
    pub dir: [u16; TEXT],
    pub icon: [u16; TEXT],
    pub note: [u16; TEXT],
    pub icon_index: i32,
    pub show: u32,
    pub hotkey: u32,
}
impl Lnk {
    pub const EMPTY: Lnk = Lnk { target: [0; TEXT], args: [0; TEXT * 4], dir: [0; TEXT], icon: [0; TEXT], note: [0; TEXT], icon_index: 0, show: 1, hotkey: 0 };
}
const CLSID: [u8; 16] = [1, 0x14, 2, 0, 0, 0, 0, 0, 0xC0, 0, 0, 0, 0, 0, 0, 0x46];
const HAS_IDS: usize = 1;
const HAS_INFO: usize = 2;
const HAS_NOTE: usize = 4;
const HAS_RELATIVE: usize = 8;
const HAS_DIR: usize = 0x10;
const HAS_ARGS: usize = 0x20;
const HAS_ICON: usize = 0x40;
const UNICODE: usize = 0x80;

/// Copies until a 0, the end or a full buffer; always leaves a 0 at the end.
fn put(out: &mut [u16], mut chars: impl Iterator<Item = u16>) {
    let last = out.len() - 1;
    let mut n = 0;
    while n < last {
        match chars.next() { Some(c) if c != 0 => { out[n] = c; n += 1 } _ => break }
    }
    out[n] = 0;
}
fn narrow(b: &[u8]) -> impl Iterator<Item = u16> + '_ { b.iter().map(|&c| c as u16) }
fn wide(b: &[u8]) -> impl Iterator<Item = u16> + '_ { b.chunks_exact(2).map(|c| u16::from_le_bytes([c[0], c[1]])) }

pub fn lnk_parse(b: &[u8], l: &mut Lnk) -> Option<()> {
    *l = Lnk::EMPTY;
    if le32(b, 0)? != 0x4C || bytes::<16>(b, 4)? != CLSID { return None; }
    let flags = le32(b, 20)?;
    l.icon_index = le32(b, 56)? as u32 as i32;
    l.show = le32(b, 60)? as u32;
    l.hotkey = le16(b, 64)? as u32;
    let mut at = 76;
    if flags & HAS_IDS != 0 { at += 2 + le16(b, at)?; }
    if flags & HAS_INFO != 0 {
        let (info, size) = (from(b, at)?, le32(b, at)?);
        let info = info.get(..size)?;
        let (header, has) = (le32(info, 4)?, le32(info, 8)?);
        if has & 1 != 0 {
            let mut end = 0;
            if header >= 0x24 && le32(info, 28)? != 0 {
                put(&mut l.target, wide(from(info, le32(info, 28)?)?));
                if let Some(rest) = le32(info, 32).and_then(|o| from(info, o)) { end = len(&l.target); put(&mut l.target[end..], wide(rest)); }
            } else {
                put(&mut l.target, narrow(from(info, le32(info, 16)?)?));
                if let Some(rest) = le32(info, 24).and_then(|o| from(info, o)) { end = len(&l.target); put(&mut l.target[end..], narrow(rest)); }
            }
            let _ = end;
        }
        at = at.checked_add(size)?;
    }
    for what in [HAS_NOTE, HAS_RELATIVE, HAS_DIR, HAS_ARGS, HAS_ICON] {
        if flags & what == 0 { continue; }
        let n = le16(b, at)?;
        let size = if flags & UNICODE != 0 { n * 2 } else { n };
        let s = b.get(at + 2..at + 2 + size)?;
        let mut skip = [0u16; 1];
        let out: &mut [u16] = match what { HAS_NOTE => &mut l.note, HAS_DIR => &mut l.dir, HAS_ARGS => &mut l.args, HAS_ICON => &mut l.icon, _ => &mut skip };
        if flags & UNICODE != 0 { put(out, wide(s)) } else { put(out, narrow(s)) }
        at += 2 + size;
    }
    // Blocks at the end: a target with %variables% in it (used when the plain one is missing)
    while let Some(size) = le32(b, at).filter(|&s| s >= 8) {
        if le32(b, at + 4)? == 0xA000_0001 && l.target[0] == 0 { if let Some(t) = b.get(at + 268..at + 788) { put(&mut l.target, wide(t)); } }
        at = at.checked_add(size)?;
    }
    Some(())
}
fn len(s: &[u16]) -> usize { s.iter().position(|&c| c == 0).unwrap_or(s.len()) }

struct Writer<'a> { out: &'a mut [u8], n: usize, full: bool }
impl Writer<'_> {
    fn add(&mut self, b: &[u8]) { match self.out.get_mut(self.n..self.n + b.len()) { Some(o) => { o.copy_from_slice(b); self.n += b.len() } None => self.full = true } }
    fn u16(&mut self, v: usize) { self.add(&(v as u16).to_le_bytes()) }
    fn u32(&mut self, v: usize) { self.add(&(v as u32).to_le_bytes()) }
    fn chars(&mut self, s: &[u16]) { for &c in s { self.u16(c as usize) } }
}
/// Writes a shortcut that Windows can read too. The number of bytes, or `None` when `out` is too small.
pub fn lnk_build(l: &Lnk, out: &mut [u8]) -> Option<usize> {
    let t = &l.target[..len(&l.target)];
    let mut w = Writer { out, n: 0, full: false };
    let mut flags = UNICODE;
    if !t.is_empty() { flags |= HAS_INFO; }
    let texts: [(&[u16], usize); 4] = [(&l.note, HAS_NOTE), (&l.dir, HAS_DIR), (&l.args, HAS_ARGS), (&l.icon, HAS_ICON)];
    for (s, f) in texts { if s[0] != 0 { flags |= f; } }
    w.u32(0x4C); w.add(&CLSID); w.u32(flags); w.u32(0x20);            // an ordinary file
    w.add(&[0; 28]);                                                  // times and size of the target: not known
    w.u32(l.icon_index as u32 as usize); w.u32(l.show as usize); w.u16(l.hotkey as usize); w.add(&[0; 10]);
    if !t.is_empty() {
        let volume = 0x24;
        let base = volume + 17;
        let (suffix, base_w) = (base + t.len() + 1, base + t.len() + 2);
        let suffix_w = base_w + 2 * (t.len() + 1);
        w.u32(suffix_w + 2); w.u32(0x24); w.u32(1); w.u32(volume); w.u32(base); w.u32(0); w.u32(suffix); w.u32(base_w); w.u32(suffix_w);
        w.u32(17); w.u32(3); w.u32(0); w.u32(16); w.add(&[0]);        // the volume: a hard disk without a name
        for &c in t { w.add(&[if c < 256 { c as u8 } else { b'?' }]); }
        w.add(&[0, 0]); w.chars(t); w.u16(0); w.u16(0);
    }
    for (s, _) in texts { let s = &s[..len(s)]; if !s.is_empty() { w.u16(s.len()); w.chars(s); } }
    w.u32(0);
    if w.full { None } else { Some(w.n) }
}

// ---- icons ----

/// Which picture of a set suits `want` pixels: the smallest that is large enough, else the largest; more colours win.
fn better(w: usize, bits: usize, best: Option<(usize, usize)>, want: usize) -> bool {
    let Some((bw, bbits)) = best else { return true };
    if w == bw { return bits > bbits; }
    if w >= want { bw < want || w < bw } else { bw < want && w > bw }
}
fn best_of(b: &[u8], entry: usize, want: usize) -> Option<(usize, usize)> {
    if le16(b, 2)? != 1 { return None; }
    let (mut best, mut at) = (None, None);
    for i in 0..le16(b, 4)?.min(256) {
        let e = 6 + i * entry;
        let Some(&w) = b.get(e) else { break };
        let w = if w == 0 { 256 } else { w as usize };
        let (Some(bits), Some(last)) = (le16(b, e + 6), le16(b, e + entry - 2)) else { break };
        if better(w, bits, best, want) { best = Some((w, bits)); at = Some((last, e)); }
    }
    at
}
/// A program's `RT_GROUP_ICON` resource: the number of the `RT_ICON` to use.
pub fn group_best(b: &[u8], want: usize) -> Option<usize> { best_of(b, 14, want).map(|x| x.0) }
/// An `.ico` file: the picture's bytes.
pub fn ico_best(b: &[u8], want: usize) -> Option<&[u8]> {
    if le16(b, 0)? != 0 { return None; }
    let e = best_of(b, 16, want)?.1;
    let (size, at) = (le32(b, e + 8)?, le32(b, e + 12)?);
    b.get(at..at.checked_add(size)?)
}

/// The resources of a program file (not loaded): the sections turn addresses into places in the file.
struct Res<'a> { file: &'a [u8], sections: usize, count: usize, root: usize }
impl<'a> Res<'a> {
    fn open(file: &'a [u8]) -> Option<Self> {
        if file.get(..2)? != b"MZ" { return None; }
        let pe = le32(file, 0x3C)?;
        if file.get(pe..pe.checked_add(4)?)? != b"PE\0\0" { return None; }
        let opt = pe + 24;
        let dirs = opt + match le16(file, opt)? { 0x20B => 112, 0x10B => 96, _ => return None };
        let mut r = Res { file, sections: opt + le16(file, pe + 20)?, count: le16(file, pe + 6)?.min(96), root: 0 };
        let rva = le32(file, dirs + 16)?;
        if rva == 0 { return None; }
        r.root = r.place(rva)?;
        Some(r)
    }
    fn place(&self, rva: usize) -> Option<usize> {
        (0..self.count).find_map(|i| {
            let s = self.sections + 40 * i;
            let (va, raw, at) = (le32(self.file, s + 12)?, le32(self.file, s + 16)?, le32(self.file, s + 20)?);
            if rva >= va && rva - va < raw { at.checked_add(rva - va) } else { None }
        })
    }
    /// Entry `pick` of the directory at `dir` (from the root): (its number or name, where it leads).
    fn entry(&self, dir: usize, i: usize) -> Option<(usize, usize)> {
        let d = self.root.checked_add(dir)?;
        if i >= le16(self.file, d + 12)? + le16(self.file, d + 14)? { return None; }
        Some((le32(self.file, d + 16 + 8 * i)?, le32(self.file, d + 20 + 8 * i)?))
    }
    fn find(&self, dir: usize, id: usize) -> Option<usize> { (0..4096).map_while(|i| self.entry(dir, i)).find(|e| e.0 == id).map(|e| e.1) }
    fn data(&self, mut to: usize) -> Option<&'a [u8]> {
        for _ in 0..3 { if to >> 31 != 0 { to = self.entry(to & 0x7FFF_FFFF, 0)?.1; } }
        if to >> 31 != 0 { return None; }
        let e = self.root.checked_add(to)?;
        let at = self.place(le32(self.file, e)?)?;
        self.file.get(at..at.checked_add(le32(self.file, e + 4)?)?)
    }
    fn kind(&self, id: usize) -> Option<usize> { self.find(0, id).filter(|t| t >> 31 != 0).map(|t| t & 0x7FFF_FFFF) }
}
/// Icon `index` of a program file (as ExtractIcon counts: from 0, or minus a resource number), the picture for `want` pixels.
pub fn exe_icon(file: &[u8], index: i32, want: usize) -> Option<&[u8]> {
    let r = Res::open(file)?;
    let groups = r.kind(14)?;
    let g = if index < 0 { r.find(groups, index.unsigned_abs() as usize)? } else { r.entry(groups, index as usize)?.1 };
    let id = group_best(r.data(g)?, want)?;
    r.data(r.find(r.kind(3)?, id)?)
}
pub fn exe_icon_count(file: &[u8]) -> usize {
    Res::open(file).and_then(|r| { let g = r.kind(14)?; Some((0..4096).take_while(|&i| r.entry(g, i).is_some()).count()) }).unwrap_or(0)
}

/// Icon bits (a DIB of twice the height: colours, then a 1-bit mask) to 0xAARRGGBB. PNG pictures are not for here.
pub fn icon_pixels(b: &[u8], out: &mut [u32]) -> Option<(usize, usize)> {
    let header = le32(b, 0)?;
    let (w, h2, bits) = (le32(b, 4)?, le32(b, 8)?, le16(b, 14)?);
    let h = h2 / 2;
    if header < 40 || w == 0 || h == 0 || w > 256 || h > 256 || le32(b, 16)? != 0 { return None; }
    let out = out.get_mut(..w * h)?;
    let colours = if bits <= 8 { match le32(b, 32)? { 0 => 1 << bits, n => n.min(256) } } else { 0 };
    let table = header;
    let image = table.checked_add(colours * 4)?;
    let stride = (w * bits + 31) / 32 * 4;
    let mask = image.checked_add(stride * h)?;
    let mask_stride = (w + 31) / 32 * 4;
    let mut any_alpha = false;
    for y in 0..h {
        let row = image + (h - 1 - y) * stride;
        let mrow = mask + (h - 1 - y) * mask_stride;
        for x in 0..w {
            let c = match bits {
                1 | 4 | 8 => {
                    let v = *b.get(row + x * bits / 8)? as usize;
                    let i = (v >> (8 - bits - (x * bits) % 8)) & ((1 << bits) - 1);
                    if i < colours { le32(b, table + i * 4)? as u32 & 0xFF_FFFF } else { 0 }
                }
                24 => { let p: [u8; 3] = bytes(b, row + x * 3)?; u32::from_le_bytes([p[0], p[1], p[2], 0]) }
                32 => { let p = le32(b, row + x * 4)? as u32; any_alpha |= p >> 24 != 0; p }
                _ => return None,
            };
            let clear = b.get(mrow + x / 8).is_some_and(|m| m >> (7 - x % 8) & 1 != 0);
            out[y * w + x] = if bits == 32 { c } else if clear { 0 } else { c | 0xFF00_0000 };
        }
    }
    if bits == 32 && !any_alpha {                                     // old 32-bit icons without alpha: the mask decides
        for y in 0..h { for x in 0..w {
            let clear = b.get(mask + (h - 1 - y) * mask_stride + x / 8).is_some_and(|m| m >> (7 - x % 8) & 1 != 0);
            out[y * w + x] = if clear { 0 } else { out[y * w + x] | 0xFF00_0000 };
        } }
    }
    Some((w, h))
}

// ---- for C ----
/// # Safety
/// `data` points at `n` readable bytes and `out` at a `struct lnk`.
#[no_mangle]
pub unsafe extern "C" fn lnk_read(data: *const u8, n: u64, out: *mut Lnk) -> i32 {
    if data.is_null() { return 0; }
    lnk_parse(core::slice::from_raw_parts(data, n as usize), &mut *out).is_some() as i32
}
/// # Safety
/// `l` points at a `struct lnk`, `out` at `cap` writable bytes. Returns the size, 0 if it does not fit.
#[no_mangle]
pub unsafe extern "C" fn lnk_write(l: *const Lnk, out: *mut u8, cap: u64) -> u64 { lnk_build(&*l, core::slice::from_raw_parts_mut(out, cap as usize)).unwrap_or(0) as u64 }
fn part(p: Option<&[u8]>, n: *mut u32) -> *const u8 { match p { Some(s) => { unsafe { *n = s.len() as u32 }; s.as_ptr() } None => core::ptr::null() } }
/// The picture of icon `index` in a program or `.ico` file: its bytes (inside `data`) and their number.
/// # Safety
/// `data` points at `n` readable bytes, `size` at a `u32`.
#[no_mangle]
pub unsafe extern "C" fn icon_in_file(data: *const u8, n: u64, index: i32, want: u32, size: *mut u32) -> *const u8 {
    if data.is_null() { return core::ptr::null(); }
    let b = core::slice::from_raw_parts(data, n as usize);
    part(if b.starts_with(b"MZ") { exe_icon(b, index, want as usize) } else { ico_best(b, want as usize) }, size)
}
/// # Safety
/// `data` points at `n` readable bytes.
#[no_mangle]
pub unsafe extern "C" fn icon_count(data: *const u8, n: u64) -> u32 {
    if data.is_null() { return 0; }
    let b = core::slice::from_raw_parts(data, n as usize);
    if b.starts_with(b"MZ") { exe_icon_count(b) as u32 } else { ico_best(b, 32).is_some() as u32 }
}
/// The number of the `RT_ICON` to use from an `RT_GROUP_ICON`, 0 for none.
/// # Safety
/// `data` points at `n` readable bytes.
#[no_mangle]
pub unsafe extern "C" fn icon_group_best(data: *const u8, n: u64, want: u32) -> u32 { group_best(core::slice::from_raw_parts(data, n as usize), want as usize).unwrap_or(0) as u32 }
/// Icon bits to pixels: width | height << 16, 0 if they make no sense.
/// # Safety
/// `data` points at `n` readable bytes, `out` at `cap` pixels.
#[no_mangle]
pub unsafe extern "C" fn icon_decode(data: *const u8, n: u64, out: *mut u32, cap: u32) -> u32 {
    icon_pixels(core::slice::from_raw_parts(data, n as usize), core::slice::from_raw_parts_mut(out, cap as usize)).map_or(0, |(w, h)| (w | h << 16) as u32)
}

#[cfg(test)]
mod tests {
    use super::*;
    fn w(s: &str, out: &mut [u16]) { put(out, s.encode_utf16()) }
    fn sample() -> Lnk {
        let mut l = Lnk::EMPTY;
        w("C:\\Program Files\\Caf\u{e9} \u{4f60}\\app.exe", &mut l.target); w("--new \"a b\"", &mut l.args); w("C:\\Program Files", &mut l.dir);
        w("C:\\x\\i.ico", &mut l.icon); w("A note", &mut l.note); l.icon_index = -3; l.show = 3;
        l
    }
    #[test]
    fn a_shortcut_comes_back_as_it_was() {
        let (l, mut b, mut r) = (sample(), [0u8; 4096], Lnk::EMPTY);
        let n = lnk_build(&l, &mut b).unwrap();
        assert!(lnk_parse(&b[..n], &mut r).is_some() && r == l);
        assert!(lnk_build(&l, &mut b[..100]).is_none());
    }
    #[test]
    fn damaged_shortcuts_do_no_harm() {
        let (mut b, mut r) = ([0u8; 4096], Lnk::EMPTY);
        let n = lnk_build(&sample(), &mut b).unwrap();
        for cut in 0..n { let _ = lnk_parse(&b[..cut], &mut r); }
        for i in 0..n { for v in [0, 1, 0x7F, 0xFF] { let mut c = b; c[i] = v; let _ = lnk_parse(&c[..n], &mut r); } }
    }
    fn ico(bits: usize, alpha: u8) -> Vec<u8> {
        let mut d = Vec::new();
        for v in [40u32, 2, 4, 1 | (bits as u32) << 16, 0, 0, 0, 0, 0, 0] { d.extend(v.to_le_bytes()); }
        match bits {
            1 => { d.extend([0, 0, 0xFF, 0, 0xFF, 0, 0, 0]); d.extend([0x40, 0, 0, 0, 0x80, 0, 0, 0]); }
            _ => for c in [[1, 2, 3, alpha]; 4] { d.extend(c); },
        }
        d.extend([0x80, 0, 0, 0, 0, 0, 0, 0]);                        // the bottom left dot is clear
        let mut f = vec![0, 0, 1, 0, 1, 0, 2, 2, 0, 0, 1, 0, bits as u8, 0];
        f.extend((d.len() as u32).to_le_bytes()); f.extend(22u32.to_le_bytes()); f.extend(d); f
    }
    #[test]
    fn icons_come_out_right() {
        let mut p = [0u32; 4];
        let f = ico(1, 0);
        assert_eq!(icon_pixels(ico_best(&f, 32).unwrap(), &mut p), Some((2, 2)));
        assert_eq!(p, [0xFF0000FF, 0xFFFF0000, 0, 0xFF0000FF]);
        assert_eq!(icon_pixels(ico_best(&ico(32, 0x80), 32).unwrap(), &mut p), Some((2, 2)));
        assert_eq!(p, [0x80030201; 4]);
        icon_pixels(ico_best(&ico(32, 0), 32).unwrap(), &mut p).unwrap();
        assert_eq!(p, [0xFF030201, 0xFF030201, 0, 0xFF030201]);
        for bits in [1, 32] { let f = ico(bits, 0); for cut in 0..f.len() { if let Some(b) = ico_best(&f[..cut], 32) { let _ = icon_pixels(b, &mut p); } }
            for i in 0..f.len() { for v in [0, 1, 0x7F, 0xFF] { let mut c = f.clone(); c[i] = v; if let Some(b) = ico_best(&c, 32) { let _ = icon_pixels(b, &mut p); } } } }
    }
    #[test]
    fn the_right_size_is_chosen() {
        let pick = |want| { let mut best = None; for (w, b) in [(16, 8), (16, 32), (48, 32), (32, 8), (32, 32), (256, 32)] { if better(w, b, best, want) { best = Some((w, b)); } } best.unwrap() };
        assert_eq!((pick(16), pick(20), pick(40), pick(64), pick(300)), ((16, 32), (32, 32), (48, 32), (256, 32), (256, 32)));
    }
    /// Real programs: SHELL_FILES=a.exe:b.exe, whole and damaged.
    #[test]
    fn programs() {
        let Ok(files) = std::env::var("SHELL_FILES") else { return };
        let mut p = vec![0u32; 65536];
        for name in files.split(':') {
            let f = std::fs::read(name).unwrap();
            let n = exe_icon_count(&f);
            let b = exe_icon(&f, 0, 32);
            println!("{name}: {n} icons, {:?}", b.map(|b| if b.starts_with(b"\x89PNG") { None } else { icon_pixels(b, &mut p) }));
            assert_eq!(n > 0, b.is_some());
            let mut c = f.clone(); let mut seed = 1u32;
            for _ in 0..3000 { seed = seed.wrapping_mul(1664525).wrapping_add(1013904223); let i = (seed >> 7) as usize % c.len().min(if seed & 1 == 0 { 1024 } else { usize::MAX }); let old = c[i]; c[i] = seed as u8; if let Some(b) = exe_icon(&c, (seed % 3) as i32, 32) { let _ = icon_pixels(b, &mut p); } if seed & 14 != 0 { c[i] = old; } }
        }
    }
}
