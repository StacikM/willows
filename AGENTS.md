# AGENTS.md

Instructions for AI coding agents working on Willows. Read this before changing anything. People are welcome to read it too;
[CONTRIBUTING.md](CONTRIBUTING.md) is the guide written for them.

Willows is a hobby x86-64 operating system that runs Windows programs (up to LibreWolf/Firefox) on its own kernel and Win32
layer. Background: [README.md](README.md), [docs/INTERNALS.md](docs/INTERNALS.md), [tools/dev/README.md](tools/dev/README.md).

## Rules
1. **Never touch `willows.img`.** It holds the maintainer's saved files and settings (downloads, keyboard layout, browser
   profile). Do not write, rebuild, boot or delete it: no `make img`, `make run-img`, `make run-exe`, `make run-c`, and never
   `make clean` (it deletes the image). Test on the private test disk `build/dev/test.img` with the tools in `tools/dev/`.
   Reading it with `tools/dev/datafs.py willows.img list` is fine.
2. **Keep test and debugging tools in the repository**, in `tools/dev/`, documented in `tools/dev/README.md`. One-off throwaway
   scripts belong in your own scratch space, outside the repository.
3. **Do not commit or push unless asked.** Commits made with AI end with a `Co-Authored-By:` trailer naming the model (see
   [Commits](#commits)). Never rewrite published history.
4. **Never add third-party binaries** to the repository: no LibreWolf/Firefox files, no Microsoft DLLs, nothing from `user/` or
   `build/dev/testdata/`. Willows downloads LibreWolf from its own servers (`getlibrewolf`).
   The same goes for updates: make them with `tools/release.sh` only, put one online only when the maintainer says so, and never print,
   copy or commit the signing key (`~/.config/willows/update-key.pem`).
5. **Test before saying something works**, on the test disk, and say plainly what was and was not verified.

## Building
    make -s all          # kernel (kernel.elf / kernel64.elf) and every app in apps/; this does not touch willows.img

The kernel is C (`gcc -m64 -ffreestanding -mgeneral-regs-only -O2`): **no floating point or SSE in kernel code**. It can also
have C++ (`src/*.cpp`, include `src/cxx.h`: no exceptions, RTTI or standard library) and Rust (`src/rust`, `no_std`, target
`x86_64-unknown-none`); see [docs/INTERNALS.md](docs/INTERNALS.md#languages-in-the-kernel). Prefer C for small changes to C files;
use C++ or Rust for new self-contained parts where they make the code simpler or safer (Rust for parsing untrusted data).
Apps are built as Windows PE files by `tools/buildc.sh` (`-mabi=ms`, a small libc in `apps/shim`, imports declared in
`apps/winui.h`); `apps/cxxtest.exe`, `apps/shelltest.exe` and `apps/tlstest.exe` are built with MinGW-w64, `apps/wowtest.exe` with the
i686 one. After adding a Windows function, run `python3 tools/dev/mkwow.py` and build again, or 32-bit programs do not get it.

## Testing
`tools/dev/mktest.sh` builds `build/dev/test.img` from the current build plus `build/dev/testdata/` (a folder that mirrors `C:\`),
with commands that run in a terminal at boot. `tools/dev/drive.py --reuse` boots it headless in QEMU, sends keys and clicks, and
saves screenshots to `build/dev/*.png`; the serial log goes to `build/dev/serial.txt`.

**Run `./TESTS.sh` before calling a change done.** It builds, boots the test disk once and checks the API suites (apitest 43,
apitest2 33, apitest3 72, cxxtest 8, shelltest 40 and, as a 32-bit program, wowtest 64 checks), the network, that saved files survive reboots (`fstest`, four boots), that `shutdown` turns the PC off, that registry changes survive a reboot (two boots), the kernel's C++/Rust self-tests (`Languages: C++ ok, Rust ok` in
the serial log), sound (Beep, waveOut and PlaySound recorded from an HD Audio card and checked for pitch and length), a UEFI PC
with only USB input and a USB stick as the disk (`PC=modern`, two boots, one through a hub, and a third with a very slow stick), a PC from before USB 3 (`PC=old` and `PC=old-hub`), a laptop with a pretend battery (`tools/dev/battery.asl`) whose keyboard and mouse interrupts are cut off, the tray's panel (Wi-Fi list, brightness, volume), Ctrl+Alt+Shift+F12 (a panic on request, also while the kernel hangs), that the desktop goes on under load (`latencytest load`), that 40 programs can run at once (`latencytest programs`), that programs run on 4 and 8 CPU cores (`smptest`, 12 checks, and the API suites) and with the kernel's lock on one core (`cores.cfg`), that files can be read from a slow USB stick and a slow SATA drive while others are being written, that the desktop goes on while a message box and a Save window are open, that settings chosen with the mouse survive a restart, the screen's size chosen in Settings (kept, and not answered), the taskbar at every side of the screen and its colour (`apitest3 taskbar`, 16 checks, and the mouse), keyboard layouts (one: no switching), Russian (every text translated, chosen in Settings, typed, kept after a restart), USB drives (`usbtest`: FAT32 and exFAT sticks read, copied from and unchanged afterwards, one pulled out and plugged in again, a stick with Willows on it, and sticks written to, also pulled out in the middle of it, and checked with Linux's `fsck`; `src/rust/src/fat.rs`, `fatwrite.rs` (`tools/dev/fattest.sh`) and `wfs.rs` on the host), installing on
a pretend SATA drive and updating it, and on an IDE one (in VMs of their own beside the other tests), updates from the internet (`tools/dev/updatefiles.sh`: bad ones refused, a good one installed, turned off halfway; only with the signing key), partition tables (`src/rust/src/parts.rs`), shortcuts and icons (`src/rust/src/shell.rs`), a program's tray icon and pinning with the mouse, that a big program clicked several times starts once and can open a file from a USB drive (`tools/dev/opentest.cpp`), Windows' encryption (`tlstest local`, 31 checks, with `tools/dev/tls_server.py`; `src/rust/src/cert.rs` on the host), the USB input parser on the
host (`tools/dev/hidtest.c`), the Realtek network driver on a pretend chip (`tools/dev/rtltest.c`), the Intel one on a pretend chipset port (`tools/dev/e1000test.c`), IDE drives on pretend controllers (`tools/dev/idetest.c`), the Wi-Fi driver on another (`tools/dev/wifitest.c`), TCP against Linux's over a lossy pretend network (`tools/dev/tcptest.c`), the touchpad driver on pretend pads (`tools/dev/tptest.c`), the file system on a pretend disk with power cuts (`tools/dev/disktest.c`) and that nothing crashed or panicked;
exit status 0 means everything passed. `./TESTS.sh --panic` adds the three
panic paths and two freezes, `--librewolf` a LibreWolf smoke test, `--all` both. Logs and screenshots:
`build/dev/tests/`. In new tests, end a boot with `until:RE:N` or `shutdown` + `off:N` (drive.py steps), not a fixed `waitN`.

The same by hand, for one scenario:

    tools/dev/mktest.sh "sleep 8" "apitest > /Documents/t1.txt" "nettest > /Documents/t4.txt"   # (sleep 8: DHCP first)
    tools/dev/drive.py --reuse wait60
    python3 tools/dev/datafs.py build/dev/test.img extract build/dev/out && tail -1 build/dev/out/Documents/t*.txt

`TESTDATA=dir tools/dev/mktest.sh ...` builds the test disk from another folder than `build/dev/testdata/`. To check a behaviour
against real Windows semantics, build a small program with `x86_64-w64-mingw32-g++ -static` and run it both under Wine on the
host and in Willows.

LibreWolf: put a LibreWolf portable folder in `build/dev/testdata/` (or run `getlibrewolf` inside the test system), then
`tools/dev/mktest.sh "/Programs/LibreWolf/LibreWolf/librewolf.exe https://example.com/"` and
`MEM=6144 tools/dev/drive.py --reuse wait90 shot1`. It needs `MEM=6144`; the default 1 GB fails with "Couldn't load XPCOM".
Each `drive.py` call boots a fresh VM from the image, so put all the steps of one scenario in one call.

## Debugging
- **Crash reports** (serial log) name the module and offset (`at xul.dll+d40f30`), scan the stack for return addresses, dump the
  object `rcx` points at, and print Firefox's crash reason. Kernel addresses appear as `k...`; name them with
  `addr2line -f -e kernel64.elf 0x...` or `tools/dev/ksym.sh`.
- `TRACE=1 tools/dev/mktest.sh ...` logs file, pipe, socket, message and completion-port activity and keeps the last API calls
  for crash reports. Tracing changes timing; a race may disappear under it.
- `ctrl-f12` (a `drive.py` step) dumps every process and thread with what it waits for.
- A **kernel panic** (`*** PANIC:` in the serial log) names kernel functions from `C:\System\kernel.sym`. In kernel code, stop on
  an impossible state with `kernel_panic("...", ...)` rather than halting by hand. `panic c|rust|fault|hang|hangcall` in the Terminal tests the
  panic path.
- Stripped DLLs: `tools/dev/pefunc.py` (which function contains an address), `tools/dev/strnear.py` (the strings a function
  uses, e.g. assertion texts, which usually name it), `tools/dev/missing.py` (Windows functions a program needs that Willows lacks).
- gdb (start QEMU with `QEMU_EXTRA=-s`): `tools/dev/gdbhits.py` (log every call of a function, cheap enough for races),
  `gdbtrace.py`, `gdbwatch.py` (hardware watchpoints), `gdbrtti.py` (name C++ objects by RTTI).
- Unimplemented APIs are logged as `[soft] unimplemented X called from y.dll+...`; a missing API that a program needs is usually
  the bug.

## Code conventions
- Match the surrounding style: dense C, short helpers, comments that explain *why* at the point where it matters (often the
  Windows behaviour being imitated and which program needs it).
- Windows API implementations are `WINAPI` (ms_abi) functions registered in an export table: `K(...)` in `src/win32.c`, `X(...)`
  in `src/win32x.c`, `YD(...)` in `src/win32y.c`, `T(...)` in `src/thread.c`, and so on. `ntdll` names are registered with an
  explicit `{"ntdll", "Name", fn}` entry.
- Imitate Windows exactly where programs depend on it: return values, `SetLastError` codes, NTSTATUS codes, structure layouts.
  A failure must set an error code (a stale one surfaces later as a confusing error, e.g. "Error 317").
- **Handle numbers are global**, not per process (file handles from `0x5000`, pipes from `0x50000`, mappings `0x40000`, kernel objects
  through `ko_get`). Anything a process holds must be owned and released when it exits, and duplicated handles must be counted.
- Every call from the kernel into a program is written `PROG(function, call)`, and every kernel function handed to a program goes through
  `gate_for`: see [docs/INTERNALS.md](docs/INTERNALS.md#cpu-cores).
- Kernel code is never preempted and runs in the calling program's thread; anything that waits must use the existing wait
  helpers (`idle_wait`, `thread_note_wait`).
- Log rare failures to the serial log with `kdbg` (prefix like `[pipe!]`); keep per-call logging behind the trace switch.
- Text is UTF-8 everywhere in Willows; cut and step through it by characters (`u8back` in the kernel, `apps/u8.h` in apps). A text the user
  sees goes through `tr("...")` (kernel) or `T("...")` (apps) and gets its Russian in `src/lang_ru.inc`; `tools/dev/langcheck.py` lists
  what is missing.
- Built-in apps use `apps/winui.h` for imports; add an `IMP(...)` line there when an app needs a new function.

## Commits
- Write a short summary line, then what changed and why, with the user-visible effect first.
- End AI-made commits with a trailer naming the model, for example:
  `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`
- Commits written entirely by a person carry no AI trailer; that is how human work is told apart (see
  [CONTRIBUTING.md](CONTRIBUTING.md#human-and-ai-work)).
