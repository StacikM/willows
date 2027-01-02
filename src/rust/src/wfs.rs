//! Reads the saved files of another copy of Willows, so that a stick with Willows on it is a drive in Files like any other (src/vol.c).
//! Only reading, never writing. The format is in src/fs.c ("The data area"): a header, then records in a row, each one a sector with a
//! file's whole path and its size, and the contents behind it.
//!
//! The stick may be damaged or made to do harm: records that do not add up end the list, and what was found before them can still be
//! opened. Paths are only accepted if every part of them is a plain name. The tests at the end run on the host (see TESTS.sh).
extern crate alloc;
use alloc::{collections::BTreeMap, string::String, vec, vec::Vec};

/// Whole 512-byte sectors, counted from the start of the drive.
pub trait Disk { fn read(&mut self, lba: u64, buf: &mut [u8]) -> bool; }

const DATA_LBA: u64 = 122880;
const SEC: usize = 512;
/// Sectors read at a time while looking for records: small files lie close together.
const PIECE: u64 = 128;
const MAX_ENTRIES: usize = 60000;
const MAX_PATH: usize = 256;
/// The kinds of records.
const FILE: u8 = 0;
const DIR: u8 = 1;
const TOMB: u8 = 2;
const FREE: u8 = 4;

struct Entry { parent: u32, dir: bool, name: String, size: u64, lba: u64, seq: u32 }

pub struct Vol<D> {
    disk: D,
    /// Format 2, which tools/mkdisk.sh writes (a stick nobody has started from yet): a record has exactly the room its data needs.
    exact: bool,
    /// Number 0 is the root folder.
    list: Vec<Entry>,
    /// Lower-case paths, as names that only differ in that are the same file.
    paths: BTreeMap<String, u32>,
    at: u64, end: u64,
    piece: Vec<u8>, piece_at: u64,
}

fn u32_at(b: &[u8], i: usize) -> u32 { u32::from_le_bytes(b[i..i + 4].try_into().unwrap()) }
fn u64_at(b: &[u8], i: usize) -> u64 { u64::from_le_bytes(b[i..i + 8].try_into().unwrap()) }
fn until_zero(b: &[u8]) -> &[u8] { &b[..b.iter().position(|&c| c == 0).unwrap_or(b.len())] }

/// A record's path: 127 bytes at its start, the rest from byte 256 on. None if it is not one that Willows would write.
fn path(h: &[u8]) -> Option<String> {
    let mut p = until_zero(&h[..127]).to_vec();
    if p.len() == 127 { p.extend_from_slice(until_zero(&h[256..])); }
    let s = String::from_utf8(p).ok()?;
    let plain = |n: &str| !n.is_empty() && n != "." && n != ".." && !n.chars().any(|c| (c as u32) < 32 || "\\:*?\"<>|".contains(c));
    (s.len() < MAX_PATH && s.split('/').all(plain)).then_some(s)
}
/// Not shown: Willows' own settings (among them the Wi-Fi password) are nobody's documents.
fn hidden(lower: &str) -> bool { ["system", "temp"].contains(&lower.split('/').next().unwrap_or("")) }

impl<D: Disk> Vol<D> {
    /// None: nothing is saved there, or not in a format known here. `scan` has to be called until it is done.
    pub fn open(mut disk: D, sectors: u64) -> Option<Self> {
        let mut h = [0u8; SEC];
        if sectors <= DATA_LBA || !disk.read(DATA_LBA, &mut h) || &h[..4] != b"WLFS" || !(2..=4).contains(&u32_at(&h, 4)) { return None; }
        let (used, exact) = (u32_at(&h, 12) as u64, u32_at(&h, 4) == 2);
        if used < 1 || used > sectors - DATA_LBA { return None; }
        let root = Entry { parent: 0, dir: true, name: String::new(), size: 0, lba: 0, seq: 0 };
        Some(Vol { disk, exact, list: vec![root], paths: BTreeMap::new(), at: DATA_LBA + 1, end: DATA_LBA + used, piece: Vec::new(), piece_at: 0 })
    }
    /// Looks at the next record; false when there are no more.
    pub fn scan(&mut self) -> bool {
        if self.at >= self.end { self.piece = Vec::new(); return false; }
        if self.step().is_none() { self.at = self.end; }
        true
    }
    fn step(&mut self) -> Option<()> {
        let have = (self.piece.len() / SEC) as u64;
        if self.at < self.piece_at || self.at >= self.piece_at + have {
            self.piece.resize((self.end - self.at).min(PIECE) as usize * SEC, 0);
            self.piece_at = self.at;
            if !self.disk.read(self.at, &mut self.piece) { self.piece.clear(); return None; }
        }
        let o = (self.at - self.piece_at) as usize * SEC;
        let h: [u8; SEC] = self.piece[o..o + SEC].try_into().unwrap();
        let (kind, size, mut room, seq) = (h[128], u64_at(&h, 136), u64_at(&h, 144), u32_at(&h, 152));
        let seq = if self.exact { room = 0; 0 } else { seq };
        if ![FILE, DIR, TOMB, FREE].contains(&kind) { return None; }
        if kind == FILE { room = room.max(size.div_ceil(SEC as u64)); }
        if room >= self.end - self.at { return None; }
        let lba = self.at + 1;
        self.at = lba + room;
        if kind == FILE || kind == DIR {
            if let Some(p) = path(&h) { self.add(&p, kind == DIR, size, lba, seq); }
        }
        Some(())
    }
    fn add(&mut self, p: &str, dir: bool, size: u64, lba: u64, seq: u32) -> Option<u32> {
        let key = p.to_ascii_lowercase();
        if hidden(&key) { return None; }
        if let Some(&i) = self.paths.get(&key) {
            let e = &mut self.list[i as usize];
            if dir != e.dir { return None; }
            if !dir && seq >= e.seq { (e.size, e.lba, e.seq) = (size, lba, seq); }       // (twice: the PC went off while the file moved; the newer one counts)
            return Some(i);
        }
        if self.list.len() >= MAX_ENTRIES { return None; }
        let (parent, name) = match p.rfind('/') { Some(k) => (self.add(&p[..k], true, 0, 0, 0)?, &p[k + 1..]), None => (0, p) };
        let i = self.list.len() as u32;
        self.list.push(Entry { parent, dir, name: name.into(), size: if dir { 0 } else { size }, lba, seq });
        self.paths.insert(key, i);
        Some(i)
    }
    /// What is in the folder numbered `dir`: name, folder or not, size, number.
    pub fn list(&self, dir: u32, mut each: impl FnMut(&str, bool, u64, u32)) {
        for (i, e) in self.list.iter().enumerate().skip(1) { if e.parent == dir { each(&e.name, e.dir, e.size, i as u32); } }
    }
    pub fn read(&mut self, file: u32, pos: u64, buf: &mut [u8]) -> bool {
        let Some(e) = self.list.get(file as usize) else { return false };
        if e.dir || pos.checked_add(buf.len() as u64).is_none_or(|end| end > e.size) { return false; }
        let (mut lba, mut off, mut rest) = (e.lba + pos / SEC as u64, (pos % SEC as u64) as usize, buf);
        while !rest.is_empty() {
            let k = if off == 0 && rest.len() >= SEC {
                let k = (rest.len() / SEC * SEC).min(4 << 20);
                if !self.disk.read(lba, &mut rest[..k]) { return false; }
                k
            } else {
                let mut one = [0u8; SEC];
                if !self.disk.read(lba, &mut one) { return false; }
                let k = rest.len().min(SEC - off);
                rest[..k].copy_from_slice(&one[off..off + k]);
                k
            };
            lba += ((off + k) / SEC) as u64;
            off = 0;
            rest = &mut rest[k..];
        }
        true
    }
}

// ---- for C (src/vol.c) ----
#[cfg(not(test))]
mod c {
    use super::*;
    use alloc::boxed::Box;
    use core::ffi::c_void;
    extern "C" { fn disk_read(d: i32, lba: u32, n: u32, b: *mut c_void) -> i32; }
    pub struct Drive(i32);
    impl Disk for Drive {
        fn read(&mut self, lba: u64, buf: &mut [u8]) -> bool {
            let (Ok(a), n) = (u32::try_from(lba), (buf.len() / SEC) as u32) else { return false };
            a.checked_add(n).is_some() && unsafe { disk_read(self.0, a, n, buf.as_mut_ptr() as *mut c_void) == 0 }
        }
    }
    /// `struct vnode` in src/kernel.h
    #[repr(C)]
    pub struct CNode { first: u32, flags: u32, valid: u64, at: u32, n: u32 }
    type Each = extern "C" fn(ctx: *mut c_void, name: *const u8, dir: i32, size: u64, time: u64, node: *const CNode);

    /// NULL: no saved files there. Closed with `wfs_close`.
    #[no_mangle]
    pub extern "C" fn wfs_open(disk: i32, sectors: u64) -> *mut Vol<Drive> { Vol::open(Drive(disk), sectors).map_or(core::ptr::null_mut(), |v| Box::into_raw(Box::new(v))) }
    /// # Safety
    /// `v` comes from `wfs_open` and is not used again.
    #[no_mangle]
    pub unsafe extern "C" fn wfs_close(v: *mut Vol<Drive>) { drop(Box::from_raw(v)); }
    /// Looks at one more record; 0 when there are no more.
    #[no_mangle]
    pub extern "C" fn wfs_scan(v: &mut Vol<Drive>) -> i32 { v.scan() as i32 }
    #[no_mangle]
    pub extern "C" fn wfs_list(v: &mut Vol<Drive>, dir: &CNode, ctx: *mut c_void, each: Each) -> i32 {
        v.list(dir.first, |name, dir, size, i| {
            let mut n = [0u8; MAX_PATH]; n[..name.len()].copy_from_slice(name.as_bytes());              // (a name is shorter than its path)
            each(ctx, n.as_ptr(), dir as i32, size, 0, &CNode { first: i, flags: 0, valid: size, at: 0, n: 0 });
        });
        1
    }
    /// 0, or -1 when it cannot be read
    /// # Safety
    /// `buf` is writable for `n` bytes.
    #[no_mangle]
    pub unsafe extern "C" fn wfs_read(v: &mut Vol<Drive>, f: &CNode, pos: u64, buf: *mut u8, n: u64) -> i32 {
        if v.read(f.first, pos, core::slice::from_raw_parts_mut(buf, n as usize)) { 0 } else { -1 }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    /// The drive from DATA_LBA on.
    #[derive(Clone)]
    struct Image(Vec<u8>);
    impl Disk for Image {
        fn read(&mut self, lba: u64, buf: &mut [u8]) -> bool {
            let at = (lba - DATA_LBA) as usize * SEC; assert!(buf.len() % SEC == 0);
            match self.0.get(at..at + buf.len()) { Some(s) => { buf.copy_from_slice(s); true } None => false }
        }
    }
    fn record(img: &mut Vec<u8>, p: &str, kind: u8, data: &[u8], spare: u64, seq: u32) {
        let (mut h, n) = (vec![0u8; SEC], p.len().min(127)); let room = data.len().div_ceil(SEC) as u64 + spare;
        h[..n].copy_from_slice(&p.as_bytes()[..n]); h[256..256 + p.len() - n].copy_from_slice(&p.as_bytes()[n..]);
        h[128] = kind; h[136..144].copy_from_slice(&(data.len() as u64).to_le_bytes()); h[144..152].copy_from_slice(&room.to_le_bytes()); h[152..156].copy_from_slice(&seq.to_le_bytes());
        img.extend(h); let end = img.len() + room as usize * SEC; img.extend(data); img.resize(end, 0);
    }
    fn bytes(n: usize) -> Vec<u8> { (0..n).map(|i| (i * 7 + i / 512) as u8).collect() }
    fn image() -> Vec<u8> {
        let mut i = vec![0u8; SEC]; let long = alloc::format!("Documents/{}.txt", "long name ".repeat(20));
        record(&mut i, "Documents", DIR, &[], 0, 1);
        record(&mut i, "Documents/old.txt", FILE, b"new", 3, 9);
        record(&mut i, "Documents/OLD.txt", FILE, b"older", 0, 4);
        record(&mut i, "", FREE, &[], 300, 5);
        record(&mut i, "Programs/Photo/big.exe", FILE, &bytes(300_001), 7, 6);
        record(&mut i, "Desktop/gone.lnk", TOMB, &[], 0, 7);
        record(&mut i, &long, FILE, b"x", 0, 8);
        record(&mut i, "System/wifi.cfg", FILE, b"secret", 0, 10);
        for bad in ["../up", "a//b", "/a", "C:/x", "a/./b", "a\\b"] { record(&mut i, bad, FILE, b"?", 0, 11); }
        record(&mut i, "empty.txt", FILE, &[], 0, 12);
        let used = (i.len() / SEC) as u32; i[..4].copy_from_slice(b"WLFS"); i[4..8].copy_from_slice(&4u32.to_le_bytes()); i[12..16].copy_from_slice(&used.to_le_bytes()); i
    }
    fn open(i: &[u8]) -> Option<Vol<Image>> {
        let mut v = Vol::open(Image(i.to_vec()), DATA_LBA + (i.len() / SEC) as u64)?; let mut n = 0;
        while v.scan() { n += 1; assert!(n <= i.len() / SEC); } Some(v)
    }
    fn walk(v: &Vol<Image>, dir: u32, at: &str, out: &mut Vec<(String, u64, u32)>) {
        let mut kids = Vec::new(); v.list(dir, |n, d, s, i| kids.push((alloc::format!("{at}{n}"), d, s, i)));
        for (p, d, s, i) in kids { assert!(p.len() < MAX_PATH); if d { walk(v, i, &alloc::format!("{p}/"), out) } else { out.push((p, s, i)) } }
    }
    #[test]
    fn files() {
        let mut v = open(&image()).unwrap(); let mut l = Vec::new(); walk(&v, 0, "", &mut l);
        let names: Vec<_> = l.iter().map(|e| (e.0.as_str(), e.1)).collect();
        assert_eq!(names.len(), 4, "{names:?}"); assert_eq!(names[0], ("Documents/old.txt", 3)); assert_eq!(names[1].0.len(), 214);
        assert_eq!(names[2], ("Programs/Photo/big.exe", 300_001)); assert_eq!(names[3], ("empty.txt", 0));
        let (big, all) = (l[2].2, bytes(300_001));
        for (pos, n) in [(0, 300_001), (0, 1), (511, 2), (512, 512), (1000, 70_000), (299_999, 2), (300_001, 0)] {
            let mut b = vec![0; n]; assert!(v.read(big, pos as u64, &mut b)); assert!(b == all[pos..pos + n], "{pos} {n}"); }
        assert!(!v.read(big, 300_000, &mut [0; 2])); assert!(!v.read(big, u64::MAX, &mut [0; 2])); assert!(!v.read(0, 0, &mut [0])); assert!(!v.read(999, 0, &mut [0]));
        let mut b = [0; 3]; assert!(v.read(l[0].2, 0, &mut b)); assert_eq!(&b, b"new");
    }
    #[test]
    fn damaged() {
        let good = image(); let heads: Vec<usize> = (0..good.len() / SEC).filter(|&s| s < 20 || s > good.len() / SEC - 30 || s % 97 == 0).collect(); let mut r = 1u32;
        for _ in 0..3000 {
            let mut i = good.clone();
            for _ in 0..3 { r ^= r << 13; r ^= r >> 17; r ^= r << 5; let o = heads[r as usize % heads.len()] * SEC + [(r >> 8) as usize % 160, 136 + (r >> 8) as usize % 20][(r >> 30) as usize & 1]; i[o] = (r >> 16) as u8; }
            if let Some(mut v) = open(&i) { let mut l = Vec::new(); walk(&v, 0, "", &mut l); for (_, s, n) in l { let mut b = vec![0; s.min(70_000) as usize]; v.read(n, 0, &mut b); } }
        }
        for cut in [0, 512, 1024, 5000 / 512 * 512] { open(&good[..cut]); }
    }
    /// WFS_REAL=disk.img=folder: a disk that Willows itself wrote, next to what tools/dev/datafs.py found on it.
    #[test]
    fn real() {
        let (Some(img), Some(want)) = (option(0), option(1)) else { return };
        struct F(std::fs::File);
        impl Disk for F { fn read(&mut self, lba: u64, b: &mut [u8]) -> bool { use std::os::unix::fs::FileExt; self.0.read_exact_at(b, lba * 512).is_ok() } }
        let f = std::fs::File::open(img).unwrap(); let n = f.metadata().unwrap().len() / 512;
        let mut v = Vol::open(F(f), n).unwrap(); while v.scan() {} let (mut todo, mut files) = (vec![(0u32, String::new())], 0);
        while let Some((d, at)) = todo.pop() {
            let mut kids = Vec::new(); v.list(d, |n, d, s, i| kids.push((alloc::format!("{at}/{n}"), d, s, i)));
            for (p, d, s, i) in kids { if d { todo.push((i, p)); } else { let mut b = vec![0; s as usize]; assert!(v.read(i, 0, &mut b)); assert!(b == std::fs::read(alloc::format!("{want}{p}")).unwrap(), "{p}"); files += 1; } } }
        assert!(files > 0); println!("{files} files are the same");
    }
    fn option(k: usize) -> Option<String> { std::env::var("WFS_REAL").ok()?.split('=').nth(k).map(Into::into) }
}
