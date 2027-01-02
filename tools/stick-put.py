#!/usr/bin/env python3
"""Put files or a folder from this PC on a Willows stick that is plugged in, without starting Willows. What is on it stays as it is.

  sudo python3 tools/stick-put.py /dev/sdX FILE-OR-FOLDER 'C:\\Programs\\Name'

A folder's contents go into the folder named last (made if needed), a file goes into it under its own name. Files that are there already with
the same contents are skipped; with other contents, the new one replaces the old one.

The new files are written after everything else, and only when they read back right does the stick's list say that they exist: if the stick is
pulled out or full before that, nothing has changed. It refuses anything but a USB drive of at most 64 GB with Willows on it. An image file
works too, except willows.img."""
import os, struct, sys
sys.dont_write_bytecode = True                                                  # (run with sudo: no files of root's in the repository)
from stickdisk import DATA_LBA, DIR, FILE, TOMB, die, header, records, target
STEP = 4 << 20

if len(sys.argv) != 4 or sys.argv[1].startswith("-"): print(__doc__); sys.exit(0)
src, dest = sys.argv[2], sys.argv[3].replace("\\", "/")
if dest[:2].lower() == "c:": dest = dest[2:]
dest = dest.strip("/"); parts = dest.split("/") if dest else []
if any(p in ("", ".", "..") for p in parts) or (parts and parts[0].lower() in ("system", "temp")): die("choose a folder such as C:\\Programs\\Name or C:\\Documents.")
todo, folders = [], ["/".join(parts[:i + 1]) for i in range(len(parts))]
if os.path.isfile(src): todo.append((src, "/".join(parts + [os.path.basename(src)])))
elif os.path.isdir(src):
    for d, dirs, files in os.walk(src):
        dirs.sort(); rel = os.path.relpath(d, src); here = parts + ([] if rel == "." else rel.split(os.sep))
        if rel != ".": folders.append("/".join(here))
        todo += [(os.path.join(d, n), "/".join(here + [n])) for n in sorted(files)]
else: die(f"{src} does not exist.")
for name in folders + [n for _, n in todo]:
    if len(name.encode()) > 126: die(f"the name {name} is too long.")

dev, size = target(sys.argv[1])
with open(dev, "rb") as f:
    ver, count, total = header(f); have, kinds, seq = {}, {}, 0
    for kind, name, n, s, pos in records(f):
        seq = max(seq, s); k = name.lower()
        if kind in (FILE, DIR): kinds[k] = (kind, name)
        if kind == FILE and s >= have.get(k, (0,))[0]: have[k] = (s, pos, n)
    def same(path, old):
        if os.path.getsize(path) != old[2]: return False
        f.seek(old[1])
        with open(path, "rb") as g:
            while b := g.read(STEP):
                if f.read(len(b)) != b: return False
        return True
    for d in folders:
        if kinds.get(d.lower(), (DIR,))[0] != DIR: die(f"{d} is a file there, not a folder.")
    for _, n in todo:
        if kinds.get(n.lower(), (FILE,))[0] != FILE: die(f"{n} is a folder there, not a file.")
    new = [(None, d) for d in folders if d.lower() not in kinds]
    new += [(p, kinds.get(n.lower(), (0, n))[1]) for p, n in todo if n.lower() not in have or not same(p, have[n.lower()])]
def amount(n): return f"{n / 1048576:.0f} MB" if n >= 10 << 20 else f"{max(n, 1) / 1024:.0f} KB" if n >= 1024 else f"{n} bytes"
if not new: print(f"Nothing to do: all {len(todo)} file(s) are there already, with the same contents."); sys.exit(0)
fresh = [(p, n) for p, n in new if p]; kept = len(todo) - len(fresh)
if kept: print(f"{kept} of {len(todo)} files are there already, with the same contents: skipped.")
for p, n in fresh[:10]: print(f"  {'changed' if n.lower() in have else 'new'}: {n.split('/')[-1]} ({amount(os.path.getsize(p))})")
if len(fresh) > 10: print(f"  ... and {len(fresh) - 10} more")
need = sum(1 + ((os.path.getsize(p) + 511) // 512 if p else 0) for p, _ in new); room = min(size // 512 - DATA_LBA, 0xFFFFFF00 - DATA_LBA) - total
if need > room: die(f"it needs {need / 2048:.0f} MB, and {max(room, 0) / 2048:.0f} MB are free at the end of it.")
big = max((os.path.getsize(p) for p, _ in new if p), default=0)
if big > (size // 512 - DATA_LBA) * 256: die("a file bigger than half of the stick cannot be saved.")

print(f"Writing {amount(sum(os.path.getsize(p) for p, _ in fresh))} ...")
with open(dev, "r+b", buffering=0) as f:
    def put(b):
        v = memoryview(b)
        while v: v = v[f.write(v):]
    f.seek((DATA_LBA + total) * 512); done = 0; written = []
    for path, name in new:
        n = os.path.getsize(path) if path else 0; seq += 1; h = bytearray(512); e = name.encode(); h[:len(e)] = e; h[128] = FILE if path else DIR
        struct.pack_into("<QQ", h, 136, n, (n + 511) // 512); struct.pack_into("<I", h, 152, seq); at = f.tell(); put(h); left = n
        if path:
            with open(path, "rb") as g:
                while left:
                    b = g.read(min(STEP, left))
                    if not b: die(f"{path} changed while it was read.")
                    left -= len(b); put(b + bytes(-len(b) % 512)); os.fsync(f.fileno()); done += len(b)
                    print(f"\r  {amount(done)}    ", end="", flush=True)
        written.append((path, at, bytes(h), n))
    os.fsync(f.fileno()); print("\nChecking what was written ...")
    os.posix_fadvise(f.fileno(), 0, 0, os.POSIX_FADV_DONTNEED)                  # from the stick, not from memory
    for path, at, h, n in written:
        f.seek(at); ok = f.read(512) == h
        if path and ok:
            with open(path, "rb") as g:
                while b := g.read(STEP):
                    r = b""
                    while len(r) < len(b) + -len(b) % 512 and (x := f.read(len(b) + -len(b) % 512 - len(r))): r += x
                    if r[:len(b)] != b: ok = False; break
        if not ok: die("it does not read back what was written: try another stick.")
    f.seek(DATA_LBA * 512); h = bytearray(f.read(512))
    if struct.unpack_from("<III", h, 4) != (ver, count, total): die("it changed meanwhile.")
    struct.pack_into("<II", h, 8, count + len(new), total + need); f.seek(DATA_LBA * 512); put(h); os.fsync(f.fileno())
with open(dev, "rb") as f: now = {n.lower() for k, n, *_ in records(f) if k == FILE}
if any(n.lower() not in now for _, n in todo): sys.exit("stick-put: the stick's list does not read back right. Start Willows from it and look.")
print(f"Done: all {len(todo)} file(s) are in C:\\{chr(92).join(parts)} now ({len(fresh)} written, {kept} were there already). You can take the stick out.")
