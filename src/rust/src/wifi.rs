//! Wi-Fi frames that anyone nearby can send: beacons and probe responses, read into a [`Bss`] for the driver (src/wifi.c), and the
//! messages of the WPA2 key exchange ([`Key`], [`KeyData`]).
//! Every length in them comes from a stranger, so this is Rust: a wrong one gives `None` or a skipped element, never a read
//! outside the frame. Only `core` is used, so tools/dev/wifitest.c can link the same file on the host.

/// One network, as src/wifi.c sees it (`struct wifi_bss` in src/kernel.h: keep the two alike).
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Bss {
    pub bssid: [u8; 6],
    pub ssid_len: u8,
    /// The channel the access point says it is on; 0 when it does not say.
    pub channel: u8,
    pub ssid: [u8; 32],
    /// Capability bits (0x10: encrypted) and the beacon interval in units of 1.024 ms.
    pub caps: u16,
    pub interval: u16,
    /// Ways to prove who you are, from the RSN element: `AKM_*`. 0 with `caps & 0x10`: WEP or the first WPA.
    pub akm: u8,
    /// Ciphers: `CIPHER_*`, for traffic to one station and for broadcasts.
    pub pairwise: u8,
    pub group: u8,
    /// Management frame protection: 1 offered, 2 required.
    pub mfp: u8,
    /// 1: the first WPA's element is present; 1: 802.11n; 1: 802.11ac.
    pub wpa1: u8,
    pub ht: u8,
    pub vht: u8,
    pub pad: u8,
    /// Filled in by the driver: signal in dBm.
    pub signal: i32,
}
pub const AKM_PSK: u8 = 1;
pub const AKM_8021X: u8 = 2;
pub const AKM_SAE: u8 = 4;
pub const AKM_PSK_SHA256: u8 = 8;
pub const AKM_OTHER: u8 = 0x80;
pub const CIPHER_TKIP: u8 = 1;
pub const CIPHER_CCMP: u8 = 2;
pub const CIPHER_OTHER: u8 = 0x80;

/// Reads little pieces off the front of a slice.
struct Cursor<'a>(&'a [u8]);
impl<'a> Cursor<'a> {
    fn take(&mut self, n: usize) -> Option<&'a [u8]> {
        if n > self.0.len() { return None; }
        let (a, b) = self.0.split_at(n);
        self.0 = b;
        Some(a)
    }
    fn u16(&mut self) -> Option<u16> { self.take(2).map(|b| u16::from_le_bytes([b[0], b[1]])) }
}

/// The IEEE's 00-0F-AC cipher and key management numbers.
fn cipher(s: &[u8]) -> u8 {
    match s { [0, 0x0F, 0xAC, 2] => CIPHER_TKIP, [0, 0x0F, 0xAC, 4] => CIPHER_CCMP, _ => CIPHER_OTHER }
}
fn akm(s: &[u8]) -> u8 {
    match s {
        [0, 0x0F, 0xAC, 2] => AKM_PSK,
        [0, 0x0F, 0xAC, 6] => AKM_PSK_SHA256,
        [0, 0x0F, 0xAC, 1 | 3 | 5 | 11 | 12] => AKM_8021X,
        [0, 0x0F, 0xAC, 8] => AKM_SAE,
        _ => AKM_OTHER,
    }
}

/// The RSN element (WPA2 and WPA3). Everything after the version may be missing; the standard's defaults are CCMP and 802.1X.
fn rsn(b: &mut Bss, body: &[u8]) -> Option<()> {
    let mut c = Cursor(body);
    if c.u16()? != 1 { return None; }
    (b.group, b.pairwise, b.akm) = (CIPHER_CCMP, CIPHER_CCMP, AKM_8021X);
    b.group = cipher(c.take(4)?);
    let n = c.u16()? as usize;
    b.pairwise = c.take(n * 4)?.chunks(4).fold(0, |m, s| m | cipher(s));
    let n = c.u16()? as usize;
    b.akm = c.take(n * 4)?.chunks(4).fold(0, |m, s| m | akm(s));
    let caps = c.u16()?;
    b.mfp = if caps & 0x40 != 0 { 2 } else { (caps >> 7 & 1) as u8 };
    Some(())
}

/// A beacon or probe response, from its 802.11 header on.
pub fn parse_bss(frame: &[u8]) -> Option<Bss> {
    let mut c = Cursor(frame);
    let head = c.take(24)?;
    if head[0] != 0x80 && head[0] != 0x50 { return None; }
    let mut b = Bss::default();
    b.bssid.copy_from_slice(&head[16..22]);
    if b.bssid[0] & 1 != 0 { return None; }
    c.take(8)?; // the timestamp
    b.interval = c.u16()?;
    b.caps = c.u16()?;
    // the elements: id, length, body. The last one may be cut short: what came before it still counts.
    let mut seen_ssid = false;
    while let Some(&[id, len]) = c.take(2) {
        let Some(body) = c.take(len as usize) else { break };
        match id {
            0 if !seen_ssid && body.len() <= 32 => {
                seen_ssid = true;
                b.ssid[..body.len()].copy_from_slice(body);
                b.ssid_len = body.len() as u8;
            }
            3 if body.len() == 1 => b.channel = body[0],
            45 => b.ht = 1,
            61 if b.channel == 0 && !body.is_empty() => b.channel = body[0],
            191 => b.vht = 1,
            48 => { let _ = rsn(&mut b, body); }
            221 if body.starts_with(&[0, 0x50, 0xF2, 1]) => b.wpa1 = 1,
            _ => {}
        }
    }
    // hidden networks send no name, or zeros
    if b.ssid.iter().all(|&x| x == 0) { b.ssid_len = 0; }
    Some(b)
}

/// One message of the exchange that proves both sides know the password and agrees on keys (an EAPOL-Key frame), as src/wifi.c
/// sees it (`struct wpa_key` in src/kernel.h: keep the two alike).
#[repr(C)]
#[derive(Clone, Copy)]
pub struct Key {
    /// `KEY_*` bits and, in the low three, how it is signed and encrypted (2: HMAC-SHA1 and AES).
    pub info: u16,
    /// The key data: where it starts in the message, and its length.
    pub data_off: u16,
    pub data_len: u16,
    /// The length of the whole message, which may be shorter than the packet it came in (short packets are padded).
    pub total: u16,
    pub replay: [u8; 8],
    pub nonce: [u8; 32],
    pub mic: [u8; 16],
}
/// Where the signature is in the message; it is computed with zeros there.
pub const MIC_OFF: usize = 81;

pub fn parse_key(msg: &[u8]) -> Option<Key> {
    let mut c = Cursor(msg);
    let head = c.take(4)?;
    if head[1] != 3 { return None; } // (other EAPOL messages: not about keys)
    let body = u16::from_be_bytes([head[2], head[3]]) as usize;
    let mut c = Cursor(c.take(body)?);
    if c.take(1)?[0] != 2 { return None; } // the RSN (WPA2) kind of message
    let be = |b: &[u8]| u16::from_be_bytes([b[0], b[1]]);
    let info = be(c.take(2)?);
    c.take(2)?; // the key's length, which follows from the cipher
    let mut k = Key { info, data_off: MIC_OFF as u16 + 18, data_len: 0, total: 4 + body as u16, replay: [0; 8], nonce: [0; 32], mic: [0; 16] };
    k.replay.copy_from_slice(c.take(8)?);
    k.nonce.copy_from_slice(c.take(32)?);
    c.take(16 + 8 + 8)?; // IV, receive counter, reserved
    k.mic.copy_from_slice(c.take(16)?);
    k.data_len = be(c.take(2)?);
    c.take(k.data_len as usize)?;
    Some(k)
}

/// What the (decrypted) key data holds: the key for broadcasts, and the security element the access point also has in its beacons
/// (`struct wpa_data` in src/kernel.h).
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct KeyData {
    pub gtk: [u8; 32],
    pub gtk_len: u8,
    pub gtk_idx: u8,
    pub have_rsn: u8,
    pub akm: u8,
    pub pairwise: u8,
    pub group: u8,
    pub mfp: u8,
    pub pad: u8,
}
pub fn parse_key_data(data: &[u8]) -> KeyData {
    let mut out = KeyData::default();
    let mut c = Cursor(data);
    while let Some(&[id, len]) = c.take(2) {
        let Some(body) = c.take(len as usize) else { break };
        match (id, body) {
            (0xDD, []) => break, // padding from here on
            (0xDD, [0, 0x0F, 0xAC, 1, flags, _, key @ ..]) if key.len() == 16 || key.len() == 32 => {
                out.gtk[..key.len()].copy_from_slice(key);
                out.gtk_len = key.len() as u8;
                out.gtk_idx = flags & 3;
            }
            (48, body) if out.have_rsn == 0 => {
                let mut b = Bss::default();
                if rsn(&mut b, body).is_some() {
                    (out.have_rsn, out.akm, out.pairwise, out.group, out.mfp) = (1, b.akm, b.pairwise, b.group, b.mfp);
                }
            }
            _ => {}
        }
    }
    out
}

/// For C: 1 and `*out` filled in, or 0 when it is not a well-formed WPA2 key message.
///
/// # Safety
/// `msg` points at `len` readable bytes and `out` at a `struct wpa_key`.
#[no_mangle]
pub unsafe extern "C" fn wpa_parse_key(msg: *const u8, len: u32, out: *mut Key) -> i32 {
    if msg.is_null() || out.is_null() { return 0; }
    match parse_key(core::slice::from_raw_parts(msg, len as usize)) {
        Some(k) => { out.write(k); 1 }
        None => 0,
    }
}
/// For C: reads what it can of the key data; `*out` says what was there.
///
/// # Safety
/// `data` points at `len` readable bytes and `out` at a `struct wpa_data`.
#[no_mangle]
pub unsafe extern "C" fn wpa_parse_data(data: *const u8, len: u32, out: *mut KeyData) {
    if data.is_null() || out.is_null() { return; }
    out.write(parse_key_data(core::slice::from_raw_parts(data, len as usize)));
}

/// For C: 1 and `*out` filled in, or 0 when the frame is not a usable beacon or probe response.
///
/// # Safety
/// `frame` points at `len` readable bytes and `out` at a `struct wifi_bss`.
#[no_mangle]
pub unsafe extern "C" fn wifi_parse_bss(frame: *const u8, len: u32, out: *mut Bss) -> i32 {
    if frame.is_null() || out.is_null() { return 0; }
    match parse_bss(core::slice::from_raw_parts(frame, len as usize)) {
        Some(b) => { out.write(b); 1 }
        None => 0,
    }
}
