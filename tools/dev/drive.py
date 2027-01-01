#!/usr/bin/env python3
"""Headless QEMU driver for testing Willows: boots willows.img with no window, sends keys / mouse clicks, takes screenshots.

  tools/dev/drive.py [--fresh] STEP...        e.g.   tools/dev/drive.py wait14 ctrl-shift-t wait4 typebrowser ret wait10 shot1

Output goes to build/dev/ (screenshots N.png, serial.txt) which is git-ignored and survives reboots (unlike /tmp).
Steps:
  waitN         sleep N seconds (a cold boot needs ~14 s)
  until:RE:N    wait until the serial log (build/dev/serial.txt) matches regex RE, at most N seconds: ends a run as soon as
                something happens, e.g. until:'exited|CPU exception':300
  off:N         wait until Willows turns the PC off (the Terminal's `shutdown`, e.g. as mktest.sh's last command), at most N
                seconds; exit status 3 if it is still running then. Must be the last step
  stack         RIP, RSP and 256 stack words -> build/dev/stack.txt (name them with tools/dev/symstack.py)
  shotNAME      screenshot -> build/dev/NAME.png
  typeTEXT      type characters (0.25 s each: faster drops keys). Handles space . / : - _ , ; = and uppercase via shift
  KEYNAME       any QEMU key name: ret, esc, ctrl-l, ctrl-shift-t, pgdn, alt_r-3 ...
  atX,Y         move the pointer to X,Y (screen pixels, 1280x720)
  byDX,DY       move the pointer that much from where it is, without the trip to the corner `at` makes (for drawing and dragging)
  mb1 / mb0     mouse button down / up   (click = mb1 wait0.3 mb0; mb2 = the right button, mb4 = the middle one)
  wheelN        scroll wheel
  mon:COMMAND   a QEMU monitor command, e.g. with PC=modern: mon:device_del ukbd  /  mon:device_add usb-kbd,bus=xhci.0,id=ukbd
--stay leaves the VM running after the last step; then  drive.py --attach STEP...  sends more steps to it (same VM=), as often as needed, and
drive.py --attach mon:quit  ends it. To try something out by hand, one look at a time, instead of booting for every click.
The tool boots a private copy of willows.img (build/dev/test.img) and never modifies the real image or its saved settings.
The copy starts with an empty saved-data area (US keyboard layout); pass --keep to keep the saved data (your layout, downloads) in the copy.
Notes: the first click on the Start button is sometimes swallowed, so click twice with a wait between. Ctrl+Shift+T opens a terminal.
The pointer is PS/2 relative; `at` homes it to the corner first, so it is slow (~3 s)."""
import os, socket, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
VM = os.environ.get("VM", "")                                # VM=name: a second machine at the same time, in build/dev/vm-name/ (with its own test.img: use --reuse)
assert VM.replace("-", "").isalnum() or not VM, "VM= letters and digits"
OUT = os.path.join(ROOT, "build", "dev", *(["vm-" + VM] if VM else [])); os.makedirs(OUT, exist_ok=True)
IMG = os.path.join(ROOT, "willows.img")
SOCK = os.path.join(os.environ.get("XDG_RUNTIME_DIR", "/tmp"), f"willows_mon{'-' + VM if VM else ''}.sock")
SHIFTED = {":": "shift-semicolon", "_": "shift-minus", "?": "shift-slash", "!": "shift-1", "@": "shift-2", "#": "shift-3", "(": "shift-9", ")": "shift-0", "+": "shift-equal", '"': "shift-apostrophe",
           "$": "shift-4", "%": "shift-5", "^": "shift-6", "&": "shift-7", "*": "shift-8", "<": "shift-comma", ">": "shift-dot", "{": "shift-bracket_left", "}": "shift-bracket_right",
           "|": "shift-backslash", "~": "shift-grave_accent"}
PLAIN = {" ": "spc", ".": "dot", "/": "slash", "-": "minus", ",": "comma", ";": "semicolon", "=": "equal", "'": "apostrophe", "\\": "backslash", "[": "bracket_left", "]": "bracket_right"}

args = sys.argv[1:]
# The tool NEVER touches willows.img (the image you boot yourself, with your saved files and settings such as an AZERTY layout).
# It boots a private copy, build/dev/test.img. By default the copy starts with an empty saved-data area (US layout, no saved files),
# which is what scripted typing needs; --keep carries your saved data into the copy instead.
KEEP = "--keep" in args
REUSE = "--reuse" in args          # boot the previous run's test.img as it was left (to check that saved files survive a reboot)
ATTACH = "--attach" in args        # no boot: the steps go to the VM that an earlier call left running
STAY = "--stay" in args or ATTACH
if ATTACH: REUSE = True
args = [a for a in args if a not in ("--keep", "--fresh", "--reuse", "--stay", "--attach")]
if not args: print(__doc__); sys.exit(0)
TEST_IMG = os.path.join(OUT, "test.img")
if not REUSE: subprocess.run(["cp", "--sparse=always", IMG, TEST_IMG], check=True)
if not KEEP and not REUSE:
    subprocess.run(["dd", "if=/dev/zero", f"of={TEST_IMG}", "bs=512", "seek=122880", "count=8192", "conv=notrunc", "status=none"], check=True)
IMG = TEST_IMG

if os.path.exists(SOCK) and not ATTACH: os.remove(SOCK)
if os.path.exists(f"{OUT}/serial.txt") and not ATTACH: os.remove(f"{OUT}/serial.txt")      # until: must not match the previous run's log
accel = ["-enable-kvm", "-cpu", "host"] if os.access("/dev/kvm", os.W_OK) else ["-cpu", "max"]
# PC=uefi: boot with UEFI firmware (OVMF) instead of the BIOS. PC=modern: a PC like current ones - UEFI, no PS/2 controller, the
# keyboard and mouse on USB and the disk a USB stick (xHCI); keys and the mouse then reach Willows through its USB driver.
# PC=modern-hub: the same with the keyboard and mouse behind a USB hub. PC=bios-usb: BIOS boot from the USB stick, no PS/2.
# PC=old: a PC from about 2009, BIOS, no PS/2 - USB 2 (EHCI) with the stick on it, and UHCI beside it for the keyboard and mouse.
# PC=old-hub: the same with the keyboard and mouse behind a (USB 1) hub. New devices: mon:device_add usb-kbd,bus=ehci.0
# Their CPU is from then too (a first Core i7: no RDRAND, no AVX).
PC = os.environ.get("PC", "")
if PC.startswith("old"): accel = [*accel[:-1], "Nehalem"]
assert PC in ("", "uefi", "modern", "modern-hub", "bios-usb", "old", "old-hub", "sata", "sata-uefi", "ide"), "PC= uefi, modern, modern-hub, bios-usb, old, old-hub, sata, sata-uefi or ide"
fw, disk = [], ["-drive", f"file={IMG},format=raw"]
if PC in ("uefi", "modern", "modern-hub", "sata-uefi"):
    code = next((p for p in ["/usr/share/edk2/x64/OVMF_CODE.4m.fd", "/usr/share/OVMF/OVMF_CODE.fd", "/usr/share/ovmf/x64/OVMF_CODE.fd"] if os.path.exists(p)), None)
    assert code, "PC=... needs OVMF (the edk2-ovmf package)"
    vars_ = os.path.join(OUT, "ovmf_vars.fd")                # the firmware's settings (boot entries): a private copy
    if not os.path.exists(vars_): subprocess.run(["cp", code.replace("CODE", "VARS"), vars_], check=True)
    fw = ["-drive", f"if=pflash,format=raw,readonly=on,file={code}", "-drive", f"if=pflash,format=raw,file={vars_}"]
if PC in ("modern", "modern-hub", "bios-usb"):
    disk = ["-machine", "pc,i8042=off", "-device", "qemu-xhci,id=xhci",
            "-drive", f"if=none,id=stick,file={IMG},format=raw", "-device", "usb-storage,bus=xhci.0,drive=stick,bootindex=0,id=ustick"]
    if PC == "modern-hub": disk += ["-device", "usb-hub,bus=xhci.0,port=4", "-device", "usb-kbd,bus=xhci.0,port=4.1", "-device", "usb-mouse,bus=xhci.0,port=4.2"]
    else: disk += ["-device", "usb-kbd,bus=xhci.0,id=ukbd", "-device", "usb-mouse,bus=xhci.0,id=umouse"]
if PC in ("old", "old-hub"):
    disk = ["-machine", "pc,i8042=off", "-device", "ich9-usb-ehci1,id=ehci,addr=1d.7,multifunction=on"]
    for i in range(3): disk += ["-device", f"ich9-usb-uhci{i + 1},masterbus=ehci.0,firstport={2 * i},addr=1d.{i},multifunction=on"]
    disk += ["-drive", f"if=none,id=stick,file={IMG},format=raw", "-device", "usb-storage,bus=ehci.0,port=1,drive=stick,bootindex=0,id=ustick"]
    if PC == "old-hub": disk += ["-device", "usb-hub,bus=ehci.0,port=3", "-device", "usb-kbd,bus=ehci.0,port=3.1", "-device", "usb-mouse,bus=ehci.0,port=3.2"]
    else: disk += ["-device", "usb-kbd,bus=ehci.0,port=3,id=ukbd,usb_version=1", "-device", "usb-mouse,bus=ehci.0,port=4,id=umouse,usb_version=1"]
# PC=sata / sata-uefi: the disk is a SATA drive (AHCI) instead of an old IDE one. SATA=file.img: one more SATA drive with that image,
# next to whatever PC= gives, e.g. a pretend internal drive to install Willows on from a USB stick (it is written to!)
# BADDISK=rules.conf: PC=sata's drive fails as QEMU's blkdebug rules say (docs: qemu blkdebug), e.g. one write to a certain sector
if PC in ("sata", "sata-uefi"):
    if os.environ.get("BADDISK"): IMG = f"blkdebug:{os.environ['BADDISK']}:{IMG}"
    disk =["-device", "ich9-ahci,id=ahci", "-drive", f"if=none,id=sata0,file={IMG},format=raw", "-device", "ide-hd,drive=sata0,bus=ahci.0,model=PRETEND SSD,serial=W0,rotation_rate=1,bootindex=0"]
if PC == "ide": disk = []                                     # (only what IDE= says)
if os.environ.get("SATA"):
    if PC not in ("sata", "sata-uefi"): disk += ["-device", "ich9-ahci,id=ahci"]
    disk += ["-drive", f"if=none,id=sata1,file={os.environ['SATA']},format=raw", "-device", "ide-hd,drive=sata1,bus=ahci.1,model=PRETEND HARD DISK,serial=W1,rotation_rate=5400"]
# IDE=2:file.img,1:cd: drives on the old IDE controller (PC= old, bios-usb, modern...; written to!), at places 0-3 (the first channel's master
# and slave, then the second's); cd: an empty CD drive. What starts is still the stick of PC=, or with PC=ide the first of these.
for spec in filter(None, os.environ.get("IDE", "").split(",")):
    at, _, f = spec.partition(":"); n = int(at); bus = f"bus=ide.{n // 2},unit={n % 2}"
    if f == "cd": disk += ["-device", f"ide-cd,{bus}"]
    else: disk += ["-drive", f"if=none,id=ide{n},file={f},format=raw", "-device", f"ide-hd,drive=ide{n},{bus},model=PRETEND IDE DISK {n},serial=I{n}"]
# STICK=file.img: a USB stick with that image plugged into any PC= that has no stick already, e.g. PC=sata, to update from
if os.environ.get("STICK"):
    disk += ["-device", "qemu-xhci,id=xhci", "-drive", f"if=none,id=stick,file={os.environ['STICK']},format=raw", "-device", "usb-storage,bus=xhci.0,drive=stick"]
# AUDIO=1: an HD Audio sound card whose output QEMU records to build/dev/audio.wav (check it with tools/dev/wavcheck.py)
if os.environ.get("AUDIO"):
    disk += ["-audiodev", f"wav,id=snd,path={OUT}/audio.wav", "-device", "intel-hda", "-device", "hda-output,audiodev=snd"]
# FWD=2222-:22 (comma-separated list): forward host TCP ports to the guest (localhost only), e.g. to test the SSH server with the
# host's ssh. The guest reaches the host itself at 10.0.2.2.
nic = "user,model=e1000" + "".join(f",hostfwd=tcp:127.0.0.1:{f}" for f in os.environ.get("FWD", "").split(",") if f)
q = None if ATTACH else subprocess.Popen(["qemu-system-x86_64", *accel, "-m", os.environ.get("MEM", "1024"), "-smp", os.environ.get("CPUS", "1"), *fw, *disk, "-nic", nic,
                      "-serial", f"file:{OUT}/serial.txt", "-monitor", f"unix:{SOCK},server,nowait", "-display", "none", *os.environ.get("QEMU_EXTRA", "").split()],
                     start_new_session=STAY, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=open(f"{OUT}/qemu.txt", "w"))      # QEMU's own complaints: a VM that stands still may be its doing
for _ in range(100):
    if os.path.exists(SOCK): break
    time.sleep(0.1)
m = socket.socket(socket.AF_UNIX); m.connect(SOCK); m.settimeout(2)

def cmd(c, d=0.05):
    m.sendall((c + "\n").encode()); time.sleep(d)
    try: m.recv(65536)
    except Exception: pass

def shot(name):
    ppm = f"{OUT}/{name}.ppm"; cmd("screendump " + ppm, 0.6)
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", ppm, f"{OUT}/{name}.png"]); os.remove(ppm); print("shot", f"{OUT}/{name}.png")

def key_for(ch):
    if ch in SHIFTED: return SHIFTED[ch]
    if ch in PLAIN: return PLAIN[ch]
    if ch.isupper(): return "shift-" + ch.lower()
    return ch

time.sleep(0.5)
try:
    for step in args:
        if step.startswith("until:"):                      # until:REGEX:SECONDS - wait until the serial log matches (or the time is up)
            import re as _re
            pat, _, secs = step[6:].rpartition(":"); limit = time.time() + float(secs or 120); rx = _re.compile(pat)
            while time.time() < limit:
                try: log = open(f"{OUT}/serial.txt", errors="replace").read()
                except OSError: log = ""
                if rx.search(log): print("until: matched", pat); break
                time.sleep(0.25)
            else: print("until: timed out waiting for", pat)
        elif step.startswith("off:"):                      # off:SECONDS - wait until the VM has turned itself off
            assert q, "off: not with --attach"
            try: q.wait(float(step[4:])); print("off: the VM turned itself off"); break
            except subprocess.TimeoutExpired: print("off: still running after", step[4:], "s"); sys.exit(3)
        elif step.startswith("wait"): time.sleep(float(step[4:]))
        elif step.startswith("shot"): shot(step[4:] or "shot")
        elif step == "regs" or step.startswith("mon:"):   # CPU registers (or any monitor command, e.g. mon:x/16wx 0x3667bdc) -> build/dev/regs.txt
            m.sendall((b"info registers" if step == "regs" else step[4:].encode()) + b"\n"); time.sleep(0.5); out = b""
            try:
                while True:
                    c = m.recv(65536)
                    if not c: break
                    out += c
            except Exception: pass
            open(f"{OUT}/regs.txt", "wb" if step == "regs" else "ab").write(out); print("regs ->", f"{OUT}/regs.txt")
        elif step.startswith("prof:"):                    # prof:N - sample the instruction pointer N times (~20 ms apart) -> build/dev/prof.txt (tools/dev/prof.py)
            import re as _re
            with open(f"{OUT}/prof.txt", "a") as pf:
                for _ in range(int(step[5:])):
                    m.sendall(b"info registers\n"); time.sleep(0.02); out = b""
                    try:
                        while True:
                            ch = m.recv(65536)
                            if not ch: break
                            out += ch
                            if b"RIP=" in out and b"\n" in out[out.index(b"RIP="):]: break
                    except Exception: pass
                    r = _re.search(rb"RIP=([0-9a-f]+)", out)
                    if r: pf.write(r.group(1).decode() + "\n")
            print("prof ->", f"{OUT}/prof.txt")
        elif step == "stack":                              # RIP, RSP and 256 stack words of the running CPU -> build/dev/stack.txt (for a hang)
            def mon(c):
                m.sendall(c.encode() + b"\n"); time.sleep(0.5); out = b""
                try:
                    while True:
                        ch = m.recv(65536)
                        if not ch: break
                        out += ch
                except Exception: pass
                return out.decode(errors="replace")
            r = mon("info registers"); import re as _re
            rip = _re.search(r"RIP=([0-9a-f]+)", r); rsp = _re.search(r"RSP=([0-9a-f]+)", r)
            txt = f"RIP={rip.group(1) if rip else '?'} RSP={rsp.group(1) if rsp else '?'}\n"
            if rsp: txt += mon(f"x/256gx 0x{rsp.group(1)}")
            open(f"{OUT}/stack.txt", "a").write(txt + "\n"); print("stack ->", f"{OUT}/stack.txt")
        elif step.startswith("mon:"):                       # mon:COMMAND - a QEMU monitor command, e.g. mon:device_del ukbd
            cmd(step[4:], 0.5)
        elif step.startswith("type"):
            for ch in step[4:]: cmd("sendkey " + key_for(ch), 0.25)
        elif step.startswith("at") and "," in step:
            tx, ty = map(int, step[2:].split(","))
            for _ in range(16): cmd("mouse_move -100 -100", 0.15)
            x = y = 0
            while x < tx or y < ty:
                dx, dy = min(50, tx - x), min(50, ty - y); cmd(f"mouse_move {dx} {dy}", 0.12); x += dx; y += dy
            time.sleep(0.3)
        elif step.startswith("by") and "," in step:
            dx, dy = map(int, step[2:].split(",")); n = max(1, (max(abs(dx), abs(dy)) + 24) // 25)
            for i in range(n): cmd(f"mouse_move {dx * (i + 1) // n - dx * i // n} {dy * (i + 1) // n - dy * i // n}", 0.05)
        elif step.startswith("mb"): cmd("mouse_button " + step[2:], 0.15)
        elif step.startswith("wheel"): cmd("mouse_move 0 0 " + step[5:])
        else: cmd("sendkey " + step, 0.1)
finally:
    if not STAY and q.poll() is None: cmd("quit"); q.wait()
