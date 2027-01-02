//! Writes FAT12, FAT16, FAT32 and exFAT drives (the other half of fat.rs).
//!
//! A stick can be pulled out at any moment, and there is no journal. So everything happens in an order that leaves all other files whole and
//! the file itself either as it was or as it should be: new contents go into free clusters, then the table says how they are linked, then
//! the file's entry points at them, and only then are the old clusters free. Writes reach the stick in the order they are made (usb.c).
//! What can be left behind by a stick pulled out too early is clusters that belong to nobody: room, not files.
//!
//! A drive that is unusual in any way that matters (a second table that is not a copy, more sectors than the stick has) is only read.
use super::*;

/// Error codes as Windows programs know them.
pub const DENIED: u32 = 5;
pub const PROTECTED: u32 = 19;
pub const EXISTS: u32 = 80;
pub const FULL: u32 = 112;
pub const BAD_NAME: u32 = 123;
pub const NOT_EMPTY: u32 = 145;
pub const TOO_LARGE: u32 = 223;
pub const IO: u32 = 1117;
type Res<T> = Result<T, u32>;

/// What only writing needs to know; `Vol` has one.
#[derive(Default)]
pub struct Writer {
    /// it may be written; a write failed, so nothing more is
    pub able: bool, broken: bool,
    fats: u64, info: u64,
    /// one bit for every cluster, as in exFAT's bitmap: taken. Filled by `scan`, `at`: the next table entry it looks at
    used: Vec<u8>, at: u32, pub free: u32, hint: u32,
    bitmap: Option<Node>, upcase: Vec<u16>,
    /// the piece of the table in memory is newer than the one on the drive
    dirty_table: bool,
    /// something changed since `quiet`; we said on the drive that it is being written to
    busy: bool, marked: bool,
}

/// Room for a file's new contents: pieces of clusters that follow each other.
pub struct Store { runs: Vec<(u32, u32)>, size: u64 }

/// A FILETIME -> DOS date and time; 1980 to 2107 is all there is.
pub fn dos_time(t: u64) -> (u16, u16) {
    let secs = t / 10_000_000; let (days, s) = ((secs / 86400) as i64, (secs % 86400) as u32);
    let z = days + 584694; let era = z / 146097; let doe = z % 146097;                            // days since 1 March of the year 0
    let yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365; let doy = doe - (365 * yoe + yoe / 4 - yoe / 100); let mp = (5 * doy + 2) / 153;
    let (d, m) = (doy - (153 * mp + 2) / 5 + 1, if mp < 10 { mp + 3 } else { mp - 9 }); let y = yoe + era * 400 + (m <= 2) as i64;
    if y < 1980 { return (0x21, 0); }
    if y > 2107 { return (0xFF9F, 0xBF7D); }
    (((y - 1980) << 9 | m << 5 | d) as u16, ((s / 3600) << 11 | (s / 60 % 60) << 5 | s % 60 / 2) as u16)
}
fn put16(b: &mut [u8], at: usize, v: u16) { b[at..at + 2].copy_from_slice(&v.to_le_bytes()); }
fn put32(b: &mut [u8], at: usize, v: u32) { b[at..at + 4].copy_from_slice(&v.to_le_bytes()); }
fn put64(b: &mut [u8], at: usize, v: u64) { b[at..at + 8].copy_from_slice(&v.to_le_bytes()); }
fn same_name(a: &str, b: &[u8]) -> bool {
    core::str::from_utf8(b).is_ok_and(|b| a.chars().flat_map(char::to_lowercase).eq(b.chars().flat_map(char::to_lowercase)))
}
fn set_sum(e: &[u8]) -> u16 { e.iter().enumerate().filter(|(i, _)| *i != 2 && *i != 3).fold(0u16, |s, (_, &b)| s.rotate_right(1).wrapping_add(b as u16)) }

/// A name as 8.3 (11 letters), and whether that says all of it.
fn short_form(name: &str) -> ([u8; 11], bool) {
    let mut out = [b' '; 11]; let mut exact = true;
    let (stem, ext) = match name.rfind('.') { Some(i) if i > 0 => (&name[..i], &name[i + 1..]), _ => (name, "") };
    for (part, range) in [(stem, 0..8), (ext, 8..11)] {
        let mut at = range.start;
        for c in part.chars() {
            let u = c.to_ascii_uppercase();
            if c == ' ' || c == '.' { exact = false; continue; }
            if at == range.end { exact = false; break; }
            let ok = u.is_ascii_alphanumeric() || "$%'-_@~`!(){}^#&".contains(u);
            exact &= ok && u == c; out[at] = if ok { u as u8 } else { b'_' }; at += 1;
        }
    }
    if out[0] == b' ' { out[0] = b'_'; exact = false; }
    if name.ends_with('.') { exact = false; }
    (out, exact)
}

impl<D: Disk> Vol<D> {
    /// Called by `open`: can this drive be written at all? `b` is its first sector.
    pub(super) fn prepare(&mut self, b: &[u8]) {
        let mut w = Writer { fats: b[16] as u64, hint: 0, ..Default::default() };
        if self.kind == Kind::ExFat {
            w.fats = 1; w.able = b[110] == 1 && self.clusters < 1 << 27 && le64(b, 72) <= self.total;
            let (mut e, mut at, mut table) = ([0u8; 32], 0, None);
            while w.able && at < DIR_MAX && self.nth(self.root, at / (self.spc * SEC)).is_some() && self.read(self.root, at, &mut e) && e[0] != 0 {
                let (first, size) = (le32(&e, 20), le64(&e, 24)); at += 32;
                if e[0] == 0x81 && e[1] & 1 == 0 { w.bitmap = Some(Node { first, valid: size, ..self.root }); }
                if e[0] == 0x82 { table = Some((Node { first, valid: size, ..self.root }, size)); }
            }
            if let Some((n, size)) = table { if size <= 1 << 17 {
                let mut raw = vec![0u8; size as usize];
                if self.read(n, 0, &mut raw) {
                    let mut it = raw.chunks_exact(2).map(|c| le16(c, 0));                          // 0xFFFF, n: the next n letters are their own capitals
                    while let Some(c) = it.next() {
                        if c != 0xFFFF || w.upcase.len() == 0xFFFF { w.upcase.push(c); continue; }
                        let n = it.next().unwrap_or(0) as usize;
                        for _ in 0..n.min(0x10000 - w.upcase.len()) { w.upcase.push(w.upcase.len() as u16); }
                    }
                }
            } }
            w.able &= w.upcase.len() >= 128 && w.bitmap.is_some_and(|m| m.valid == (self.clusters as u64).div_ceil(8));
        } else {
            let all = match le16(b, 19) { 0 => le32(b, 32) as u64, n => n as u64 };
            w.able = all <= self.total && self.clusters < 1 << 28 && (self.kind != Kind::Fat32 || b[40] & 0x80 == 0 && le16(b, 42) == 0);
            if self.kind == Kind::Fat32 { w.info = match le16(b, 48) as u64 { 0 | 0xFFFF => 0, n if n < self.table => n, _ => 0 }; }
        }
        self.w = w;
    }
    pub fn writable(&self) -> bool { self.w.able && !self.w.broken }
    /// The largest file there can be on it.
    pub fn max_size(&self) -> u64 { if self.kind == Kind::ExFat { u64::MAX >> 1 } else { 0xFFFF_FFFF } }
    pub fn free_bytes(&self) -> u64 { self.w.free as u64 * self.spc * SEC }

    /// Finds the free clusters, a piece at a time: that is megabytes of table on a big stick. False: that was all.
    pub fn scan(&mut self) -> bool {
        if !self.writable() || self.w.at >= self.clusters { return false; }
        if self.w.used.is_empty() { self.w.used = vec![0; (self.clusters as usize / 8 + 1).next_multiple_of(SEC as usize)]; }
        let from = self.w.at; let mut buf = vec![0u8; 65536]; let ok;
        if let Some(map) = self.w.bitmap {
            let at = from as usize / 8; let n = (map.valid as usize - at).min(buf.len());
            ok = self.read(map, at as u64, &mut buf[..n]); self.w.used[at..at + n].copy_from_slice(&buf[..n]); self.w.at = from + 8 * n as u32;
        } else if self.kind == Kind::Fat12 {
            ok = (0..self.clusters).all(|i| { let v = self.entry(i + 2); if v != Some(0) { self.w.used[i as usize / 8] |= 1 << (i % 8); } v.is_some() });
            self.w.at = self.clusters;
        } else {
            let size = if self.kind == Kind::Fat16 { 2 } else { 4 };
            let sector = (from as u64 + 2) * size / SEC; let n = ((self.table_len - sector) * SEC).min(buf.len() as u64) as usize;
            ok = self.sectors(self.table + sector, &mut buf[..n]);
            let end = ((sector * SEC + n as u64) / size - 2).min(self.clusters as u64) as u32;
            for i in from..end {
                let at = ((i as u64 + 2) * size - sector * SEC) as usize;
                if if size == 2 { le16(&buf, at) != 0 } else { le32(&buf, at) & 0x0FFF_FFFF != 0 } { self.w.used[i as usize / 8] |= 1 << (i % 8); }
            }
            self.w.at = end;
        }
        if !ok { self.w.broken = true; return false; }
        if self.w.at < self.clusters { return true; }
        self.w.free = (0..self.clusters).filter(|&i| !self.taken(i)).count() as u32;
        false
    }
    fn taken(&self, i: u32) -> bool { self.w.used[i as usize / 8] >> (i % 8) & 1 != 0 }
    fn take(&mut self, i: u32, on: bool) {
        if self.taken(i) == on { return; }
        self.w.used[i as usize / 8] ^= 1 << (i % 8);
        if on { self.w.free -= 1; } else { self.w.free += 1; }
    }
    fn put_sectors(&mut self, at: u64, buf: &[u8]) -> Res<()> {
        let inside = at.checked_add(buf.len() as u64 / SEC).is_some_and(|e| e <= self.total);
        if self.w.broken || !inside || !self.disk.write(self.base + at, buf) { self.w.broken = true; return Err(IO); }
        Ok(())
    }
    /// First in everything that changes the drive.
    fn begin(&mut self) -> Res<()> {
        if !self.w.able { return Err(PROTECTED); }
        while self.scan() {}
        if self.w.broken { return Err(IO); }
        if !self.w.busy { self.w.marked = self.mark(true)?; self.w.busy = true; }
        Ok(())
    }
    /// "Being written to": Windows then offers to check the drive. True if it did not say so already, from another time.
    fn mark(&mut self, on: bool) -> Res<bool> {
        let bit = match self.kind {
            Kind::ExFat => {
                let mut b = [0u8; 512]; if !self.sectors(0, &mut b) { return Err(IO); }
                if (b[106] & 2 != 0) == on { return Ok(false); }
                b[106] ^= 2; if !on { b[112] = ((self.clusters - self.w.free) as u64 * 100 / self.clusters as u64) as u8; }
                self.put_sectors(0, &b)?; return Ok(true);
            }
            Kind::Fat32 => 0x0800_0000, Kind::Fat16 => 0x8000, Kind::Fat12 => return Ok(true),
        };
        let v = self.entry(1).ok_or(IO)?;
        if (v & bit == 0) == on { return Ok(false); }
        self.set(1, v ^ bit)?; self.flush()?; Ok(true)
    }
    /// Nothing more to write for now: the drive is whole.
    pub fn quiet(&mut self) -> bool {
        if !self.w.busy || self.w.broken { return !self.w.broken; }
        let mut b = [0u8; 512];
        if self.w.info != 0 && self.sectors(self.w.info, &mut b) && le32(&b, 0) == 0x4161_5252 && le32(&b, 484) == 0x6141_7272 {
            put32(&mut b, 488, self.w.free); put32(&mut b, 492, self.w.hint.min(self.clusters - 1) + 2);
            if self.put_sectors(self.w.info, &b).is_err() { return false; }
        }
        self.w.busy = false; !core::mem::take(&mut self.w.marked) || self.mark(false).is_ok()
    }

    // ---- the table ----
    fn set(&mut self, c: u32, v: u32) -> Res<()> {
        let i = c as u64; self.last = (0, 0, 0);
        let (at, n) = match self.kind { Kind::Fat12 => (i + i / 2, 2), Kind::Fat16 => (i * 2, 2), _ => (i * 4, 4) };
        let mut old = 0u32;
        for k in 0..n { old |= (self.table_byte(at + k).ok_or(IO)? as u32) << (8 * k); }
        let new = match self.kind {
            Kind::Fat12 if c & 1 != 0 => old & 0xF | (v & 0xFFF) << 4, Kind::Fat12 => old & 0xF000 | v & 0xFFF,
            Kind::Fat32 => old & 0xF000_0000 | v & 0x0FFF_FFFF, _ => v };
        for k in 0..n {
            self.table_byte(at + k).ok_or(IO)?;                                                    // (the piece with this byte is in memory now)
            self.cache[(at + k - self.cached * SEC) as usize] = (new >> (8 * k)) as u8; self.w.dirty_table = true;
        }
        Ok(())
    }
    /// The piece of the table in memory, into every copy of the table.
    pub(super) fn flush(&mut self) -> Res<()> {
        if !self.w.dirty_table { return Ok(()); }
        self.w.dirty_table = false;
        let c = core::mem::take(&mut self.cache); let n = (TABLE.min(self.table_len - self.cached) * SEC) as usize;
        let r = (0..self.w.fats).try_for_each(|k| self.put_sectors(self.table + k * self.table_len + self.cached, &c[..n]));
        self.cache = c; r
    }
    /// `n` clusters, in one piece if there is one. They are only taken in memory until `link`.
    fn alloc(&mut self, n: u32) -> Res<Vec<(u32, u32)>> {
        if n > self.w.free { return Err(FULL); }
        let mut runs: Vec<(u32, u32)> = Vec::new(); if n == 0 { return Ok(runs); }
        let all = self.clusters; let hint = if self.w.hint < all { self.w.hint } else { 0 };
        'find: for whole in [true, false] {                                                       // first one piece, else what there is
            let mut left = n;
            for (mut i, end) in [(hint, all), (0, if whole { all } else { hint })] {
                while i < end {
                    if i % 8 == 0 && self.w.used[i as usize / 8] == 0xFF { i += 8; continue; }
                    if self.taken(i) { i += 1; continue; }
                    let from = i; while i < end && i - from < left && !self.taken(i) { i += 1; }
                    if whole { if i - from == n { runs.push((from + 2, n)); break 'find; } continue; }
                    runs.push((from + 2, i - from)); left -= i - from;
                    if left == 0 { break 'find; }
                }
            }
        }
        for &(c, n) in &runs { for k in 0..n { self.take(c - 2 + k, true); } }
        if let Some(&(c, n)) = runs.last() { self.w.hint = c - 2 + n; }
        Ok(runs)
    }
    fn give_back(&mut self, runs: &[(u32, u32)]) { for &(c, n) in runs { for k in 0..n { self.take(c - 2 + k, false); } } }
    /// exFAT's bitmap on the drive, where it has these clusters
    fn put_bitmap(&mut self, runs: &[(u32, u32)]) -> Res<()> {
        let Some(map) = self.w.bitmap else { return Ok(()) };
        for &(c, n) in runs {
            let (a, b) = ((c as usize - 2) / 8 / 512 * 512, ((c + n - 3) as usize / 8 + 1).next_multiple_of(512));
            let used = core::mem::take(&mut self.w.used); let r = self.put(map, a as u64, &used[a..b]); self.w.used = used; r?;
        }
        Ok(())
    }
    /// The table for new clusters, on the drive. The node that stands for them.
    fn link(&mut self, runs: &[(u32, u32)], valid: u64) -> Res<Node> {
        let whole = self.kind == Kind::ExFat && runs.len() == 1;
        if !whole {
            for (i, &(c, n)) in runs.iter().enumerate() {
                for k in 0..n { self.set(c + k, if k + 1 < n { c + k + 1 } else { runs.get(i + 1).map_or(u32::MAX, |r| r.0) })?; }
            }
        }
        self.flush()?; self.put_bitmap(runs)?;
        Ok(Node { first: runs.first().map_or(0, |r| r.0), flags: if whole { CONTIGUOUS } else { 0 }, valid, at: 0, n: 0 })
    }
    /// The clusters of a file that is gone are free. Only once nothing on the drive points at them any more.
    fn release(&mut self, first: u32, whole: bool, size: u64) -> Res<()> {
        if !self.good(first) { return Ok(()); }
        let mut runs: Vec<(u32, u32)> = Vec::new();
        if whole {
            let n = size.div_ceil(self.spc * SEC).min((self.clusters - (first - 2)) as u64) as u32; if n > 0 { runs.push((first, n)); }
        } else {
            let (mut c, mut left) = (Some(first), self.clusters);
            while let Some(x) = c { if left == 0 { break; } left -= 1;
                match runs.last_mut() { Some(r) if r.0 + r.1 == x => r.1 += 1, _ => runs.push((x, 1)) }
                c = self.next(x); }
            if self.kind != Kind::ExFat { for &(c, n) in &runs { for k in 0..n { self.set(c + k, 0)?; } } self.flush()?; }
        }
        self.last = (0, 0, 0); self.give_back(&runs); self.put_bitmap(&runs)
    }

    // ---- contents ----
    /// Whole sectors into a file or folder that has the room.
    fn put(&mut self, n: Node, mut pos: u64, mut buf: &[u8]) -> Res<()> {
        let size = self.spc * SEC;
        while !buf.is_empty() {
            let (room, start) = if n.flags & FIXED_ROOT != 0 { ((self.fixed.1 * SEC).saturating_sub(pos), self.fixed.0 + pos / SEC) }
                                else { let c = self.nth(n, pos / size).ok_or(IO)?; (size - pos % size, self.data + (c as u64 - 2) * self.spc + pos % size / SEC) };
            let k = room.min(buf.len() as u64) as usize; if k == 0 { return Err(IO); }
            self.put_sectors(start, &buf[..k])?; pos += k as u64; buf = &buf[k..];
        }
        Ok(())
    }
    /// A few bytes of a folder, in one go where they lie together.
    fn patch(&mut self, dir: Node, at: u64, b: &[u8]) -> Res<()> {
        let (from, to) = (at / SEC * SEC, (at + b.len() as u64).next_multiple_of(SEC)); let mut s = vec![0u8; (to - from) as usize];
        if !self.read(Node { valid: u64::MAX, ..dir }, from, &mut s) { return Err(IO); }
        let o = (at - from) as usize; s[o..o + b.len()].copy_from_slice(b); self.put(dir, from, &s)
    }
    /// Entries of a folder that may lie in two sectors: one after the other, so that the part that makes it a file comes last (or goes first).
    /// That is the last entry on FAT, the first one on exFAT; without it the others mean nothing.
    fn patch_set(&mut self, dir: Node, at: u64, b: &[u8], appear: bool) -> Res<()> {
        let first = ((SEC - at % SEC) as usize).min(b.len()); let mut parts = vec![(0, first)]; let mut o = first;
        while o < b.len() { let n = (b.len() - o).min(SEC as usize); parts.push((o, n)); o += n; }
        if (self.kind == Kind::ExFat) == appear { parts.reverse(); }
        parts.into_iter().try_for_each(|(o, n)| self.patch(dir, at + o as u64, &b[o..o + n]))
    }
    /// Room for a file of `size` bytes.
    pub fn store(&mut self, size: u64) -> Res<Store> {
        self.begin()?; if size > self.max_size() { return Err(TOO_LARGE); }
        let n = u32::try_from(size.div_ceil(self.spc * SEC)).map_err(|_| FULL)?;
        Ok(Store { runs: self.alloc(n)?, size })
    }
    /// Some of its contents. `pos` is the start of a sector, and only the last piece ends within one.
    pub fn fill(&mut self, s: &Store, mut pos: u64, mut b: &[u8]) -> Res<()> {
        let (size, mut start) = (self.spc * SEC, 0u64);
        for &(c, n) in &s.runs {
            let len = n as u64 * size;
            while !b.is_empty() && pos < start + len {
                let sector = self.data + (c as u64 - 2) * self.spc + (pos - start) / SEC; let k = (start + len - pos).min(b.len() as u64) as usize;
                if k >= SEC as usize { let k = k / 512 * 512; self.put_sectors(sector, &b[..k])?; pos += k as u64; b = &b[k..]; }
                else { let mut one = [0u8; 512]; one[..k].copy_from_slice(&b[..k]); self.put_sectors(sector, &one)?; b = &[]; }
            }
            start += len;
        }
        if b.is_empty() { Ok(()) } else { Err(IO) }
    }
    pub fn abort(&mut self, s: Store) { self.give_back(&s.runs); }
    /// The new contents are the file's contents now.
    pub fn finish(&mut self, dir: Node, node: &mut Node, s: Store, time: u64) -> Res<()> {
        let mut e = match self.entries(dir, *node) { Ok(e) => e, Err(x) => { self.abort(s); return Err(x); } };
        let new = self.link(&s.runs, s.size)?; let (d, t) = dos_time(time); let last = e.len() - 32;
        let old = self.what(&e);
        if self.kind == Kind::ExFat {
            let attr = le16(&e, 4) | 0x20; put16(&mut e, 4, attr); put32(&mut e, 12, (d as u32) << 16 | t as u32); e[21] = 0; e[23] = 0;
            e[33] = e[33] & !3 | if new.flags & CONTIGUOUS != 0 { 3 } else { 1 };
            put64(&mut e, 40, s.size); put32(&mut e, 52, new.first); put64(&mut e, 56, s.size);
            let sum = set_sum(&e); put16(&mut e, 2, sum); self.patch(dir, node.at as u64 * 32, &e[..64])?;
        } else {
            let l = &mut e[last..]; l[11] |= 0x20; put16(l, 18, d); put16(l, 22, t); put16(l, 24, d);
            if self.kind == Kind::Fat32 { put16(l, 20, (new.first >> 16) as u16); } put16(l, 26, new.first as u16); put32(l, 28, s.size as u32);
            let l = e[last..].to_vec(); self.patch(dir, node.at as u64 * 32 + last as u64, &l)?;
        }
        *node = Node { at: node.at, n: node.n, flags: new.flags | node.flags & READ_ONLY, ..new };
        self.release(old.0, old.1, old.2)
    }

    // ---- folders ----
    /// The entries of a file, if they are still what they were when the folder was read.
    fn entries(&mut self, dir: Node, f: Node) -> Res<Vec<u8>> {
        if f.n == 0 || f.n > 21 { return Err(IO); }
        let mut e = vec![0u8; f.n as usize * 32]; if !self.read(Node { valid: u64::MAX, ..dir }, f.at as u64 * 32, &mut e) { return Err(IO); }
        let ok = if self.kind == Kind::ExFat { f.n >= 3 && e[0] == 0x85 && e[1] as u32 + 1 == f.n && e[32] == 0xC0 }
                 else { let l = &e[e.len() - 32..]; l[0] != 0 && l[0] != 0xE5 && l[11] & 0x3F != 0x0F && l[11] & 8 == 0 };
        if ok && self.what(&e).0 == f.first { Ok(e) } else { Err(IO) }
    }
    /// Entries -> first cluster, no table, size
    fn what(&self, e: &[u8]) -> (u32, bool, u64) {
        if self.kind == Kind::ExFat { return (le32(e, 52), e[33] & 2 != 0, le64(e, 56)); }
        let l = &e[e.len() - 32..]; let hi = if self.kind == Kind::Fat32 { le16(l, 20) as u32 } else { 0 };
        (hi << 16 | le16(l, 26) as u32, false, le32(l, 28) as u64)
    }
    /// How many bytes the folder has room for.
    fn dir_len(&mut self, dir: Node) -> u64 {
        if dir.flags & (FIXED_ROOT | CONTIGUOUS) != 0 { return dir.valid; }
        let mut n = 0; while n * self.spc * SEC < DIR_MAX && self.nth(dir, n).is_some() { n += 1; }
        n * self.spc * SEC
    }
    /// Calls `each` with every entry's number and its 32 bytes, until it says false; after the end too, up to where the folder's room ends.
    fn raw(&mut self, dir: Node, mut each: impl FnMut(u32, &[u8]) -> bool) -> Res<u64> {
        let len = self.dir_len(dir); let mut b = vec![0u8; 4096]; let mut at = 0;
        while at < len {
            let n = (len - at).min(4096) as usize;
            if !self.read(Node { valid: u64::MAX, ..dir }, at, &mut b[..n]) { return Err(IO); }
            for (i, e) in b[..n].chunks_exact(32).enumerate() { if !each((at / 32) as u32 + i as u32, e) { return Ok(len); } }
            at += n as u64;
        }
        Ok(len)
    }
    /// One more piece for a folder that is full. Its size is in the folder above it (exFAT).
    fn grow(&mut self, above: Option<Node>, dir: &mut Node, len: u64, need: u64) -> Res<u64> {
        if dir.flags & FIXED_ROOT != 0 || len + need > if self.kind == Kind::ExFat { DIR_MAX } else { 2 << 20 } { return Err(FULL); }
        let size = self.spc * SEC; let runs = self.alloc(need.div_ceil(size) as u32)?; let more = runs.iter().map(|r| r.1 as u64).sum::<u64>() * size;
        let zero = vec![0u8; size as usize];
        for &(c, n) in &runs { for k in 0..n { self.put_sectors(self.data + ((c + k) as u64 - 2) * self.spc, &zero)?; } }
        for (i, &(c, n)) in runs.iter().enumerate() { for k in 0..n { self.set(c + k, if k + 1 < n { c + k + 1 } else { runs.get(i + 1).map_or(u32::MAX, |r| r.0) })?; } }
        self.flush()?; self.put_bitmap(&runs)?;
        let old = len / size;
        if dir.flags & CONTIGUOUS != 0 { for k in 0..old as u32 { self.set(dir.first + k, if k as u64 + 1 < old { dir.first + k + 1 } else { runs[0].0 })?; } }
        else { let last = self.nth(*dir, old.checked_sub(1).ok_or(IO)?).ok_or(IO)?; self.set(last, runs[0].0)?; }
        self.flush()?;
        if self.kind == Kind::ExFat && dir.first != self.root.first {
            let above = above.ok_or(IO)?; let mut e = self.entries(above, *dir)?;
            e[33] = e[33] & !3 | 1; put64(&mut e, 40, len + more); put64(&mut e, 56, len + more);
            let sum = set_sum(&e); put16(&mut e, 2, sum); self.patch(above, dir.at as u64 * 32, &e[..64])?;
            dir.flags &= !CONTIGUOUS; dir.valid = len + more;
        }
        Ok(len + more)
    }
    fn upper(&self, c: u16) -> u16 { self.w.upcase.get(c as usize).copied().unwrap_or(c) }
    /// A new entry in a folder: `body` is an entry (FAT) or the first two (exFAT) with everything but the name.
    fn insert(&mut self, above: Option<Node>, dir: &mut Node, name: &str, body: &[u8]) -> Res<Node> {
        let wide: Vec<u16> = name.encode_utf16().collect();
        if wide.is_empty() || wide.len() > 255 || name.ends_with([' ', '.']) || name.chars().any(|c| c < ' ' || "/\\:*?\"<>|\x7F".contains(c)) { return Err(BAD_NAME); }
        let mut there = false; self.hidden = true; let ok = self.list(*dir, |e| there |= same_name(name, e.name)); self.hidden = false;
        if there { return Err(EXISTS); } if !ok { return Err(IO); }
        let (mut short, exact) = short_form(name); let mut set: Vec<u8> = Vec::new();
        let exfat = self.kind == Kind::ExFat;
        if exfat {
            set.extend_from_slice(&body[..64]); let hash = wide.iter().flat_map(|&c| self.upper(c).to_le_bytes()).fold(0u16, |s, b| s.rotate_right(1).wrapping_add(b as u16));
            for part in wide.chunks(15) { set.extend([0xC1, 0]); for k in 0..15 { set.extend(part.get(k).copied().unwrap_or(0).to_le_bytes()); } }
            set[1] = (set.len() / 32 - 1) as u8; set[35] = wide.len() as u8; put16(&mut set, 36, hash);
            let sum = set_sum(&set); put16(&mut set, 2, sum);
        } else {
            let mut all: Vec<[u8; 11]> = Vec::new();
            self.raw(*dir, |_, e| { if e[0] != 0xE5 && e[0] != 0 && e[11] & 0x3F != 0x0F { all.push(bytes(e, 0).unwrap_or([0; 11])); } e[0] != 0 })?;
            if !exact || all.contains(&short) {                                                     // NAME~1.TXT; after four of them some of it comes from the whole name, as in Windows
                let stem = short; let end = (0..8).find(|&i| stem[i] == b' ').unwrap_or(8);
                let mut h = wide.iter().fold(0x1505u32, |h, &c| h.wrapping_mul(33) ^ c as u32); let mut n = 0u32;
                loop {
                    n += 1; let mut t: Vec<u8> = Vec::new();
                    if n <= 4 { t.extend(&stem[..end.min(6)]); t.extend([b'~', b'0' + n as u8]); }
                    else { t.extend(&stem[..end.min(2)]); for k in 0..4 { t.push(b"0123456789ABCDEF"[(h >> (4 * k) & 15) as usize]); } t.extend(b"~1"); h = h.wrapping_mul(0x19660D).wrapping_add(0x3C6EF35F); h ^= h >> 15; }
                    short[..8].fill(b' '); short[..t.len()].copy_from_slice(&t);
                    if !all.contains(&short) { break; }
                    if n > 100_000 { return Err(FULL); }
                }
                let sum = short.iter().fold(0u8, |s, &c| s.rotate_right(1).wrapping_add(c)); let parts = wide.len().div_ceil(13);
                for p in (0..parts).rev() {
                    let mut e = [0u8; 32]; e[0] = (p + 1) as u8 | if p + 1 == parts { 0x40 } else { 0 }; e[11] = 0x0F; e[13] = sum;
                    for (k, at) in LONG_AT.into_iter().enumerate() { let i = p * 13 + k; put16(&mut e, at, if i < wide.len() { wide[i] } else if i == wide.len() { 0 } else { 0xFFFF }); }
                    set.extend(e);
                }
            }
            let from = set.len(); set.extend_from_slice(&body[..32]); set[from..from + 11].copy_from_slice(&short); set[from + 12] = 0;
        }
        // a gap that is long enough, or the end
        let n = (set.len() / 32) as u32; let (mut from, mut run, mut end) = (0, 0u32, None::<u32>);
        let mut len = self.raw(*dir, |i, e| {
            let free = end.is_some() || e[0] == 0 || if exfat { e[0] & 0x80 == 0 } else { e[0] == 0xE5 };
            if e[0] == 0 && end.is_none() { end = Some(i); }
            if !free || run == 0 && exfat && i % 16 == 15 { run = 0; } else { if run == 0 { from = i; } run += 1; }   // (exFAT: the two entries that change with the contents are in one sector, so that they change together)
            run < n
        })?;
        if run < n { if run == 0 { from = (len / 32) as u32; } len = self.grow(above, dir, len, ((n - run) * 32) as u64)?; }
        let after = from + n;
        if end.is_some_and(|e| e < after) && (after as u64) < len / 32 {                          // the end moves: what comes after it must say that it is the end, and first
            let mut e = [0u8; 32]; if !self.read(Node { valid: u64::MAX, ..*dir }, after as u64 * 32, &mut e) { return Err(IO); }
            if e[0] != 0 { self.patch(*dir, after as u64 * 32, &[0; 32])?; }
        }
        self.patch_set(*dir, from as u64 * 32, &set, true)?;
        if let Some(e) = end { if e < from { let mut gap = [0u8; 32]; gap[0] = 5; self.patch(*dir, e as u64 * 32, &gap)?; } }      // (one entry was passed over: it must not be the end any more)
        let (first, whole, size) = self.what(&set);
        let is_dir = if exfat { set[4] } else { set[set.len() - 21] } & 0x10 != 0;
        Ok(Node { first, flags: if whole { CONTIGUOUS } else { 0 }, valid: if is_dir && !exfat { DIR_MAX } else { size }, at: from, n })
    }
    /// A new empty file or folder. `above`: the folder `dir` is in (none: `dir` is the root); `dir` may be somewhere else afterwards.
    pub fn create(&mut self, above: Option<Node>, dir: &mut Node, name: &str, folder: bool, time: u64) -> Res<Node> {
        self.begin()?; let (d, t) = dos_time(time); let stamp = (d as u32) << 16 | t as u32; let size = self.spc * SEC;
        let mut first = 0;
        if folder {
            let runs = self.alloc(1)?; first = runs[0].0; let mut b = vec![0u8; size as usize];
            if self.kind != Kind::ExFat {
                let up = if dir.flags & FIXED_ROOT != 0 || dir.first == self.root.first { 0 } else { dir.first };      // (the root is always 0 here)
                for (i, (dots, c)) in [(b".          ", first), (b"..         ", up)].into_iter().enumerate() { let e = &mut b[i * 32..i * 32 + 32]; e[..11].copy_from_slice(dots); e[11] = 0x10; fat_body(e, c, 0, d, t); }
            }
            let r = self.put_sectors(self.data + (first as u64 - 2) * self.spc, &b).and_then(|_| self.link(&runs, size)); if let Err(x) = r { self.give_back(&runs); return Err(x); }
        }
        let mut b = [0u8; 64];
        if self.kind == Kind::ExFat {
            b[0] = 0x85; put16(&mut b, 4, if folder { 0x10 } else { 0x20 }); for at in [8, 12, 16] { put32(&mut b, at, stamp); }
            b[32] = 0xC0; b[33] = if folder { 3 } else { 1 }; put32(&mut b, 52, first); if folder { put64(&mut b, 40, size); put64(&mut b, 56, size); }
        } else { b[11] = if folder { 0x10 } else { 0x20 }; fat_body(&mut b[..32], first, 0, d, t); }
        let r = self.insert(above, dir, name, &b);
        if r.is_err() && folder && !self.w.broken { self.release(first, self.kind == Kind::ExFat, size)?; }
        r
    }
    fn erase(&mut self, dir: Node, f: Node, mut e: Vec<u8>) -> Res<()> {
        for x in e.chunks_exact_mut(32) { if self.kind == Kind::ExFat { x[0] &= 0x7F; } else { x[0] = 0xE5; } }
        self.patch_set(dir, f.at as u64 * 32, &e, false)
    }
    /// A file, or a folder with nothing in it: not even things that are not shown.
    pub fn remove(&mut self, dir: Node, f: Node, folder: bool) -> Res<()> {
        self.begin()?; let e = self.entries(dir, f)?;
        if folder {
            let (mut empty, exfat) = (true, self.kind == Kind::ExFat);
            self.raw(f, |_, e| { if if exfat { e[0] & 0x80 != 0 } else { !matches!(e[0], 0 | 0xE5 | b'.') } { empty = false; } e[0] != 0 && empty })?;
            if !empty { return Err(NOT_EMPTY); }
        }
        let (first, whole, size) = self.what(&e); self.erase(dir, f, e)?; self.release(first, whole, size)
    }
    /// A new name, or another folder. For a moment it is in both places: better twice than not at all.
    pub fn rename(&mut self, from: Node, f: &mut Node, above: Option<Node>, to: &mut Node, name: &str) -> Res<()> {
        self.begin()?; let e = self.entries(from, *f)?; let body = if self.kind == Kind::ExFat { e[..64].to_vec() } else { e[e.len() - 32..].to_vec() };
        let folder = if self.kind == Kind::ExFat { body[4] } else { body[11] } & 0x10 != 0;
        let new = self.insert(above, to, name, &body)?;
        if folder && self.kind != Kind::ExFat && from.first != to.first {                          // its ".."
            let up = if to.flags & FIXED_ROOT != 0 || to.first == self.root.first { 0 } else { to.first }; let mut b = [0u8; 32];
            if self.read(*f, 32, &mut b) && &b[..3] == b".. " { put16(&mut b, 20, (up >> 16) as u16); put16(&mut b, 26, up as u16); self.patch(*f, 32, &b)?; }
        }
        self.erase(from, *f, e)?; *f = Node { at: new.at, n: new.n, ..*f }; Ok(())
    }
}
/// Everything in a FAT entry after its name and attributes
fn fat_body(e: &mut [u8], first: u32, size: u32, d: u16, t: u16) {
    put16(e, 14, t); put16(e, 16, d); put16(e, 18, d); put16(e, 22, t); put16(e, 24, d); put16(e, 20, (first >> 16) as u16); put16(e, 26, first as u16); put32(e, 28, size);
}
