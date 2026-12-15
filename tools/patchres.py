#!/usr/bin/env python3
"""patchres.py kernel.elf outdir -- write kernel copies whose Multiboot headers ask GRUB for other screen resolutions
(the Multiboot 1 header, used on BIOS PCs, and the Multiboot 2 framebuffer tag, used on UEFI PCs)."""
import struct, sys, os
src, out = sys.argv[1], sys.argv[2]
data = bytearray(open(src, "rb").read())
off = next(i for i in range(0, 8192, 4) if struct.unpack_from("<I", data, i)[0] == 0x1BADB002)   # header lies in the first 8 KB
assert struct.unpack_from("<I", data, off + 4)[0] & 4, "kernel has no video request"
m2 = next(i for i in range(0, 32768, 8) if struct.unpack_from("<I", data, i)[0] == 0xE85250D6)   # Multiboot 2: first 32 KB
end, t, fb = m2 + struct.unpack_from("<I", data, m2 + 8)[0], m2 + 16, None
while t < end:
    typ, _, size = struct.unpack_from("<HHI", data, t)
    if typ == 5: fb = t
    if typ == 0: break
    t += (size + 7) & ~7
assert fb, "kernel has no Multiboot 2 framebuffer tag"
for name, (w, h) in {"1080p": (1920, 1080), "900p": (1600, 900), "768": (1024, 768)}.items():
    d = bytearray(data); struct.pack_into("<II", d, off + 36, w, h); struct.pack_into("<II", d, fb + 8, w, h)
    open(os.path.join(out, f"kernel-{name}.elf"), "wb").write(d)
print("variants written")
