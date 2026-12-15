#!/bin/sh
# TESTS.sh - build Willows and run its tests headless in QEMU, on the private test disk build/dev/test.img (never willows.img).
#   ./TESTS.sh              build, boot checks, the API suites (apitest, apitest2, apitest3, cxxtest) and the network test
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
# boot the test disk headless: drive.py [steps...]; the serial log lands in build/dev/serial.txt
boot(){ timeout 600 python3 tools/dev/drive.py --reuse "$@" >>"$OUT/drive.log" 2>&1; }
# mk "command" ...: a fresh test disk from $EMPTY (TD=default mk ...: from build/dev/testdata). The old disk is deleted first, so a
# failed build cannot leave the previous section's disk to be booted (and blamed) instead
mk(){ td=$EMPTY; [ "${TD-}" = default ] && td=; TD=; rm -f build/dev/test.img
  if TESTDATA=$td tools/dev/mktest.sh "$@" >>"$OUT/mktest.log" 2>&1; then return 0; fi
  fail "making the test disk for: $*" "see $OUT/mktest.log"; return 1; }
boot_pc(){ p=$1; shift; PC=$p timeout 600 python3 tools/dev/drive.py --reuse "$@" >>"$OUT/drive.log" 2>&1; }   # boot_pc modern|modern-hub|uefi STEPS

echo "Building"
if make -s all >"$OUT/build.log" 2>&1; then pass "build (kernel and apps)"; else fail "build" "see $OUT/build.log"; exit 1; fi

# ---- one boot runs every suite; each writes its report to C:\Documents ----
echo "API suites and network"
set -- "sleep 8" "apitest > /Documents/t1.txt" "apitest2 > /Documents/t2.txt" "apitest3 > /Documents/t3.txt" "nettest > /Documents/t4.txt"
[ -f apps/cxxtest.exe ] && set -- "$@" "cxxtest > /Documents/t5.txt"
TESTDATA=$EMPTY tools/dev/mktest.sh "$@" >"$OUT/mktest.log" 2>&1 || { fail "making the test disk" "see $OUT/mktest.log"; exit 1; }
boot wait75 shot1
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
if [ -f apps/cxxtest.exe ]; then suite t5 "cxxtest (C++ exceptions)"; else skip "cxxtest (MinGW-w64 is not installed)"; fi
n=$(sed -n 's/.*-- \([0-9]*\) bytes received --.*/\1/p' "$OUT/disk/Documents/t4.txt" 2>/dev/null | tail -n 1)
if [ -n "$n" ] && [ "$n" -gt 0 ]; then pass "nettest: $n bytes over HTTP"; else fail "nettest" "$(tail -n 1 "$OUT/disk/Documents/t4.txt" 2>/dev/null) (no network from the VM?)"; fi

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
mk "fstest >> /Documents/fstest.txt"
for b in 1 2 3 4; do boot wait22; done
python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-fs" >/dev/null 2>&1
f="$OUT/disk-fs/Documents/fstest.txt"; ok=$(grep -c "ALL TESTS PASSED" "$f" 2>/dev/null)
if [ "$ok" = 4 ]; then pass "files survive 4 reboots: $(tail -n 1 "$f" | sed 's/.*boot [0-9]*: //; s/; ALL.*//') each"
else fail "files survive reboots ($ok of 4 boots passed)" "$(grep -v PASSED "$f" 2>/dev/null | head -3 | tr '\n' ';')"; fi

# ---- the registry survives a reboot: the same commands run at both boots; the second boot's query must see the first boot's values ----
echo "Registry"
K=HKCU/Software/WillowsTest
mk "reg query $K >> /Documents/reg.txt" "reg add $K /v Num /t REG_DWORD /d 42" "reg add $K/Sub /v Str /d persisted" \
  "reg add HKLM/HARDWARE/WillowsTest /v Gone /d x"
boot wait20 && boot wait20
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
if TESTDATA=$AUD tools/dev/mktest.sh "sleep 2" "beep 440 1000" "sleep 1" "soundtest > /Documents/sound.txt" "sleep 1" "play /Documents/tone.wav" >>"$OUT/mktest.log" 2>&1; then
  AUDIO=1 timeout 300 python3 tools/dev/drive.py --reuse wait30 >>"$OUT/drive.log" 2>&1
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

# ---- a PC like current ones: UEFI firmware, no PS/2 controller, keyboard, mouse and the boot disk on USB (xHCI). Two boots of
#      the USB stick: typed text and fstest's files must be saved to it; the second boot has the keyboard and mouse behind a hub ----
echo "Modern PC (UEFI, USB only)"
ovmf=""; for f in /usr/share/edk2/x64/OVMF_CODE.4m.fd /usr/share/OVMF/OVMF_CODE.fd /usr/share/ovmf/x64/OVMF_CODE.fd; do [ -f "$f" ] && ovmf=$f; done
if [ -z "$ovmf" ]; then skip "UEFI and USB (OVMF is not installed)"
else
  mk "fstest >> /Documents/fstest.txt"
  rm -f build/dev/ovmf_vars.fd
  boot_pc modern wait40 'typeecho typed on a usb keyboard >> /Documents/usb.txt' ret wait4 at610,686 mb1 wait0.3 mb0 wait2 shot1
  cp build/dev/serial.txt "$OUT/serial-usb1.txt"; cp build/dev/1.png "$OUT/usb-start-menu.png" 2>/dev/null
  boot_pc modern-hub wait40; cp build/dev/serial.txt "$OUT/serial-usb2.txt"
  python3 tools/dev/datafs.py build/dev/test.img extract "$OUT/disk-usb" >/dev/null 2>&1
  S1="$OUT/serial-usb1.txt" S2="$OUT/serial-usb2.txt"
  if grep -q 'Multiboot 2' "$S1" && grep -q 'no PS/2 controller' "$S1"; then pass "boots with UEFI firmware and no PS/2 controller"; else fail "UEFI boot" "see $S1"; fi
  if grep -q 'saved files on the USB drive' "$S1" && grep -q 'saved files on the USB drive' "$S2"; then pass "saved files go to the USB stick"; else fail "USB stick as the saved-files disk" "see $S1"; fi
  if grep -q 'typed on a usb keyboard' "$OUT/disk-usb/Documents/usb.txt" 2>/dev/null; then pass "USB keyboard types"; else fail "USB keyboard" "no typed text in C:\\Documents\\usb.txt"; fi
  if grep -q 'hub' "$S2" && grep -q 'USB: keyboard connected' "$S2" && grep -q 'USB: mouse connected' "$S2"; then pass "USB keyboard and mouse behind a hub"; else fail "USB hub" "see $S2"; fi
  ok=$(grep -c "ALL TESTS PASSED" "$OUT/disk-usb/Documents/fstest.txt" 2>/dev/null)
  if [ "$ok" = 2 ]; then pass "files on the USB stick survive a reboot"; else fail "files on the USB stick ($ok of 2 boots passed)" "see $OUT/disk-usb/Documents/fstest.txt"; fi
  c=$(cat "$S1" "$S2" | grep -c 'CPU exception\|\*\*\* PANIC'); if [ "$c" -eq 0 ]; then pass "no crash on the modern PC"; else fail "no crash on the modern PC" "$c crash report(s) in $S1 / $S2"; fi
fi

# ---- the panic paths: each halts its machine, then the report is checked ----
if [ $PANIC = 1 ]; then
  echo "Kernel panics"
  for k in c rust fault; do
    mk "panic $k"
    boot wait25 shot1; cp build/dev/serial.txt "$OUT/serial-panic-$k.txt"; cp build/dev/1.png "$OUT/panic-$k.png" 2>/dev/null
    case $k in c) want='test panic requested' ;; rust) want='Rust panic: ' ;; fault) want='panic_service+' ;; esac
    if grep -q '\*\*\* PANIC: Willows stopped' "$OUT/serial-panic-$k.txt" && grep -q "$want" "$OUT/serial-panic-$k.txt"
    then pass "panic $k: report and screen ($OUT/panic-$k.png)"
    else fail "panic $k" "expected \"$want\" in $OUT/serial-panic-$k.txt"; fi
  done
fi

# ---- LibreWolf: starts, opens its content processes, nothing crashes for 90 s ----
if [ $LIBREWOLF = 1 ]; then
  echo "LibreWolf"
  lw=""
  for p in Programs/LibreWolf/LibreWolf/librewolf.exe Downloads/librewolf/LibreWolf/librewolf.exe; do [ -f "build/dev/testdata/$p" ] && { lw="/$p"; break; }; done
  if [ -z "$lw" ]; then skip "LibreWolf (put a LibreWolf portable folder in build/dev/testdata, e.g. run getlibrewolf in a test system)"
  else
    TD=default mk "$lw https://example.com/"
    MEM=6144 boot wait90 shot1; cp build/dev/serial.txt "$OUT/serial-librewolf.txt"; cp build/dev/1.png "$OUT/librewolf.png" 2>/dev/null
    L="$OUT/serial-librewolf.txt"
    if grep -q -- '-contentproc' "$L"; then pass "LibreWolf started its content processes"; else fail "LibreWolf start" "no content process in $L"; fi
    c=$(grep -c 'CPU exception\|Unhandled exception\|\*\*\* PANIC' "$L"); ce=$(grep -c 'channel error' "$L")
    if [ "$c" -eq 0 ] && [ "$ce" -eq 0 ]; then pass "LibreWolf ran 90 s without a crash ($OUT/librewolf.png)"; else fail "LibreWolf stability" "$c crash(es), $ce channel error(s) in $L"; fi
  fi
fi

T=$(( $(date +%s) - START ))
echo
if [ $FAIL -eq 0 ]; then printf "${G}ALL TESTS PASSED${N}: %d passed, %d skipped (%d s). Logs: %s/\n" $PASS $SKIP $T "$OUT"; exit 0
else printf "${R}SOME TESTS FAILED${N}: %d failed, %d passed, %d skipped (%d s). Logs: %s/\n" $FAIL $PASS $SKIP $T "$OUT"; exit 1; fi
