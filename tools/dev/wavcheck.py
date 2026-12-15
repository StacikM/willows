#!/usr/bin/env python3
"""wavcheck.py [file.wav] -- what a recorded WAV file (drive.py's AUDIO=1 output, build/dev/audio.wav) contains: its length and,
for each stretch of sound, how long it lasts, how loud it is and its main frequency (from zero crossings). For checking that a tone
played in Willows (beep 440 1000) came out of the sound card as that tone."""
import struct, sys, wave
path = sys.argv[1] if len(sys.argv) > 1 else "build/dev/audio.wav"
raw = open(path, "rb").read()
# QEMU's wav output may leave the RIFF and data sizes at 0 (they are filled in only at a clean audio shutdown): read the chunks by hand
assert raw[:4] == b"RIFF" and raw[8:12] == b"WAVE", "not a WAV file"
o = 12; rate = ch = width = 0; data = b""
while o + 8 <= len(raw):
    cid, sz = raw[o:o + 4], struct.unpack_from("<I", raw, o + 4)[0]
    if cid == b"fmt ": _, ch, rate, _, _, bits = struct.unpack_from("<HHIIHH", raw, o + 8); width = bits // 8
    if cid == b"data": data = raw[o + 8:o + 8 + sz] if sz else raw[o + 8:]; break
    o += 8 + sz + (sz & 1)
n = len(data) // (ch * width)
print(f"{path}: {n / rate:.2f} s, {rate} Hz, {ch} channel(s), {8 * width}-bit")
if width != 2: sys.exit("only 16-bit files")
left = struct.unpack(f"<{n * ch}h", data)[::ch]
win = rate // 50                                            # 20 ms windows: sound or silence
loud = [max(abs(x) for x in left[i:i + win]) > 300 for i in range(0, len(left) - win, win)]
i = 0; found = 0
while i < len(loud):
    if not loud[i]: i += 1; continue
    j = i
    while j < len(loud) and loud[j]: j += 1
    seg = left[i * win:j * win]
    mid = seg[len(seg) // 10:len(seg) * 9 // 10]                  # the frequency from the middle (the edges hold silence and fades)
    cross = [k for k in range(1, len(mid)) if mid[k - 1] < 0 <= mid[k]]       # upward zero crossings
    hz = (len(cross) - 1) / ((cross[-1] - cross[0]) / rate) if len(cross) > 2 else 0
    print(f"  sound at {i * win / rate:6.2f} s for {len(seg) / rate:.2f} s: peak {max(abs(x) for x in seg)}, {hz:.0f} Hz")
    found += 1; i = j
if not found: print("  silence")
