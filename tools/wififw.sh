#!/bin/sh
# Collect the Wi-Fi chip's firmware for the image: build/firmware/System/firmware/qca9377/ becomes C:\System\firmware\qca9377.
# It is Qualcomm's, so it is not in this repository: it is taken from this PC's linux-firmware package, when that is installed
# (Arch: linux-firmware-atheros, Debian: firmware-atheros). Without it Willows works the same, except for Wi-Fi. Run by gencfg.sh.
# FWDIR=dir: look somewhere else than /usr/lib/firmware and /lib/firmware.
cd "$(dirname "$0")/.." || exit 1
OUT=build/firmware/System/firmware/qca9377; mkdir -p "$OUT"
get(){   # get NAME OUTPUT: NAME as it is or compressed, whichever the distribution ships
  for d in ${FWDIR:-/usr/lib/firmware /lib/firmware}; do f=$d/ath10k/QCA9377/hw1.0/$1
    if   [ -f "$f" ];     then cat "$f"
    elif [ -f "$f.zst" ]; then zstd -dcq "$f.zst"
    elif [ -f "$f.xz" ];  then xz -dc "$f.xz"
    else continue; fi > "$OUT/$2.tmp" && [ -s "$OUT/$2.tmp" ] && mv "$OUT/$2.tmp" "$OUT/$2" && return 0
    rm -f "$OUT/$2.tmp"
  done; rm -f "$OUT/$2"; return 1; }
get firmware-6.bin firmware.bin || get firmware-5.bin firmware.bin || echo "note: no Wi-Fi firmware on this PC (linux-firmware, zstd): Wi-Fi will not work in this image" >&2
get board-2.bin board-2.bin; get board.bin board.bin
exit 0
