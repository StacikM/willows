#!/bin/sh
# The programs that make and check FAT and exFAT drives (mkfs.fat, fsck.fat, mkfs.exfat, fsck.exfat) for tools/dev/fattest.sh, when this PC has
# none: Arch Linux's packages, unpacked into build/dev/fsck. Nothing is installed.
set -e
cd "$(dirname "$0")/../.."; D=build/dev/fsck; mkdir -p $D/bin; T=$(mktemp -d -p build/dev fsck-XXXXXX)
for p in core:dosfstools extra:exfatprogs; do n=${p#*:}; r=${p%%:*}
  f=$(curl -sSfL "https://archlinux.org/packages/$r/x86_64/$n/json/" | python3 -I -c 'import json, sys; print(json.load(sys.stdin)["filename"])')
  case $f in */*|"") exit 1 ;; esac
  curl -sSfL -o "$T/$n.pkg" "https://geo.mirror.pkgbuild.com/$r/os/x86_64/$f"; mkdir "$T/$n"; tar -xf "$T/$n.pkg" -C "$T/$n" usr/bin; mv "$T/$n"/usr/bin/* $D/bin/; done
rm -rf "$T"; ls $D/bin
