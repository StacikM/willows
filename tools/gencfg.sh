#!/bin/sh
# Generate iso/boot/grub/grub.cfg. Every entry loads ALL programs (user/*.exe, apps/*.exe) and files (files/*) as modules;
# the programs show up in the Start menu. "autostart=" entries additionally launch one program at boot.
# Multiboot 2 (multiboot2/module2): it works with GRUB for BIOS and for UEFI, and passes the ACPI tables' address and the memory
# map, which UEFI PCs need (src/bootinfo.c). The kernel still accepts Multiboot 1 (QEMU -kernel, make run).
# OURS_ONLY=1: without the programs in user/ and the Wi-Fi firmware, for what goes online (tools/release.sh).
OUT=iso/boot/grub/grub.cfg; mkdir -p iso/boot/grub      # (not in a fresh clone)
MODS=""; USER_DIR=user; FW_DIR=build/firmware; [ -z "$OURS_ONLY" ] || { USER_DIR=/nonexistent; FW_DIR=/nonexistent; }
for f in $USER_DIR/*.dll; do [ -f "$f" ] && MODS="$MODS    module2 /apps/$(basename $f) $(basename $f)\n"; done
for f in $USER_DIR/*.exe; do [ -f "$f" ] && MODS="$MODS    module2 /apps/$(basename $f) $(basename $f)\n"; done
for f in apps/*.dll; do [ -f "$f" ] && MODS="$MODS    module2 /apps/$(basename $f) $(basename $f)\n"; done
for f in apps/*.exe; do [ -f "$f" ] || continue; b=$(basename $f); tag=" demo"; { [ "$b" = "browser.exe" ] || [ "$b" = "terminal.exe" ] || [ "$b" = "files.exe" ] || [ "$b" = "notes.exe" ] || [ "$b" = "settings.exe" ] || [ "$b" = "winstall.exe" ]; } && tag=""; MODS="$MODS    module2 /apps/$b $b$tag\n"; done
[ -n "$OURS_ONLY" ] || ./tools/wififw.sh                                                        # build/firmware: copied over files/ in the image (mkdisk.sh, make iso)
for f in $( (cd files 2>/dev/null && find . -type f; cd "$OLDPWD" && cd $FW_DIR 2>/dev/null && find . -type f) | sed "s|^\./||" | sort -u); do MODS="$MODS    module2 /files/$f $f\n"; done
{
# the menu (other resolutions) only shows when Esc is pressed within 2 seconds
echo "set timeout_style=hidden"; echo "set timeout=2"; echo "set default=0"; echo 'echo "Willows  (Esc: other screen resolutions)"'
# UEFI: firmware numbers disks in its own order and GRUB found this file by searching; use the disk GRUB itself was started from
# ($cmdpath is like "(hd1,msdos2)/EFI/BOOT") when it has Willows, so that a second Willows disk cannot get mixed in
echo 'if [ "$grub_platform" = "efi" ]; then regexp --set=1:wd '"'"'^\(([^,)]+)'"'"' "$cmdpath"; if [ -n "$wd" -a -f ($wd,msdos1)/boot/willows.disk ]; then set root=($wd,msdos1); fi; fi'
# this disk's own number (disk.cfg, written by mkdisk.sh; the installer changes it), so that the kernel knows which disk it came from
# and the screen's size chosen in Settings: sector 2045 of the disk, "set wres=1" (src/screen.c); nothing there: the first entry
echo 'if [ -f /boot/grub/disk.cfg ]; then source /boot/grub/disk.cfg; export wdisk'
echo '  sd=hd0; if [ "$grub_platform" = "efi" ]; then regexp --set=1:sd '"'"'^([^,]+)'"'"' "$root"; fi; source ($sd)2045+1; if [ -n "$wres" ]; then set default="$wres"; fi; fi'
i=0
for v in "1280x720:kernel.elf" "1920x1080:kernel-1080p.elf" "1600x900:kernel-900p.elf" "1024x768:kernel-768.elf"; do
  res=${v%%:*}; k=${v##*:}
  echo "menuentry \"Willows desktop ($res)\" {"; echo "    multiboot2 /boot/$k disk=\$wdisk screen=$i"; printf "$MODS"; echo "}"; i=$((i+1))
done
for f in $USER_DIR/*.exe; do [ -f "$f" ] || continue; b=$(basename $f)
  echo "menuentry \"Willows desktop + start $b\" {"; echo "    multiboot2 /boot/kernel.elf disk=\$wdisk autostart=$b"; printf "$MODS"; echo "}"
done
} > $OUT
