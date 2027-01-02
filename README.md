# Willows

**A small x86-64 operating system that runs Windows programs: its own kernel, its own Win32 layer, and enough of both to run
a modern web browser (LibreWolf, a Firefox build) with YouTube, extensions and downloads.**

Willows boots with GRUB, loads 64-bit Windows `.exe` and `.dll` files directly, and gives them the Windows APIs they expect:
windows and messages, GDI, threads and synchronization, files, pipes, Winsock, TLS, COM basics and more. It has its own
desktop (taskbar, Start menu, file manager, terminal, text editor, settings) and its own small web browser.

> [!NOTE]
> **Willows is 100% AI-generated.** Every line of code, every tool and every document in this repository so far was written by
> AI (Anthropic's Claude, working through Claude Code), directed, tested and reviewed by StacikM.
> Contributions written by people are welcome, and are credited as human work; see [CONTRIBUTING.md](CONTRIBUTING.md#human-and-ai-work).

## What works
| Area | Status |
|---|---|
| **LibreWolf / Firefox** | Runs with its usual multi-process setup: HTTPS sites, YouTube pages, extensions (uBlock Origin), downloads with a save dialog, menus and its own title bar. Runs on a laptop with 4 GB of RAM; tested in QEMU with 6 GB, and 1 GB is too little. Video playback does not work yet. |
| **Classic Win32 programs** | PuTTY's real configuration dialog and terminal; dialog-based and GDI programs; console programs. |
| **Desktop** | Taskbar with program icons and pinned programs (at any side of the screen, in the colour and glass you like), Start menu, programs' own shortcuts, tray icons and messages (through the Windows functions installers use), a panel with the volume, the screen's brightness and the Wi-Fi networks (brightness: Intel laptops of about 2013 to 2018 or through ACPI; not tried on a real one yet), desktop icons, file manager with search, copy and paste, and list/grid views, terminal with pipes and redirection, Notes, Settings (wallpapers or your own picture, colours, brightness, text, volume, mouse and touchpad, US, French AZERTY and Russian keyboards, clock, CPU cores). |
| **Languages** | English and Russian (Settings > Keyboard, language): the desktop and Willows' own programs, file names, and programs that have a Russian version of their own. The Terminal, the browser's messages and the installer are English only. |
| **Files** | `C:\` file system saved to the boot disk (all of it, up to 2 TB; a SATA or IDE drive, or the USB stick Willows booted from), with the Windows behaviour programs rely on. USB drives appear in Files as `D:`, `E:` ... when they are plugged in (FAT, exFAT, and sticks with another Willows on them, which can only be read); files can be saved, copied, renamed and deleted on FAT and exFAT ones, and a message says when a stick can be pulled out (saving is new and not tried on a real PC yet). |
| **PCs** | Boots on BIOS and UEFI PCs from a USB stick, and can be installed on a SATA drive inside the PC and updated from a stick (so far only tried on pretend drives); USB keyboards, mice, touchpads (as a mouse) and hubs (USB 3 controllers, and the USB 2 ones of older Intel PCs, new and only tried in QEMU) or PS/2 ones; a laptop's battery level (ACPI; works on an Acer Aspire E 15). |
| **Network** | Intel e1000 and Realtek RTL8168 (new, not tried on a real card yet), IPv4 (DHCP, DNS, TCP, UDP, ICMP), Winsock 2, TLS 1.2 with verified certificates, WinINet, Windows' own encryption (Schannel) for 64-bit programs: `git clone https://...` works. |
| **Wi-Fi** | Qualcomm QCA9377 only. `wifi` lists the networks nearby; `wifi connect NAME` joins one with a WPA2 password or none and remembers it. Works on an Acer Aspire E 15. |
| **SSH** | `ssh user@host` (keys from `ssh -keygen`, passwords, known hosts) and an SSH server (`sshd -password`, then `run sshd`); both work with OpenSSH. |
| **Sound** | HD Audio sound cards; programs play through waveOut, PlaySound, Beep and WASAPI (LibreWolf's Web Audio plays; its `<audio>`/`<video>` playback still has gaps). |
| **Exceptions** | Windows structured exception handling: C++ `throw`/`catch` (tested with MinGW-built programs), vectored handlers, unwinding; `__try`/`__except` and MSVC's C++ handler are implemented but not yet tested with real programs. |
| **Not yet** | Video playback in LibreWolf, many 32-bit programs (classic ones like Minesweeper run; those that need COM or Microsoft C++ exceptions do not), Wi-Fi cards other than the Qualcomm QCA9377, WPA3, network cards other than Intel e1000 and Realtek RTL8168, NVMe drives, NTFS, microphones, Secure Boot. |

How each part works is described in [docs/INTERNALS.md](docs/INTERNALS.md).

## Download
[**willows.zip**](https://github.com/StacikM/willows/releases/latest/download/willows.zip) has an image to write to a USB stick of 8 GB or more
(with [balenaEtcher](https://etcher.balena.io), for example; **this erases the stick**) or to start in QEMU, and a README with the steps.
It has no Wi-Fi firmware in it, because that is Qualcomm's; an image you build yourself does. [Website](https://stacikm.github.io/willows/)

## Quick start
To build it yourself:

You need a Linux machine with `gcc`/`g++`, `binutils`, `python3`, the GRUB 2 tools (`grub-mkimage`, `grub-bios-setup`,
`grub-mkrescue`), `sfdisk`, `xorriso` and `qemu-system-x86_64`. Optional: Rust with the `x86_64-unknown-none` target (for the
kernel's Rust code; `rustup target add x86_64-unknown-none`) and MinGW-w64 (`x86_64-w64-mingw32-g++`, for the C++ exception test).

    make img                  # build willows.img (kernel, apps and a boot disk with a saved-data area)
    make run-img              # boot it in QEMU (3 GB of RAM by default)
    make run-img MEM=6144     # with enough RAM for LibreWolf

Other targets: `make iso` (a BIOS-bootable `willows.iso`), `make run-c SRC=examples/primes.c` (build and run a plain C file),
`make run-exe EXE=path/to/prog.exe` (boot with your own program; anything in `user/` appears in the Start menu).
`python3 tools/peinfo.py prog.exe` shows which of a program's imports Willows implements.

`make img` keeps the saved files of an existing `willows.img`; delete the image to start from scratch.

## Running on a real PC
`willows.img` is also a USB stick image that boots both BIOS and UEFI PCs. Put it on a stick (8 GB or bigger) with:

    make img
    make usb                  # tools/usb-install.py: pick the stick, confirm, write, check

`make usb` lists only USB drives, never the computer's internal disks, and refuses the drive Linux runs from, drives that are
too small, and drives over 300 GB (usually backup drives; `--allow-big` overrides). Before erasing it shows what is on the stick
and asks you to type its name. It writes only the used part of the image (about a minute) and reads it back to check it.
Writing **erases the stick**, except when it already has Willows: then `make usb` offers to update it and keep the files, settings and
Wi-Fi network saved on it. Then boot the PC from the stick (usually F12, F11 or F8 at power-on), with **Secure Boot turned off** in the firmware settings.
Willows saves your files on the stick itself. It does not write to the PC's own disks unless you install it on one (below): it saves
only to the Willows disk it was started from, and other disks are left alone even when it can see them. What works on real hardware: the
desktop on the firmware's framebuffer, USB and PS/2 keyboards and mice, saving to the stick, power off and restart. The network
needs a cable and an Intel e1000-family or Realtek RTL8168/8111 port, or a Qualcomm QCA9377 Wi-Fi card. The Realtek driver, and
the Intel one for ports in the chipset (ICH9, ICH10), have only been tested on pretend chips so far, so to be safe download LibreWolf in QEMU first (`getlibrewolf`), then write the image to
the stick. Files are read from the stick when they are needed, so leave it plugged in while Willows runs.

To put programs or files from this PC on a stick that already has Willows, without changing anything else on it:

    sudo python3 tools/stick-put.py /dev/sdX Folder 'C:\Programs\Name'

If Willows stops reacting, **Ctrl+Alt+Shift+F12** (on many laptops with Fn) shows at once a screen that says what it was doing: take a photo of it
for a bug report, then hold the power button.

### Installing on the PC, and updating
Start the PC from the stick and open **Install Willows** in the Start menu. It lists the drives inside the PC with what is on them.
Installing **erases the whole drive**: it asks you to type ERASE first, copies Willows (and, if you like, your files, settings and Wi-Fi
network), and reads everything back to check it. Then shut down, pull the stick out and turn the PC on. Willows uses the whole
drive (up to 2 TB). It needs a SATA drive or an old IDE one of 1.2 GB or more; NVMe drives do not work yet. AHCI
and IDE mode in the BIOS settings both work; with RAID mode the drive is not found. Willows cannot share a drive with another system.

To update an installed Willows, make a stick with the new version (`make img`, `make usb`), plug it in, and open **Install Willows**
again, on the running system or started from the stick: **Update** replaces the system and keeps your files. If the power goes out
during the few seconds an update writes, start from the stick and update again; the files are not touched.

With a network there is a way without a stick: **Settings > Updates** (or `update` in the Terminal) looks for a newer release of Willows
here on GitHub when you press the button, and installs it. Only updates signed with this project's key are accepted. Programs you added
to the image yourself (`user/`) and the Wi-Fi firmware are not in an update; the ones on your disk stay. To send out updates for your own
version of Willows, put your own key in `src/updatekey.h` and your address in `apps/update.h`; `tools/release.sh` makes the files.

For Wi-Fi, click the icons at the bottom right and pick a network (or, in the Terminal, `wifi` and `wifi connect NAME`). The network is
remembered on the stick (`C:\System\wifi.cfg`, with a key that opens that network, so do not share that file); `wifi forget` removes it.

If a keyboard, touchpad or something else does not work, open **Start → System log** (the mouse is enough): it shows what Willows
found on USB and saves the whole kernel log as `Documents\system-log.txt`. In the Terminal, `dmesg` shows it.
With no working mouse or keyboard, leave the PC on for two minutes: Willows also saves the log by itself, as `C:\System\boot-log.txt`
on the stick. Read it on a Linux PC with `sudo python3 tools/dev/datafs.py /dev/sdX extract DIR`, which only reads the stick.

## Getting LibreWolf
Open **Start → Get LibreWolf**, or type `getlibrewolf` in the Terminal. Willows downloads the newest official portable build
from [librewolf.net](https://librewolf.net), checks it against the published SHA-256, unpacks it to `C:\Programs\LibreWolf`
(about 510 MB) and adds it to the Start menu. Run it again to update. Willows does not include LibreWolf itself; LibreWolf is
distributed by its own project under its own license.

## Repository layout
| Path | What it is |
|---|---|
| `src/` | The kernel: boot, memory, scheduler, file system, drivers, network stack, window manager, and the Win32 layer (`win32*.c`, `thread.c`, `ipc.c`, `seh.c`, `ucrt.c`, `gdi*.inc`, ...). Mostly C, with C++ (`*.cpp`) and Rust (`src/rust`) support. |
| `apps/` | Built-in programs (all ordinary Windows programs): file manager, terminal, notes, settings, browser and its engine (`apps/web`), QuickJS (`apps/qjs`), tests. |
| `files/` | Files copied onto the disk at boot (`C:\Documents`, fonts in `C:\Windows\Fonts`). |
| `tools/` | Build scripts (disk image, PE writer, C/DLL builders) and `tools/dev/`, the test and debugging tools. |
| `third_party/` | BearSSL (TLS) and uACPI (the firmware's ACPI code). |
| `docs/` | Documentation, and the website (`index.html` and `site/`, for GitHub Pages; no build step, it loads nothing from other servers). |

## Development
- `./TESTS.sh` builds everything and runs the tests headless in QEMU (`--all` for the long set); it never touches `willows.img`.
- [docs/INTERNALS.md](docs/INTERNALS.md) explains the kernel and each part of the Win32 layer.
- [tools/dev/README.md](tools/dev/README.md) describes the headless test setup (a private test disk, scripted QEMU sessions,
  screenshots) and the debugging tools: crash reports, API traces, thread dumps, gdb scripts.
- [CONTRIBUTING.md](CONTRIBUTING.md) covers how to contribute and how human and AI work are labelled.
- [AGENTS.md](AGENTS.md) holds the rules for AI coding agents working on this repository.

## License
Willows is free software under the [GNU General Public License, version 3](LICENSE). You may use, study, change and share it;
anything you distribute that is built from it must be released under the same license, with its source.

Third-party parts keep their own licenses: BearSSL (`third_party/bearssl/LICENSE.txt`, MIT), uACPI 7.0.0 (`third_party/uacpi/LICENSE`, MIT), QuickJS-ng (`apps/qjs/LICENSE`, MIT),
the Open Sans and Hack fonts (`files/Windows/Fonts/LICENSE-*.txt`), musl's math functions (`apps/qjs/math/COPYRIGHT`, MIT). LibreWolf, Firefox and
other Windows programs mentioned here belong to their own projects. The Wi-Fi chip's firmware is Qualcomm's and is not in this
repository: building an image copies it from the PC's `linux-firmware` package, if installed, so an image you share contains it.
