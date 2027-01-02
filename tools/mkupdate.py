#!/usr/bin/env python3
"""Make the two files of an update from the internet out of a disk image (called by tools/release.sh; the format: src/update.c).

  tools/mkupdate.py IMAGE OUTDIR [NOTES.txt]      -> OUTDIR/willows-latest.bin (signed) and OUTDIR/willows-update.z

The image must have been made with OURS_ONLY=1 (tools/mkdisk.sh): without the programs in user/ and the Wi-Fi firmware, which are not
Willows' to give away. The key: ~/.config/willows/update-key.pem, or UPDATE_KEY=file."""
import hashlib, os, re, struct, subprocess, sys, tempfile, zlib
sys.dont_write_bytecode = True
DATA_LBA = 122880
if len(sys.argv) < 3: sys.exit(__doc__)
img, out = sys.argv[1:3]; notes = open(sys.argv[3], encoding="utf-8").read().strip() if len(sys.argv) > 3 else ""
if os.path.basename(os.path.realpath(img)) == "willows.img": sys.exit("mkupdate: not from willows.img: it has programs that are not ours")
if len(notes.encode()) > 1900: sys.exit("mkupdate: the notes are too long (1900 bytes)")
key = os.environ.get("UPDATE_KEY") or os.path.expanduser("~/.config/willows/update-key.pem")
with open(img, "rb") as f: raw = f.read(DATA_LBA * 512)
if len(raw) != DATA_LBA * 512 or raw[2046 * 512:2046 * 512 + 4] != b"WLID": sys.exit("mkupdate: that is not a Willows image")
if struct.unpack_from("<I", raw, 2046 * 512 + 4)[0]: sys.exit("mkupdate: that is an installed disk, not a fresh image")
built, = struct.unpack_from("<Q", raw, 2046 * 512 + 8); version = raw[2046 * 512 + 16:2046 * 512 + 80].split(b"\0")[0]

# what is in it, from GRUB's configuration: programs by their name, files by their path
with tempfile.TemporaryDirectory() as t:
    p = os.path.join(t, "part"); open(p, "wb").write(raw[2048 * 512:104448 * 512])
    cfg = subprocess.run(["debugfs", "-R", "cat /boot/grub/grub.cfg", p], capture_output=True, text=True, check=True).stdout
names = sorted({m.group(1) for m in re.finditer(r"^\s*module2 /(?:apps|files)/\S+ (\S+)", cfg, re.M)})
if "terminal.exe" not in names or "System/kernel.sym" not in names: sys.exit("mkupdate: the image has no programs")
user = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "user")
foreign = [n for n in names if "firmware" in n.lower() or os.path.exists(os.path.join(user, os.path.basename(n)))]
if foreign: sys.exit("mkupdate: not ours to give away: " + " ".join(foreign) + " (make the image with OURS_ONLY=1)")

z = zlib.compressobj(9, zlib.DEFLATED, -15); packed = z.compress(raw) + z.flush()
body = notes.encode() + b"\0" + "\n".join(names).encode() + b"\0"
head = b"WUPDATE1" + struct.pack("<IIQII", 128 + len(body), len(raw), built, len(packed), 0) + hashlib.sha256(raw).digest() + version[:63].ljust(64, b"\0") + body
der = subprocess.run(["openssl", "dgst", "-sha256", "-sign", key], input=head, capture_output=True, check=True).stdout
def number(at):                                                                # r and s from the DER structure openssl writes
    n = der[at + 1]; return der[at + 2:at + 2 + n].lstrip(b"\0").rjust(32, b"\0"), at + 2 + n
r, at = number(2); s, _ = number(at)
os.makedirs(out, exist_ok=True)
open(os.path.join(out, "willows-latest.bin"), "wb").write(head + r + s); open(os.path.join(out, "willows-update.z"), "wb").write(packed)
print(f"{version.decode()}: {len(names)} programs and files, {len(packed) / 1e6:.1f} MB to download")
