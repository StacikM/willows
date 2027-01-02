"""What stick-cores.py and stick-put.py share: is this a Willows stick, and what is saved on it (the format: src/fs.c, "The data area")."""
import json, os, stat, struct, subprocess, sys
DATA_LBA, WILLOWS_ID, MAX = 122880, 0x574C5753, 64 * 10**9                     # (the first two as in tools/usb-install.py)
FILE, DIR, TOMB, FREE = 0, 1, 2, 4

def die(m): sys.exit(os.path.basename(sys.argv[0]) + ": " + m + " Nothing was changed.")

def target(path):
    """(real path, size in bytes) of a USB stick of at most 64 GB, or of an image file, with Willows on it; anything else ends the program"""
    dev = os.path.realpath(path)
    if os.path.basename(dev) == "willows.img": die("that is your own image: do it in Willows.")
    if not os.path.exists(dev): die(f"{dev} does not exist.")
    if stat.S_ISBLK(os.stat(dev).st_mode):
        d = json.loads(subprocess.run(["lsblk", "-J", "-b", "-d", "-o", "PATH,SIZE,TRAN,TYPE,MODEL", dev], capture_output=True, text=True, check=True).stdout)["blockdevices"][0]
        if d["type"] != "disk" or d["tran"] != "usb" or int(d["size"]) > MAX: die(f"{dev} is not a USB stick of at most 64 GB.")
        size = int(d["size"]); print(f"{dev}: {(d['model'] or 'USB drive').strip()}, {size / 1e9:.1f} GB")
    elif os.path.isfile(dev): size = os.path.getsize(dev)
    else: die(f"{dev} is neither a drive nor an image file.")
    try:
        with open(dev, "rb") as f: mbr = f.read(512)
    except PermissionError: die(f"{dev} can only be read with sudo.")
    if len(mbr) < 512 or mbr[510:512] != b"\x55\xAA" or struct.unpack_from("<I", mbr, 0x1B8)[0] != WILLOWS_ID: die("Willows is not on it.")
    return dev, size

def header(f):
    """(version, number of records, sectors in use)"""
    f.seek(DATA_LBA * 512); magic, ver, n, total = struct.unpack_from("<IIII", f.read(512))
    if magic != 0x53464C57 or ver not in (3, 4): die("there are no saved files of a known format on it: start Willows from it once.")
    return ver, n, total

def records(f):
    """every record: (kind, name, size, sequence number, position of its data). Ends the program if they do not add up"""
    ver, n, total = header(f); at, end = (DATA_LBA + 1) * 512, (DATA_LBA + total) * 512
    while at < end:
        f.seek(at); h = f.read(512)
        if len(h) < 512 or h[128] not in (FILE, DIR, TOMB, FREE): die("what is saved on it cannot be read.")
        name = h[:127].split(b"\0")[0]
        if len(name) == 127: name += h[256:].split(b"\0")[0]
        size, alloc = struct.unpack_from("<QQ", h, 136); kind = h[128]
        if kind == FILE: alloc = max(alloc, (size + 511) // 512)
        yield kind, name.decode("utf-8", "backslashreplace"), size, struct.unpack_from("<I", h, 152)[0], at + 512
        at += 512 + alloc * 512
    if at != end: die("the list of what is saved on it is damaged.")
