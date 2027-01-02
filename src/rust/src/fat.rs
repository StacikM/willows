//! Reads FAT12, FAT16, FAT32 and exFAT drives: USB sticks and memory cards (src/vol.c gives them a letter). fatwrite.rs writes them.
//!
//! A stick may be damaged or made to do harm, so every number on it is checked: sectors stay inside the partition, cluster chains
//! that run in circles end at the size they should have, and names cannot contain anything that means something in a path. The tests at the
//! end run on the host (`rustc --test src/rust/src/fat.rs`, see TESTS.sh), some of them on images made by QEMU and Linux.
extern crate alloc;
use alloc::{string::String, vec, vec::Vec};

/// Whole 512-byte sectors, counted from the start of the drive.
pub trait Disk { fn read(&mut self, lba: u64, buf: &mut [u8]) -> bool; fn write(&mut self, lba: u64, buf: &[u8]) -> bool; }
#[path = "fatwrite.rs"]
pub mod write;

#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Kind { Fat12, Fat16, Fat32, ExFat }

/// The clusters lie one after the other and the table says nothing about them (exFAT).
pub const CONTIGUOUS: u32 = 1;
/// The root folder of FAT12 and FAT16, which has a place of its own before the clusters.
pub const FIXED_ROOT: u32 = 2;

/// The file is marked as one that must not be changed.
pub const READ_ONLY: u32 = 4;

/// Where a file or folder is. `valid`: so many bytes were ever written (exFAT); a file reads as zeros after that. `at`, `n`: its entries in
/// the folder it is in, the first one and how many.
#[derive(Clone, Copy, PartialEq, Debug)]
pub struct Node { pub first: u32, pub flags: u32, pub valid: u64, pub at: u32, pub n: u32 }

pub struct Entry<'a> { pub name: &'a [u8], pub dir: bool, pub size: u64, pub time: u64, pub node: Node }

const SEC: u64 = 512;
/// Sectors of the table kept in memory at a time.
const TABLE: u64 = 8;
/// No folder is larger than this (FAT allows 2 MB); a chain in circles ends here.
const DIR_MAX: u64 = 16 << 20;

pub struct Vol<D> {
    disk: D, base: u64, total: u64,
    pub kind: Kind,
    /// sectors per cluster, the table and its length, the first cluster, how many there are
    spc: u64, table: u64, table_len: u64, data: u64, clusters: u32,
    fixed: (u64, u64),
    pub root: Node,
    cached: u64, cache: Vec<u8>,
    /// the last place found: first cluster of the chain, how many further, which one that is
    last: (u32, u64, u32),
    label: Vec<u8>,
    /// `list` gives what nobody is shown too
    hidden: bool,
    pub w: write::Writer,
}

fn bytes<const N: usize>(b: &[u8], at: usize) -> Option<[u8; N]> { b.get(at..at.checked_add(N)?)?.try_into().ok() }
fn le16(b: &[u8], at: usize) -> u16 { bytes(b, at).map_or(0, u16::from_le_bytes) }
fn le32(b: &[u8], at: usize) -> u32 { bytes(b, at).map_or(0, u32::from_le_bytes) }
fn le64(b: &[u8], at: usize) -> u64 { bytes(b, at).map_or(0, u64::from_le_bytes) }

/// Date and time as DOS writes them -> a Windows FILETIME (100 ns since 1601); 0 if it is no date.
pub fn filetime(date: u16, time: u16) -> u64 {
    let (y, m, d) = (1980 + (date >> 9) as u64, (date >> 5 & 15) as u64, (date & 31) as u64);
    if !(1..=12).contains(&m) || d == 0 { return 0; }
    let (yy, mm) = if m > 2 { (y, m - 3) } else { (y - 1, m + 9) };                              // years that begin in March
    let days = yy * 365 + yy / 4 - yy / 100 + yy / 400 + (mm * 153 + 2) / 5 + d - 1 - 584694;    // since 1 January 1601
    let secs = (time >> 11) as u64 * 3600 + (time >> 5 & 63) as u64 * 60 + (time & 31) as u64 * 2;
    (days * 86400 + secs) * 10_000_000
}

/// A name as Willows keeps it: UTF-8, without what no name may hold; at most 200 bytes (a letter that does not fit is left out whole).
fn utf8(name: impl IntoIterator<Item = u16>) -> Vec<u8> {
    let mut out = String::new();
    for c in char::decode_utf16(name) {
        let c = match c.unwrap_or('_') {
            '/' | '\\' | ':' | '*' | '?' | '"' | '<' | '>' | '|' | '\0'..='\x1F' | '\x7F' => '_',
            // Macs write an accent after its letter. Together they are one letter, as everybody else writes it
            m @ '\u{300}'..='\u{36F}' => match out.chars().last().and_then(|l| composed(l, m)) { Some(one) => { out.pop(); one }, None => m },
            c => c,
        };
        if out.len() + c.len_utf8() > 200 { break; }
        out.push(c);
    }
    let n = out.trim_end_matches([' ', '.']).len(); out.truncate(n);                             // Windows ignores these at the end; and "..", "." are no names
    out.into_bytes()
}
fn composed(letter: char, accent: char) -> Option<char> {
    const ALL: [(char, &str, &str); 8] = [('\u{300}', "AEIOUaeiou", "ÀÈÌÒÙàèìòù"), ('\u{301}', "AEIOUYaeiouyГКгк", "ÁÉÍÓÚÝáéíóúýЃЌѓќ"), ('\u{302}', "AEIOUaeiou", "ÂÊÎÔÛâêîôû"),
        ('\u{303}', "ANOano", "ÃÑÕãñõ"), ('\u{306}', "ИиУуGg", "ЙйЎўĞğ"), ('\u{308}', "AEIOUaeiouyЕеІі", "ÄËÏÖÜäëïöüÿЁёЇї"), ('\u{30A}', "Aa", "Åå"), ('\u{327}', "CcSs", "ÇçŞş")];
    let (_, from, to) = ALL.iter().find(|a| a.0 == accent)?;
    to.chars().nth(from.chars().position(|c| c == letter)?)
}
/// The old 8.3 names and labels are in the code page of the PC that wrote them, which they do not say. Two letters beyond ASCII next to
/// each other are taken for Russian (866); a single one is an accented letter of some Western page: `_`.
fn old_letters(b: &[u8]) -> Vec<u16> {
    let high = |i: usize| b.get(i).is_some_and(|c| matches!(c, 0x80..=0xAF | 0xE0..=0xF1));
    (0..b.len()).map(|i| match b[i] {
        c if c < 0x80 => c as u16,
        c if high(i) && (high(i + 1) || i > 0 && high(i - 1)) => match c { 0x80..=0xAF => 0x410 + (c - 0x80) as u16, 0xE0..=0xEF => 0x440 + (c - 0xE0) as u16, 0xF0 => 0x401, _ => 0x451 },
        _ => b'_' as u16,
    }).collect()
}

/// The long name before a FAT entry comes in pieces of 13 letters, last piece first.
const LONG_AT: [usize; 13] = [1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30];
struct LongName { left: u8, sum: u8, len: usize, buf: [u16; 260] }
impl LongName {
    fn piece(&mut self, e: &[u8]) {
        let (seq, n) = (e[0], (e[0] & 0x1F) as usize);
        if seq & 0x40 != 0 && (1..=20).contains(&n) { self.left = n as u8 + 1; self.sum = e[13]; self.len = n * 13; }
        if n == 0 || self.left != n as u8 + 1 || e[13] != self.sum { self.left = 0; return; }
        self.left = n as u8;
        for (k, at) in LONG_AT.into_iter().enumerate() {
            let c = le16(e, at); self.buf[(n - 1) * 13 + k] = c;
            if c == 0 { self.len = self.len.min((n - 1) * 13 + k); }
        }
    }
    /// the whole name, if all of it came and it belongs to this entry
    fn take(&mut self, short: &[u8]) -> Option<&[u16]> {
        let sum = short.iter().take(11).fold(0u8, |s, &c| s.rotate_right(1).wrapping_add(c));
        let ok = self.left == 1 && self.sum == sum; self.left = 0;
        if ok { self.buf.get(..self.len) } else { None }
    }
}
fn short_name(e: &[u8]) -> Vec<u8> {
    let part = |r: core::ops::Range<usize>, lower: bool| {
        let b: Vec<u8> = r.map(|i| match e[i] { 5 if i == 0 => 0xE5, c if lower => c.to_ascii_lowercase(), c => c }).collect();
        utf8(old_letters(&b))
    };
    let (mut n, ext) = (part(0..8, e[12] & 8 != 0), part(8..11, e[12] & 16 != 0));
    if !ext.is_empty() { n.push(b'.'); n.extend(ext); }
    n
}

impl<D: Disk> Vol<D> {
    /// The partition of `total` sectors at `base`; `None` if there is no FAT or exFAT file system in it, or one with nonsense in its first sector.
    pub fn open(mut disk: D, base: u64, total: u64) -> Option<Self> {
        let mut b = [0u8; 512];
        base.checked_add(total)?;
        if total < 8 || !disk.read(base, &mut b) || b[510] != 0x55 || b[511] != 0xAA { return None; }
        let none = Node { first: 0, flags: 0, valid: 0, at: 0, n: 0 };
        let mut v = Vol { disk, base, total, kind: Kind::ExFat, spc: 0, table: 0, table_len: 0, data: 0, clusters: 0, fixed: (0, 0), root: none,
            cached: u64::MAX, cache: vec![0; (TABLE * SEC) as usize], last: (0, 0, 0), label: Vec::new(), hidden: false, w: Default::default() };
        if &b[3..11] == b"EXFAT   " {
            if b[108] != 9 || b[109] > 16 { return None; }
            v.spc = 1 << b[109];
            v.table = le32(&b, 80) as u64; v.table_len = le32(&b, 84) as u64; v.data = le32(&b, 88) as u64; v.clusters = le32(&b, 92);
            v.root = Node { first: le32(&b, 96), valid: DIR_MAX, ..none };
        } else {
            let (bps, spc, reserved, fats) = (le16(&b, 11), b[13] as u64, le16(&b, 14) as u64, b[16] as u64);
            if !matches!(b[0], 0xEB | 0xE9) || bps != 512 || !spc.is_power_of_two() || reserved == 0 || !(1..=4).contains(&fats) { return None; }
            let small = le16(&b, 22) as u64;
            let size = if small != 0 { small } else { le32(&b, 36) as u64 };
            let all = match le16(&b, 19) { 0 => le32(&b, 32) as u64, n => n as u64 };
            let roots = (le16(&b, 17) as u64 * 32).div_ceil(SEC);
            v.spc = spc; v.table = reserved; v.table_len = size; v.fixed = (reserved + fats * size, roots); v.data = reserved + fats * size + roots;
            v.clusters = u32::try_from(all.min(total).checked_sub(v.data)? / spc).ok()?;
            v.kind = if small == 0 { Kind::Fat32 } else if v.clusters < 4085 { Kind::Fat12 } else { Kind::Fat16 };
            v.root = if v.kind == Kind::Fat32 { Node { first: le32(&b, 44) & 0x0FFF_FFFF, valid: DIR_MAX, ..none } }
                     else { Node { flags: FIXED_ROOT, valid: roots * SEC, ..none } };
            v.label = utf8(old_letters(&b[if small == 0 { 71..82 } else { 43..54 }]));
            if v.label == b"NO NAME" || b[if small == 0 { 66 } else { 38 }] != 0x29 { v.label.clear(); }
        }
        let holds = v.table_len * SEC * 8 / match v.kind { Kind::Fat12 => 12, Kind::Fat16 => 16, _ => 32 };          // clusters the table has room for
        v.clusters = v.clusters.min(u32::try_from(holds.saturating_sub(2)).unwrap_or(u32::MAX)).min(0xFFFF_FFF0);
        let end = v.data.checked_add(v.clusters as u64 * v.spc)?;
        if v.clusters == 0 || v.table == 0 || v.table + v.table_len > v.data || end > total { return None; }
        if v.root.flags & FIXED_ROOT == 0 && !v.good(v.root.first) { return None; }
        v.prepare(&b);
        Some(v)
    }
    fn good(&self, c: u32) -> bool { c >= 2 && c - 2 < self.clusters }
    fn sectors(&mut self, at: u64, buf: &mut [u8]) -> bool {
        at.checked_add(buf.len() as u64 / SEC).is_some_and(|e| e <= self.total) && self.disk.read(self.base + at, buf)
    }
    fn table_byte(&mut self, at: u64) -> Option<u8> {
        let block = at / (TABLE * SEC) * TABLE;
        if at / SEC >= self.table_len { return None; }
        if self.cached != block {
            self.flush().ok()?; self.cached = u64::MAX;
            let n = (TABLE.min(self.table_len - block) * SEC) as usize;
            let mut c = core::mem::take(&mut self.cache);
            let ok = self.sectors(self.table + block, &mut c[..n]);
            self.cache = c;
            if !ok { return None; }
            self.cached = block;
        }
        self.cache.get((at - block * SEC) as usize).copied()
    }
    /// the cluster after `c` in its chain; `None`: it was the last one, or the table is damaged
    fn next(&mut self, c: u32) -> Option<u32> { let v = self.entry(c)?; self.good(v).then_some(v) }
    /// what the table says about `c`; `None`: it cannot be read
    fn entry(&mut self, c: u32) -> Option<u32> {
        let (i, n) = (c as u64, match self.kind { Kind::Fat12 | Kind::Fat16 => 2, _ => 4 });
        let at = match self.kind { Kind::Fat12 => i + i / 2, Kind::Fat16 => i * 2, _ => i * 4 };
        let mut v = 0u32;
        for k in 0..n { v |= (self.table_byte(at + k)? as u32) << (8 * k); }
        Some(match self.kind { Kind::Fat12 => if c & 1 != 0 { v >> 4 } else { v & 0xFFF }, Kind::Fat32 => v & 0x0FFF_FFFF, _ => v })
    }
    /// the cluster `i` places further than the first
    fn nth(&mut self, n: Node, i: u64) -> Option<u32> {
        if n.flags & CONTIGUOUS != 0 { let c = u32::try_from(n.first as u64 + i).ok()?; return self.good(c).then_some(c); }
        if !self.good(n.first) || i >= self.clusters as u64 { return None; }
        let (mut at, mut c) = if self.last.0 == n.first && self.last.1 <= i { (self.last.1, self.last.2) } else { (0, n.first) };
        while at < i { c = self.next(c)?; at += 1; }
        self.last = (n.first, i, c);
        Some(c)
    }
    /// Fill `buf` with what is at `pos`. The caller keeps to the file's size. False: the drive cannot be read, or the chain ends too early.
    pub fn read(&mut self, n: Node, mut pos: u64, mut buf: &mut [u8]) -> bool {
        let size = self.spc * SEC;
        while !buf.is_empty() {
            if pos >= n.valid { buf.fill(0); return true; }
            let within = pos % size;
            let Some(c) = (if n.flags & FIXED_ROOT != 0 { Some(0) } else { self.nth(n, pos / size) }) else { return false };
            let (mut room, start) = if n.flags & FIXED_ROOT != 0 { (self.fixed.1 * SEC - pos, self.fixed.0 + pos / SEC) }
                                    else { (size - within, self.data + (c as u64 - 2) * self.spc + within / SEC) };
            let want = (buf.len() as u64).min(n.valid - pos);
            let mut end = c;                                                                      // clusters that follow each other are read at once
            while n.flags & FIXED_ROOT == 0 && room < want && room < 4 << 20 {
                match self.nth(n, (pos + room) / size) { Some(x) if x == end + 1 => { end = x; room += size; } _ => break }
            }
            let k = want.min(room);
            let done = if pos % SEC == 0 && k >= SEC {
                let k = (k / SEC * SEC) as usize;
                if !self.sectors(start, &mut buf[..k]) { return false; }
                k
            } else {
                let (mut one, off) = ([0u8; 512], (pos % SEC) as usize);
                if !self.sectors(start, &mut one) { return false; }
                let k = (k as usize).min(512 - off);
                buf[..k].copy_from_slice(&one[off..off + k]);
                k
            };
            pos += done as u64;
            buf = &mut buf[done..];
        }
        true
    }
    /// Everything in a folder, in the order it is written there. False: it could not be read to its end.
    pub fn list(&mut self, dir: Node, mut each: impl FnMut(Entry)) -> bool {
        let is_root = dir.first == self.root.first;
        let mut b = vec![0u8; 4096]; let mut from = 0;                                            // from: where the entries of a file began
        let shown = if self.hidden { 0 } else { 6 };
        let mut long = LongName { left: 0, sum: 0, len: 0, buf: [0; 260] };
        let (mut left, mut want, mut name, mut file) = (0u8, 0usize, Vec::<u16>::new(), None::<Entry<'static>>);           // exFAT: a file is several entries
        let mut at = 0;
        while at < dir.valid.min(DIR_MAX) {
            let n = (dir.valid.min(DIR_MAX) - at).min(self.spc * SEC - at % (self.spc * SEC)).min(4096) as usize & !31;
            if n == 0 || (dir.flags & (FIXED_ROOT | CONTIGUOUS) == 0 && self.nth(dir, at / (self.spc * SEC)).is_none()) { return at > 0; }                    // the chain's end
            if !self.read(dir, at, &mut b[..n]) { return false; }
            let begin = (at / 32) as u32; at += n as u64;
            for (here, e) in b[..n].chunks_exact(32).enumerate() {
                let here = begin + here as u32;
                if e[0] == 0 { return true; }
                if self.kind != Kind::ExFat {
                    if e[0] == 0xE5 { long.left = 0; continue; }
                    let attr = e[11];
                    if attr & 0x3F == 0x0F { if e[0] & 0x40 != 0 { from = here; } long.piece(e); continue; }
                    let full = long.take(e).map(|w| utf8(w.iter().copied()));
                    if attr & 8 != 0 { if is_root { self.label = utf8(old_letters(&e[..11])); } continue; }
                    if full.is_none() { from = here; }
                    if e[0] == b'.' || attr & shown == 6 { continue; }                              // hidden system folders ("System Volume Information")
                    let name = match full { Some(f) if !f.is_empty() => f, _ => short_name(e) };
                    let hi = if self.kind == Kind::Fat32 { le16(e, 20) as u32 } else { 0 };
                    let (dir, size) = (attr & 0x10 != 0, le32(e, 28) as u64);
                    let node = Node { first: hi << 16 | le16(e, 26) as u32, flags: if attr & 1 != 0 { READ_ONLY } else { 0 }, valid: if dir { DIR_MAX } else { size }, at: from, n: here - from + 1 };
                    if !name.is_empty() { each(Entry { name: &name, dir, size: if dir { 0 } else { size }, time: filetime(le16(e, 24), le16(e, 22)), node }); }
                    continue;
                }
                match e[0] {
                    0x83 => if is_root { self.label = utf8((0..(e[1] as usize).min(11)).map(|i| le16(e, 2 + 2 * i))); },
                    0x85 => {
                        let (attr, t) = (le16(e, 4), le32(e, 12));
                        left = e[1]; want = 0; name.clear();
                        let node = Node { flags: if attr & 1 != 0 { READ_ONLY } else { 0 }, at: here, n: left as u32 + 1, ..self.root };
                        file = (attr & shown as u16 != 6).then_some(Entry { name: &[], dir: attr & 0x10 != 0, size: 0, time: filetime((t >> 16) as u16, t as u16), node });
                        continue;
                    }
                    0xC0 if left > 0 => if let Some(f) = &mut file {
                        want = e[3] as usize; f.size = le64(e, 24);
                        let flags = if e[1] & 2 != 0 { CONTIGUOUS } else { 0 };
                        f.node = Node { first: le32(e, 20), flags: f.node.flags | flags, valid: if f.dir { f.size } else { le64(e, 8).min(f.size) }, ..f.node };
                        if f.size > self.clusters as u64 * self.spc * SEC { file = None; }
                    },
                    0xC1 if left > 0 => for i in 0..15 { if name.len() < want { name.push(le16(e, 2 + 2 * i)); } },
                    _ => if e[0] & 0x40 == 0 { left = 0; file = None; },
                }
                if left > 0 {
                    left -= 1;
                    if left == 0 { if let Some(f) = file.take() {
                        let a = utf8(name.drain(..));
                        if want > 0 && !a.is_empty() { each(Entry { name: &a, size: if f.dir { 0 } else { f.size }, ..f }); }
                    } }
                }
            }
        }
        true
    }
    pub fn label(&mut self) -> &[u8] { let r = self.root; self.list(r, |_| ()); &self.label }
}

// ---- for C (src/vol.c) ----
#[cfg(not(test))]
mod c {
    use super::*;
    use alloc::boxed::Box;
    use core::ffi::c_void;
    extern "C" { fn disk_read(d: i32, lba: u32, n: u32, b: *mut c_void) -> i32; fn disk_write(d: i32, lba: u32, n: u32, b: *const c_void) -> i32; }
    pub struct Drive(i32);
    impl Disk for Drive {
        fn read(&mut self, lba: u64, buf: &mut [u8]) -> bool {
            let (Ok(a), n) = (u32::try_from(lba), (buf.len() / 512) as u32) else { return false };
            a.checked_add(n).is_some() && unsafe { disk_read(self.0, a, n, buf.as_mut_ptr() as *mut c_void) == 0 }
        }
        fn write(&mut self, lba: u64, buf: &[u8]) -> bool {
            let (Ok(a), n) = (u32::try_from(lba), (buf.len() / 512) as u32) else { return false };
            a.checked_add(n).is_some() && unsafe { disk_write(self.0, a, n, buf.as_ptr() as *const c_void) == 0 }
        }
    }
    type Each = extern "C" fn(ctx: *mut c_void, name: *const u8, dir: i32, size: u64, time: u64, node: *const CNode);
    /// `struct vnode` in src/kernel.h
    #[repr(C)]
    #[derive(Clone, Copy)]
    pub struct CNode { first: u32, flags: u32, valid: u64, at: u32, n: u32 }
    impl From<CNode> for Node { fn from(n: CNode) -> Node { Node { first: n.first, flags: n.flags, valid: n.valid, at: n.at, n: n.n } } }
    impl From<Node> for CNode { fn from(n: Node) -> CNode { CNode { first: n.first, flags: n.flags, valid: n.valid, at: n.at, n: n.n } } }

    // Writing (fatwrite.rs). These return 0 or a Windows error code.
    use super::write::{Store, BAD_NAME};
    fn code(r: Result<(), u32>) -> u32 { r.err().unwrap_or(0) }
    /// 1: call it again, 0: the free room is known
    #[no_mangle]
    pub extern "C" fn fat_scan(v: &mut Vol<Drive>) -> i32 { v.scan() as i32 }
    #[no_mangle]
    pub extern "C" fn fat_writable(v: &Vol<Drive>) -> i32 { v.writable() as i32 }
    #[no_mangle]
    pub extern "C" fn fat_free(v: &Vol<Drive>) -> u64 { v.free_bytes() }
    #[no_mangle]
    pub extern "C" fn fat_max(v: &Vol<Drive>) -> u64 { v.max_size() }
    #[no_mangle]
    pub extern "C" fn fat_quiet(v: &mut Vol<Drive>) -> i32 { v.quiet() as i32 }
    unsafe fn text<'a>(s: *const u8) -> Result<&'a str, u32> { core::ffi::CStr::from_ptr(s as *const _).to_str().map_err(|_| BAD_NAME) }
    /// `above`: the folder that `dir` is in, NULL when `dir` is the root. `dir` may change.
    /// # Safety
    /// `name` is a C string.
    #[no_mangle]
    pub unsafe extern "C" fn fat_create(v: &mut Vol<Drive>, above: Option<&CNode>, dir: &mut CNode, name: *const u8, folder: i32, time: u64, out: &mut CNode) -> u32 {
        let mut d: Node = (*dir).into();
        let r = text(name).and_then(|n| v.create(above.map(|a| (*a).into()), &mut d, n, folder != 0, time)); *dir = d.into();
        code(r.map(|n| *out = n.into()))
    }
    #[no_mangle]
    pub extern "C" fn fat_remove(v: &mut Vol<Drive>, dir: &CNode, f: &CNode, folder: i32) -> u32 { code(v.remove((*dir).into(), (*f).into(), folder != 0)) }
    /// `from` and `to` can be the same folder (but not the same pointer).
    /// # Safety
    /// `name` is a C string.
    #[no_mangle]
    pub unsafe extern "C" fn fat_rename(v: &mut Vol<Drive>, from: &CNode, f: &mut CNode, above: Option<&CNode>, to: &mut CNode, name: *const u8) -> u32 {
        let (mut n, mut d): (Node, Node) = ((*f).into(), (*to).into());
        let r = text(name).and_then(|t| v.rename((*from).into(), &mut n, above.map(|a| (*a).into()), &mut d, t)); *f = n.into(); *to = d.into(); code(r)
    }
    /// New contents for a file: room for them (NULL: `err` says why not), then `fat_fill` from the start to the end, then `fat_finish` or `fat_abort`.
    #[no_mangle]
    pub extern "C" fn fat_store(v: &mut Vol<Drive>, size: u64, err: &mut u32) -> *mut Store {
        match v.store(size) { Ok(s) => Box::into_raw(Box::new(s)), Err(e) => { *err = e; core::ptr::null_mut() } }
    }
    /// # Safety
    /// `buf` is readable for `n` bytes.
    #[no_mangle]
    pub unsafe extern "C" fn fat_fill(v: &mut Vol<Drive>, s: &Store, pos: u64, buf: *const u8, n: u64) -> u32 { code(v.fill(s, pos, core::slice::from_raw_parts(buf, n as usize))) }
    /// # Safety
    /// `s` comes from `fat_store` and is not used again.
    #[no_mangle]
    pub unsafe extern "C" fn fat_finish(v: &mut Vol<Drive>, s: *mut Store, dir: &CNode, f: &mut CNode, time: u64) -> u32 {
        let mut n: Node = (*f).into(); let r = v.finish((*dir).into(), &mut n, *Box::from_raw(s), time); *f = n.into(); code(r)
    }
    /// `v`: NULL when the drive is gone.
    /// # Safety
    /// `s` comes from `fat_store` and is not used again.
    #[no_mangle]
    pub unsafe extern "C" fn fat_abort(v: Option<&mut Vol<Drive>>, s: *mut Store) { let s = *Box::from_raw(s); if let Some(v) = v { v.abort(s); } }

    /// NULL: no FAT or exFAT there. Closed with `fat_close`.
    #[no_mangle]
    pub extern "C" fn fat_open(disk: i32, base: u64, total: u64, root: &mut CNode) -> *mut Vol<Drive> {
        match Vol::open(Drive(disk), base, total) { Some(v) => { *root = v.root.into(); Box::into_raw(Box::new(v)) } None => core::ptr::null_mut() }
    }
    /// # Safety
    /// `v` comes from `fat_open` and is not used again.
    #[no_mangle]
    pub unsafe extern "C" fn fat_close(v: *mut Vol<Drive>) { drop(Box::from_raw(v)); }
    /// The stick's name, as a C string.
    /// # Safety
    /// `out` is writable for `max` bytes.
    #[no_mangle]
    pub unsafe extern "C" fn fat_label(v: &mut Vol<Drive>, out: *mut u8, max: usize) {
        let l = v.label(); let n = l.len().min(max - 1);
        core::ptr::copy_nonoverlapping(l.as_ptr(), out, n); *out.add(n) = 0;
    }
    #[no_mangle]
    pub extern "C" fn fat_list(v: &mut Vol<Drive>, dir: &CNode, ctx: *mut c_void, each: Each) -> i32 {
        v.list((*dir).into(), |e| {
            let mut name = [0u8; 256]; let n = e.name.len().min(255); name[..n].copy_from_slice(&e.name[..n]);
            each(ctx, name.as_ptr(), e.dir as i32, e.size, e.time, &e.node.into());
        }) as i32
    }
    /// 0, or -1 when it cannot be read
    /// # Safety
    /// `buf` is writable for `n` bytes.
    #[no_mangle]
    pub unsafe extern "C" fn fat_read(v: &mut Vol<Drive>, f: &CNode, pos: u64, buf: *mut u8, n: u64) -> i32 {
        if v.read((*f).into(), pos, core::slice::from_raw_parts_mut(buf, n as usize)) { 0 } else { -1 }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    struct Image(Vec<u8>);
    impl Disk for Image {
        fn read(&mut self, lba: u64, buf: &mut [u8]) -> bool {
            let at = lba as usize * 512; assert!(buf.len() % 512 == 0);
            match self.0.get(at..at + buf.len()) { Some(s) => { buf.copy_from_slice(s); true } None => false }
        }
        fn write(&mut self, lba: u64, buf: &[u8]) -> bool {
            let at = lba as usize * 512; assert!(buf.len() % 512 == 0 && !buf.is_empty());
            match self.0.get_mut(at..at + buf.len()) { Some(s) => { s.copy_from_slice(buf); true } None => false }
        }
    }
    fn walk(v: &mut Vol<Image>, dir: Node, path: &str, depth: u32, budget: &mut u64, out: &mut Vec<(String, u64, u64)>) {
        let mut kids = Vec::new();
        v.list(dir, |e| if kids.len() < 3000 { kids.push((String::from_utf8(e.name.to_vec()).unwrap(), e.dir, e.size, e.node)) });
        for (name, dir, size, node) in kids {
            assert!(!name.is_empty() && !name.contains(['/', '\\', ':']) && name != "." && name != "..");
            let p = format!("{path}/{name}");
            if dir { if depth < 6 && *budget > 0 { walk(v, node, &p, depth + 1, budget, out); } continue; }
            let n = size.min(*budget); *budget -= n;
            let (mut sum, mut b, mut at) = (0xcbf29ce484222325u64, vec![0u8; 70001], 0);           // (an odd size: reads begin and end anywhere)
            while at < n { let k = (n - at).min(70001) as usize; if !v.read(node, at, &mut b[..k]) { sum = 0; break; } for x in &b[..k] { sum = (sum ^ *x as u64).wrapping_mul(0x100000001b3); } at += k as u64; }
            out.push((p, size, sum));
        }
    }
    #[test] fn times() {
        assert_eq!(filetime(0, 0), 0);
        assert_eq!(filetime((46 << 9) | (12 << 5) | 29, (18 << 11) | (30 << 5) | 5), (20816 * 86400 + 18 * 3600 + 30 * 60 + 10 + 11644473600) * 10_000_000);
        assert_eq!(filetime((20 << 9) | (2 << 5) | 29, 0), (11016 * 86400 + 11644473600) * 10_000_000);       // 29 February 2000
    }
    #[test] fn names() {
        let n = |s: &str| String::from_utf8(utf8(s.encode_utf16())).unwrap();
        assert_eq!(n("Photo été.jpg"), "Photo été.jpg"); assert_eq!(n("e\u{301}\u{1F600}x. "), "é\u{1F600}x"); assert_eq!(n("и\u{306}е\u{308}q\u{301}"), "йёq\u{301}");
        assert_eq!(n(".."), ""); assert_eq!(n("a/b\\c:d"), "a_b_c_d"); assert_eq!(n("Фото с моря.JPG"), "Фото с моря.JPG");
        assert_eq!(n(&"ж".repeat(150)), "ж".repeat(100)); assert_eq!(utf8([0xD800, 0x41]), b"_A");
        let old = |b: &[u8]| String::from_utf8(utf8(old_letters(b))).unwrap();
        assert_eq!(old(b"\x94\x8E\x92\x8E    "), "ФОТО"); assert_eq!(old(b"CAF\x90"), "CAF_"); assert_eq!(old(b"WILLOWS    "), "WILLOWS");
        for c in "AEIOUYaeiouyГКгкИиУуANOanoGgCcSsЕеІі".chars() { for a in '\u{300}'..='\u{36F}' { let _ = composed(c, a); } }
    }
    /// FAT_IMAGES=a.img=a.txt,...: every image must hold exactly the files its list names, "path size fnv1a" (tools/dev/fatimages.sh)
    #[test] fn images() {
        for pair in std::env::var("FAT_IMAGES").unwrap_or_default().split(',').filter(|s| !s.is_empty()) {
            let (img, list) = pair.split_once('=').unwrap();
            let (data, mut want): (_, Vec<String>) = (std::fs::read(img).unwrap(), std::fs::read_to_string(list).unwrap().lines().map(String::from).collect());
            let part = (le32(&data, 454) as u64, le32(&data, 458) as u64);                          // the whole image, or its first partition
            let (base, total) = if Vol::open(Image(data.clone()), 0, data.len() as u64 / 512).is_some() { (0, data.len() as u64 / 512) } else { part };
            let mut v = Vol::open(Image(data.clone()), base, total).expect(img); let root = v.root;
            let (mut out, mut budget) = (Vec::new(), u64::MAX); walk(&mut v, root, "", 0, &mut budget, &mut out);
            let mut got: Vec<String> = out.iter().map(|(p, s, h)| format!("{p} {s} {h:x}")).collect(); got.sort(); want.sort();
            assert_eq!(got, want, "{img}");
            let label = String::from_utf8_lossy(v.label()).into_owned(); println!("{img}: {:?} \"{label}\", {} files", v.kind, got.len());
            // the same image damaged in many ways: no panic, no endless loop, no read outside (Image::read would refuse, sectors() checks)
            let mut r = 88172645463325252u64; let mut rnd = move || { r ^= r << 13; r ^= r >> 7; r ^= r << 17; r };
            let small = &data[..data.len().min(3 << 20)]; let used: Vec<usize> = small.chunks(512).enumerate().filter(|(_, s)| s.iter().any(|&x| x != 0)).map(|(i, _)| i).collect();
            for round in 0..150 {
                let mut d = small.to_vec();
                for _ in 0..1 + rnd() % 40 { let s = if round % 3 == 0 { base as usize } else { used[rnd() as usize % used.len()] }; let at = s * 512 + rnd() as usize % if s == base as usize { 120 } else { 512 }; d[at] = rnd() as u8; }
                if let Some(mut v) = Vol::open(Image(d), base, total) { let root = v.root; walk(&mut v, root, "", 0, &mut (8 << 20), &mut Vec::new());
                    // changing it: may be refused, must not panic or go on for ever
                    let mut r = v.root; let _ = v.create(None, &mut r, "new folder", true, 0); let _ = v.create(None, &mut r, "new file.txt", false, 0);
                    let mut all = Vec::new(); v.list(r, |e| all.push((e.dir, e.node))); let n = all.len().max(1);
                    for k in 0..6 { let Some(&(dir, mut f)) = all.get(rnd() as usize % n) else { break };
                        if k % 3 == 0 && !dir { if let Ok(s) = v.store(5000) { let _ = v.fill(&s, 0, &[7; 5000]); let _ = v.finish(r, &mut f, s, 0); } }
                        else if k % 3 == 1 { let mut to = r; let _ = v.rename(r, &mut f, None, &mut to, "another name.dat"); } else { let _ = v.remove(r, f, dir); } }
                    v.quiet(); }
            }
        }
    }
    /// Keeps every write, to see what would be there if the stick had been pulled out after any of them.
    struct Taped { now: Vec<u8>, tape: Vec<(usize, Vec<u8>)> }
    impl Disk for Taped {
        fn read(&mut self, lba: u64, buf: &mut [u8]) -> bool { let at = lba as usize * 512; match self.now.get(at..at + buf.len()) { Some(s) => { buf.copy_from_slice(s); true } None => false } }
        fn write(&mut self, lba: u64, buf: &[u8]) -> bool {
            let at = lba as usize * 512; assert!(buf.len() % 512 == 0 && !buf.is_empty());
            let Some(s) = self.now.get_mut(at..at + buf.len()) else { return false }; s.copy_from_slice(buf); self.tape.push((at, buf.to_vec())); true
        }
    }
    type Tree = std::collections::BTreeMap<String, Option<Vec<u8>>>;                                    // None: a folder
    /// Everything on the drive; no cluster may belong to two of them (but the two names of something that is being renamed).
    fn tree<D: Disk>(v: &mut Vol<D>, twice: bool) -> Tree {
        let (mut out, mut todo, mut owner) = (Tree::new(), vec![(String::new(), v.root)], std::collections::HashMap::new());
        while let Some((path, dir)) = todo.pop() {
            let mut kids = Vec::new(); assert!(v.list(dir, |e| kids.push((String::from_utf8(e.name.to_vec()).unwrap(), e.dir, e.size, e.node))), "{path}");
            for (name, folder, size, node) in kids {
                let p = format!("{path}/{name}"); let mut i = 0;
                while i * v.spc * SEC < if folder { 1 } else { size } { let c = v.nth(node, i).expect(&p); if let Some(o) = owner.insert(c, p.clone()) { assert!(twice, "{o} and {p} share cluster {c}"); } i += 1; }
                if folder { todo.push((p.clone(), node)); assert!(out.insert(p, None).is_none()); continue; }
                let mut b = vec![0; size as usize]; assert!(v.read(node, 0, &mut b), "{p}"); assert!(out.insert(p, Some(b)).is_none());
            }
        }
        out
    }
    fn place<D: Disk>(v: &mut Vol<D>, path: &str) -> (Option<Node>, Node, Node) {                      // the folder above, the folder, the thing itself
        let (mut above, mut dir, mut at) = (None, v.root, v.root); let root = v.root;
        for (i, part) in path.split('/').skip(1).enumerate() {
            if i > 0 { above = if i > 1 { Some(dir) } else { Some(root) }; dir = at; }
            let mut found = None; v.list(dir, |e| if e.name == part.as_bytes() { found = Some(e.node) }); at = found.unwrap_or(Node { first: 0, flags: 0, valid: 0, at: 0, n: 0 });
        }
        (above, dir, at)
    }
    /// WRITE_IMAGES=a.img,b.img: empty drives from mkfs. Files and folders are made, changed, renamed and deleted at random; the drive has to agree
    /// with a list kept beside it, at any point where the stick could be pulled out too. The results (a.img.out) are for fsck.
    #[test] fn writing() {
        for img in std::env::var("WRITE_IMAGES").unwrap_or_default().split(',').filter(|s| !s.is_empty()) {
            let data = std::fs::read(img).unwrap(); let total = data.len() as u64 / 512; let mut r = 0x2545F4914F6CDD1Du64 ^ total; let mut rnd = move |n: u64| { r ^= r << 13; r ^= r >> 7; r ^= r << 17; r % n };
            let mut v = Vol::open(Taped { now: data, tape: Vec::new() }, 0, total).expect(img); assert!(v.writable(), "{img}");
            while v.scan() {} let empty = v.free_bytes(); let most = (empty / 6).min(3 << 20);
            let mut want = Tree::new(); let (mut full, mut cuts) = (0, 0); let time = filetime(46 << 9 | 3 << 5 | 9, 12 << 11 | 30 << 5 | 7);
            const NAMES: [&str; 12] = ["a.txt", "README.TXT", "A long file name with spaces.dat", "Фото с моря.jpg", ".hidden", "no extension", "x.tar.gz", "LONGNAME1.TXT", "longname12345.text", "Ünïcödé", "b", "a file whose name is much longer than the others so that it needs many entries in the folder, 120 letters or so.html"];
            for step in 0..700u64 {
                let before = if step % 5 == 0 { v.disk.now.clone() } else { Vec::new() }; v.disk.tape.clear(); let was = want.clone(); let mut touched: Vec<String> = Vec::new(); let mut renamed = false;
                let dirs: Vec<String> = core::iter::once(String::new()).chain(want.iter().filter(|(_, c)| c.is_none()).map(|(p, _)| p.clone())).collect();
                let all: Vec<String> = want.keys().cloned().collect(); let dir = dirs[rnd(dirs.len() as u64) as usize].clone();
                let name = format!("{}{}", if rnd(3) == 0 { String::new() } else { format!("{} ", rnd(900)) }, NAMES[rnd(12) as usize]); let p = format!("{dir}/{name}");
                let clash = want.keys().any(|k| k.to_lowercase() == p.to_lowercase()); let what = rnd(10);
                let (above, mut d, _) = place(&mut v, &format!("{p}?"));
                match what {
                    0 if dir.matches('/').count() < 4 => match v.create(above, &mut d, &name, true, time) { Ok(_) => { assert!(!clash); want.insert(p.clone(), None); } Err(e) => { assert!(e == if clash { write::EXISTS } else { write::FULL }, "{p}: {e}"); full += !clash as u32; } },
                    1..=5 => {
                        let old = all.iter().filter(|k| want[*k].is_some()).nth(rnd(all.len() as u64 + 1) as usize).cloned(); let p = if what > 3 { old.unwrap_or(p) } else { p };    // a new one, or new contents for one that is there
                        let name = p.rsplit('/').next().unwrap(); let (above, mut d, mut f) = place(&mut v, &p); let there = want.get(&p).is_some();
                        if !there { match v.create(above, &mut d, name, false, time) { Ok(n) => { assert!(!clash); f = n; want.insert(p.clone(), Some(Vec::new())); } Err(e) => { assert!(e == if clash { write::EXISTS } else { write::FULL }, "{p}: {e}"); full += !clash as u32; continue; } } }
                        if want[&p].is_none() { continue; }
                        let size = match rnd(4) { 0 => rnd(600), 1 => 0, 2 => rnd(70000), _ => rnd(most) }; let b: Vec<u8> = (0..size).map(|i| (i * 7 + step * 31 + i / 251) as u8).collect();
                        touched.push(p.clone());
                        match v.store(size) { Ok(s) => {
                            let mut at = 0; while at < size { let k = (size - at).min(1 << (9 + rnd(9))); v.fill(&s, at, &b[at as usize..(at + k) as usize]).unwrap(); at += k; }
                            if rnd(12) == 0 { v.abort(s); } else { v.finish(d, &mut f, s, time).unwrap(); let (_, _, now) = place(&mut v, &p); assert_eq!(f, now); want.insert(p.clone(), Some(b)); } }
                            Err(e) => { assert_eq!(e, write::FULL); full += 1; } }
                    }
                    6 | 7 => if let Some(p) = all.get(rnd(all.len() as u64 + 1) as usize) {
                        let (_, d, f) = place(&mut v, p); let kids = want.keys().any(|k| k.starts_with(&format!("{p}/")));
                        match v.remove(d, f, want[p].is_none()) { Ok(()) => { assert!(!kids); want.remove(p); touched.push(p.clone()); } Err(e) => assert!(kids && e == write::NOT_EMPTY, "{e}") }
                    },
                    _ => if let Some(q) = all.get(rnd(all.len() as u64 + 1) as usize) {
                        if clash || p.starts_with(&format!("{q}/")) { continue; }
                        let (_, from, mut f) = place(&mut v, q); let (above, mut d, _) = place(&mut v, &p);
                        match v.rename(from, &mut f, above, &mut d, &name) { Ok(()) => {
                            renamed = true; let moved: Vec<_> = want.iter().filter(|(k, _)| *k == q || k.starts_with(&format!("{q}/"))).map(|(k, c)| (k.clone(), c.clone())).collect();
                            for (k, c) in moved { want.remove(&k); let n = format!("{p}{}", &k[q.len()..]); touched.push(k); touched.push(n.clone()); want.insert(n, c); } }
                            Err(e) => { assert_eq!(e, write::FULL); full += 1; } }
                    },
                }
                if rnd(4) == 0 { assert!(v.quiet()); }
                // pulled out somewhere on the way: what was not being changed is as it was, and what was is the old or the new one
                if step % 5 == 0 && !v.disk.tape.is_empty() { for near_end in [false, true, true] {       // (the last writes are the ones that matter most: tables and folders)
                    let n = v.disk.tape.len() as u64; let k = (if near_end { n - 1 - rnd(n.min(10)) } else { rnd(n) }) as usize; let mut cut = before.clone(); for (at, b) in &v.disk.tape[..k] { cut[*at..*at + b.len()].copy_from_slice(b); }
                    let mut c = Vol::open(Image(cut), 0, total).unwrap(); let got = tree(&mut c, renamed); cuts += 1;
                    for (p, old) in &was { if touched.contains(p) { continue; } assert!(got.get(p) == Some(old), "{img} step {step}, write {k}: {p} is damaged"); }
                    for (p, now) in &got { let ok = was.get(p) == Some(now) || want.get(p) == Some(now) || (!was.contains_key(p) && now.as_ref().is_none_or(|b| b.is_empty())); assert!(ok, "{img} step {step}, write {k}: {p} is neither old nor new"); }
                    if renamed { for p in want.keys().filter(|p| !was.contains_key(*p)) { assert!(got.contains_key(p) || touched.chunks(2).any(|t| t[1] == *p && got.contains_key(&t[0])), "{p} is lost"); } }
                } }
                if step % 50 == 49 { let now = v.disk.now.clone(); let mut c = Vol::open(Image(now), 0, total).unwrap(); assert!(tree(&mut c, false) == want, "{img} step {step}"); while c.scan() {} assert_eq!(c.free_bytes(), v.free_bytes()); }
            }
            assert!(v.quiet()); let n = want.len(); std::fs::write(format!("{img}.out"), &v.disk.now).unwrap();
            // and all of it away again: no cluster is lost (folders keep their length, so only the root's may be missing)
            while let Some((p, c)) = want.pop_last() { let (_, d, f) = place(&mut v, &p); v.remove(d, f, c.is_none()).unwrap(); }
            assert!(empty - v.free_bytes() <= 64 << 10, "{img}: {} bytes lost", empty - v.free_bytes()); assert!(tree(&mut v, false).is_empty()); assert!(v.quiet()); std::fs::write(format!("{img}.empty"), &v.disk.now).unwrap();
            println!("{img}: {:?}, {n} files and folders at the end, full {full} times, pulled out {cuts} times", v.kind);
        }
    }
    #[test] fn dates_and_short_names() {
        for (d, t) in [(46u16 << 9 | 12 << 5 | 29, 18u16 << 11 | 30 << 5 | 5), (20 << 9 | 2 << 5 | 29, 0), (1 << 5 | 1, 0), (47 << 9 | 1 << 5 | 1, 23 << 11 | 59 << 5 | 29), (20 << 9 | 3 << 5 | 1, 1)] { assert_eq!(write::dos_time(filetime(d, t)), (d, t)); }
        assert_eq!(write::dos_time(0), (0x21, 0)); assert_eq!(write::dos_time(u64::MAX), (0xFF9F, 0xBF7D));
    }
    #[test] fn nonsense() {
        assert!(Vol::open(Image(vec![0; 1 << 16]), 0, 128).is_none()); assert!(Vol::open(Image(vec![0xFF; 1 << 16]), 0, 128).is_none());
        assert!(Vol::open(Image(vec![]), u64::MAX, 128).is_none());
    }
}
