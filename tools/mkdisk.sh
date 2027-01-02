#!/bin/sh
# Build a bootable disk image without root/xorriso, for BIOS and UEFI PCs (and QEMU). The layout (sectors):
#      0          MBR: GRUB's BIOS boot code, the partition table, the Willows disk ID (label-id, checked by src/fs.c before it saves)
#      1..2039    GRUB's BIOS core image
#   2045          the screen's size chosen in Settings, for GRUB (src/screen.c); empty in a new image
#   2046          this copy's number, build time and version (src/disk.c)
#   2048..104447  partition 1, ext2: GRUB's configuration, the kernel, programs and files
# 104448..122879  partition 2, FAT16, type EF: the UEFI system partition, EFI/BOOT/BOOTX64.EFI (GRUB for UEFI)
# 122880..        the saved-data area (src/fs.c), outside every partition, to the end of the disk (at most 2 TB); kept across rebuilds
# Written to a USB stick (dd), the same image boots a PC either way.
set -e
OUT=${1:-willows.img}; STAGE=$(mktemp -d); mkdir -p build; W=$(mktemp -d -p build)
# The image is built next to the old one and takes its place only when it is finished: stopped halfway (Ctrl+C, an error, no space
# left), the old image, which holds the user's saved files, is untouched
NEW="${OUT%.img}.new.img"; trap 'rm -rf "$STAGE" "$W" "$NEW"' EXIT; trap 'exit 130' INT TERM HUP
mkdir -p "$STAGE/boot/grub" "$STAGE/apps"
./tools/gencfg.sh
cp iso/boot/grub/grub.cfg "$STAGE/boot/grub/"; cp kernel.elf "$STAGE/boot/"; python3 tools/patchres.py kernel.elf "$STAGE/boot"; cp apps/*.exe apps/*.dll "$STAGE/apps/"
echo "Willows system partition" > "$STAGE/boot/willows.disk"             # (GRUB for UEFI looks for it if it cannot tell its disk)
# this copy's number: 0 here, a random one on an installed disk. The installer (src/install.c) finds the sector that begins with this
# line and changes the digits in place, together with the copy of the number in sector 2046 (below)
printf 'set wdisk=00000000 # Willows disk number\n' > "$STAGE/boot/grub/disk.cfg"
[ -n "$OURS_ONLY" ] || cp user/*.exe user/*.dll "$STAGE/apps/" 2>/dev/null || true      # (OURS_ONLY: gencfg.sh)
mkdir -p "$STAGE/files"; cp -r files/. "$STAGE/files/" 2>/dev/null || true
[ -n "$OURS_ONLY" ] || cp -r build/firmware/. "$STAGE/files/" 2>/dev/null || true       # the Wi-Fi firmware (tools/wififw.sh, run by gencfg.sh)
rm -f "$NEW"; truncate -s 4156M "$NEW"                                   # sparse: the unused part takes no space on the host
printf 'label: dos\nlabel-id: 0x574c5753\nstart=2048, size=102400, type=83, bootable\nstart=104448, size=18432, type=ef\n' | sfdisk -q "$NEW"
mke2fs -q -F -t ext2 -d "$STAGE" -E offset=$((2048*512)) "$NEW" 51200k
# keep files the user saved in Willows (data area at LBA 122880 = 60 MB, outside the partitions) across rebuilds; a copy that fails
# stops the build (set -e), with the old image still in place
if [ -f "$OUT" ] && [ "$(stat -c %s "$OUT")" -gt $((122880*512)) ]; then dd if="$OUT" of="$NEW" bs=64k skip=960 seek=960 conv=notrunc,sparse status=none; fi
grub-mkimage -O i386-pc -o "$W/core.img" -p '(hd0,msdos1)/boot/grub' \
  biosdisk part_msdos ext2 multiboot multiboot2 normal configfile echo ls test vbe video video_fb
# UEFI: GRUB finds the system partition by its marker file, reads the same grub.cfg (which then switches to the disk GRUB was
# started from, if another disk has Willows too) and loads the kernel with Multiboot 2 (which works the same on BIOS). This early
# script runs before GRUB's full shell is loaded: plain commands only, no "if".
cat > "$W/early.cfg" <<'EOF'
search --no-floppy --file --set=root /boot/willows.disk
set prefix=($root)/boot/grub
EOF
mkdir -p "$W/esp/EFI/BOOT"
grub-mkimage -O x86_64-efi -o "$W/esp/EFI/BOOT/BOOTX64.EFI" -c "$W/early.cfg" -p /boot/grub \
  part_msdos part_gpt ext2 fat multiboot multiboot2 normal configfile echo ls test regexp search search_fs_file efi_gop video video_fb all_video
# EFI/BOOT/BOOTX64.EFI is where firmware must look on any disk, but some laptops only try the path Windows uses on a built-in drive
mkdir -p "$W/esp/EFI/Microsoft/Boot"; cp "$W/esp/EFI/BOOT/BOOTX64.EFI" "$W/esp/EFI/Microsoft/Boot/bootmgfw.efi"
python3 tools/mkfat.py "$NEW" 104448 18432 "$W/esp" >/dev/null
# Equivalent of grub-bios-setup (which needs root): patch boot.img, embed core.img in the MBR gap.
python3 - "$NEW" "$W/core.img" <<'PY'
import struct, subprocess, sys, time
img, core = sys.argv[1], open(sys.argv[2], 'rb').read()
boot = bytearray(open('/usr/lib/grub/i386-pc/boot.img', 'rb').read())
core = bytearray(core.ljust((len(core) + 511) // 512 * 512, b'\0'))
nsect = len(core) // 512
assert nsect < 2040, "core.img too big for MBR gap"
f = open(img, 'r+b')
mbr = f.read(512)
boot[0x1B8:0x200] = mbr[0x1B8:0x200]                    # keep disk signature + partition table
struct.pack_into('<Q', boot, 0x5C, 1)                   # core.img lives at LBA 1
struct.pack_into('<QHH', core, 512 - 12, 2, nsect - 1, 0x820)   # blocklist: rest of core after sector 0
f.seek(0); f.write(boot); f.seek(512); f.write(core)
# sector 2046 (src/disk.c, disk_info): the disk's number, when it was built, the version as text
now = int(time.time()); rev = subprocess.run(["git", "rev-parse", "--short", "HEAD"], capture_output=True, text=True).stdout.strip()
ver = time.strftime("%d %b %Y %H:%M", time.localtime(now)) + (f" ({rev})" if rev else "")
f.seek(2046 * 512); f.write((b"WLID" + struct.pack("<IQ", 0, now) + ver.encode()[:63]).ljust(512, b"\0")); f.close()
print("core.img: %d sectors embedded" % nsect)
PY
sync "$NEW"; mv -f "$NEW" "$OUT"; echo "built $OUT"
