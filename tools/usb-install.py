#!/usr/bin/env python3
"""usb-install.py [IMAGE] -- put Willows on a USB stick, safely (make usb).

Lists the USB drives plugged into this computer (never internal disks, never the disk Linux runs from), lets you pick one,
shows what is on it, asks you to type its name to confirm, writes the image (default willows.img; build it with make img) and
reads it back to check every byte. Writing erases the stick. Only the used part of the image is written: the system
partitions and the saved files, not the empty rest of the data area, so a stick takes about a minute instead of ten.
A stick that already has Willows can be updated instead: only the system is written (60 MB), and the files, settings and Wi-Fi
network saved on the stick stay; the image's own saved files are then not copied. The stick then boots BIOS and UEFI PCs (turn Secure Boot off) and Willows saves its files on it.

Options:  --list           only list the USB drives
          --yes DEVICE     no questions (scripts): write to DEVICE, which must still pass every check
          --to-file PATH   write to a file instead of a drive (for testing; no root needed)
          --erase          replace the files saved on the stick too (--yes and --to-file keep them otherwise)
          --allow-big      allow drives over 300 GB (refused by default: those are usually backup or system drives)
Writing to a drive needs root: the tool runs dd and cmp with sudo, which asks for your password."""
import json, os, re, struct, subprocess, sys

DATA_LBA = 122880                       # src/kernel.h: the saved-data area starts here, behind the partitions
WILLOWS_ID = 0x574C5753                 # tools/mkdisk.sh label-id, checked by src/fs.c
BIG = 300 * 10**9                       # drives bigger than this are more likely a backup or system disk than a stick: refused without --allow-big
allow_big = False

def die(msg): print("usb-install: " + msg, file=sys.stderr); sys.exit(1)
def gb(n): return f"{n / 1e9:.1f} GB"

def image_info(path):
    """(bytes to write, bytes of saved files) for a Willows image, or exit if it is not one"""
    with open(path, "rb") as f:
        mbr = f.read(512)
        if mbr[510:512] != b"\x55\xAA" or struct.unpack_from("<I", mbr, 0x1B8)[0] != WILLOWS_ID:
            die(f"{path} is not a Willows disk image (rebuild it with: make img)")
        f.seek(DATA_LBA * 512); hdr = f.read(512)
    size = os.path.getsize(path)
    used = 0
    if hdr[:4] == b"WLFS" and struct.unpack_from("<I", hdr, 4)[0] in (1, 2, 3, 4):
        used = struct.unpack_from("<I", hdr, 12)[0] * 512     # sectors in use, header included
    end = DATA_LBA * 512 + max(used, 512)                        # (an image with no saved files: still write the empty header sector)
    return min(end, size), used

def stick_files(img, target, to_file):
    """bytes of saved files on a stick that already has Willows with the same layout, or None. Only reads the stick"""
    if FAKE and not os.path.isfile(target): return None            # (a test's drive list may name a file as the drive)
    sudo = [] if to_file or FAKE or os.geteuid() == 0 else ["sudo"]
    def sector(path, lba, pre):
        r = subprocess.run(pre + ["dd", f"if={path}", "bs=512", f"skip={lba}", "count=1", "status=none"], stdout=subprocess.PIPE)
        if r.returncode: die(f"{path} could not be read, so nothing was written")     # never take "unreadable" for "empty"
        return r.stdout
    mbr, hdr = sector(target, 0, sudo), sector(target, DATA_LBA, sudo)
    if len(mbr) < 512 or len(hdr) < 512 or mbr[0x1B8:] != sector(img, 0, [])[0x1B8:]: return None    # the disk ID and the partition table
    if hdr[:4] != b"WLFS" or struct.unpack_from("<I", hdr, 4)[0] not in (1, 2, 3, 4): return None
    return struct.unpack_from("<I", hdr, 12)[0] * 512

# Test mode: USB_INSTALL_FAKE=file.json (lsblk -J output) replaces the real drive list, and nothing is ever written to a drive.
FAKE = os.environ.get("USB_INSTALL_FAKE")
def drives():
    out = open(FAKE).read() if FAKE else subprocess.run(["lsblk", "-J", "-b", "-o", "NAME,PATH,SIZE,MODEL,VENDOR,TRAN,TYPE,RO,MOUNTPOINTS,LABEL,FSTYPE"],
                                                        capture_output=True, text=True, check=True).stdout
    res = []
    for d in json.loads(out)["blockdevices"]:
        if d.get("type") != "disk" or d.get("tran") != "usb" or d.get("ro"): continue
        parts = d.get("children") or []
        mounts = [m for x in [d] + parts for m in (x.get("mountpoints") or []) if m]
        res.append({"path": d["path"], "size": int(d["size"] or 0), "model": " ".join(filter(None, [(d.get("vendor") or "").strip(), (d.get("model") or "").strip()])) or "USB drive",
                    "mounts": mounts, "parts": [f'{p["name"]} {(p.get("fstype") or "")} {(p.get("label") or "")} {gb(int(p["size"] or 0))}'.replace("  ", " ") for p in parts]})
    return res

def system_mounts(mounts):
    return [m for m in mounts if m in ("/", "/boot", "/boot/efi", "/efi", "/home", "/usr", "/var") or m == "[SWAP]"]

def check(d, need):
    """why this drive cannot be used (None: it can)"""
    if system_mounts(d["mounts"]): return "Linux is running from it (" + ", ".join(system_mounts(d["mounts"])) + ")"
    if d["size"] < need: return f"too small ({gb(d['size'])}; Willows needs {gb(need)})"
    if d["size"] > BIG and not allow_big: return f"{gb(d['size'])} is more likely a backup or system drive than a stick (--allow-big if you really mean it)"
    return None

def show(ds, need):
    if not ds: print("No USB drives found. Plug in a USB stick (4.2 GB or more) and run this again."); return
    print("USB drives:")
    for i, d in enumerate(ds, 1):
        why = check(d, need)
        print(f"  {i}. {d['path']}  {gb(d['size']):>9}  {d['model']}" + (f"   (can't use: {why})" if why else ""))
        for p in d["parts"]: print(f"       {p}")
        if d["mounts"] and not why: print(f"       mounted at {', '.join(d['mounts'])} (it will be unmounted)")
        if d["size"] > BIG and not why: print(f"       {gb(d['size'])} is big for a USB stick: make sure this is not a backup drive")

def write(img, target, nbytes, to_file):
    if FAKE and not to_file: print(f"TEST MODE: would write {nbytes / 1e6:.0f} MB to {target}; nothing was written"); return
    sudo = [] if to_file or os.geteuid() == 0 else ["sudo"]
    if not to_file:
        for p in subprocess.run(["lsblk", "-ln", "-o", "PATH,MOUNTPOINTS", target], capture_output=True, text=True).stdout.splitlines():
            f = p.split(None, 1)
            if len(f) == 2 and f[1].strip(): print(f"Unmounting {f[0]} ..."); subprocess.run(sudo + ["umount", f[0]], check=True)
    print(f"Writing {nbytes / 1e6:.0f} MB to {target} ...")
    dd = sudo + ["dd", f"if={img}", f"of={target}", "bs=4M", f"count={nbytes}", "iflag=count_bytes", "status=progress", "conv=fsync" + (",notrunc" if to_file else "")]
    if not to_file: dd.append("oflag=direct")
    if subprocess.run(dd).returncode: die("writing failed: the stick may be damaged or was unplugged")
    subprocess.run(sudo + ["sync"])
    if not to_file: subprocess.run(sudo + ["blockdev", "--flushbufs", target], stderr=subprocess.DEVNULL)
    print("Checking what was written ...")
    if subprocess.run(sudo + ["cmp", "-n", str(nbytes), img, target]).returncode:
        die("the stick does not read back what was written: try another stick")

def ask(question):
    """what the user typed, without what they cannot see: codes of arrow keys and of the terminal itself, control characters, halves of erased letters"""
    s = re.sub(r"\x1b(\[[0-?]*[ -/]*[@-~]|O.|.)?", "", input(question))
    return "".join(c for c in s if c.isprintable()).strip()

def main():
    sys.stdin.reconfigure(errors="ignore")
    a = sys.argv[1:]
    if "-h" in a or "--help" in a: print(__doc__); return
    def opt(name):
        if name in a: i = a.index(name); v = a[i + 1] if i + 1 < len(a) else die(f"{name} needs a value"); del a[i:i + 2]; return v
    global allow_big
    listonly, allow_big, erase = "--list" in a, "--allow-big" in a, "--erase" in a; a = [x for x in a if x not in ("--list", "--allow-big", "--erase")]
    yes, to_file = opt("--yes"), opt("--to-file")
    img = a[0] if a else "willows.img"
    if not os.path.isfile(img): die(f"no {img}: build it first with: make img")
    nbytes, saved = image_info(img)
    need = os.path.getsize(img)                                   # the whole image: the data area may grow to its end
    print(f"Image: {img} ({gb(need)} disk, {nbytes / 1e6:.0f} MB to write, {saved / 1e6:.0f} MB of saved files)")
    if to_file:
        if os.path.exists(to_file) and not os.path.isfile(to_file): die("--to-file must be a regular file")
        kept = None if erase or not os.path.exists(to_file) else stick_files(img, to_file, True)
        if kept is not None: print(f"Keeping {kept / 1e6:.0f} MB of files saved on it"); nbytes = DATA_LBA * 512
        with open(to_file, "ab") as f: f.truncate(max(need, os.path.getsize(to_file)))   # a fresh "stick" of the right size (sparse)
        write(img, to_file, nbytes, True); print(f"Done: {to_file}"); return
    ds = drives()
    if listonly or not ds: show(ds, need); return
    if yes:
        d = next((x for x in ds if x["path"] == yes), None)
        if not d: die(f"{yes} is not a USB drive (usb-install.py --list shows them)")
    else:
        show(ds, need); print()
        ok = [d for d in ds if not check(d, need)]
        if not ok: die("none of these drives can be used")
        d = None
        while not d:
            s = ask(f"Which drive? (1-{len(ds)}, Enter to cancel): ")
            if not s: print("Cancelled."); return
            d = next((x for i, x in enumerate(ds, 1) if s in (str(i), x["path"], os.path.basename(x["path"]))), None)
            if not d: print(f"There is no drive {ascii(s)} in the list. Type its number, for example {ds.index(ok[0]) + 1}.")
    why = check(d, need)
    if why: die(f"{d['path']} can't be used: {why}")
    kept = None if erase else stick_files(img, d["path"], False)
    if kept is not None:
        print(f"\nThis stick already has Willows, with {kept / 1e6:.0f} MB of files saved on it (settings, Wi-Fi, downloads).")
        if not yes:
            s = ask("Update Willows and keep those files? (Enter = yes, erase = start over with the files from this PC, c = cancel): ").lower()
            if s == "erase": kept = None
            elif s not in ("", "y", "yes"): print("Cancelled: nothing was written."); return
    if kept is not None: nbytes = DATA_LBA * 512
    elif not yes:
        print(f"\nEVERYTHING on {d['path']} ({gb(d['size'])} {d['model']}) will be erased:")
        for p in d["parts"] or ["(no partitions)"]: print(f"  {p}")
        name = os.path.basename(d["path"])
        if ask(f"Type {name} to erase it and install Willows: ") != name: print("Cancelled: nothing was written."); return
    write(img, d["path"], nbytes, False)
    print(f"\nDone. Willows is on {d['path']}. Unplug it, then boot a PC from it (the boot menu key is usually F12, F11 or F8;")
    print("Secure Boot must be off). Your files and settings are saved on the stick.")

if __name__ == "__main__":
    try: main()
    except KeyboardInterrupt: print("\nCancelled."); sys.exit(1)
