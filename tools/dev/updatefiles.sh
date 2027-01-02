#!/bin/sh
# Updates to test "Check for updates" with (src/update.c, apps/update.h): a folder for a web server, with good/ and with ones that must be
# refused. Needs the signing key (tools/mkupdate.py). Run it some seconds after making the disk that is to be updated: it has to be older.
#   tools/dev/updatefiles.sh OUTDIR        then   (cd OUTDIR && python3 -m http.server 8123 --bind 127.0.0.1)
#   and in the VM:   update http://10.0.2.2:8123/good/     or     settings updates http://10.0.2.2:8123/good/
#   good/     the current build, without the programs in user/ and the Wi-Fi firmware (OURS_ONLY, tools/mkdisk.sh)
#   forged/   the same, signed with another key       altered/  the signed part was changed afterwards
#   damaged/  one byte of the system is different     short/    the download ends early
#   older/    genuine, but from long ago
set -e
cd "$(dirname "$0")/../.."; O=$1; mkdir -p "$O"; W=$(mktemp -d -p build); trap 'rm -rf "$W"' EXIT; trap 'exit 130' INT TERM HUP
OURS_ONLY=1 tools/mkdisk.sh "$W/new.img" >/dev/null
printf 'A test update\nWith a second line of news\n' >"$W/notes.txt"; python3 tools/mkupdate.py "$W/new.img" "$O/good" "$W/notes.txt"
openssl ecparam -name prime256v1 -genkey -noout -out "$W/other.pem"; UPDATE_KEY="$W/other.pem" python3 tools/mkupdate.py "$W/new.img" "$O/forged" "$W/notes.txt" >/dev/null &
python3 - "$W/new.img" "$W/old.img" "$O" <<'PY'
import os, sys
new, old, o = sys.argv[1:]
with open(new, "rb") as f: b = bytearray(f.read(122880 * 512))
b[2046 * 512 + 8:2046 * 512 + 16] = (1_000_000_000).to_bytes(8, "little"); open(old, "wb").write(b)       # built in 2001
head, z = (open(f"{o}/good/{n}", "rb").read() for n in ("willows-latest.bin", "willows-update.z"))
def put(name, h, d):
    os.makedirs(f"{o}/{name}", exist_ok=True); open(f"{o}/{name}/willows-latest.bin", "wb").write(h); open(f"{o}/{name}/willows-update.z", "wb").write(d)
put("altered", head.replace(b"A test", b"B test"), z)
at = len(z) // 2; put("damaged", head, z[:at] + bytes([z[at] ^ 1]) + z[at + 1:]); put("short", head, z[:at])
PY
python3 tools/mkupdate.py "$W/old.img" "$O/older" >/dev/null; wait
