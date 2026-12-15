#!/bin/sh
# Build a bootable disk image without root/xorriso, for BIOS and UEFI PCs (and QEMU). The layout (sectors):
#      0          MBR: GRUB's BIOS boot code, the partition table, the Willows disk ID (label-id, checked by src/fs.c before it saves)
#      1..2047    GRUB's BIOS core image
#   2048..104447  partition 1, ext2: GRUB's configuration, the kernel, programs and files
# 104448..122879  partition 2, FAT16, type EF: the UEFI system partition, EFI/BOOT/BOOTX64.EFI (GRUB for UEFI)
# 122880..        the saved-data area (src/fs.c), outside every partition, up to 4 GB; kept across rebuilds
# Written to a USB stick (dd), the same image boots a PC either way.
set -e
OUT=${1:-willows.img}; STAGE=$(mktemp -d); mkdir -p build; W=$(mktemp -d -p build)
mkdir -p "$STAGE/boot/grub" "$STAGE/apps"
./tools/gencfg.sh
cp iso/boot/grub/grub.cfg "$STAGE/boot/grub/"; cp kernel.elf "$STAGE/boot/"; python3 tools/patchres.py kernel.elf "$STAGE/boot"; cp apps/*.exe apps/*.dll "$STAGE/apps/"
echo "Willows system partition" > "$STAGE/boot/willows.disk"             # (GRUB for UEFI looks for it if it cannot tell its disk)
cp user/*.exe user/*.dll "$STAGE/apps/" 2>/dev/null || true
mkdir -p "$STAGE/files"; cp -r files/. "$STAGE/files/" 2>/dev/null || true
# keep files the user saved in Willows (data area at LBA 122880, outside the partitions) across rebuilds
mkdir -p build
KEEP=$(mktemp -p build 2>/dev/null || mktemp)
[ -f "$OUT" ] && dd if="$OUT" of="$KEEP" bs=512 skip=122880 conv=sparse status=none 2>/dev/null || : > "$KEEP"
rm -f "$OUT"; truncate -s 4156M "$OUT"                                   # sparse: the unused part takes no space on the host
printf 'label: dos\nlabel-id: 0x574c5753\nstart=2048, size=102400, type=83, bootable\nstart=104448, size=18432, type=ef\n' | sfdisk -q "$OUT"
mke2fs -q -F -t ext2 -d "$STAGE" -E offset=$((2048*512)) "$OUT" 51200k
[ -s "$KEEP" ] && dd if="$KEEP" of="$OUT" bs=512 seek=122880 conv=notrunc,sparse status=none; rm -f "$KEEP"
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
python3 tools/mkfat.py "$OUT" 104448 18432 "$W/esp" >/dev/null
# Equivalent of grub-bios-setup (which needs root): patch boot.img, embed core.img in the MBR gap.
python3 - "$OUT" "$W/core.img" <<'PY'
import struct, sys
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
f.seek(0); f.write(boot); f.seek(512); f.write(core); f.close()
print("core.img: %d sectors embedded" % nsect)
PY
rm -rf "$STAGE" "$W"; echo "built $OUT"
