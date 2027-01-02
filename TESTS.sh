#!/bin/sh
# TESTS.sh - build Willows and run its tests headless in QEMU, on the private test disk build/dev/test.img (never willows.img).
#   ./TESTS.sh              build, boot checks, the API suites (apitest, apitest2, apitest3, cxxtest, shelltest) and the network test
#   ./TESTS.sh --panic      also the three kernel panic paths (each one halts its own test machine, on purpose)
#   ./TESTS.sh --librewolf  also start LibreWolf on a web page (needs a LibreWolf portable folder in build/dev/testdata and
#                           6 GB of RAM for the VM)
#   ./TESTS.sh --all        everything
# Exit status: 0 when everything passed, 1 when something failed, 2 for a usage or setup problem.
# Results, logs and screenshots go to build/dev/tests/.
set -u
cd "$(dirname "$0")"

PANIC=0 LIBREWOLF=0
for a in "$@"; do
  case $a in
    --panic) PANIC=1 ;;
    --librewolf) LIBREWOLF=1 ;;
    --all) PANIC=1; LIBREWOLF=1 ;;
    -h|--help) sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
    *) echo "TESTS.sh: unknown option $a (try --help)"; exit 2 ;;
  esac
done
for t in make python3 qemu-system-x86_64; do command -v "$t" >/dev/null || { echo "TESTS.sh needs $t"; exit 2; }; done

OUT=build/dev/tests; rm -rf "$OUT"; mkdir -p "$OUT"
EMPTY=build/dev/testdata-tests; rm -rf "$EMPTY"; mkdir -p "$EMPTY"     # a C:\ with nothing in it: small and fast to boot
PASS=0 FAIL=0 SKIP=0; START=$(date +%s)
if [ -t 1 ]; then G='\033[32m' R='\033[31m' Y='\033[33m' N='\033[0m'; else G='' R='' Y='' N=''; fi   # colours on a terminal only
pass(){ PASS=$((PASS+1)); printf "  ${G}PASS${N}  %s\n" "$1"; }
fail(){ FAIL=$((FAIL+1)); printf "  ${R}FAIL${N}  %s\n" "$1"; [ $# -gt 1 ] && [ -n "$2" ] && printf '        %s\n' "$2"; }
skip(){ SKIP=$((SKIP+1)); printf "  ${Y}SKIP${N}  %s\n" "$1"; }
# boot the test disk headless: drive.py [steps...]; the serial log lands in build/dev/serial.txt. No fixed waits: a boot ends when the
# log shows its last program ended (until:RE:N) or when the disk's last command, shutdown, turns the VM off (off:N); N is only the
# limit for a hang. The boots that end with until: stop without a shutdown, which also checks that changes get saved while running
boot(){ timeout 600 python3 tools/dev/drive.py --reuse "$@" >>"$OUT/drive.log" 2>&1; }
# mk "command" ...: a fresh test disk from $EMPTY (TD=default mk ...: from build/dev/testdata). The old disk is deleted first, so a
# failed build cannot leave the previous section's disk to be booted (and blamed) instead
mk(){ td=$EMPTY; [ "${TD-}" = default ] && td=; TD=; rm -f build/dev/test.img
  if TESTDATA=$td tools/dev/mktest.sh "$@" >>"$OUT/mktest.log" 2>&1; then return 0; fi
  fail "making the test disk for: $*" "see $OUT/mktest.log"; return 1; }
boot_pc(){ p=$1; shift; PC=$p timeout 600 python3 tools/dev/drive.py --reuse "$@" >>"$OUT/drive.log" 2>&1; }   # boot_pc modern|modern-hub|uefi STEPS

echo "Building"
if make -s all >"$OUT/build.log" 2>&1; then pass "build (kernel and apps)"; else fail "build" "see $OUT/build.log"; exit 1; fi
if python3 tools/dev/langcheck.py >"$OUT/langcheck.txt" 2>&1; then pass "every text has its Russian translation"; else fail "texts without a Russian translation" "see $OUT/langcheck.txt"; fi

# ---- drivers for hardware QEMU does not have, on the host, all at the same time: the USB input parser (descriptors of real devices,
#      then damaged ones), the Realtek network and Qualcomm Wi-Fi drivers on pretend chips, the touchpad driver on pretend pads ----
pw=""; command -v rustc >/dev/null && { tools/dev/fattest.sh >"$OUT/fatwrite.txt" 2>&1 & pw=$!; }      # (writing USB sticks: half a minute, beside these)
if echo 'int main(void){ return 0; }' | gcc -fsanitize=address,undefined -x c -o build/dev/asantest - 2>/dev/null; then
  hosttest(){   # hosttest NAME DEFINE [MORE FOR GCC]: exit status 0 passed, 1 failed or did not build
    gcc -D$2 -O1 -fsanitize=address,undefined -Wall -o build/dev/$1 tools/dev/$1.c ${3-} >"$OUT/$1.txt" 2>&1 && build/dev/$1 >>"$OUT/$1.txt" 2>&1; }
  hosttest hidtest HID_HOST & p1=$!; hosttest rtltest RTL_HOST & p2=$!; hosttest e1000test E1000_HOST -Wno-misleading-indentation & p7=$!; hosttest idetest IDE_HOST "-g -w -no-pie -fno-sanitize=alignment" & p8=$!; hosttest tptest TP_HOST & p3=$!; hosttest tcptest NET_HOST -Wno-misleading-indentation & p5=$!; p4=""
  if command -v rustc >/dev/null; then
    { rustc --edition 2021 --crate-type staticlib -O -o build/dev/libwifi_rs.a src/rust/src/wifi.rs >"$OUT/wifitest-rust.txt" 2>&1 &&
      b=third_party/bearssl && hosttest wifitest WIFI_HOST "build/dev/libwifi_rs.a -I$b/inc -I$b/src $b/src/hash/sha1.c $b/src/mac/hmac.c $b/src/symcipher/aes_ct64*.c $b/src/codec/*32?e.c"; } & p4=$!; fi
  { gcc -g -O1 -w -fsanitize=address,undefined -fno-sanitize=alignment -o build/dev/disktest tools/dev/disktest.c &&
    seq 1 40 | ASAN_OPTIONS=detect_leaks=0 xargs -P 6 -I{} build/dev/disktest {} 150; } >"$OUT/disktest.txt" 2>&1 & p6=$!      # (40 different runs of random changes)
  if wait $p1; then pass "USB keyboard/mouse/touchpad descriptions (hidtest)"; else fail "hidtest" "see $OUT/hidtest.txt"; fi
  if wait $p2; then pass "Realtek network driver on a pretend chip (rtltest)"; else fail "rtltest" "see $OUT/rtltest.txt"; fi
  if wait $p7; then pass "Intel network driver on a pretend chipset port (e1000test)"; else fail "e1000test" "see $OUT/e1000test.txt"; fi
  if wait $p8; then pass "IDE drives on pretend controllers: every place, no DMA, bad sectors, asleep, dying (idetest)"; else fail "idetest" "see $OUT/idetest.txt"; fi
  if wait $p3; then pass "touchpad: moving, tapping, scrolling, dragging on pretend pads (tptest)"; else fail "tptest" "see $OUT/tptest.txt"; fi
  if wait $p6; then pass "saved files on a pretend disk: power cuts, lost writes, a full disk (disktest)"; else fail "disktest" "see $OUT/disktest.txt"; fi
  wait $p5; r=$?
  if [ $r = 0 ]; then pass "TCP against Linux's, with lost, late and repeated packets (tcptest)"
  elif [ $r = 77 ]; then skip "tcptest (needs unprivileged network namespaces and /dev/net/tun)"; else fail "tcptest" "see $OUT/tcptest.txt"; fi
  if [ -z "$p4" ]; then skip "wifitest (Rust is not installed)"
  elif wait $p4; then pass "Wi-Fi driver with a pretend chip and access point (wifitest)"; else fail "wifitest" "see $OUT/wifitest.txt and wifitest-rust.txt"; fi
else skip "hidtest, rtltest, e1000test, idetest, tptest, tcptest, disktest, wifitest (gcc's address sanitizer is not installed)"; fi

if command -v rustc >/dev/null; then
  if rustc --edition 2021 -O --test -o build/dev/partstest src/rust/src/parts.rs >"$OUT/partstest.txt" 2>&1 && build/dev/partstest >>"$OUT/partstest.txt" 2>&1; then pass "reading (damaged) partition tables (parts.rs)"; else fail "parts.rs" "see $OUT/partstest.txt"; fi
  if rustc --edition 2021 -O --test -o build/dev/shelltest src/rust/src/shell.rs >"$OUT/shelltest.txt" 2>&1 && SHELL_FILES=$(ls apps/shelltest.exe 2>/dev/null) && SHELL_FILES=${SHELL_FILES:-apps/hello.exe} build/dev/shelltest >>"$OUT/shelltest.txt" 2>&1
  then pass "(damaged) shortcuts and icons (shell.rs)"; else fail "shell.rs" "see $OUT/shelltest.txt"; fi
  if rustc --edition 2021 -O --test -o build/dev/certtest src/rust/src/cert.rs >"$OUT/certtest.txt" 2>&1 && build/dev/certtest >>"$OUT/certtest.txt" 2>&1; then pass "(damaged) certificates (cert.rs)"; else fail "cert.rs" "see $OUT/certtest.txt"; fi
  if rustc --edition 2021 -O --test -o build/dev/wfstest src/rust/src/wfs.rs >"$OUT/wfstest.txt" 2>&1 && build/dev/wfstest >>"$OUT/wfstest.txt" 2>&1; then pass "(damaged) sticks with Willows on them (wfs.rs)"; else fail "wfs.rs" "see $OUT/wfstest.txt"; fi
else skip "parts.rs, shell.rs, cert.rs, wfs.rs (Rust is not installed)"; fi
# pretend USB sticks with FAT12, FAT16, FAT32 and exFAT, written by Linux and QEMU (made once, then kept in build/dev/fat)
FAT=build/dev/fat; tools/dev/fatimages.sh >"$OUT/fatimages.txt" 2>&1; fats=
for i in fat12 fat16 fat32 exfat; do if [ -s $FAT/$i.img ] && [ -s $FAT/$i.txt ]; then fats="$fats${fats:+,}$PWD/$FAT/$i.img=$PWD/$FAT/$i.txt"; else skip "$i.img could not be made (see $OUT/fatimages.txt)"; fi; done
if [ -n "$pw" ]; then wait $pw; r=$?
  if [ $r = 0 ]; then pass "writing USB sticks: eight kinds, pulled out at any moment, whole for fsck (fatwrite.rs)"
  elif [ $r = 3 ]; then skip "fattest.sh (no dosfstools and exfatprogs: tools/dev/getfsck.sh)"; else fail "writing USB sticks (fattest.sh)" "see $OUT/fatwrite.txt"; fi
else skip "fattest.sh (Rust is not installed)"; fi
if command -v rustc >/dev/null && [ -n "$fats" ]; then
  if rustc --edition 2021 -O --test -o build/dev/fattest src/rust/src/fat.rs >"$OUT/fattest.txt" 2>&1 && FAT_IMAGES=$fats build/dev/fattest >>"$OUT/fattest.txt" 2>&1; then pass "reading USB sticks: FAT12 to exFAT, and damaged ones (fat.rs)"; else fail "fat.rs" "see $OUT/fattest.txt"; fi
else skip "fat.rs (needs Rust and the pretend sticks)"; fi

# ---- installing Willows on a drive inside the PC, and updating it. This runs beside the sections below, in machines of its own
#      (drive.py's VM=), and reports at the end. A stick with files on it is installed, by clicking, on a pretend SATA drive that has a
#      Linux on it; then, on copies of the result: the drive alone, with a newer stick plugged in to update from, and started from that
#      stick. Also a drive that cannot be written to, one that fails once while saving, and an old PC without AHCI: its IDE drive is at
#      the last of the controller's four places, beside an empty CD drive ----
INST=build/dev/tests-install; rm -rf "$INST"; mkdir -p "$INST"
note(){ printf '%s|%s|%s\n' "$1" "$2" "${3-}" >>"$INST/results"; }          # note PASS|FAIL WHAT [DETAIL]
vm(){ v=$1; shift; VM=$v timeout 200 python3 tools/dev/drive.py --reuse "$@" >>"$INST/drive-$v.log" 2>&1; r=$?; cp "build/dev/vm-$v/serial.txt" "$INST/serial-$v.txt" 2>/dev/null; return $r; }
disk(){ mkdir -p "build/dev/vm-$2"; cp --sparse=always "$1" "build/dev/vm-$2/test.img"; }                                                # disk IMAGE VM
files(){ rm -rf "$INST/files-$2"; python3 tools/dev/datafs.py "$1" extract "$INST/files-$2" >/dev/null 2>&1; }                            # files IMAGE NAME
version(){ dd if="$1" bs=512 skip=2046 count=1 status=none | tail -c +17 | tr -d '\0'; }
fst(){ [ "$(grep -c 'ALL TESTS PASSED' "$INST/files-$1/Documents/fstest.txt" 2>/dev/null)" = "$2" ]; }                                   # fst NAME BOOTS
savedarea(){ dd if="$1" bs=1M skip=60 count=100 status=none | cksum; }
UP='until:Starting winstall.exe[^!]*Starting winstall.exe:90'               # (the disks run fstest, winstall -update, winstall)
CLICK="at713,331 mb1 wait0.2 mb0 wait1"
install_tests(){
  truncate -s 20G "$INST/linux.img"; printf 'label: gpt\nsize=200M, type=C12A7328-F81F-11D2-BA4B-00A0C93EC93B\nsize=6G\nsize=2G\n' | sfdisk -q "$INST/linux.img"
  mke2fs -q -F -t ext4 -E offset=$((411648*512)) "$INST/linux.img" 6G >/dev/null 2>&1
  cp --sparse=always "$INST/linux.img" "$INST/pc.img"; cp --sparse=always "$INST/linux.img" "$INST/badpc.img"
  printf '[inject-error]\nevent = "none"\niotype = "write"\nerrno = "5"\nsector = "50000"\nonce = "off"\n' >"$INST/bad.conf"
  printf '[inject-error]\nevent = "none"\niotype = "write"\nerrno = "5"\nsector = "122880"\nonce = "on"\n' >"$INST/once.conf"
  disk "$INST/stick1.img" install; disk "$INST/stick1.img" baddrive; disk "$INST/stick1.img" ide; cp --sparse=always "$INST/linux.img" "$INST/pc-ide.img"
  ( PC=old IDE="2:cd,3:$INST/pc-ide.img" vm ide "$UP" wait3 $CLICK typeerase wait0.5 ret 'until:install. done|install!:60' wait1 shot1 at750,587 mb1 off:20; cp "$INST/serial-ide.txt" "$INST/serial-ide1.txt"; PC=ide IDE="2:cd,3:$INST/pc-ide.img" vm ide "$UP" wait4 ) &
  ( PC=modern SATA="$INST/pc.img" vm install "$UP" wait3 $CLICK typeeras ret wait1 shot1 typee wait0.5 ret 'until:install. done|install!:60' wait1 shot2 at750,587 mb1 off:20; echo $? >"$INST/off" ) &
  ( PC=modern SATA="blkdebug:$INST/bad.conf:$INST/badpc.img" vm baddrive "$UP" wait3 $CLICK typeerase ret 'until:install. done|install!:60' wait1 shot1 ) &
  wait
  L="$INST/serial-install.txt"; files "$INST/pc-ide.img" ide
  if grep -q 'install. done' "$INST/serial-ide1.txt" && grep -q 'started from PRETEND IDE DISK 3' "$INST/serial-ide.txt" && fst ide 2; then note PASS "installing on an IDE drive at the last place, and starting from it"
  else note FAIL "installing on an IDE drive" "see $INST/serial-ide1.txt and serial-ide.txt"; fi
  if grep -q 'install. done' "$L" && [ "$(cat "$INST/off")" = 0 ]; then note PASS "Install Willows: from a stick to a SATA drive"; else note FAIL "Install Willows" "see $L and build/dev/vm-install/*.png"; return; fi
  if grep -q 'install!. The drive did not take' "$INST/serial-baddrive.txt" && [ -z "$(dd if="$INST/badpc.img" bs=512 count=1 status=none | tr -d '\0')" ]; then note PASS "a broken drive is reported, and nothing starts from it"
  else note FAIL "installing on a broken drive" "see $INST/serial-baddrive.txt"; fi
  disk "$INST/pc.img" bios; disk "$INST/pc.img" uefi; disk "$INST/pc.img" once; disk "$INST/stick2.img" both
  cp --sparse=always "$INST/pc.img" "$INST/pc-both.img"; cp --sparse=always "$INST/stick2.img" "$INST/stick-bios.img"
  ( PC=sata STICK="$INST/stick-bios.img" vm bios "$UP" wait4; cp "$INST/serial-bios.txt" "$INST/serial-bios1.txt"; PC=sata vm bios "$UP" wait4 ) &      # updates itself from the stick; then starts the new version, alone
  ( PC=sata-uefi vm uefi "$UP" wait4 ) &
  ( PC=sata BADDISK="$INST/once.conf" vm once "$UP" wait6; cp "$INST/serial-once.txt" "$INST/serial-once1.txt"; PC=sata vm once "$UP" wait4 ) &
  ( PC=modern SATA="$INST/pc-both.img" vm both "$UP" wait4 ) &                                                                                         # started from the newer stick, which updates the drive
  wait
  new=$(version "$INST/stick2.img"); for v in bios uefi once both; do files "build/dev/vm-$v/test.img" $v; done
  if grep -q 'started from PRETEND SSD' "$INST/serial-uefi.txt" && fst uefi 2; then note PASS "the drive starts by itself (UEFI), with the files from the stick"; else note FAIL "starting from the installed drive (UEFI)" "see $INST/serial-uefi.txt"; fi
  if grep -q 'install. updating' "$INST/serial-bios1.txt" && [ "$(version build/dev/vm-bios/test.img)" = "$new" ] && grep -q "version $new" "$INST/serial-bios.txt" && fst bios 3; then note PASS "updating from a stick while running, files kept (BIOS)"
  else note FAIL "updating from a stick while running" "see $INST/serial-bios1.txt and serial-bios.txt"; fi
  if grep -q 'another copy of Willows: left alone' "$INST/serial-both.txt" && grep -q 'started from USB' "$INST/serial-both.txt" && [ "$(version "$INST/pc-both.img")" = "$new" ] && fst both 1 \
     && [ "$(savedarea "$INST/pc.img")" = "$(savedarea "$INST/pc-both.img")" ]; then note PASS "stick and drive in one PC: files go to the right one, the update changes no files"
  else note FAIL "stick and drive in one PC" "see $INST/serial-both.txt"; fi
  if ! grep -q 'ahci!.*writing.*failed after' "$INST/serial-once1.txt"; then note FAIL "a SATA write that fails once" "no write failed in this run, so nothing was tested: see $INST/serial-once1.txt"
  elif fst once 3; then note PASS "a SATA write that fails once is done again"; else note FAIL "a SATA write that fails once" "see $INST/serial-once.txt"; fi
  c=$(cat "$INST"/serial-*.txt | grep -c 'CPU exception\|\*\*\* PANIC'); if [ "$c" -eq 0 ]; then note PASS "no crash while installing"; else note FAIL "no crash while installing" "$c crash report(s) in $INST/"; fi
}
if [ -f /usr/share/edk2/x64/OVMF_CODE.4m.fd ] || [ -f /usr/share/OVMF/OVMF_CODE.fd ] || [ -f /usr/share/ovmf/x64/OVMF_CODE.fd ]; then
  mk "fstest >> /Documents/fstest.txt" "winstall -update" "winstall" && cp --sparse=always build/dev/test.img "$INST/stick1.img"; sleep 1
  mk "fstest >> /Documents/fstest.txt" "winstall -update" "winstall" && cp --sparse=always build/dev/test.img "$INST/stick2.img"
  install_tests >"$INST/log.txt" 2>&1 & INSTALL=$!
else INSTALL=""; fi

# ---- one boot runs every suite; each writes its report to C:\Documents ----
echo "API suites and network"
set -- "sleep 8" "apitest > /Documents/t1.txt" "apitest2 > /Documents/t2.txt" "apitest3 > /Documents/t3.txt" "nettest > /Documents/t4.txt" "wifi > /Documents/wifi.txt" "ls /System/firmware/qca9377 >> /Documents/wifi.txt"
end=nettest; [ -f apps/cxxtest.exe ] && { set -- "$@" "cxxtest > /Documents/t5.txt" "shelltest > /Documents/t6.txt"; end=shelltest; }
wow=0; [ -f apps/wowtest.exe ] && { wow=1; set -- "$@" "wowtest > /Documents/t7.txt"; end=wowtest; }
TESTDATA=$EMPTY tools/dev/mktest.sh "$@" >"$OUT/mktest.log" 2>&1 || { fail "making the test disk" "see $OUT/mktest.log"; exit 1; }
boot "until:< $end.exe exited:120" wait4 shot1                          # (wait4: changes are saved within 2 s)
cp build/dev/serial.txt "$OUT/serial-suites.txt" 2>/dev/null; cp build/dev/1.png "$OUT/suites.png" 2>/dev/null
python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk" >/dev/null 2>&1
suite(){                                                               # suite FILE NAME
  f="$OUT/disk/Documents/$1.txt"
  if [ ! -f "$f" ]; then fail "$2" "no report: it did not run or it crashed (see $OUT/serial-suites.txt)"; return; fi
  last=$(tail -n 1 "$f")
  case $last in
    *"ALL TESTS PASSED"*) pass "$2: ${last#*: }" ;;
    *) fail "$2: $last" "$(grep FAIL "$f" | head -5 | tr '\n' ';')" ;;
  esac
}
suite t1 apitest; suite t2 apitest2; suite t3 apitest3
if [ -f apps/cxxtest.exe ]; then suite t5 "cxxtest (C++ exceptions)"; suite t6 "shelltest (shortcuts, icons, the tray and the taskbar)"; else skip "cxxtest, shelltest (MinGW-w64 is not installed)"; fi
if [ $wow = 1 ]; then suite t7 "wowtest (a 32-bit program)"; else skip "wowtest (MinGW-w64 for i686 is not installed)"; fi
n=$(sed -n 's/.*-- \([0-9]*\) bytes received --.*/\1/p' "$OUT/disk/Documents/t4.txt" 2>/dev/null | tail -n 1)
if [ -n "$n" ] && [ "$n" -gt 0 ]; then pass "nettest: $n bytes over HTTP"; else fail "nettest" "$(tail -n 1 "$OUT/disk/Documents/t4.txt" 2>/dev/null) (no network from the VM?)"; fi
w="$OUT/disk/Documents/wifi.txt"; if grep -q 'no supported Wi-Fi card' "$w" 2>/dev/null; then pass "wifi says there is no card"; else fail "wifi without a card" "see $w"; fi
if [ ! -f build/firmware/System/firmware/qca9377/firmware.bin ]; then skip "Wi-Fi firmware (no linux-firmware on this PC)"
elif grep -q 'firmware.bin' "$w" 2>/dev/null && grep -q 'wifi. no supported card; the firmware is on this disk' "$OUT/serial-suites.txt"; then pass "the Wi-Fi driver finds its firmware on the disk"   # (from the Terminal, whose current folder is Documents)
else fail "Wi-Fi firmware on the disk" "see $w and $OUT/serial-suites.txt"; fi

# ---- the boot itself ----
echo "Boot"
S="$OUT/serial-suites.txt"
lang=$(grep -o 'Languages: .*' "$S" | head -n 1)
case $lang in
  "Languages: C++ ok, Rust ok") pass "kernel C++ and Rust self-tests" ;;
  *"C++ ok, Rust not built in"*) pass "kernel C++ self-test"; skip "kernel Rust (the x86_64-unknown-none Rust target is not installed)" ;;
  *) fail "kernel language self-tests" "${lang:-no Languages line in the serial log}" ;;
esac
if grep -q '\*\*\* PANIC' "$S"; then fail "no kernel panic" "$(grep -A1 '\*\*\* PANIC' "$S" | tail -n 1)"; else pass "no kernel panic"; fi
c=$(grep -c 'CPU exception' "$S"); if [ "$c" -eq 0 ]; then pass "no program crashed"; else fail "no program crashed" "$c crash report(s) in $S"; fi

# ---- saved files survive reboots: fstest checks every file the previous boot wrote, then creates, rewrites (smaller, bigger, too
#      big for their record) and deletes files at random; four boots of the same disk, starting from a packed (format 2) area ----
echo "Saved files"
mk "fstest >> /Documents/fstest.txt" "shutdown"
off=0; for b in 1 2 3 4; do boot off:60 && off=$((off+1)); done
if [ $off = 4 ]; then pass "shutdown turns the PC off"; else fail "shutdown turns the PC off" "only in $off of 4 boots"; fi
python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-fs" >/dev/null 2>&1
f="$OUT/disk-fs/Documents/fstest.txt"; ok=$(grep -c "ALL TESTS PASSED" "$f" 2>/dev/null)
if [ "$ok" = 4 ]; then pass "files survive 4 reboots: $(tail -n 1 "$f" | sed 's/.*boot [0-9]*: //; s/; ALL.*//') each"
else fail "files survive reboots ($ok of 4 boots passed)" "$(grep -v PASSED "$f" 2>/dev/null | head -3 | tr '\n' ';')"; fi

# ---- the registry survives a reboot: the same commands run at both boots; the second boot's query must see the first boot's values ----
echo "Registry"
K=HKCU/Software/WillowsTest
mk "reg query $K >> /Documents/reg.txt" "reg add $K /v Num /t REG_DWORD /d 42" "reg add $K/Sub /v Str /d persisted" \
  "reg add HKLM/HARDWARE/WillowsTest /v Gone /d x" "shutdown"
boot off:60; boot off:60
python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-reg" >/dev/null 2>&1
r="$OUT/disk-reg/Documents/reg.txt"
if grep -q 'Num .*REG_DWORD .*0x2a (42)' "$r" 2>/dev/null && grep -q 'WillowsTest\\Sub' "$r"; then pass "registry values survive a reboot"
else fail "registry values survive a reboot" "$(tr '\n' ' ' <"$r" 2>/dev/null | cut -c1-200)"; fi
if grep -aq 'WillowsTest' "$OUT/disk-reg/System/registry.dat" 2>/dev/null && ! grep -aq 'Gone' "$OUT/disk-reg/System/registry.dat"; then pass "registry.dat saved, HKLM\\HARDWARE left out"
else fail "registry.dat saved, HKLM\\HARDWARE left out" "see $OUT/disk-reg/System/registry.dat"; fi

# ---- sound: an HD Audio card whose output QEMU records; Beep, waveOut (soundtest) and PlaySound (a WAV file) must come out of it at
#      the right pitch and length ----
echo "Sound"
AUD=build/dev/testdata-sound; rm -rf "$AUD"; mkdir -p "$AUD/Documents"
python3 - "$AUD/Documents/tone.wav" <<'PY'
import math, struct, sys, wave                              # 0.8 s of 660 Hz, 44.1 kHz stereo 16-bit
w = wave.open(sys.argv[1], "wb"); w.setnchannels(2); w.setsampwidth(2); w.setframerate(44100)
w.writeframes(b"".join(struct.pack("<hh", v, v) for v in (int(9000 * math.sin(2 * math.pi * 660 * i / 44100)) for i in range(35280)))); w.close()
PY
rm -f build/dev/audio.wav build/dev/test.img
if TESTDATA=$AUD tools/dev/mktest.sh "sleep 2" "beep 440 1000" "sleep 1" "soundtest > /Documents/sound.txt" "sleep 1" "play /Documents/tone.wav" "sleep 2" "shutdown" >>"$OUT/mktest.log" 2>&1; then
  AUDIO=1 timeout 300 python3 tools/dev/drive.py --reuse off:60>>"$OUT/drive.log" 2>&1
  cp build/dev/serial.txt "$OUT/serial-sound.txt"; python3 tools/dev/wavcheck.py > "$OUT/sound.txt" 2>&1
  python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-sound" >/dev/null 2>&1
  if grep -q "Sound: HD Audio" "$OUT/serial-sound.txt"; then pass "HD Audio card found and set up"; else fail "HD Audio" "see $OUT/serial-sound.txt"; fi
  st=$(tail -n 1 "$OUT/disk-sound/Documents/sound.txt" 2>/dev/null)
  case $st in *"ALL TESTS PASSED"*) pass "waveOut: ${st#soundtest: }" ;; *) fail "waveOut (soundtest)" "$(grep FAIL "$OUT/disk-sound/Documents/sound.txt" 2>/dev/null | tr '\n' ';')$st" ;; esac
  # wavcheck lines: "sound at T s for D s: peak P, F Hz" -> each expected tone (frequency, length) within a few percent
  python3 - "$OUT/sound.txt" <<'PY' && pass "Beep, waveOut and PlaySound come out at the right pitch and length" || fail "sound output" "see $OUT/sound.txt"
import re, sys
got = [(float(d), int(f)) for d, f in re.findall(r"for ([\d.]+) s: peak \d+, (\d+) Hz", open(sys.argv[1]).read())]
want = [(1.0, 440), (2.0, 551), (0.8, 660)]
ok = len(got) == 3 and all(abs(d - wd) < 0.1 and abs(f - wf) <= wf * 0.02 for (d, f), (wd, wf) in zip(got, want))
print(got); sys.exit(0 if ok else 1)
PY
else fail "making the sound test disk" "see $OUT/mktest.log"; fi

# ---- a laptop: a pretend battery (tools/dev/battery.asl: 64 %, then charging) with an embedded controller that never answers. The
#      Start menu's System log (with the mouse only) saves the kernel log, and the power button turns the PC off. The keyboard's and
#      mouse's interrupts are cut off first (masked in the 8259s, which needs QEMU's own instead of KVM's): both must keep working ----
echo "Laptop"
if mk "sleep 1"; then
  QEMU_EXTRA="-machine kernel-irqchip=split -acpitable file=$PWD/tools/dev/battery.aml" boot 'until:acpi. battery 0:40' wait1 'mon:o /b 0x21 0xfa' 'mon:o /b 0xa1 0xff' \
    'typeecho typed without interrupts > /Documents/ps2.txt' ret wait1 at41,686 mb1 wait0.3 mb0 wait1 at271,526 mb1 wait0.3 mb0 wait4 shot1 mon:system_powerdown wait1.5 shot2 mon:system_powerdown off:20; off=$?
  cp build/dev/serial.txt "$OUT/serial-laptop.txt"; cp build/dev/1.png "$OUT/laptop.png" 2>/dev/null; cp build/dev/2.png "$OUT/laptop-power.png" 2>/dev/null
  python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-laptop" >/dev/null 2>&1; l="$OUT/disk-laptop/Documents/system-log.txt"
  if grep -q 'interrupt was missed' "$OUT/serial-laptop.txt" && grep -q 'typed without interrupts' "$OUT/disk-laptop/Documents/ps2.txt" 2>/dev/null; then pass "PS/2 keyboard and mouse survive missed interrupts"; else fail "PS/2 keyboard and mouse after a missed interrupt" "see $OUT/serial-laptop.txt"; fi
  if grep -q 'battery 0: state 1, 3200 left of 5000' "$OUT/serial-laptop.txt"; then pass "battery read through ACPI ($OUT/laptop.png)"; else fail "battery" "see $OUT/serial-laptop.txt"; fi
  if grep -aq '^Willows ' "$l" 2>/dev/null && grep -aq 'battery 0: state 1' "$l"; then pass "System log (dmesg) shows and saves the kernel log"; else fail "System log" "no kernel log in $l"; fi
  if [ $off = 0 ] && [ "$(grep -c 'acpi. power button' "$OUT/serial-laptop.txt")" = 2 ]; then pass "the power button shuts down when pressed twice"; else fail "power button" "see $OUT/serial-laptop.txt"; fi
  if grep -q 'CPU exception\|\*\*\* PANIC' "$OUT/serial-laptop.txt"; then fail "no crash on the laptop" "see $OUT/serial-laptop.txt"; else pass "no crash on the laptop"; fi
fi

# ---- the tray's panel on the same laptop: a Wi-Fi network from a pretend list (System\wifi-pretend.cfg; the real driver is wifitest's),
#      first with a wrong password, the brightness through ACPI (its key, then the slider) and the volume key, saved for the next start ----
echo "Tray panel"
TRAY=build/dev/testdata-tray; rm -rf "$TRAY"; mkdir -p "$TRAY/System"; echo on > "$TRAY/System/wifi-pretend.cfg"; rm -f build/dev/test.img
if TESTDATA=$TRAY tools/dev/mktest.sh "sleep 1" >>"$OUT/mktest.log" 2>&1; then
  QEMU_EXTRA="-acpitable file=$PWD/tools/dev/battery.aml" boot 'until:screen brightness:40' wait1 at1220,686 mb1 wait0.2 mb0 'until:pretend job 1. done:10' wait0.5 \
    at1050,520 mb1 wait0.2 mb0 wait0.5 typewrongpass ret 'until:job 2. the access point:10' wait0.5 typepassword ret 'until:job 2. done:10' wait0.5 shot1 \
    'until:LCDP reports 86:15' wait0.5 at1000,394 mb1 wait0.3 mb0 wait0.5 esc volumeup wait3 mon:system_powerdown wait1 mon:system_powerdown off:20
  T="$OUT/serial-tray.txt"; cp build/dev/serial.txt "$T"; cp build/dev/1.png "$OUT/tray.png" 2>/dev/null
  python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-tray" >/dev/null 2>&1
  if grep -q 'job 2: the access point does not accept' "$T" && grep -q 'job 2: done' "$T"; then pass "Wi-Fi list: a wrong password is reported, the right one connects ($OUT/tray.png)"; else fail "Wi-Fi list" "see $T"; fi
  if grep -q 'screen brightness 70: no error' "$T" && [ "$(grep -c 'screen brightness [0-9]*: no error' "$T")" -ge 2 ]; then pass "brightness key and slider"; else fail "brightness" "see $T"; fi
  if grep -q '^volume=75' "$OUT/disk-tray/System/settings.cfg" 2>/dev/null; then pass "the volume key works and the volume is saved"; else fail "volume" "see $OUT/disk-tray/System/settings.cfg"; fi
  if grep -aq 'wrongpass' "$T"; then fail "Wi-Fi passwords stay out of the log" "see $T"; else pass "Wi-Fi passwords stay out of the log"; fi
  if grep -q 'CPU exception\|\*\*\* PANIC' "$T"; then fail "no crash in the tray" "see $T"; else pass "no crash in the tray"; fi
else fail "making the tray test disk" "see $OUT/mktest.log"; fi

# ---- a PC like current ones: UEFI firmware, no PS/2 controller, keyboard, mouse and the boot disk on USB (xHCI). Two boots of
#      the USB stick: typed text and fstest's files must be saved to it; the second boot has the keyboard and mouse behind a hub ----
echo "Modern PC (UEFI, USB only)"
ovmf=""; for f in /usr/share/edk2/x64/OVMF_CODE.4m.fd /usr/share/OVMF/OVMF_CODE.fd /usr/share/ovmf/x64/OVMF_CODE.fd; do [ -f "$f" ] && ovmf=$f; done
if [ -z "$ovmf" ]; then skip "UEFI and USB (OVMF is not installed)"
else
  mk "fstest >> /Documents/fstest.txt"
  rm -f build/dev/ovmf_vars.fd
  # (the keyboard and mouse are set up again 3 s after the desktop appears, wake_silent in usb.c; then the keyboard drops out and comes back)
  boot_pc modern 'until:< fstest.exe exited:90' 'until:port 7. silent since boot:20' wait2 'typeecho typed on a usb keyboard >> /Documents/usb.txt' ret wait2 mon:device_del\ ukbd 'until:disconnected after:10' wait1 'mon:device_add usb-kbd,bus=xhci.0,id=ukbd' wait3 'typeecho typed after it came back >> /Documents/usb.txt' ret wait4 at41,686 mb1 wait0.3 mb0 wait2 shot1
  cp build/dev/serial.txt "$OUT/serial-usb1.txt"; cp build/dev/1.png "$OUT/usb-start-menu.png" 2>/dev/null
  # (behind the hub: a second keyboard at full speed, as most real ones are, plugged in while running, and an absolute pointer, which has no boot protocol)
  boot_pc modern-hub 'until:< fstest.exe exited:90' 'until:usb. controller 0 port 1 :40' 'mon:device_add usb-tablet,bus=xhci.0,port=3' 'mon:device_add usb-kbd,bus=xhci.0,port=4.3,usb_version=1' wait4 'typeecho typed behind the hub >> /Documents/usb.txt' ret wait4; cp build/dev/serial.txt "$OUT/serial-usb2.txt"
  python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-usb" >/dev/null 2>&1
  S1="$OUT/serial-usb1.txt" S2="$OUT/serial-usb2.txt"
  if grep -q 'Multiboot 2' "$S1" && grep -q 'no PS/2 controller' "$S1"; then pass "boots with UEFI firmware and no PS/2 controller"; else fail "UEFI boot" "see $S1"; fi
  if grep -q 'saved files on the USB drive' "$S1" && grep -q 'saved files on the USB drive' "$S2"; then pass "saved files go to the USB stick"; else fail "USB stick as the saved-files disk" "see $S1"; fi
  if grep -q 'typed on a usb keyboard' "$OUT/disk-usb/Documents/usb.txt" 2>/dev/null; then pass "USB keyboard types"; else fail "USB keyboard" "no typed text in C:\\Documents\\usb.txt"; fi
  if grep -q 'silent since boot' "$S1" && grep -q 'typed after it came back' "$OUT/disk-usb/Documents/usb.txt" 2>/dev/null; then pass "USB keyboard set up again when silent, and after dropping out"; else fail "USB keyboard dropping out" "see $S1"; fi
  if grep -q 'hub' "$S2" && grep -q 'USB: mouse connected' "$S2" && grep -q 'typed behind the hub' "$OUT/disk-usb/Documents/usb.txt" 2>/dev/null; then pass "USB mouse and a hot-plugged keyboard behind a hub"; else fail "USB hub" "see $S2"; fi
  if grep -q 'interface 0: tablet' "$S2"; then pass "USB pointer without the boot protocol"; else fail "USB tablet" "see $S2"; fi
  if grep -aq '\[usb\] controller 0 port 1 .* in use' "$OUT/disk-usb/System/boot-log.txt" 2>/dev/null; then pass "the kernel log is saved to the stick by itself"; else fail "saved boot log" "nothing in $OUT/disk-usb/System/boot-log.txt"; fi
  ok=$(grep -c "ALL TESTS PASSED" "$OUT/disk-usb/Documents/fstest.txt" 2>/dev/null)
  if [ "$ok" = 2 ]; then pass "files on the USB stick survive a reboot"; else fail "files on the USB stick ($ok of 2 boots passed)" "see $OUT/disk-usb/Documents/fstest.txt"; fi
  c=$(cat "$S1" "$S2" | grep -c 'CPU exception\|\*\*\* PANIC'); if [ "$c" -eq 0 ]; then pass "no crash on the modern PC"; else fail "no crash on the modern PC" "$c crash report(s) in $S1 / $S2"; fi
  # a stick that takes a second for every write: saving must not hold up the desktop, and turning off must wait until all is written
  mk "sleep 4" "echo first > /Documents/slow1.txt" "sleep 5" "echo second > /Documents/slow2.txt" "sleep 5" "shutdown"
  boot_pc modern 'until:desktop after:60' 'mon:block_set_io_throttle stick 0 0 0 0 0 1' off:90; r=$?
  S3="$OUT/serial-slowstick.txt"; cp build/dev/serial.txt "$S3"; python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-slow" >/dev/null 2>&1
  if ! grep -q 'took [0-9]* ms to write' "$S3"; then fail "slow USB stick" "the stick was not slow in this run, so nothing was tested: see $S3"
  elif sed '1,/desktop after/d' "$S3" | grep -q '\[stall\]\|held everything up'; then fail "slow USB stick: the desktop stood still while saving" "see $S3"
  elif [ $r = 0 ] && grep -q first "$OUT/disk-slow/Documents/slow1.txt" && grep -q second "$OUT/disk-slow/Documents/slow2.txt"; then pass "a slow USB stick does not hold up the desktop, and nothing is lost at shutdown"
  else fail "slow USB stick: files missing after the shutdown" "see $S3"; fi
fi

# ---- the desktop under load, three machines at once: many busy threads (latencytest load: nobody may wait long, and everybody gets a
#      share of the CPU), and files read from a slow disk (a write takes a second) while others are still being written to it: the
#      desktop goes on and the copies are right, on a USB stick and on a SATA drive ----
echo "Under load"
LOAD=build/dev/testdata-load; rm -rf "$LOAD"; mkdir -p "$LOAD/Documents"; for n in 1 2 3; do head -c 1500000 /dev/urandom >"$LOAD/Documents/big$n.bin"; done
loadvm(){ v=$1 p=$2; shift 2; mkdir -p "build/dev/vm-$v"; mv build/dev/test.img "build/dev/vm-$v/test.img"
  ( PC=$p VM=$v timeout 200 python3 tools/dev/drive.py --reuse "$@" >>"$OUT/drive-$v.log" 2>&1; echo $? >"$OUT/off-$v"; cp "build/dev/vm-$v/serial.txt" "$OUT/serial-$v.txt"
    python3 tools/dev/datafs.py "build/dev/vm-$v/test.img" extract "$OUT/disk-$v" >/dev/null 2>&1; rm -f "build/dev/vm-$v/test.img"; : >"$OUT/done-$v" ) & }   # loadvm VM PC STEPS: takes the test disk just made
stood(){ sed '1,/desktop after/d' "$OUT/serial-$1.txt" | grep -q '\[stall\]\|held everything up\|\[freeze'; }
mk "sleep 2" "latencytest load 8 > /Documents/load.txt" "latencytest programs > /Documents/programs.txt" "shutdown" && loadvm load "" off:90
copies(){ rm -f build/dev/test.img; TESTDATA=$LOAD tools/dev/mktest.sh "sleep 4" "cp /Documents/big1.bin /Documents/copy1.bin" "sleep 4" "cp /Documents/big2.bin /Documents/copy2.bin" "sleep 4" "cp /Documents/big3.bin /Documents/copy3.bin" "shutdown" >>"$OUT/mktest.log" 2>&1; }
slow="usb sata"; [ -z "$ovmf" ] && slow=sata
for d in $slow; do case $d in usb) dev=stick pc=modern ;; *) dev=sata0 pc=sata ;; esac
  if copies; then loadvm slow$d $pc 'until:desktop after:60' "mon:block_set_io_throttle $dev 0 0 0 0 0 1" off:120; else fail "making the slow $d disk" "see $OUT/mktest.log"; fi; done
# a Save window and a message box stay open longer than FREEZE_MS (proc.c): a second terminal works meanwhile, and nothing is closed as "frozen"
mk "notes" && loadvm save "" 'until:Starting notes:60' wait3 typehallo wait1 ctrl-s wait1 typebox.txt ctrl-shift-t wait2 'typeecho meanwhile > /Documents/while.txt' ret wait42 shot1 \
  typeexit ret wait1 ret wait1 typex wait1 at831,87 mb1 wait0.3 mb0 wait1 shot2 y wait2 ctrl-shift-t wait2 typeshutdown ret off:30
mk "hello > /Documents/hello.txt" "shutdown" && loadvm msgbox "" 'until:Starting hello:60' wait3 ctrl-shift-t wait2 'typeecho meanwhile > /Documents/while.txt' ret wait42 shot1 typeexit ret wait1 ret off:30
# Settings: a picture as the wallpaper, an accent colour and a 12-hour clock chosen with the mouse; all of it must still be there after a restart (shot2)
LOOK=build/dev/testdata-look; rm -rf "$LOOK"; mkdir -p "$LOOK/Documents"; rm -f build/dev/test.img
ffmpeg -v error -y -f lavfi -i color=c=0xC8283C:s=1600x450 -f lavfi -i color=c=0x143CB4:s=1600x450 -filter_complex vstack -frames:v 1 "$LOOK/Documents/photo.jpg"
if TESTDATA=$LOOK tools/dev/mktest.sh "settings" >>"$OUT/mktest.log" 2>&1; then mkdir -p build/dev/vm-look; mv build/dev/test.img build/dev/vm-look/test.img
  ( d="timeout 200 python3 tools/dev/drive.py --reuse"; export VM=look
    $d 'until:Starting settings:60' wait3 at413,630 mb1 wait0.3 mb0 wait1 typephoto.jpg ret wait3 $(printf 'wheel-1 %.0s' $(seq 15)) wait0.5 at771,315 mb1 wait0.3 mb0 wait0.5 at921,605 mb1 wait0.3 mb0 wait0.5 shot1 \
      down down down down down down wait0.5 at904,300 mb1 wait0.3 mb0 wait0.5 ctrl-shift-t wait2 typeshutdown ret off:30 >>"$OUT/drive-look.log" 2>&1; echo $? >"$OUT/off-look"; cp build/dev/vm-look/serial.txt "$OUT/serial-look1.txt"
    $d 'until:Starting settings:60' wait3 shot2 >>"$OUT/drive-look.log" 2>&1; cp build/dev/vm-look/serial.txt "$OUT/serial-look.txt"; cp build/dev/vm-look/2.png "$OUT/settings.png"
    python3 tools/dev/datafs.py build/dev/vm-look/test.img extract "$OUT/disk-look" >/dev/null 2>&1; rm -f build/dev/vm-look/test.img; : >"$OUT/done-look" ) &
else fail "making the Settings test disk" "see $OUT/mktest.log"; fi
# a program's message, tray icon and its menu, clicked; then pinning it with a right click on its place in the taskbar (Notes, Terminal, Shell test)
shellvm=; if [ -f apps/shelltest.exe ] && mk "shelltest gui"; then shellvm=shell
  loadvm shell "" 'until:shelltest gui:60' wait0.5 at1100,600 wait0.5 mb1 wait0.2 mb0 wait0.8 at1068,685 mb1 wait0.2 mb0 wait0.8 mb2 wait0.2 mb0 wait0.8 at1000,550 mb1 wait0.2 mb0 wait0.8 \
    at690,684 mb2 wait0.3 mb0 wait1 shot2 at760,585 mb1 wait0.3 mb0 wait1 at690,684 mb2 wait0.3 mb0 wait1 at760,553 mb1 wait0.3 mb0 wait1 shot1 ctrl-shift-t wait2 typeshutdown ret off:30; fi
# the screen's size, chosen in Settings (screen.c): on a BIOS PC it is kept and must still be there after another restart; on a UEFI PC nobody
# answers, so the old one must be back
screenvms=
if mk "settings display"; then screenvms=screen; loadvm screen "" 'until:settings display:60' wait3 at891,292 mb1 wait0.2 mb0 wait0.8 by35,62 mb1 wait0.2 mb0 'until:started with size 1:60' wait4 ret wait2 mon:system_reset 'until:(?s)started with size 1.*started with size 1:60' wait2 shot1; fi
if [ -n "$ovmf" ] && mk "settings display"; then screenvms="$screenvms screenefi"; loadvm screenefi modern 'until:settings display:60' wait4 at788,292 mb1 wait0.2 mb0 wait0.8 by106,62 mb1 wait0.2 mb0 'until:started with size 2:60' wait4 mon:system_reset 'until:(?s)started with size 2.*started with size 0:60' wait1; fi
# Russian (lang.c), chosen in Settings with the mouse: a text and a file's name typed with Alt+Shift, then a restart; programs must be told Russian then
langvm=; if mk "apitest3 language > /Documents/language.txt" "settings keyboard"; then langvm=lang
  loadvm lang "" 'until:settings keyboard:60' wait3 at903,230 mb1 wait0.2 mb0 wait1 ctrl-shift-t wait2 'typeecho ' mon:sendkey\ alt-shift wait0.3 typeghbdtn mon:sendkey\ alt-shift wait0.3 'type > /Documents/' \
    mon:sendkey\ alt-shift wait0.3 typevbh mon:sendkey\ alt-shift wait0.3 ret wait4 mon:system_reset 'until:(?s)settings keyboard.*settings keyboard:60' wait3 shot1 ctrl-shift-t wait2 typeshutdown ret off:30; fi
# the taskbar (bar.inc): what programs are told with it at each side, then the left side and light glass chosen in Settings, which must still be so after
# a restart. And the keyboard layouts: with one, Alt+Shift changes nothing (q stays q); with French turned on, it does (q is a)
barvm=; if mk "apitest3 taskbar > /Documents/taskbar.txt" "settings taskbar"; then barvm=bar
  loadvm bar "" 'until:settings taskbar:60' wait3 at810,230 mb1 wait0.2 mb0 wait0.8 at675,581 mb1 wait0.2 mb0 wait0.8 ctrl-shift-t wait2 'typeecho ' mon:sendkey\ alt-shift wait0.3 'typeq > /Documents/one.txt' ret wait0.5 typeexit ret wait1 \
    at180,400 mb1 wait0.2 mb0 wait0.8 at920,395 mb1 wait0.2 mb0 wait0.8 ctrl-shift-t wait2 'typeecho ' mon:sendkey\ alt-shift wait0.3 typeq mon:sendkey\ alt-shift wait0.3 'type > /Documents/two.txt' ret wait4 \
    mon:system_reset 'until:(?s)settings taskbar.*settings taskbar:60' wait3 shot1 ctrl-shift-t wait2 typeshutdown ret off:30; fi
# Windows' encryption (Schannel, crypt32) and what git's helpers need, against github.com and a server of our own on this PC
tlsvm=; if [ -f apps/tlstest.exe ] && command -v openssl >/dev/null && mk "sleep 4" "tlstest local > /Documents/tls.txt" "shutdown"; then tlsvm=tls
  python3 tools/dev/tls_server.py 200 >"$OUT/tls_server.txt" 2>&1 & tlsserver=$!; loadvm tls "" off:90; fi
# updates from the internet (update.c), from a web server on this PC: bad ones refused, a good one installed, which then runs, finds nothing newer and
# still has the programs and the firmware that are not in an update. And one during which the PC is shut down: it is finished first
updvm=; UPD=$OUT/update; UK=${UPDATE_KEY:-$HOME/.config/willows/update-key.pem}
U="update http://10.0.2.2:8129"
if [ -f "$UK" ] && command -v debugfs >/dev/null && command -v openssl >/dev/null; then
  if mk "sleep 4" "$U/good/" && mkdir -p build/dev/vm-updoff && mv build/dev/test.img build/dev/vm-updoff/test.img &&
     mk "sleep 4" "$U/none/ >> /Documents/u.txt" "$U/forged/ >> /Documents/u.txt" "$U/altered/ >> /Documents/u.txt" "$U/older/ >> /Documents/u.txt" "$U/short/ >> /Documents/u.txt" "$U/damaged/ >> /Documents/u.txt" "$U/good/ >> /Documents/u.txt" "fastfetch > /Documents/ff.txt" "sleep 3" "shutdown"; then
    printf 'set wres=0\n' | dd of=build/dev/test.img bs=512 seek=2045 conv=notrunc,sync status=none; mkdir -p build/dev/vm-update; mv build/dev/test.img build/dev/vm-update/test.img
    sleep 1.1                                                                  # (the update has to be newer, and its time is in seconds)
    if tools/dev/updatefiles.sh "$UPD" >"$OUT/updatefiles.txt" 2>&1; then updvm="update updoff"
      ( cd "$UPD" && exec python3 -m http.server 8129 --bind 127.0.0.1 ) >"$OUT/update_server.txt" 2>&1 & updserver=$!
      ( d="timeout 200 python3 tools/dev/drive.py --reuse"; export VM=update; for b in 1 2; do $d off:100 >>"$OUT/drive-update.log" 2>&1; echo $? >"$OUT/off-update$b"; cp build/dev/vm-update/serial.txt "$OUT/serial-update$b.txt"; done
        python3 tools/dev/datafs.py build/dev/vm-update/test.img extract "$OUT/disk-update" >/dev/null 2>&1; dd if=build/dev/vm-update/test.img of="$OUT/update-gap.bin" bs=512 skip=2045 count=2 status=none; rm -f build/dev/vm-update/test.img; : >"$OUT/done-update" ) &
      ( d="timeout 200 python3 tools/dev/drive.py --reuse"; export VM=updoff
        $d 'until:updating disk:60' 'mon:block_set_io_throttle ide0-hd0 0 0 4000000 0 0 0' 'until:are not in the update stay:60' ctrl-shift-t wait1.5 typeshutdown ret off:60 >>"$OUT/drive-updoff.log" 2>&1; echo $? >"$OUT/off-updoff"; cp build/dev/vm-updoff/serial.txt "$OUT/serial-updoff.txt"
        $d 'until:< update.*|desktop after:60' wait12 >>"$OUT/drive-updoff.log" 2>&1; cp build/dev/vm-updoff/serial.txt "$OUT/serial-updoff2.txt"; dd if=build/dev/vm-updoff/test.img of="$OUT/updoff-gap.bin" bs=512 skip=2045 count=2 status=none; rm -f build/dev/vm-updoff/test.img; : >"$OUT/done-updoff" ) &
    else fail "making updates" "see $OUT/updatefiles.txt"; fi; fi; fi
# Ctrl+Alt+Shift+F12 is the panic screen at once, also while the kernel itself hangs (long before the 40 s after which it notices), with a USB keyboard
keyvm=; if mk "panic hang"; then keyvm=key; kpc=; [ -n "$ovmf" ] && kpc=modern
  loadvm key "$kpc" 'until:nothing else has run for 5 s:60' mon:sendkey\ ctrl-alt-shift-f12 'until:\*\*\* PANIC:10' wait2 shot1; fi
# PCs from before USB 3 (usb2.inc): started from a stick on an EHCI controller, keyboard and mouse on UHCI; the keyboard is swapped for a
# high-speed one and back. Then the same with a hub, and with a second stick, on which every file is read
oldvms=
if mk "fstest > /Documents/fstest.txt" "apitest3 > /Documents/t3.txt"; then oldvms=old                 # (apitest3: this PC's CPU has no RDRAND)
  loadvm old old 'until:< fstest.exe exited:60''until:port 2. silent since boot:20' wait3 'typeecho typed on old usb > /Documents/u1.txt' ret wait2 mon:device_del\ ukbd wait2 'mon:device_add usb-kbd,bus=ehci.0,port=5,id=k2' wait3 'typeecho high speed > /Documents/u2.txt' ret wait2 \
    mon:device_del\ k2 wait2 'mon:device_add usb-kbd,bus=ehci.0,port=3,id=k3,usb_version=1' wait3 'typeecho back again > /Documents/u3.txt' ret wait2 typeshutdown ret off:30; fi
if [ -s $FAT/fat32.txt ] && mk "usbtest wait D: 1 60 > /Documents/wait.txt" "usbtest check D: > /Documents/check.txt" "usbtest list D: C:\\Documents\\list.txt > /Documents/wait.txt"; then oldvms="$oldvms oldhub"
  export QEMU_EXTRA="-blockdev driver=raw,node-name=s1,read-only=on,file.driver=file,file.filename=$PWD/$FAT/fat32.img"
  loadvm oldhub old-hub 'until:desktop after:60' wait2 'mon:device_add usb-storage,bus=ehci.0,port=5,drive=s1,id=u1' 'until:usbtest.exe exited[^!]*usbtest.exe exited[^!]*usbtest.exe exited:60' wait2 'typeecho behind a hub > /Documents/u1.txt' ret wait2 typeshutdown ret off:30; unset QEMU_EXTRA; fi
# a big program on a slow disk, double-clicked again and again: it starts once, and the desktop goes on. Then a file from a USB drive in its Open window
startvm=; BIG=build/dev/testdata-start; rm -rf "$BIG"; mkdir -p "$BIG/Desktop" "$BIG/Documents"; rm -f build/dev/test.img
if [ -s $FAT/fat32.txt ] && x86_64-w64-mingw32-g++ -O2 -static -s -mwindows -o "$BIG/Desktop/Big.exe" tools/dev/opentest.cpp -lcomdlg32 -lshell32 -lole32 -luuid 2>/dev/null; then
  truncate -s 60M "$BIG/Desktop/Big.exe"; dbl="mb1 wait0.05 mb0 wait0.05 mb1 wait0.05 mb0"
  if TESTDATA=$BIG tools/dev/mktest.sh "exit" >>"$OUT/mktest.log" 2>&1; then startvm=start
    export QEMU_EXTRA="-device qemu-xhci,id=x2 -blockdev driver=raw,node-name=s1,read-only=on,file.driver=file,file.filename=$PWD/$FAT/fat32.img -device usb-storage,bus=x2.0,drive=s1"
    loadvm start "" 'until:desktop after:60' wait3 'mon:block_set_io_throttle ide0-hd0 0 15000000 0 0 0 0' at62,50 $dbl wait0.5 shot1 $dbl wait0.5 $dbl 'until:Big. [0-9]* ms from:60' wait1 \
      at340,285 mb1 wait0.2 mb0 wait1 at520,357 mb1 wait0.2 mb0 wait0.5 shot2 at848,534 mb1 wait0.2 mb0 wait1 ctrl-shift-t wait2 typeshutdown ret off:60; unset QEMU_EXTRA
  else fail "making the disk for the slow start" "see $OUT/mktest.log"; fi; fi
# more CPU cores (smp.c): all of them start and run programs, on a BIOS PC and on a UEFI one, and everything else works as before
CORES=build/dev/testdata-cores; rm -rf "$CORES"; mkdir -p "$CORES/System"; echo all >"$CORES/System/cores.cfg"
cores(){ rm -f build/dev/test.img; TESTDATA=$CORES tools/dev/mktest.sh "sleep 2" "smptest > /Documents/c0.txt" "apitest > /Documents/c1.txt" "apitest2 > /Documents/c2.txt" "apitest3 > /Documents/c3.txt" "cxxtest > /Documents/c4.txt" "shelltest > /Documents/c5.txt" "wowtest > /Documents/c6.txt" "latencytest load 4 > /Documents/load.txt" "shutdown" >>"$OUT/mktest.log" 2>&1; }
corevms="cores4"; [ -n "$ovmf" ] && corevms="cores4 cores8"
for v in $corevms; do case $v in cores4) pc= ;; *) pc=modern ;; esac
  if cores; then export CPUS=${v#cores}; loadvm $v "$pc" off:150; unset CPUS; else fail "making the disk for $v" "see $OUT/mktest.log"; fi; done
# the kernel's lock and the gates in front of its functions, on one core: every API suite
GATES=build/dev/testdata-gates; rm -rf "$GATES"; mkdir -p "$GATES/System"; echo gates >"$GATES/System/cores.cfg"; rm -f build/dev/test.img
if TESTDATA=$GATES tools/dev/mktest.sh "sleep 2" "apitest > /Documents/g1.txt" "apitest2 > /Documents/g2.txt" "apitest3 > /Documents/g3.txt" "cxxtest > /Documents/g4.txt" "shelltest > /Documents/g5.txt" "wowtest > /Documents/g6.txt" "latencytest load 4 > /Documents/load.txt" "shutdown" >>"$OUT/mktest.log" 2>&1
then loadvm gates "" off:120; else fail "making the disk for the gates" "see $OUT/mktest.log"; fi
for v in load save msgbox look gates $startvm $shellvm $screenvms $langvm $barvm $tlsvm $updvm $keyvm $oldvms $corevms $(for d in $slow; do echo slow$d; done); do n=0; while [ ! -f "$OUT/done-$v" ] && [ $n -lt 220 ]; do sleep 1; n=$((n+1)); done; done      # (not wait: the installer's machines are still running)
for v in $oldvms; do s="$OUT/serial-$v.txt" c="$OUT/disk-$v/Documents"; ok=1
  case $v in old) what="USB 2 and older controllers: start from a stick, save on it, swap keyboards"
      grep -q 'ALL TESTS PASSED' "$c/fstest.txt" 2>/dev/null && grep -q 'ALL TESTS PASSED' "$c/t3.txt" 2>/dev/null && grep -q 'typed on old usb' "$c/u1.txt" 2>/dev/null && grep -q 'high speed' "$c/u2.txt" 2>/dev/null && grep -q 'back again' "$c/u3.txt" 2>/dev/null || ok=0 ;;
    *) what="USB 2 and older controllers: a hub, and every file on a second stick"
      sort "$FAT/fat32.txt" >"$OUT/old-want.txt"; sort "$c/list.txt" 2>/dev/null >"$OUT/old-got.txt"
      grep -q 'ALL TESTS PASSED' "$c/check.txt" 2>/dev/null && cmp -s "$OUT/old-want.txt" "$OUT/old-got.txt" && grep -q 'behind a hub' "$c/u1.txt" 2>/dev/null || ok=0 ;; esac
  if [ $ok = 1 ] && grep -q '1 EHCI, 3 UHCI' "$s" && grep -q 'saved files on the USB drive' "$s" && [ "$(cat "$OUT/off-$v")" = 0 ] && ! grep -q 'CPU exception\|\*\*\* PANIC' "$s"; then pass "$what"; else fail "$what" "see $s and $c"; fi; done
if [ -n "$tlsvm" ]; then kill $tlsserver 2>/dev/null; c="$OUT/disk-tls/Documents/tls.txt"
  if grep -q 'ALL TESTS PASSED' "$c" 2>/dev/null && [ "$(cat "$OUT/off-tls")" = 0 ] && ! grep -q 'CPU exception\|\*\*\* PANIC' "$OUT/serial-tls.txt"; then pass "Windows' encryption: every cipher, and bad certificates refused ($(sed -n 's/.*: \([0-9]* of [0-9]* checks\).*/\1/p' "$c"))"
  else fail "tlstest" "see $c, $OUT/serial-tls.txt and $OUT/tls_server.txt"; fi
else skip "tlstest (needs MinGW-w64 and openssl)"; fi
if [ -n "$keyvm" ]; then s="$OUT/serial-key.txt"; cp build/dev/vm-key/1.png "$OUT/panic-key.png" 2>/dev/null
  if grep -q 'asked for with Ctrl+Alt+Shift+F12' "$s" && grep -q 'test_hang+' "$s"; then pass "Ctrl+Alt+Shift+F12 shows where a hanging kernel is ($OUT/panic-key.png)"; else fail "Ctrl+Alt+Shift+F12" "see $s"; fi; fi
if [ -n "$updvm" ]; then kill $updserver 2>/dev/null; c="$OUT/disk-update" s="$OUT/serial-update"; want=$(python3 -c 'import sys; sys.stdout.write(open(sys.argv[1],"rb").read()[16:24].hex())' "$UPD/good/willows-latest.bin")
  built(){ python3 -c 'import sys; b=open(sys.argv[1],"rb").read(); sys.stdout.write(b[520:528].hex())' "$1" 2>/dev/null; }                     # (sectors 2045 and 2046)
  got=$(tr -d '\r' <"$c/Documents/u.txt" 2>/dev/null | sed 's/\x1b\[[0-9;]*m//g' | sed -n 's/^There are no updates.*/none/p; s/.*not a genuine.*/fake/p; s/^Willows is up to date.*/same/p; s/^The download stopped.*/short/p; s/^The update was damaged.*/damaged/p; s/^the new version is installed.*/new/p' | tr '\n' ' ')
  if [ "$got" = "none fake fake same short damaged new none fake fake same same same same " ] && [ "$(cat "$OUT/off-update1")$(cat "$OUT/off-update2")" = 00 ] && [ "$(built "$OUT/update-gap.bin")" = "$want" ] && ! grep -q 'CPU exception\|\*\*\* PANIC' "${s}1.txt" "${s}2.txt"
  then pass "updates from the internet: forged, changed, old and damaged ones refused, a good one installed"; else fail "updates from the internet" "got '$got', see ${s}1.txt, ${s}2.txt and $c/Documents/u.txt"; fi
  ok=1; n=0; for f in user/*.exe build/firmware/System/firmware/qca9377/*.bin; do [ -f "$f" ] || continue; n=$((n+1)); case $f in user/*) k="$c/System/Kept/${f#user/}" ;; *) k="$c/${f#build/firmware/}" ;; esac; cmp -s "$f" "$k" || ok=0; done
  [ ! -f user/fastfetch.exe ] || grep -q 'Starting fastfetch' "${s}2.txt" || ok=0
  if [ $n = 0 ]; then skip "what an update keeps (no programs in user/, no firmware)"
  elif [ $ok = 1 ] && [ "$(head -c 10 "$OUT/update-gap.bin")" = 'set wres=0' ]; then pass "an update keeps what it does not bring: $n programs and firmware files, and the screen's size"; else fail "what an update keeps" "see $c/System and ${s}2.txt"; fi
  if grep -q 'finished without its program' "$OUT/serial-updoff.txt" && grep -q 'install. done' "$OUT/serial-updoff.txt" && [ "$(cat "$OUT/off-updoff")" = 0 ] && [ "$(built "$OUT/updoff-gap.bin")" = "$want" ] && grep -q 'desktop after' "$OUT/serial-updoff2.txt" && ! grep -q 'CPU exception\|\*\*\* PANIC' "$OUT"/serial-updoff*.txt
  then pass "turning the PC off in the middle of an update finishes it first"; else fail "turning the PC off in the middle of an update" "see $OUT/serial-updoff.txt and serial-updoff2.txt"; fi
else skip "updates from the internet (needs the signing key, debugfs and openssl)"; fi
l=$(grep '^load:' "$OUT/disk-load/Documents/load.txt" 2>/dev/null); w=$(echo "$l" | sed -n 's/.*Sleep(10) \([0-9]*\) ms.*/\1/p'); share=$(echo "$l" | sed -n 's/.*between \([0-9]*\) and.*/\1/p')
if [ -z "$l" ]; then fail "busy threads" "no report: see $OUT/serial-load.txt"
elif stood load; then fail "busy threads: the desktop stood still" "see $OUT/serial-load.txt"
elif [ "$w" -le 200 ] && [ "$share" -ge 25 ]; then pass "60 busy threads: the desktop goes on, everybody gets a turn (worst Sleep(10) $w ms)"; else fail "busy threads" "$l"; fi
if grep -q '^programs: ok' "$OUT/disk-load/Documents/programs.txt" 2>/dev/null; then pass "40 programs at the same time"; else fail "40 programs at the same time" "see $OUT/disk-load/Documents/programs.txt and $OUT/serial-load.txt"; fi
for v in $corevms; do n=${v#cores} s="$OUT/serial-$v.txt" c="$OUT/disk-$v/Documents"
  if ! grep -q "CPU cores: $n found, $n started" "$s"; then fail "$n CPU cores do not start" "see $s"
  elif stood $v; then fail "$n CPU cores: the desktop stood still" "see $s"
  elif [ "$(cat "$c"/c[0-6].txt 2>/dev/null | grep -c 'ALL TESTS PASSED')" = $((6+wow)) ] && grep -q '^load:' "$c/load.txt" && [ "$(cat "$OUT/off-$v")" = 0 ] && ! grep -q '\*\*\* PANIC\|\[smp!\]' "$s"
  then pass "$n CPU cores run programs ($(sed -n 's/.*: \([0-9.]* times as fast\)/\1/p' "$c/c0.txt")), all API suites"; else fail "$n CPU cores" "see $s and $c/c*.txt"; fi; done
s="$OUT/serial-gates.txt" c="$OUT/disk-gates/Documents"
if grep -q 'gates on' "$s" && [ "$(cat "$c"/g[1-6].txt 2>/dev/null | grep -c 'ALL TESTS PASSED')" = $((5+wow)) ] && grep -q '^load:' "$c/load.txt" && [ "$(cat "$OUT/off-gates")" = 0 ] && ! grep -q '\*\*\* PANIC\|\[smp!\]' "$s"
then pass "the kernel's lock and gates: all API suites"; else fail "the kernel's lock and gates" "see $s and $c/g*.txt"; fi
if [ -n "$shellvm" ]; then cp build/dev/vm-shell/1.png "$OUT/shell.png" 2>/dev/null; c="$OUT/disk-shell"; pins="$c/AppData/Roaming/Microsoft/Internet Explorer/Quick Launch/User Pinned/TaskBar"
  if [ "$(tr -d '\r' <"$c/Documents/shelltest.txt" 2>/dev/null | tr '\n' ,)" = "tray: added,message: clicked,tray: clicked,menu: 11," ] && [ "$(cat "$OUT/off-shell")" = 0 ] && [ -s "$pins/Notes.lnk" ] && [ "$(ls "$pins" | wc -l)" = 2 ] && [ -s "$c/Desktop/Terminal.lnk" ] && ! grep -q 'CPU exception\|\*\*\* PANIC' "$OUT/serial-shell.txt"
  then pass "a program's tray icon, its message and menu, pinning to the taskbar and adding to the desktop, with the mouse ($OUT/shell.png)"; else fail "tray icon and pinning with the mouse" "see $c/Documents/shelltest.txt, $OUT/shell.png and $OUT/serial-shell.txt"; fi; fi
if [ -n "$startvm" ]; then s="$OUT/serial-start.txt"; cp build/dev/vm-start/1.png "$OUT/starting.png" 2>/dev/null
  if stood start; then fail "starting a big program: the desktop stood still" "see $s"
  elif [ "$(grep -c '^> Starting Big.exe' "$s")" = 1 ] && tr -d '\r' <"$OUT/disk-start/Documents/opentest.txt" 2>/dev/null | grep -qx 'w: D:\\NOTES.TXT 3 9' && [ "$(cat "$OUT/off-start")" = 0 ]
  then pass "a big program clicked three times starts once, and opens a file from a USB drive ($OUT/starting.png)"; else fail "starting a big program, opening from a USB drive" "see $s, $OUT/disk-start/Documents/opentest.txt and build/dev/vm-start/*.png"; fi; fi
sizes(){ sed -n 's/.*\[screen\] started with size \([0-9]\) (\([0-9]*\) x.*/\1:\2/p' "$OUT/serial-$1.txt" | tr '\n' ' '; }
for v in $screenvms; do [ $v = screen ] && want="0:1280 1:1920 1:1920 " || want="0:1280 2:1600 0:1280 "
  if [ "$(sizes $v)" = "$want" ]; then pass "the screen's size chosen in Settings ($v: $want)"; else fail "the screen's size chosen in Settings ($v)" "got $(sizes $v), see $OUT/serial-$v.txt"; fi; done
if [ -n "$langvm" ]; then d="$OUT/disk-lang/Documents"; cp build/dev/vm-lang/1.png "$OUT/russian.png" 2>/dev/null
  if [ "$(cat "$OUT/off-lang")" = 0 ] && [ "$(cat "$d/мир" 2>/dev/null | tr -d '\r')" = привет ] && grep -q '^0419 ru-RU, 2 января 2027 г., Удалить' "$d/language.txt" && ! grep -q 'CPU exception\|\*\*\* PANIC' "$OUT/serial-lang.txt"; then
    pass "Russian: chosen in Settings, typed, and still there after a restart ($OUT/russian.png)"; else fail "Russian" "see $d and $OUT/russian.png"; fi; fi
pixel(){ ffmpeg -v error -i "$1" -vf "crop=1:1:$2:$3" -f rawvideo -pix_fmt rgb24 - 2>/dev/null | od -An -tu1; }            # pixel PICTURE X Y: "r g b"
near(){ [ $# = 6 ] && [ $(( ($1-$4)*($1-$4) + ($2-$5)*($2-$5) + ($3-$6)*($3-$6) )) -le 300 ]; }
if [ -n "$barvm" ]; then d="$OUT/disk-bar/Documents" p="$OUT/taskbar.png"; cp build/dev/vm-bar/1.png "$p" 2>/dev/null; bright(){ set -- $(pixel "$p" $1 $2); [ $# = 3 ] && [ $(($1+$2+$3)) -gt 500 ]; }
  if grep -q 'ALL TESTS PASSED' "$d/taskbar.txt" 2>/dev/null && bright 36 150 && ! bright 1000 685 && [ "$(cat "$OUT/off-bar")" = 0 ] && ! grep -q 'CPU exception\|\*\*\* PANIC' "$OUT/serial-bar.txt"
  then pass "the taskbar at every side of the screen, and where and how it was chosen in Settings after a restart ($p)"; else fail "the taskbar at another side" "see $d/taskbar.txt and $p"; fi
  if [ "$(tr -d '\r\n' <"$d/one.txt" 2>/dev/null)" = q ] && [ "$(tr -d '\r\n' <"$d/two.txt" 2>/dev/null)" = a ] && grep -q '^layouts=us,fr$' "$OUT/disk-bar/System/settings.cfg"; then pass "keyboard layouts: nothing to switch with one, Alt+Shift with two"; else fail "keyboard layouts" "see $d/one.txt, two.txt and $OUT/disk-bar/System/settings.cfg"; fi; fi
c="$OUT/disk-look/System/settings.cfg"
if [ "$(cat "$OUT/off-look")" = 0 ] && [ "$(grep -c '^theme=100$\|^accent=2$\|^clock=12$\|^layout=us$\|^program_notes=0$' "$c" 2>/dev/null)" = 5 ] && near $(pixel "$OUT/settings.png" 1200 100) 200 40 60 && near $(pixel "$OUT/settings.png" 1200 600) 20 60 180 \
  && ! grep -q 'CPU exception\|\*\*\* PANIC' "$OUT/serial-look1.txt" "$OUT/serial-look.txt"; then pass "Settings: a picture as wallpaper, colour and clock survive a restart ($OUT/settings.png)"; else fail "Settings" "see $c and $OUT/settings.png"; fi
for v in save msgbox; do c="$OUT/disk-$v/Documents"; case $v in save) what="a Save window, then \"Save changes?\"" f=box.txt want=hallox ;; *) what="a message box" f=hello.txt want='not reached' ;; esac
  if stood $v; then fail "$what: the desktop stood still" "see $OUT/serial-$v.txt"
  elif grep -q meanwhile "$c/while.txt" 2>/dev/null && grep -q "$want" "$c/$f" 2>/dev/null && [ "$(cat "$OUT/off-$v")" = 0 ]; then pass "$what: other programs go on meanwhile"
  else fail "$what" "see $c, $OUT/serial-$v.txt and build/dev/vm-$v/*.png"; fi; done
for d in $slow; do s="$OUT/serial-slow$d.txt" c="$OUT/disk-slow$d/Documents"; same=1; for n in 1 2 3; do cmp -s "$LOAD/Documents/big$n.bin" "$c/copy$n.bin" || same=0; done
  if ! grep -q 'took [0-9]* ms to \(write\|empty\)' "$s"; then fail "reading from a slow disk ($d)" "the disk was not slow in this run, so nothing was tested: see $s"
  elif stood slow$d; then fail "slow disk ($d): the desktop stood still" "see $s"
  elif [ "$(cat "$OUT/off-slow$d")" = 0 ] && [ $same = 1 ]; then pass "files are read while a slow disk still writes others, the desktop goes on ($d)"
  else fail "slow disk ($d): wrong copies, or it did not turn off" "see $s and $c"; fi; done

# ---- USB drives as D:, E: ... (vol.c), three machines at once: a FAT32 and an exFAT stick that are there from the start (every file is
#      read, nothing can be written, files are copied to C:), and one that is plugged in, pulled out while a file on it is open, and
#      plugged in again. The sticks must be unchanged afterwards ----
echo "USB drives"
usbs=
# and a stick with another Willows on it, whose files appear in the same way (wfs.rs), except those in System
WST=build/dev/testdata-stick; rm -rf "$WST"; mkdir -p "$WST/Programs/Ёлка"; rm -f build/dev/test.img
python3 - "$WST" >"$FAT/willows.txt" <<'PY'
import sys
for name, size in (("note.txt", 300), ("Programs/big.bin", 900001), ("Programs/Ёлка/a file.dat", 4096), ("Programs/" + "long name " * 18 + ".txt", 70000)):
    b = bytes(i * 7 + i // 256 & 255 for i in range(size)); open(f"{sys.argv[1]}/{name}", "wb").write(b); s = 0xcbf29ce484222325
    for c in b: s = (s ^ c) * 0x100000001b3 & (1 << 64) - 1
    print(f"/{name} {size} {s:x}")
PY
TESTDATA=$WST tools/dev/mktest.sh "echo" >>"$OUT/mktest.log" 2>&1 && mv build/dev/test.img "$FAT/willows.img" || rm -f "$FAT/willows.txt"
for i in fat32 exfat willows; do [ -s $FAT/$i.txt ] || continue
  mk "usbtest wait D: 1 30 > /Documents/wait.txt" "usbtest list D: C:\\Documents\\list.txt > /Documents/wait.txt" "usbtest check D: > /Documents/check.txt" "usbtest copy D: C:\\Copies > /Documents/copy.txt" "shutdown" || continue
  usbs="$usbs usb$i"; cp --sparse=always $FAT/$i.img "$OUT/$i.img"; export STICK="$OUT/$i.img"; loadvm usb$i "" off:120; unset STICK; done
if [ -s $FAT/fat32.txt ] && mk "usbtest wait D: 1 60 > /Documents/wait.txt" "usbtest pull D: last.txt > /Documents/pull.txt" "usbtest wait D: 1 60 > /Documents/wait.txt" "usbtest list D: C:\\Documents\\list.txt > /Documents/wait.txt" "shutdown"; then   # (redirected: the Terminal does not wait for other programs)
  usbs="$usbs usbplug"; plug='mon:device_add usb-storage,bus=xhci.0,drive=plug,id=plug'
  export QEMU_EXTRA="-device qemu-xhci,id=xhci -blockdev driver=raw,node-name=plug,read-only=on,file.driver=file,file.filename=$FAT/fat32.img"
  loadvm usbplug "" 'until:desktop after:60' wait3 "$plug" 'until:is D:30' wait6 'mon:device_del plug' wait5 "$plug" off:90; unset QEMU_EXTRA; fi
# writing to copies of them: on 4 cores, and a slow stick that is pulled out in the middle of a copy. Afterwards every file that was there
# before must be there unchanged, and Linux's fsck must find nothing worse than lost room
wrote=
for i in fat32 exfat; do [ -s $FAT/$i.txt ] || continue
  if TD=$CORES mk "usbtest wait D: 1 30 > /Documents/wait.txt" "usbtest write D: > /Documents/write.txt" "usbtest big D: 60 > /Documents/big.txt" "usbtest list D: C:\\Documents\\list.txt > /Documents/wait.txt" "shutdown"; then
    wrote="$wrote usbwrite$i"; cp --sparse=always $FAT/$i.img "$OUT/usbwrite$i.img"; export CPUS=4 STICK="$OUT/usbwrite$i.img"; loadvm usbwrite$i "" off:120; unset CPUS STICK; fi
  if mk "usbtest wait D: 1 60 > /Documents/wait.txt" "usbtest big D: 60 > /Documents/big.txt" "usbtest wait D: 1 60 > /Documents/wait.txt" "usbtest list D: C:\\Documents\\list.txt > /Documents/wait.txt" "shutdown"; then
    wrote="$wrote usbyank$i"; cp --sparse=always $FAT/$i.img "$OUT/usbyank$i.img"
    export QEMU_EXTRA="-device qemu-xhci,id=xhci -object throttle-group,id=slow,x-bps-write=6000000 -blockdev driver=throttle,node-name=plug,throttle-group=slow,file.driver=raw,file.file.driver=file,file.file.filename=$OUT/usbyank$i.img"
    loadvm usbyank$i "" 'until:desktop after:60' wait3 "$plug" 'until:command line. usbtest big:60' wait5 'mon:device_del plug' wait3 "$plug" off:120; unset QEMU_EXTRA; fi; done
for v in $usbs; do n=0; while [ ! -f "$OUT/done-$v" ] && [ $n -lt 220 ]; do sleep 1; n=$((n+1)); done
  s="$OUT/serial-$v.txt" c="$OUT/disk-$v/Documents" i=${v#usb}; [ $i = plug ] && i=fat32
  LC_ALL=C sort "$FAT/$i.txt" >"$OUT/$v.want"; LC_ALL=C sort "$c/list.txt" >"$OUT/$v.got" 2>/dev/null
  if grep -q 'CPU exception\|\*\*\* PANIC' "$s" || [ "$(cat "$OUT/off-$v")" != 0 ]; then fail "USB drive ($v): a crash, or it did not turn off" "see $s"
  elif ! cmp -s "$OUT/$v.want" "$OUT/$v.got"; then fail "USB drive ($v): not the files that are on it" "compare $OUT/$v.want and $OUT/$v.got"
  elif [ $v = usbplug ]; then if grep -q 'ALL TESTS PASSED' "$c/pull.txt"; then pass "a USB stick plugged in, pulled out while a file is open, and plugged in again"; else fail "pulling out a USB stick" "see $c/pull.txt and $s"; fi
  elif ! grep -q 'ALL TESTS PASSED' "$c/check.txt"; then fail "USB drive ($i): what programs are told" "see $c/check.txt"
  elif [ "$(grep -c '^/' "$c/copy.txt")" != "$(grep -c '^/[^/]*$' "$FAT/$i.txt")" ] || [ -n "$(LC_ALL=C sort "$c/copy.txt" | LC_ALL=C comm -23 - "$OUT/$v.want")" ]; then fail "USB drive ($i): copying from it" "see $c/copy.txt"
  elif ! cmp -s "$FAT/$i.img" "$OUT/$i.img"; then fail "USB drive ($i): something was written to it" "compare $FAT/$i.img and $OUT/$i.img"
  else pass "USB drive with $i: $(wc -l <"$OUT/$v.got") files read, copied, nothing written"; fi; rm -f "$OUT/$i.img"; done
fsck_stick(){ ( PATH=$PWD/build/dev/fsck/bin:$PATH:/usr/sbin:/sbin; command -v fsck.fat >/dev/null && command -v fsck.exfat >/dev/null || { echo "no fsck"; exit 3; }      # fsck_stick KIND IMAGE: 0 whole
  if [ $1 = exfat ]; then fsck.exfat -n "$2"; else fsck.fat -n "$2" | grep -v '^fsck\|irty bit\|^Free cluster summary\|^Leaving\|^ *Reclaimed\|^$\| files, ' | grep . && exit 1; exit 0; fi ); }
for v in $wrote; do n=0; while [ ! -f "$OUT/done-$v" ] && [ $n -lt 220 ]; do sleep 1; n=$((n+1)); done
  s="$OUT/serial-$v.txt" c="$OUT/disk-$v/Documents" i=${v#usbwrite}; i=${i#usbyank}
  LC_ALL=C sort "$FAT/$i.txt" >"$OUT/$v.want"; LC_ALL=C sort "$c/list.txt" >"$OUT/$v.got" 2>/dev/null; fsck_stick $i "$OUT/$v.img" >"$OUT/$v.fsck" 2>&1; r=$?
  if grep -q 'CPU exception\|\*\*\* PANIC\|\[stall\]' "$s" || [ "$(cat "$OUT/off-$v")" != 0 ]; then fail "writing to a USB drive ($v): a crash, the desktop stood still, or it did not turn off" "see $s"
  elif [ -n "$(LC_ALL=C comm -23 "$OUT/$v.want" "$OUT/$v.got")" ]; then fail "writing to a USB drive ($v): a file that was on it is gone or changed" "compare $OUT/$v.want and $OUT/$v.got"
  elif [ $r != 0 ] && [ $r != 3 ]; then fail "writing to a USB drive ($v): fsck finds mistakes" "see $OUT/$v.fsck"
  elif [ $v = usbyank$i ]; then if grep -q 'copy to the drive (error 1117)' "$c/big.txt" && grep -q 'pulled out too early' "$s"; then pass "a USB stick ($i) pulled out in the middle of a copy: nothing that was on it is lost"; else fail "pulling out a USB stick ($i) in the middle of a copy" "see $c/big.txt and $s"; fi
  elif [ "$(cat "$c/write.txt" "$c/big.txt" | grep -c 'ALL TESTS PASSED')" = 2 ] && grep -q 'everything is saved' "$s"; then pass "writing to a USB drive with $i: files, folders, 60 MB$([ $r = 3 ] || echo ', whole for fsck')"
  else fail "writing to a USB drive ($i)" "see $c/write.txt and $c/big.txt"; fi; [ $r = 3 ] && skip "fsck of $v (no dosfstools and exfatprogs: tools/dev/getfsck.sh)"; rm -f "$OUT/$v.img"; done
rm -f "$FAT/willows.img" "$FAT/willows.txt"
[ -n "$usbs" ] || skip "USB drives (no pretend sticks)"

echo "Installing and updating"
if [ -z "$INSTALL" ]; then skip "installing (OVMF is not installed)"
else
  wait $INSTALL; [ -s "$INST/results" ] || echo "FAIL|installing: no results|see $INST/log.txt" >"$INST/results"
  while IFS='|' read -r r what why; do if [ "$r" = PASS ]; then pass "$what"; else fail "$what" "$why"; fi; done <"$INST/results"
  rm -f "$INST"/*.img build/dev/vm-*/test.img                               # (big; the logs and screenshots stay)
fi

# ---- the panic paths: each halts its machine, then the report is checked ----
if [ $PANIC = 1 ]; then
  echo "Kernel panics"
  for k in c rust fault; do
    mk "panic $k"
    boot 'until:\*\*\* PANIC:40' wait3 shot1; cp build/dev/serial.txt "$OUT/serial-panic-$k.txt"; cp build/dev/1.png "$OUT/panic-$k.png" 2>/dev/null
    case $k in c) want='test panic requested' ;; rust) want='Rust panic: ' ;; fault) want='panic_service+' ;; esac
    if grep -q '\*\*\* PANIC: Willows stopped' "$OUT/serial-panic-$k.txt" && grep -q "$want" "$OUT/serial-panic-$k.txt"
    then pass "panic $k: report and screen ($OUT/panic-$k.png)"
    else fail "panic $k" "expected \"$want\" in $OUT/serial-panic-$k.txt"; fi
  done
  # endless loops: in the kernel (panic screen after 40 s) and in one program's call (only that program is closed, saving goes on)
  for k in hang hangcall; do mk "panic $k" && { mkdir -p build/dev/vm-$k; cp --sparse=always build/dev/test.img build/dev/vm-$k/test.img; }; done
  VM=hang timeout 200 python3 tools/dev/drive.py --reuse 'until:\*\*\* PANIC:80' wait3 shot1 >>"$OUT/drive.log" 2>&1 & p1=$!
  VM=hangcall timeout 200 python3 tools/dev/drive.py --reuse 'until:freeze!. terminal.exe is closed:80' wait2 at41,686 mb1 wait0.3 mb0 wait1 shot1 >>"$OUT/drive.log" 2>&1 & p2=$!
  wait $p1; wait $p2; for k in hang hangcall; do cp build/dev/vm-$k/serial.txt "$OUT/serial-panic-$k.txt"; cp build/dev/vm-$k/1.png "$OUT/panic-$k.png"; rm -f build/dev/vm-$k/test.img; done
  if grep -q 'stuck in a loop' "$OUT/serial-panic-hang.txt" && grep -q 'test_hang+' "$OUT/serial-panic-hang.txt"; then pass "a frozen kernel ends in the panic screen ($OUT/panic-hang.png)"; else fail "a frozen kernel" "see $OUT/serial-panic-hang.txt"; fi
  if grep -q 'terminal.exe exited' "$OUT/serial-panic-hangcall.txt" && ! grep -q '\*\*\* PANIC' "$OUT/serial-panic-hangcall.txt"; then pass "a program stuck in a Windows call is closed, the rest goes on ($OUT/panic-hangcall.png)"; else fail "a program stuck in a call" "see $OUT/serial-panic-hangcall.txt"; fi
fi

# ---- LibreWolf: starts, opens its content processes, nothing crashes for 90 s ----
if [ $LIBREWOLF = 1 ]; then
  echo "LibreWolf"
  lw=""
  for p in Programs/LibreWolf/LibreWolf/librewolf.exe Downloads/librewolf/LibreWolf/librewolf.exe; do [ -f "build/dev/testdata/$p" ] && { lw="/$p"; break; }; done
  if [ -z "$lw" ]; then skip "LibreWolf (put a LibreWolf portable folder in build/dev/testdata, e.g. run getlibrewolf in a test system)"
  else
    TD=default mk "$lw about:license https://example.com/"
    MEM=6144 boot wait82 at640,400 wait1 shot1 wheel-1 wait0.2 wheel-1 wait0.2 wheel-1 wait6 shot2 ctrl-f12 wait2; cp build/dev/serial.txt "$OUT/serial-librewolf.txt"
    cp build/dev/1.png "$OUT/librewolf.png" 2>/dev/null; cp build/dev/2.png "$OUT/librewolf-scrolled.png" 2>/dev/null
    L="$OUT/serial-librewolf.txt"
    if grep -q -- '-contentproc' "$L"; then pass "LibreWolf started its content processes"; else fail "LibreWolf start" "no content process in $L"; fi
    page(){ ffmpeg -v error -i "$1" -vf crop=560:440:40:180 -f rawvideo - 2>/dev/null | md5sum; }    # the page without tabs, scroll bar and clock
    if [ -f "$OUT/librewolf-scrolled.png" ] && [ "$(page "$OUT/librewolf.png")" != "$(page "$OUT/librewolf-scrolled.png")" ]; then pass "the mouse wheel scrolls a page in LibreWolf"
    else fail "LibreWolf scrolling" "compare $OUT/librewolf.png and librewolf-scrolled.png"; fi
    # what LibreWolf patches in Windows' functions is for itself: programs started beside it crashed in its code (own_stub in pe.c)
    if grep -q 'shared code patched: 0' "$L" && grep -q 'functions, [1-9][0-9]* patched by the program' "$L"; then pass "LibreWolf's patches to Windows functions stay its own"; else fail "LibreWolf's patches" "$(grep '\[patch' "$L" | head -3 | tr '\n' ';')"; fi
    c=$(grep -c 'CPU exception\|Unhandled exception\|\*\*\* PANIC' "$L"); ce=$(grep -c 'channel error' "$L")
    if [ "$c" -eq 0 ] && [ "$ce" -eq 0 ]; then pass "LibreWolf ran 90 s without a crash ($OUT/librewolf.png)"; else fail "LibreWolf stability" "$c crash(es), $ce channel error(s) in $L"; fi
  fi
fi

T=$(( $(date +%s) - START ))
echo
if [ $FAIL -eq 0 ]; then printf "${G}ALL TESTS PASSED${N}: %d passed, %d skipped (%d s). Logs: %s/\n" $PASS $SKIP $T "$OUT"; exit 0
else printf "${R}SOME TESTS FAILED${N}: %d failed, %d passed, %d skipped (%d s). Logs: %s/\n" $FAIL $PASS $SKIP $T "$OUT"; exit 1; fi
