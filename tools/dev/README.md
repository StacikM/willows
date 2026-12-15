# Dev / test tools

- `drive.py` boots `willows.img` in a headless QEMU and sends keys, clicks and screenshots (`build/dev/*.png`). Run it with no arguments for the full step list. Example (build first with `make iso img`):
  `tools/dev/drive.py wait14 ctrl-shift-t wait4 typebrowser ret wait8 ctrl-l typenews.ycombinator.com ret wait25 shot1`
- `post_server.py` is a small echo server for testing POST, `fetch` and `XMLHttpRequest` from the browser (guest URL `http://10.0.2.2:8002/`).
- Test pages live in `files/Documents/` (`jstest.html`, `posttest.html`, `elemtest.html`, `test.js`) and are on the Willows disk under `Documents`. Open one with `browser /documents/jstest.html`.
- `dlltest` (Start menu > Demos & tests) exercises the DLL loader; `jstest "1+2"` runs QuickJS in the terminal.
- `drive.py` always boots a private copy of the image (`build/dev/test.img`), so it never touches your real `willows.img` or its saved files and settings (layout, theme, downloads). The copy starts with an empty data area (US layout); `--keep` carries your saved data into the copy.
- Other PCs: `PC=uefi drive.py ...` boots with UEFI firmware (OVMF, the `edk2-ovmf` package; its settings live in `build/dev/ovmf_vars.fd`). `PC=modern` is a PC like current ones: UEFI, no PS/2 controller, and the keyboard, mouse and disk (as a USB stick) on an xHCI controller, so keys, clicks and saved files go through `src/usb.c`. `PC=modern-hub` puts the keyboard and mouse behind a USB hub; `PC=bios-usb` boots the stick the BIOS way. `./TESTS.sh` runs `modern` and `modern-hub`.
- `tools/usb-install.py` (`make usb`) writes an image to a USB stick. Test it without hardware: `--to-file build/dev/stick.img` writes to a file (boot it as a stick by moving it to `build/dev/test.img`, then `PC=modern drive.py --reuse ...`), and `USB_INSTALL_FAKE=drives.json` (lsblk -J output) replaces the drive list and disables writing to drives. Never test it against the computer's real drives.
- Sound: `AUDIO=1 drive.py ...` gives the VM an HD Audio card whose output QEMU records to `build/dev/audio.wav`; `tools/dev/wavcheck.py` lists the sounds in it with their length, loudness and frequency (e.g. after `beep 440 1000` in the Terminal: one sound of about 1 s at about 440 Hz).
- SSH: `FWD=2222-:22 drive.py ...` forwards a host port to the VM (the guest reaches the host at 10.0.2.2). Test the server with the host's `ssh -p 2222 user@127.0.0.1`; test the client against a throwaway host `sshd` on 127.0.0.1 with its own config, key-only and a `ForceCommand`, stopped afterwards.
- `tools/mkfat.py IMAGE START SECTORS DIR` writes a FAT16 file system (the UEFI system partition) into an image without root; `tools/mkdisk.sh` uses it.

## Running big Windows programs (test.img)
- `mktest.sh ["command" ...]` builds `build/dev/test.img` from the current kernel and apps plus the files in `build/dev/testdata/` (a folder that mirrors `C:\`). Each command runs in turn in a terminal at boot (`C:\System\autorun.cfg`); boot it with `drive.py --reuse wait60 shot1`. Output redirected to a file (`apitest > /Documents/t.txt`) can be read back with `datafs.py`.
  Example: `tools/dev/mktest.sh "apitest -v > /Documents/t1.txt" "/Downloads/librewolf/LibreWolf/librewolf.exe"`
- `datafs.py IMAGE [list | extract DIR | settings | pack DIR]` reads the saved-data area of an image (read-only on `willows.img`; `pack` refuses it). Seed `testdata/` with `datafs.py willows.img extract build/dev/testdata`.
- `missing.py app.exe [dll ...]` follows a program's whole DLL tree and lists the Windows functions Willows does not provide yet.
- Debugging in the running system (all output goes to `build/dev/serial.txt`):
  - crash reports name the module and offset (`at xul.dll+353b18`), scan the stack for return addresses, and print Firefox's `gMozCrashReason`;
  - `TRACE=1 mktest.sh ...` records every DLL's Windows calls (and functions found with GetProcAddress); crash reports list the program's last 40;
  - `Ctrl+F12` (drive.py step `ctrl-f12`) dumps every process and thread: what it waits for, where it was called from, its stack;
  - error exits, `RaiseException`, fail-fast and failed `VirtualAlloc` calls are logged with the caller; page 0 is unmapped, so NULL pointers fault.
  - `Ctrl+F12` dumps also list kernel frames as `k:0x...`; `ksym.sh` names them.
- `strnear.py file.dll ADDR...` names a function in a stripped DLL by the strings it uses (assertions, log texts, pref names).
- `gdbwatch.py`: hardware watchpoint on a running system ("who overwrites this?"); `WATCH_PTR` = a pointer variable whose target to watch, or `WATCH_ADDR`. Start QEMU with `QEMU_EXTRA=-s`.
- LibreWolf: `mktest.sh "set MOZ_DISABLE_SOCKET_PROCESS=1 MOZ_DISABLE_CONTENT_SANDBOX=1" "/Downloads/librewolf/LibreWolf/librewolf.exe"`, then
  `MEM=6144 drive.py --reuse "until:CPU exception:200" wait30 at500,101 mb1 wait0.3 mb0 typefile:///C:/Documents/hello.html ret wait25 shot1`
  (it needs more than 3 GB of RAM; Willows uses the memory above 4 GB for programs' pages and images).
- `tools/mkiconfont.py` rebuilds `files/Windows/Fonts/WillowsIcons.ttf`, the caption-button icon font that DirectWrite serves as "Segoe Fluent Icons" / "Segoe MDL2 Assets".
- With `TRACE=1` the serial log also shows pipe traffic (`[pipe]`), completion-port packets (`[iocp]`), cross-thread posted messages (`[msg]`) and top-level window activity (`[wm]`).
