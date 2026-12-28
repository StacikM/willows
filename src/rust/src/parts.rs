//! What is on a drive? Partition tables (MBR and GPT) and the first sectors of file systems, for the installer (src/install.c), which
//! shows the user what they are about to erase. The drive may hold anything, damaged or made up, so this is Rust: every read is
//! checked, and nonsense gives fewer partitions or "unknown", never a read outside the buffer. Only `core` is used; the tests at the
//! end run on the host (`rustc --test src/rust/src/parts.rs`, see TESTS.sh).

/// One partition (`struct part` in src/install.c: keep the two alike).
#[repr(C)]
#[derive(Clone, Copy, Default, Debug, PartialEq)]
pub struct Part {
    pub start: u64,
    pub sectors: u64,
    /// `KIND_*`: what the table says; `KIND_DATA` for everything whose contents say more than its type.
    pub kind: u32,
    pub pad: u32,
}
pub const KIND_DATA: u32 = 0;
pub const KIND_EFI: u32 = 1;
pub const KIND_RESERVED: u32 = 2;
pub const KIND_RECOVERY: u32 = 3;

const GUID_EFI: [u8; 16] = [0x28, 0x73, 0x2a, 0xc1, 0x1f, 0xf8, 0xd2, 0x11, 0xba, 0x4b, 0x00, 0xa0, 0xc9, 0x3e, 0xc9, 0x3b];
const GUID_RESERVED: [u8; 16] = [0x16, 0xe3, 0xc9, 0xe3, 0x5c, 0x0b, 0xb8, 0x4d, 0x81, 0x7d, 0xf9, 0x2d, 0xf0, 0x02, 0x15, 0xae];
const GUID_RECOVERY: [u8; 16] = [0xa4, 0xbb, 0x94, 0xde, 0xd1, 0x06, 0x40, 0x4d, 0xa1, 0x6a, 0xbf, 0xd5, 0x01, 0x79, 0xd6, 0xac];

fn bytes<const N: usize>(b: &[u8], at: usize) -> Option<[u8; N]> { b.get(at..at.checked_add(N)?)?.try_into().ok() }
fn le32(b: &[u8], at: usize) -> Option<u32> { bytes(b, at).map(u32::from_le_bytes) }
fn le64(b: &[u8], at: usize) -> Option<u64> { bytes(b, at).map(u64::from_le_bytes) }
fn has(b: &[u8], at: usize, what: &[u8]) -> bool { at.checked_add(what.len()).and_then(|e| b.get(at..e)) == Some(what) }

/// The partitions of a drive of `total` sectors whose first sectors are `head` (34 of them hold a whole GPT). `None`: no table at all.
pub fn read(head: &[u8], total: u64, out: &mut [Part]) -> Option<usize> {
    if !has(head, 510, &[0x55, 0xAA]) { return None; }
    let mut n = 0;
    let mut add = |start: u64, sectors: u64, kind: u32| {
        if start > 0 && sectors > 0 && start < total && sectors <= total - start && n < out.len() {
            out[n] = Part { start, sectors, kind, pad: 0 };
            n += 1;
        }
    };
    let mbr = |i: usize| Some((*head.get(446 + 16 * i + 4)?, le32(head, 446 + 16 * i + 8)?, le32(head, 446 + 16 * i + 12)?));
    if (0..4).filter_map(mbr).any(|(t, _, _)| t == 0xEE) && has(head, 512, b"EFI PART") {
        let at = le64(head, 512 + 72)?.checked_mul(512).and_then(|x| usize::try_from(x).ok())?;
        let (count, size) = (le32(head, 512 + 80)?.min(1024) as usize, le32(head, 512 + 84)? as usize);
        if !(128..=4096).contains(&size) { return Some(0); }
        for i in 0..count {
            let Some(e) = (i * size).checked_add(at) else { break };
            let (Some(kind), Some(first), Some(last)) = (bytes::<16>(head, e), le64(head, e + 32), le64(head, e + 40)) else { break };
            if kind == [0; 16] || last < first { continue; }
            let kind = match kind { GUID_EFI => KIND_EFI, GUID_RESERVED => KIND_RESERVED, GUID_RECOVERY => KIND_RECOVERY, _ => KIND_DATA };
            add(first, (last - first).saturating_add(1), kind);
        }
    } else {
        for (t, start, sectors) in (0..4).filter_map(mbr) {
            if t != 0 { add(start as u64, sectors as u64, match t { 0xEF => KIND_EFI, 0x27 => KIND_RECOVERY, _ => KIND_DATA }); }
        }
    }
    Some(n)
}

/// What the file system beginning with `b` (at least 66 KB of it) is.
pub fn name(b: &[u8]) -> &'static str {
    if has(b, 3, b"NTFS    ") { "Windows (NTFS)" }
    else if has(b, 3, b"-FVE-FS-") { "Windows (BitLocker, encrypted)" }
    else if has(b, 3, b"EXFAT   ") { "exFAT" }
    else if has(b, 1080, &[0x53, 0xEF]) { "Linux (ext)" }
    else if has(b, 0x10040, b"_BHRfS_M") { "Linux (btrfs)" }
    else if has(b, 0, b"XFSB") { "Linux (XFS)" }
    else if has(b, 0x400, &[0x10, 0x20, 0xF5, 0xF2]) { "Linux (F2FS)" }
    else if has(b, 4086, b"SWAPSPACE2") { "Linux swap" }
    else if has(b, 0, b"LUKS\xba\xbe") { "Linux (encrypted)" }
    else if has(b, 512, b"LABELONE") { "Linux (LVM)" }
    else if has(b, 82, b"FAT32") || has(b, 54, b"FAT1") { "FAT" }
    else if b.iter().all(|&x| x == 0) { "empty" }
    else { "unknown" }
}

/// `head`: the first `len` bytes of the drive. The number of partitions written to `out`, or -1 when there is no partition table.
///
/// # Safety
/// `head` must be readable for `len` bytes and `out` writable for `max` partitions.
#[no_mangle]
pub unsafe extern "C" fn parts_read(head: *const u8, len: usize, total: u64, out: *mut Part, max: usize) -> i32 {
    let (head, out) = (core::slice::from_raw_parts(head, len), core::slice::from_raw_parts_mut(out, max));
    read(head, total, out).map_or(-1, |n| n as i32)
}

/// The name of the file system that begins with `b`, as a C string in `out`.
///
/// # Safety
/// `b` must be readable for `len` bytes and `out` writable for `max`.
#[no_mangle]
pub unsafe extern "C" fn parts_name(b: *const u8, len: usize, out: *mut u8, max: usize) {
    let (s, out) = (name(core::slice::from_raw_parts(b, len)).as_bytes(), core::slice::from_raw_parts_mut(out, max));
    let n = s.len().min(max.saturating_sub(1));
    if let (Some(to), Some(from)) = (out.get_mut(..n), s.get(..n)) { to.copy_from_slice(from); }
    if let Some(end) = out.get_mut(n) { *end = 0; }
}

#[cfg(test)]
mod tests {
    use super::*;
    fn mbr(entries: &[(u8, u32, u32)]) -> Vec<u8> {
        let mut b = vec![0u8; 34 * 512];
        for (i, (t, s, n)) in entries.iter().enumerate() {
            let e = 446 + 16 * i;
            b[e + 4] = *t; b[e + 8..e + 12].copy_from_slice(&s.to_le_bytes()); b[e + 12..e + 16].copy_from_slice(&n.to_le_bytes());
        }
        b[510] = 0x55; b[511] = 0xAA; b
    }
    fn gpt(entries: &[([u8; 16], u64, u64)]) -> Vec<u8> {
        let mut b = mbr(&[(0xEE, 1, u32::MAX)]);
        b[512..520].copy_from_slice(b"EFI PART"); b[584..592].copy_from_slice(&2u64.to_le_bytes());
        b[592..596].copy_from_slice(&128u32.to_le_bytes()); b[596..600].copy_from_slice(&128u32.to_le_bytes());
        for (i, (g, s, l)) in entries.iter().enumerate() {
            let e = 1024 + 128 * i;
            b[e..e + 16].copy_from_slice(g); b[e + 32..e + 40].copy_from_slice(&s.to_le_bytes()); b[e + 40..e + 48].copy_from_slice(&l.to_le_bytes());
        }
        b
    }
    #[test] fn tables() {
        let mut p = [Part::default(); 16];
        assert_eq!(read(&[0; 17408], 1 << 30, &mut p), None);
        assert_eq!(read(&mbr(&[(0x83, 2048, 102400), (0xEF, 104448, 18432)]), 1 << 23, &mut p), Some(2));
        assert_eq!(p[1], Part { start: 104448, sectors: 18432, kind: KIND_EFI, pad: 0 });
        assert_eq!(read(&mbr(&[(0x83, 2048, u32::MAX)]), 1 << 23, &mut p), Some(0));                  // runs past the end
        assert_eq!(read(&gpt(&[(GUID_EFI, 2048, 4095), ([1; 16], 4096, 9999), ([1; 16], 9, 3)]), 1 << 23, &mut p), Some(2));
        assert_eq!(p[0], Part { start: 2048, sectors: 2048, kind: KIND_EFI, pad: 0 });
        assert_eq!(read(&gpt(&[([1; 16], 1, u64::MAX)]), 1 << 23, &mut p), Some(0));
    }
    #[test] fn names() {
        let mut b = vec![0u8; 70000]; assert_eq!(name(&b), "empty"); assert_eq!(name(&[]), "empty");
        b[1080] = 0x53; b[1081] = 0xEF; assert_eq!(name(&b), "Linux (ext)"); assert_eq!(name(&b[..1081]), "unknown");
        b[3..11].copy_from_slice(b"NTFS    "); assert_eq!(name(&b), "Windows (NTFS)");
    }
    #[test] fn garbage() {                                      // 200000 damaged tables: no panic, and never a partition outside the drive
        let mut p = [Part::default(); 16]; let mut r = 1u64;
        let mut rnd = move || { r ^= r << 13; r ^= r >> 7; r ^= r << 17; r };
        let good = [gpt(&[(GUID_EFI, 2048, 4095), ([1; 16], 4096, 9999)]), mbr(&[(0x83, 2048, 102400), (5, 104448, 18432)])];
        for i in 0..200000 {
            let mut b = good[i % 2].clone();
            for _ in 0..1 + rnd() % 8 { let at = 446 + (rnd() % 1000) as usize; b[at] = rnd() as u8; }
            b.truncate((rnd() % 17409) as usize);
            let total = rnd() >> (rnd() % 64);
            if let Some(n) = read(&b, total, &mut p) { for q in &p[..n] { assert!(q.start < total && q.sectors <= total - q.start); } }
            name(&b);
        }
    }
}
