#!/usr/bin/env python3
"""mkfat.py IMAGE OFFSET_SECTORS SIZE_SECTORS DIR -- write a FAT16 file system holding the files in DIR into IMAGE at the given
sector (a partition made by tools/mkdisk.sh), without root or mtools. Used for the UEFI system partition (EFI/BOOT/BOOTX64.EFI).
Short (8.3) upper-case names only, which is all the EFI boot path needs."""
import os, struct, sys

img, start, total, src = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
SPC, RES, NFAT, ROOTN = 4, 4, 2, 512                       # 2 KB clusters, reserved sectors, FAT copies, root directory entries
root_secs = ROOTN * 32 // 512
fat_secs = 1
while True:                                                # FAT size: enough 16-bit entries for every cluster
    clusters = (total - RES - NFAT * fat_secs - root_secs) // SPC
    need = ((clusters + 2) * 2 + 511) // 512
    if need <= fat_secs: break
    fat_secs = need
assert 4085 <= clusters < 65525, "size does not make a FAT16 volume"
data0 = RES + NFAT * fat_secs + root_secs                  # first data sector (cluster 2)
fat = [0xFFF8, 0xFFFF] + [0] * clusters
data = {}                                                  # cluster -> bytes
nextc = [2]

def short(name):
    base, _, ext = name.upper().partition(".")
    assert 0 < len(base) <= 8 and len(ext) <= 3, f"not an 8.3 name: {name}"
    return base.ljust(8).encode() + ext.ljust(3).encode()

def entry(name11, attr, clus, size):
    return struct.pack("<11sBBBHHHHHHHI", name11, attr, 0, 0, 0, 0x21, 0, 0, 0, 0x21, clus, size)

def alloc(blob):                                           # a cluster chain holding blob; its first cluster (0 if empty)
    if not blob: return 0
    n = (len(blob) + SPC * 512 - 1) // (SPC * 512); first = nextc[0]
    assert first + n <= clusters + 2, "the files do not fit"
    for i in range(n):
        c = first + i; fat[c] = c + 1 if i < n - 1 else 0xFFFF
        data[c] = blob[i * SPC * 512:(i + 1) * SPC * 512]
    nextc[0] += n; return first

def directory(path, parent_clus, is_root):                 # the entries of a directory (its subdirectories written first)
    ents = []
    for name in sorted(os.listdir(path)):
        p = os.path.join(path, name)
        if os.path.isdir(p):
            # a subdirectory needs its own cluster number in "."; reserve one cluster per 64 entries
            kids = len(os.listdir(p)) + 2; n = (kids * 32 + SPC * 512 - 1) // (SPC * 512)
            me = nextc[0]; nextc[0] += n
            for i in range(n): fat[me + i] = me + i + 1 if i < n - 1 else 0xFFFF
            body = entry(b".          ", 0x10, me, 0) + entry(b"..         ", 0x10, 0 if is_root else parent_clus, 0)
            body += directory(p, me, False)
            body = body.ljust(n * SPC * 512, b"\0")
            for i in range(n): data[me + i] = body[i * SPC * 512:(i + 1) * SPC * 512]
            ents.append(entry(short(name), 0x10, me, 0))
        else:
            blob = open(p, "rb").read()
            ents.append(entry(short(name), 0x20, alloc(blob), len(blob)))
    return b"".join(ents)

root = directory(src, 0, True)
assert len(root) <= ROOTN * 32
bs = bytearray(512)
bs[0:3] = b"\xEB\x3C\x90"; bs[3:11] = b"WILLOWS "
struct.pack_into("<HBHBHHBHHHII", bs, 11, 512, SPC, RES, NFAT, ROOTN, total if total < 65536 else 0, 0xF8, fat_secs, 63, 255, start,
                 total if total >= 65536 else 0)
struct.pack_into("<BBBI11s8s", bs, 36, 0x80, 0, 0x29, 0x57494C4C, b"WILLOWS EFI", b"FAT16   ")
bs[510:512] = b"\x55\xAA"
f = open(img, "r+b")
def put(sector, blob): f.seek((start + sector) * 512); f.write(blob)
put(0, bytes(bs))
fatb = b"".join(struct.pack("<H", v) for v in fat).ljust(fat_secs * 512, b"\0")
for i in range(NFAT): put(RES + i * fat_secs, fatb)
put(RES + NFAT * fat_secs, root.ljust(root_secs * 512, b"\0"))
for c, blob in data.items(): put(data0 + (c - 2) * SPC, blob.ljust(SPC * 512, b"\0"))
f.close()
print(f"FAT16: {clusters} clusters, {nextc[0] - 2} used")
