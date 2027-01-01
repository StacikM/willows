#!/usr/bin/env python3
"""Choose how many CPU cores Willows uses, on a stick that is plugged into this PC (the same as Settings in Willows, without starting it).

  sudo python3 tools/stick-cores.py /dev/sdX          show the setting, change nothing
  sudo python3 tools/stick-cores.py /dev/sdX 8        use up to 8 cores from the next start (1 to 9)

It changes one character: the digit in C:\\System\\cores.cfg. It refuses anything but a USB drive of at most 64 GB with Willows on it, and a
setting it does not know (pick the cores in Willows' Settings once; then this can change them). An image file works too, except willows.img."""
import json, os, stat, struct, subprocess, sys
DATA_LBA, WILLOWS_ID, MAX = 122880, 0x574C5753, 64 * 10**9     # (the first two as in tools/usb-install.py)

def die(m): sys.exit("stick-cores: " + m + " Nothing was changed.")

def find(f):
    """position of the data of the newest System/cores.cfg, and the data (walks the records as tools/dev/datafs.py does)"""
    f.seek(DATA_LBA * 512); magic, ver, n, total = struct.unpack_from("<IIII", f.read(512))
    if magic != 0x53464C57 or ver not in (3, 4): die("there are no saved Willows files of a known format on it.")
    best = None; at = (DATA_LBA + 1) * 512
    while at < (DATA_LBA + total) * 512:
        f.seek(at); h = f.read(512)
        if len(h) < 512: break
        flags = h[128]; size, alloc = struct.unpack_from("<QQ", h, 136); seq = struct.unpack_from("<I", h, 152)[0]
        if flags == 0:
            alloc = max(alloc, (size + 511) // 512)
            if h[:127].split(b"\0")[0].lower() == b"system/cores.cfg" and (best is None or seq >= best[0]): best = (seq, at + 512, size)
        at += 512 + alloc * 512
    if not best: die("no number of cores was ever chosen on it: do that once in Willows' Settings.")
    f.seek(best[1]); return best[1], f.read(512)[:best[2]]

if len(sys.argv) not in (2, 3) or sys.argv[1].startswith("-"): print(__doc__); sys.exit(0)
dev = os.path.realpath(sys.argv[1]); want = sys.argv[2] if len(sys.argv) == 3 else None
if want is not None and (len(want) != 1 or want not in "123456789"): die("the number of cores is 1 to 9.")
if os.path.basename(dev) == "willows.img": die("that is your own image: use Settings in Willows.")
if stat.S_ISBLK(os.stat(dev).st_mode):
    d = json.loads(subprocess.run(["lsblk", "-J", "-b", "-d", "-o", "PATH,SIZE,TRAN,TYPE,MODEL", dev], capture_output=True, text=True, check=True).stdout)["blockdevices"][0]
    if d["type"] != "disk" or d["tran"] != "usb" or int(d["size"]) > MAX: die(f"{dev} is not a USB stick of at most 64 GB.")
    print(f"{dev}: {(d['model'] or 'USB drive').strip()}, {int(d['size']) / 1e9:.1f} GB")
elif not os.path.isfile(dev): die(f"{dev} is neither a drive nor an image file.")

with open(dev, "rb") as f:
    mbr = f.read(512)
    if mbr[510:512] != b"\x55\xAA" or struct.unpack_from("<I", mbr, 0x1B8)[0] != WILLOWS_ID: die("Willows is not on it.")
    pos, old = find(f)
if len(old) != 2 or old[:1] not in b"123456789" or old[1:] != b"\n":
    if old == b"all\n": print("It uses all cores already."); sys.exit(0)
    die(f"its setting is {old!r}, which this cannot change.")
print(f"Cores it uses now: at most {old[:1].decode()}")
if want is None or want.encode() == old[:1]: sys.exit(0)
with open(dev, "r+b", buffering=0) as f:
    f.seek(pos); sec = bytearray(f.read(512))
    if sec[:2] != old: die("it changed while this was reading it.")
    sec[0] = ord(want); f.seek(pos); f.write(sec); os.fsync(f.fileno())
with open(dev, "rb") as f: now = find(f)[1]
if now != want.encode() + b"\n": sys.exit("stick-cores: the stick does not read back what was written. Check the setting in Willows.")
print(f"Changed: at most {want} from the next start.")
