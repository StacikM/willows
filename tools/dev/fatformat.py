#!/usr/bin/env python3
"""Make an empty FAT32 or exFAT drive image (for tests, see fatimages.sh; mkfs.fat and mkfs.exfat are often not installed).
  tools/dev/fatformat.py fat32|exfat FILE MEGABYTES LABEL       FILE is made new; an existing file or a device is refused"""
import struct, sys
kind, path, mb, label = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
total = mb * 2048
with open(path, "xb") as f:                                             # x: never over something that exists
    f.truncate(total * 512)
    def put(sector, data): f.seek(sector * 512); f.write(data)
    if kind == "fat32":
        spc, res = 8, 32; size = (total - res) // (spc * 128 + 2) + 1
        b = bytearray(512); b[0:3] = b"\xeb\x58\x90"; b[3:11] = b"WILLOWS "; b[510:512] = b"\x55\xaa"
        struct.pack_into("<HBHBHHBHHHII", b, 11, 512, spc, res, 2, 0, 0, 0xF8, 0, 63, 255, 0, total)
        struct.pack_into("<IHHIHH", b, 36, size, 0, 0, 2, 1, 6); b[64] = 0x80; b[66] = 0x29; b[67:71] = b"\1\2\3\4"; b[71:82] = label.encode().ljust(11); b[82:90] = b"FAT32   "
        info = bytearray(512); info[0:4] = b"RRaA"; info[484:488] = b"rrAa"; info[488:496] = b"\xff" * 8; info[510:512] = b"\x55\xaa"
        put(0, b); put(6, b); put(1, info); put(7, info)
        for k in range(2): put(res + k * size, struct.pack("<III", 0x0FFFFFF8, 0x0FFFFFFF, 0x0FFFFFFF))
        put(res + 2 * size, label.encode().ljust(11) + b"\x08" + bytes(20))
    elif kind == "exfat":
        shift, table = 5, 128; spc = 1 << shift; size = (total // spc * 4 + 511) // 512 + 8; heap = (table + size + spc - 1) // spc * spc; count = (total - heap) // spc
        units = [ord(chr(i).upper()) if len(chr(i).upper()) == 1 and not 0xD800 <= i < 0xE000 else i for i in range(65536)]
        up = b"".join(struct.pack("<H", u if u < 65536 else i) for i, u in enumerate(units))           # uncompressed
        def chk(data, s=0, skip=()):
            for i, x in enumerate(data):
                if i not in skip: s = ((s << 31 | s >> 1) + x) & 0xFFFFFFFF
            return s
        cb = spc * 512; bitmap = (count + 7) // 8; nb, nu = -(-bitmap // cb), -(-len(up) // cb); root = 2 + nb + nu
        b = bytearray(512); b[0:3] = b"\xeb\x76\x90"; b[3:11] = b"EXFAT   "; b[510:512] = b"\x55\xaa"
        struct.pack_into("<QQIIIIIIHHBBBBB", b, 64, 0, total, table, size, heap, count, root, 0x1234ABCD, 0x100, 0, 9, shift, 1, 0x80, 0)
        boot = bytes(b) + (bytes(510) + b"\x55\xaa") * 8 + bytes(1024); s = chk(boot, 0, (106, 107, 112))
        for at in (0, 12): put(at, boot + struct.pack("<I", s) * 128)
        fat = [0xFFFFFFF8, 0xFFFFFFFF]
        for n in (nb, nu, 1): fat += [len(fat) + k + 1 for k in range(n - 1)] + [0xFFFFFFFF]
        put(table, struct.pack(f"<{len(fat)}I", *fat))
        used = nb + nu + 1; put(heap, ((1 << used) - 1).to_bytes(bitmap, "little")); put(heap + nb * spc, up)
        name = label.encode("utf-16le")
        put(heap + (nb + nu) * spc, bytes([0x83, len(label)]) + name.ljust(30, b"\0") + struct.pack("<BB18xIQ", 0x81, 0, 2, bitmap) + struct.pack("<B3xI12xIQ", 0x82, chk(up), 2 + nb, len(up)))
    else: sys.exit("fat32 or exfat")
