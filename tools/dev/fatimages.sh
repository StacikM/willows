#!/bin/sh
# Pretend USB sticks for testing src/rust/src/fat.rs and src/vol.c, written by others than us: tools/dev/fatimages.sh [DIR]   (default: build/dev/fat)
#   fat12.img, fat16.img   by QEMU's "folder as a FAT drive"
#   fat32.img, exfat.img   by Linux's own drivers: this PC's kernel file boots in QEMU with tools/dev/fatwriter.c as its only program.
#                          Accents, long names, fragmented files, an empty one, 700 in a folder. Needs a readable /lib/modules/*/vmlinuz
# Each comes with a .txt that names what must be in it: "path size fnv1a". No root rights, no mounting, no real disks. Images that
# are there already are kept; one that cannot be made is left out.
set -e
cd "$(dirname "$0")/../.."
D=${1:-build/dev/fat}; mkdir -p "$D"; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir -p "$T/src/Folder/Deeper"
python3 -I - "$T/src" "$T/qemu.txt" <<'PY'
import os, random, sys
root, out = sys.argv[1:]; random.seed(1); lines = []
for name, size in (("readme.txt", 300), ("A long file name with spaces.dat", 70000), ("Folder/empty.bin", 0), ("Folder/Deeper/exactly.bin", 4096), ("Folder/big.bin", 900001)):
    data = random.randbytes(size); open(f"{root}/{name}", "wb").write(data); h = 0xcbf29ce484222325
    for x in data: h = (h ^ x) * 0x100000001b3 & (1 << 64) - 1
    lines.append(f"/{name} {size} {h:x}")
open(out, "w").write("\n".join(lines) + "\n")
PY
[ -f "$D/fat12.img" ] || { qemu-img convert -f raw -O raw "fat:floppy:12:$T/src" "$T/i" && mv "$T/i" "$D/fat12.img" && cp "$T/qemu.txt" "$D/fat12.txt"; }
[ -f "$D/fat16.img" ] || { qemu-img convert -f raw -O raw "fat:16:$T/src" "$T/i" && mv "$T/i" "$D/fat16.img" && cp "$T/qemu.txt" "$D/fat16.txt"; }

for i in fat32 exfat; do grep -q Ёлка "$D/$i.txt" 2>/dev/null || rm -f "$D/$i.img" "$D/$i.txt"; done      # (made before the Russian names were added)
[ -f "$D/fat32.img" ] && [ -f "$D/exfat.img" ] && exit 0
K=/lib/modules/$(uname -r); [ -r "$K/vmlinuz" ] || { echo "no readable kernel in $K: fat32.img and exfat.img are not made"; exit 0; }
mkdir -p "$T/root/m" "$T/root/mnt" "$T/root/dev"
gcc -O2 -static -o "$T/root/init" tools/dev/fatwriter.c
n=10; for m in virtio_blk vfat exfat nls_iso8859-1 nls_cp437; do modprobe -S "$(uname -r)" --show-depends "$m" 2>/dev/null; done | awk '$1=="insmod" && !seen[$2]++ {print $2}' | while read -r f; do
  case $f in *.zst) zstd -dqc "$f" ;; *.xz) xz -dc "$f" ;; *.gz) gzip -dc "$f" ;; *) cat "$f" ;; esac >"$T/root/m/$n.ko"; n=$((n+1)); done
(cd "$T/root" && find . | cpio -o -H newc --quiet) >"$T/initrd"
python3 -I tools/dev/fatformat.py fat32 "$T/fat32.img" 300 WILLOWFAT
python3 -I tools/dev/fatformat.py exfat "$T/exfat.img" 200 WillowEx
kvm=; [ -w /dev/kvm ] && kvm="-enable-kvm -cpu host"
timeout 100 qemu-system-x86_64 $kvm -m 512 -nic none -display none -no-reboot -kernel "$K/vmlinuz" -initrd "$T/initrd" -append "console=ttyS0 quiet panic=-1" \
  -drive "file=$T/fat32.img,format=raw,if=virtio" -drive "file=$T/exfat.img,format=raw,if=virtio" -serial "file:$T/log" || true
for i in fat32 exfat; do
  if grep -q "^$i done" "$T/log"; then tr -d '\r' <"$T/log" | sed -n "s/^$i: //p" >"$D/$i.txt"; mv "$T/$i.img" "$D/$i.img"; else echo "$i.img could not be made:"; tail -15 "$T/log"; fi; done
