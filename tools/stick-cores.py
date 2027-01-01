#!/usr/bin/env python3
"""Choose how many CPU cores Willows uses, on a stick that is plugged into this PC (the same as Settings in Willows, without starting it).

  sudo python3 tools/stick-cores.py /dev/sdX          show the setting, change nothing
  sudo python3 tools/stick-cores.py /dev/sdX 8        use up to 8 cores from the next start (1 to 9)

It changes one character: the digit in C:\\System\\cores.cfg. It refuses anything but a USB drive of at most 64 GB with Willows on it, and a
setting it does not know (pick the cores in Willows' Settings once; then this can change them). An image file works too, except willows.img."""
import os, sys
sys.dont_write_bytecode = True                                                  # (run with sudo: no files of root's in the repository)
from stickdisk import FILE, die, records, target

def find(f):
    """position of the newest System/cores.cfg, and what is in it"""
    best = max(((seq, pos, size) for kind, name, size, seq, pos in records(f) if kind == FILE and name.lower() == "system/cores.cfg"), default=None)
    if not best: die("no number of cores was ever chosen on it: do that once in Willows' Settings.")
    f.seek(best[1]); return best[1], f.read(512)[:best[2]]

if len(sys.argv) not in (2, 3) or sys.argv[1].startswith("-"): print(__doc__); sys.exit(0)
want = sys.argv[2] if len(sys.argv) == 3 else None
if want is not None and (len(want) != 1 or want not in "123456789"): die("the number of cores is 1 to 9.")
dev, _ = target(sys.argv[1])
with open(dev, "rb") as f: pos, old = find(f)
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
