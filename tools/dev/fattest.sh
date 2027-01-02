#!/bin/sh
# Tests writing USB sticks (src/rust/src/fatwrite.rs) on the host: tools/dev/fattest.sh
# Empty pretend sticks of every kind are made with the real mkfs programs, the test in fat.rs works on them at random (and pulls the stick
# out at random), and the real fsck programs say whether what is left is whole. Files only, no root rights, no real drives.
# The programs: this PC's (dosfstools, exfatprogs), or the ones tools/dev/getfsck.sh puts in build/dev/fsck. Exit 3: there are none.
cd "$(dirname "$0")/../.." || exit 1
PATH=$PWD/build/dev/fsck/bin:$PATH:/usr/sbin:/sbin; export PATH
for p in mkfs.fat fsck.fat mkfs.exfat fsck.exfat; do command -v $p >/dev/null || { echo "no $p: run tools/dev/getfsck.sh"; exit 3; }; done
D=build/dev/fatw; mkdir -p $D; rm -f $D/*.img $D/*.img.out $D/*.img.empty; r=0
new(){ truncate -s "$2" "$D/$1.img"; shift 2; "$@" >/dev/null || exit 1; }
new fat12 1440K   mkfs.fat -F 12 $D/fat12.img
new fat16 20M     mkfs.fat -F 16 -s 4 $D/fat16.img
new fat16s 12M    mkfs.fat -F 16 -s 1 -r 64 $D/fat16s.img
new fat32 40M     mkfs.fat -F 32 -s 1 $D/fat32.img
new fat32b 140M   mkfs.fat -F 32 -s 4 $D/fat32b.img
new exfat 12M     mkfs.exfat -c 4K $D/exfat.img
new exfats 6M     mkfs.exfat -c 512 $D/exfats.img
new exfatb 64M    mkfs.exfat -c 128K $D/exfatb.img
[ "$1" = built ] || rustc --edition 2021 -O --test -o build/dev/fattest src/rust/src/fat.rs || exit 1
pids=
for i in "$D"/*.img; do WRITE_IMAGES=$i build/dev/fattest --nocapture writing >"$i.txt" 2>&1 & pids="$pids $!"; done
for p in $pids; do wait "$p" || r=1; done
for i in "$D"/*.img; do grep -E "^$D|panicked|^[a-z /].*(lost|damaged|neither|share)" "$i.txt"
  for k in out empty; do [ -f "$i.$k" ] || { echo "$i.$k is missing"; r=1; continue; }
    case $i in *exfat*) fsck.exfat -n "$i.$k" ;; *) fsck.fat -n "$i.$k" ;; esac >"$i.$k.txt" 2>&1 || { echo "fsck does not like $i.$k:"; head -20 "$i.$k.txt"; r=1; }; done; done
[ $r = 0 ] && { echo "fsck: all of them are whole"; rm -f $D/*.img $D/*.img.out $D/*.img.empty; }
exit $r
