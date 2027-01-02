# Willows internals

How Willows is put together, subsystem by subsystem. For building and running it, see the [README](../README.md); for the test and
debugging tools, see [tools/dev/README.md](../tools/dev/README.md).

## Kernel model
- One address space, ring 0 for everything. Programs and the kernel share the page tables; RAM above 4 GB is mapped at 48 GB and used
  for program pages and DLL images.
- Processes and threads are scheduled cooperatively inside the kernel (they switch when they wait: message loops, `Sleep`, waits on
  objects, I/O). Program code is also preempted by the timer every 10 ms (`timer_preempt` in `src/proc.c`), so a program that spins
  cannot freeze the system. Kernel code is never preempted, so the kernel needs no locks.
- Who runs next (`schedule` in `src/proc.c`): threads that compute take turns (the "round"); a thread that waits only looks whether its
  wait is over, so after every turn, and whenever something is woken, each waiting thread gets one look (a "sweep"). A sweep ends after
  10 ms, because threads that keep waking each other would make it endless, and the desktop (slot 0) gets the CPU at least
  every 20 ms, or twice as long as it last needed. `latencytest load` checks this.
- Faults go through an IDT with a TSS; page faults and double faults use their own stack (IST1), and so do the
  timer, keyboard and mouse interrupts (IST2): a page fault while the CPU pushes an interrupt's frame on a stack that has yet to grow
  loses the interrupt, and the 8259 waits for its end forever. CR0.WP is on.
- Stacks are reserved and committed lazily (`vmem_alloc_stack` / `vmem_grow_stack`). Read-only pages of a DLL are shared between the
  processes that load it, with copy-on-write (`pe_cow_fault`).
- Most tables have a fixed size and are shared by all programs: 63 programs (`MAXPROC`), 2560 threads, 4096 file mappings, 1024 open
  files and 1024 pipes. LibreWolf alone uses a process per open site and half a dozen more. Running out is logged (`[proc!]` ...).
- Per-process resources (heap blocks, pipes, kernel objects, sockets, GDI objects, environment, window classes, exception handlers)
  are owned by their process and released when it exits.

## CPU cores
Willows can run programs on up to 16 cores. This is new and off by default: `C:\System\cores.cfg` says how many to use (`all` or a number);
without the file it uses one core and leaves the others asleep. Settings writes it, and `tools/stick-cores.py` changes the number on a stick.
- Starting them (`src/smp.c`): the cores listed in the ACPI MADT are woken with INIT and start-up messages, go from real mode to 64-bit mode in
  `ap_boot` (`src/boot.S`, copied to a free page below 640 KB), get their own GDT, TSS and interrupt stacks, and sleep.
- One lock around the whole kernel (`bkl_lock`). Only one core at a time runs kernel code, so "kernel code is never preempted" stays
  true for all the code that relies on it; programs' own code runs on all cores at once. The lock belongs to a core and stays taken
  across a thread switch; cores get it in the order they asked (an unfair lock starved the desktop for seconds). `cur`, `cur_thr` and `cur_teb` stay ordinary variables: the core that takes the lock sets them.
- Programs call the kernel's functions directly (there is no system call instruction), so a *gate* in front of each function takes the lock
  (`gate_for`, `gate_enter` in `src/boot.S`), put there when an import is resolved, by `GetProcAddress`, and in the tables of COM objects.
  The gate copies the stack arguments (16 arguments in all; more for `printf` and `scanf`). A new way to hand a kernel function to a
  program must use `gate_for` or `gate_table` too. A few functions have no gate (`ungated` in `src/smp.c`): the ones that look at their
  caller's frame (`RaiseException`, `RtlUnwind`...) take the lock themselves, `memcpy` and its kind need none. SRW locks,
  `SwitchToThread` and the clocks have none either, because programs with many threads call them all the time: a free SRW lock is taken with one
  atomic operation, and only a thread that must wait, or a release that somebody waits for, goes into the kernel. Code without a gate
  must not use `cur` before `bkl_enter()`.
- **Every call from the kernel into a program must be written `PROG(function, call)`** (`PROGV` if it returns nothing): it lets go of the
  lock meanwhile. A forgotten one is logged as `[smp!]`. `CALLER()` is the program's return address, looking through the gate.
- `cores.cfg` with the word `gates` uses one core with the lock and the gates, to test them alone. Without the file there are none, and
  the calls are as direct as before.
- Scheduling (`schedule` in `src/proc.c`): every core picks its next thread itself. The first core runs the desktop and all 32-bit programs;
  the others take the rest and sleep when there is nothing (`sched_idle_loop`). A core that gives the lock back and leaves something to do
  (`bkl_work`) wakes a sleeping one with an interrupt (`smp_kick`). Only the first core has a timer interrupt; it interrupts the others when a
  time slice is over. A thread that was in the kernel at that moment is switched when its call returns (`gate_work`).
- Interrupt handlers of the drivers may touch what kernel code uses, so their work runs on the core that holds the lock (`dev_irq`).
- When a mapping is removed or replaced, every core must forget it (`TLB_CHANGED`): that happens before the lock is given back.
- A thread must leave the other cores before it is suspended or ended, and all of a program's threads before the program is cleaned up:
  `sched_stop`, which gives the lock back meanwhile, so look again at what you knew before.
- Known limits: programs that call the kernel all the time gain little, as they wait for the one lock. 32-bit programs share one core.

## Booting and hardware
- The disk image (`tools/mkdisk.sh`) boots BIOS and UEFI PCs: GRUB's BIOS boot code in the MBR, and GRUB for UEFI in a small
  FAT partition (`EFI/BOOT/BOOTX64.EFI`, written by `tools/mkfat.py`). Both read the same `grub.cfg` from the ext2 partition and
  load the kernel with Multiboot 2; the kernel also accepts Multiboot 1 (`make run`, `qemu -kernel`). `src/bootinfo.c` copies the
  loader's information before anything else (GRUB on UEFI leaves it where the heap will be) and converts Multiboot 2 to the
  Multiboot 1 layout; it also keeps the ACPI root pointer, which UEFI firmware does not put where BIOS-era code looks.
- Memory: the kernel heap is the largest usable range below 3 GB in the firmware's memory map that holds neither the kernel nor
  the modules (UEFI leaves holes in low memory); RAM above 4 GB is mapped at 48 GB. Device memory above 4 GB (64-bit PCI BARs, a
  graphics card's framebuffer) is mapped into a window at `0xFFFFFF0000000000` (`mm_map_dev`); the framebuffer is write-combining.
  Windows programs read the system's clock, version and memory size straight from a page at `0x7FFE0000`
  (`KUSER_SHARED_DATA`; `usd_init` and `usd_tick` in `src/nt.c`). That is an address of real RAM or firmware tables on many PCs, so
  `mm_shared_page` puts our page there, read-only, and firmware tables must be read through `mm_phys`.
- Addresses below 2 GB for 32-bit programs (`src/mm.c`): the kernel is linked at 32 MB (`linker.ld`), because old programs without
  relocations want `0x400000` or `0x1000000`. Such a program gets page tables of its own (`mm_space_new`) that differ from the common
  ones only from 4 to 32 MB, so several can run at once. `0x60000000`-`0x7FE00000` is for the heaps, stacks and DLLs of all 32-bit
  programs, each at its own address. The kernel reaches the RAM behind both ranges at its physical address + `0xB00000000`; whatever
  gives a device a physical address must use `mm_plain` (is this memory mapped one to one?), and device registers `mm_map_dev`.
- Interrupts come from the 8259 PICs through the local APIC's LINT0 ("virtual wire"), which `lapic_virtual_wire` sets up because
  UEFI firmware need not leave it so. Spurious IRQ 7/15 and the APIC's spurious vector have handlers. Power off and restart use
  ACPI (the FADT from the XSDT or RSDT; the reset register, then port 0xCF9), with the PS/2 controller only as a last resort.
- Input: PS/2 keyboard and mouse when there is a controller (`ps2_present`: PCs without one read 0xFF from its ports), and USB.
  The two PS/2 devices share one controller that sends nothing more until its byte is read, so a single missed interrupt would silence
  both; the timer picks such a byte up (`ps2_tick` in `src/keyboard.c`), and the `[ps2]` lines of the kernel log count them.
  `src/usb.c` drives xHCI controllers by polling (the 1 kHz timer reads the event rings): it takes the controller from the firmware
  (BIOS handoff), resets ports, sets devices up (Enable Slot, Address Device, descriptors, Configure Endpoint), and serves HID
  devices, hubs (USB 2 and 3, transaction translators for low/full-speed devices behind high-speed hubs) and bulk-only USB storage
  (SCSI READ/WRITE(10) through a bounce buffer). Devices plugged in later are set up by `usb_service` in the System process's loop;
  a device that fails to set up is reset and tried again, and a failed report transfer is recovered; if reports keep failing, the
  device is set up again. Keyboards and mice on the PC's own ports that are still silent 3 s after the desktop appeared are set up
  again once (`wake_silent`: a Surface Go's Type Cover did not work from boot, only when attached later).
- PCs from before about 2012 have EHCI controllers (USB 2.0) with UHCI ones beside them for slow devices: `src/usb2.inc`, a second layer
  under the same `usb.c`. Each endpoint has a page with its queue head and transfer descriptors; results are reported as if they came
  from xHCI. Slow devices behind a high-speed hub are reached with split transactions, which QEMU cannot test. OHCI (older AMD and NVIDIA
  chipsets) is not supported.
- HID: `src/hid.c` parses each interface's report descriptor into the fields Willows uses (keys as bits or as a list, movement,
  positions, wheel, buttons, with report IDs), so touchpads in mouse mode, tablets and second keyboard interfaces work, not only
  boot-protocol devices; a boot device with an unusable descriptor gets the boot protocol. Keys become PS/2 scancodes for
  `src/keyboard.c`, with key repeat. The raw descriptors are in the kernel log.
- Boot screen: `src/splash.c` (`splash_step(text, percent)`), until the window manager starts. The boot messages it hides are in the
  kernel log, with the time each step began. Of the saved files only the list is read, not their contents.
- Kernel log: everything sent to the serial port is also kept in memory (`klog_read` in `src/console.c`: the first 48 KB and the
  last 128 KB). The Terminal's `dmesg` reads it through a Willows-only kernel32 function, `WillowsKernelLog`; Start > System log
  runs `dmesg -s usb`, which also saves it all to `Documents\system-log.txt`. `klog_service` saves it by itself 20, 60 and 120 s
  after boot (`System\boot-log.txt`), with the state of the USB ports and the PCI devices, and again when a USB device drops out.
- Battery: `src/acpi.c` reads it through the firmware's ACPI code, which uACPI (`third_party/uacpi`) interprets: `_BST`, `_BIX` or
  `_BIF`, `_PSR`, every 10 s from the System process's loop. It includes an embedded controller driver (polled; the ACPI interrupt
  stays masked). PCs whose tables mention no battery (PNP0C0A) are left alone: uACPI is not started and ACPI mode stays off. Once
  ACPI mode is on, the power button is watched too: a second press within 5 s shuts Willows down properly (`power_button` in
  `src/tray.inc`; Settings can change that). The tray and `GetSystemPowerStatus` show `battery`.
- Screen brightness: `src/backlight.c` sets the backlight's duty in the chipset registers of Intel graphics (8 to 200 series, as
  Linux's i915 does); other laptops go through ACPI (`_BCL`, `_BCM`, `_BQC` in `src/acpi.c`). ACPI also reports the brightness keys
  (Notify 0x86 and 0x87). It is not saved. Not tried on real hardware yet.
- The tray's panel (`src/tray.inc`, part of `wm.c`): volume (`audio_master` in the mixer, saved as `volume` in `settings.cfg`),
  brightness and the Wi-Fi list. One function, `tray_ui`, both draws the panel and says what is at a point. Wi-Fi requests take
  seconds, so `wifi_ui_ask` leaves them for a program of its own, `wificon -job`; `wifi_ui` holds the list and the result.

- Laptop touchpads on the PS/2 port (`src/touchpad.c`): Synaptics and Elan pads are switched from pretending to be a mouse to reporting
  finger positions, which become pointer movement with acceleration, taps, tap and drag, two-finger scrolling (the page follows the
  fingers) and clicks (right: two fingers, or the bottom right corner of a pad that is pressed as a whole). Other makes stay mice.
  Scrolling goes to programs in 1/120 of a wheel step (`mouse_scroll`; lists and 32-bit programs get whole steps), rolls on after a
  swipe until the pad is touched or a key is pressed, and survives a finger the pad loses for a moment. Pads that are pressed as a whole
  click easily by accident, so a press during scrolling is ignored and a two-finger press clicks only when the fingers did not move.
  Tested on the pretend pads of `tools/dev/tptest.c`; pointer, taps and clicks also on one real Synaptics clickpad.

## Sound
- `src/hda.c` drives Intel HD Audio controllers (every PC since ~2006, QEMU's `intel-hda`): codec commands through the CORB/RIRB
  rings, then from each connected output pin (line out, speaker, headphones) a path back to a DAC through mixers and selectors,
  unmuted (only the amplifiers a widget has); every DAC plays the same stream, 48 kHz 16-bit stereo, from a ring of 8 DMA buffers.
  Realtek codecs also need vendor settings before the speaker amplifier turns on (`realtek_setup()`; not confirmed on real laptops yet).
- `src/audio.c` is the mixer: up to 16 streams in any PCM/float format and rate, converted and resampled (linear) in integer code,
  mixed from the timer interrupt 40 ms ahead of the card. Without a card, streams are consumed in real time all the same.
- `src/winmm.c`: waveOut (a helper thread per device feeds the mixer and returns buffers through the callback the program chose),
  PlaySound / sndPlaySound (WAV files, memory, resources; async and looped), Beep, MessageBeep.
- `src/wasapi.cpp`: WASAPI (IMMDeviceEnumerator, IMMDevice, IAudioClient 1-3, IAudioRenderClient, IAudioClock, volume and session
  objects) for one "Speakers" endpoint, shared mode, event-driven streams. The padding it reports is the real queue minus up to
  60 ms, so programs keep enough queued for the mixer's lead and late thread wake-ups.

## SSH
- `apps/sshlib.h` is the protocol on BearSSL (compiled for programs into `build/bearssl-app.a` by `tools/buildssh.sh`):
  curve25519-sha256, ecdsa-sha2-nistp256 host and user keys (the client also checks rsa-sha2-256/512 host keys), aes128-ctr with
  hmac-sha2-256, rekeying. `apps/ssh.c` is the client (known_hosts, keys, passwords and keyboard-interactive, a pty with VT keys);
  `apps/sshd.c` the server (a salted password hash in `C:\System\sshd.cfg`, `authorized_keys`, one connection at a time). Its shell
  is `terminal --stdio`: the Terminal without a window, reading command lines from a pipe; sshd does the line editing.

## Files
- A hierarchical file system rooted at `C:\`, whose list of files is held in RAM. Everything in `files/` is loaded at boot; `Desktop`, `Documents` and
  `Downloads` are the user's folders.
- The contents of saved files stay on the disk until a program opens them: `f->data` is 0 until `fs_load(f)`, so kernel code never uses
  it without calling that first (or `fs_data(f)`, for a pointer that is kept). Programs' reads and starts go through `fs_prepare`, which reads big files in
  steps of 1 MB and lets the desktop run in between; files over 16 MB are read in pieces and not kept. While less than a third
  of the RAM is free, saved files nobody has used for a minute leave memory again (5 s when less than a fifth is free), the longest unused first and
  programs and DLLs last (`fs_forget`). So a stick must stay plugged in while Willows runs.
- Changes are saved to a data area on the boot disk (from LBA 122880, behind the partitions, to the end of the disk, at most 2 TB), folders and deletions
  included, so they survive reboots. `C:\Temp` is never saved, and a file bigger than half the area stays in RAM only. `make img`
  keeps the data area when it rebuilds the image. `src/disk.c` gives the drives inside the PC (`src/ahci.c`) and USB drives
  (`src/usb.c`) one numbering. Drives on a controller in IDE mode are found and driven by `src/ata.c`, at every place of every
  controller; `ahci.c` treats them like its own, so both kinds share the queue for writes and the handling of errors. Files are only saved to a Willows disk: `fs_willows_disk()` in `src/fs.c` requires Willows' partition table (disk ID `0x574C5753`, the system partition at
  sector 2048, no partition reaching into the data area) or an existing saved-data header, so it never writes over another
  system's disk. ISO/CD boots and NVMe drives have no disk driver, so files stay in RAM there.
- Two Willows disks in one PC (an installed one and a stick): each has a number, 0 on a stick and a random one on an installed drive,
  in sector 2046 (`disk_info` in `src/disk.c`, with the build time and version) and in `/boot/grub/disk.cfg`, which GRUB passes to the
  kernel as `disk=...`. The kernel loads and saves files only on the disk with that number, so never on the one it was not started from.
- The area is a header ("WLFS", format 4; paths have up to 256 characters below `C:\`, as on Windows, and longer ones are refused) and records in a row: a 512-byte record header (path, kind, size, sectors reserved), then
  the data. A changed file is rewritten in place when it fits (records keep a quarter more room to grow), otherwise it gets a new record, and
  the old one becomes free space once the new one is complete; if the power goes in between, both are there and the higher sequence number
  (in the record header) wins. When the area is full to its end, records from the end move into gaps, then the spare room behind files
  is given back, and only then do outgrown versions make room before the new ones are written. Damaged saved data, or data from a newer Willows, is never
  written over: saving is switched off instead. `tools/dev/disktest.c` tests all of this with power cuts and lost writes.
- Background saving must not freeze the desktop on a slow stick: it works in slices of about 60 ms with pauses between them, and of a
  file over 64 KB only the pieces that changed are written (`changed()`, up to 64 pieces per file). A big file in a new place is
  written first and its record header last, so a power cut in between leaves free space there, not half a file. An `[fs]` line
  in the log names a save that took too long.
- USB drives are `D:`, `E:` ... (`src/vol.c`, called from the System process's loop): every partition with FAT12, FAT16, FAT32 or exFAT on it, and
  the saved files of a stick that has another Willows on it (`src/rust/src/wfs.rs`; its list is read a little at a time, and `System`, where the Wi-Fi
  passwords are, is left out). `src/rust/src/fat.rs` reads the FAT ones and exFAT (untrusted data), `fatwrite.rs` writes them. A stick with another Willows on it can only be
  read, and so can a stick whose file system looks damaged: programs that try get error 19 (`ERROR_WRITE_PROTECT`).
  - A drive can be pulled out at any time, so nothing is ever written over: new contents go to free clusters, then the table (both copies of the FAT, or
    exFAT's bitmap) is written, then the folder's entry switches over to them in one sector, and only then are the old clusters free again. Pulled
    out in between, there is the old file or the new one, and at worst some lost room that a disk check gives back. The "not clean" mark is set before the first write.
  - Making, deleting and renaming goes to the drive at once. What a program writes stays in memory and is saved as a whole when it
    has been quiet for a second (`fs_vol_save`, a piece at a time from the System process's loop); `CopyFile` to a drive does not go
    through memory (`copy_to_vol`). Once everything is on the drive, its cache is emptied, the "not clean" mark goes and a message says it can be pulled
    out (`rest` in `src/vol.c`).
  - Their files are in the same table as those of `C:\`, under names like `D:/Photos/a.jpg`. A folder is read when somebody first
    looks into it (`vol_folder` in `src/fs.c`), and folders nobody has used for a while leave the table when it is full (`vol_evict`).
  - Contents are loaded like those of saved files. When the drive is pulled out, its names go, and handles that are still open return errors.
    `usb_disk_plug(i)` counts, so another stick in the same place is noticed.
  - Names are UTF-8 in Willows, as on its own disk; a name that exists twice gets `~2`.
- A `[stall]` line in the log means the desktop stood still for over a second (`stall_check` in `src/proc.c`). It says how long the
  kernel waited for a disk, the longest time without a thread switch and where in the code that was (long: one call held everything up;
  short: too many threads wanted the CPU), and which programs had the CPU.
- Windows semantics that programs rely on: directory listings return `.` and `..`; a file deleted while open stays readable through
  its open handles; `DuplicateHandle` of a file is a counted reference; names with an alternate data stream (`file:stream`) are
  refused, as on FAT32; `GetDiskFreeSpaceEx` reports the real saved-data space.
- File APIs: `fopen`, `CreateFile`, `FindFirstFile`, `MoveFile(Ex)`, `CopyFile(Ex)`, `SetFileInformationByHandle` (rename, delete,
  size), `GetFileInformationByHandleEx`, `NtReadFile`/`NtWriteFile` (Rust's standard library uses them), the Open/Save dialogs.

## Programs and DLLs
- 64-bit PE32+ programs and DLLs load from the file system (`src/pe.c`, `src/dll.c`): static and delay-load imports, exports by name,
  ordinal and forwarder, relocations, nested dependencies, `DllMain`, implicit TLS. A DLL is found in the program's folder first, then
  the current folder and the system folders. Built-in DLLs (`kernel32`, `user32`, `ucrt`, ...) have small real PE images with export
  tables; a real file is used for names the built-ins do not provide (e.g. a bundled `msvcp140.dll`).
- Some programs write over the first bytes of a Windows function (Firefox does, to look at every DLL that is loaded). Each program
  therefore gets its own small stub in front of a kernel function (`own_stub`, `pe_for_prog` in `src/pe.c`), given back when it ends;
  when they were shared, a program's patch stayed after it had ended and crashed the others.
- Standard handles are always 3, 7 and 11. What stands in for them (a pipe, a file, `NUL`) is in `struct proc` (`in_h`, `out_h`, `err_h`) and
  fixed at the start; `std_target` finds it. `SetStdHandle` changes only what `GetStdHandle` answers and new processes inherit.
- There is no `cmd.exe`: `CreateProcess` starts the Terminal for it (`cmd_alias` in `src/win32.c`). `cmd /c X` becomes `terminal --cmd X`, which
  runs X with the caller's output and returns its exit code; `cmd` and `cmd /k` open a window. Batch files do not run. A program named
  without a folder is also looked for in the caller's folder and in `PATH`.
- MSYS2/Cygwin programs (git's `bash`, `less`...) do not run: they need fixed addresses and `fork`. `GIT_PAGER=cat` keeps git away from `less`.
  `git clone https://...`, `fetch` and `pull` work (PortableGit's `cmd\git.exe`); git over SSH does not yet.
- A process handle is the number of its slot in `procs`. A slot whose handle a program still holds is used again only when no other is
  left (`proc_hold` in `src/proc.c`), so the exit code of a program that has ended can still be asked for.
- The Terminal waits for a console program until it ends (Ctrl+C gives the prompt back; the program goes on). One that has a window gives
  the prompt back after a quiet moment, and so does everything started with `run` (`run sshd`).
- "> Starting ..." and "< ... exited" lines are `knote` (`src/console.c`): always in the serial log, in the Console window unless
  Settings > Appearance > Program messages is off.
- Unimplemented Windows APIs are reported by name when called; optional ones return a failure instead of stopping the program.
- 32-bit (PE32) programs run in the CPU's compatibility mode (`src/wow.c`). Each import is a stub that switches to 64-bit
  mode; `wow_dispatch` reads the function's signature from `src/wowsig.h`, widens the arguments, converts structures whose layout
  differs and calls the same function that 64-bit programs use. `tools/dev/mkwow.py` writes `wowsig.h` from the export tables and the
  Windows headers, so most new functions need nothing by hand; a few (`GetProcAddress`, window procedures, `setjmp`...) are written in `wow.c`.
  Functions a program hands over (window procedures, thread functions, `qsort`) get a 64-bit stub that switches back (`wow_callback`).
- 32-bit programs have the C runtime, their own 32-bit DLLs, threads with a 32-bit TEB, and exceptions through the chain at `fs:[0]`
  (`src/wow32.c`). They run on the first CPU core only. Not there yet: C++ exceptions of Microsoft's compiler (`_CxxThrowException`),
  COM objects, and `WM_NOTIFY` structures beyond their header. A message's `lParam` has 32 bits there, so `TranslateMessage`
  remembers the character of the last key (`key_char` in `src/wm.c`). A program can lie below the kernel: ask `IN_KERNEL(address)`.
- Menu bars, accelerators and the other window functions of older programs are in `src/menu.inc`.

## Exceptions
Windows x64 structured exception handling, in `src/seh.c` (entry points in `src/boot.S`):
- A CPU fault in a program's own code becomes an `EXCEPTION_RECORD` and `CONTEXT` on the thread's stack (`veh_redirect` in
  `src/idt.c`); `RaiseException` captures its caller's registers. Both go to the vectored handlers (`AddVectoredExceptionHandler`)
  first, then up the program's frames to each frame's language handler, then to the `SetUnhandledExceptionFilter` filter.
  "Continue execution" resumes from the possibly changed `CONTEXT` (`ctx_restore`, SSE state included); an unhandled fault ends
  the program with a crash report.
- `RtlLookupFunctionEntry` searches the module's `.pdata` and the tables added at run time (`RtlAddFunctionTable`,
  `RtlAddGrowableFunctionTable` for JITs); `RtlVirtualUnwind` runs the unwind codes (prolog, epilog, chained entries; the logic
  follows Wine). `RtlUnwindEx` calls the unwind handlers up to the target frame and resumes there; `RtlRestoreContext` handles
  `STATUS_UNWIND_CONSOLIDATE` (MSVC runs catch blocks this way) and `longjmp`. `__C_specific_handler` implements
  `__try`/`__except`/`__finally`.
- So C++ `throw`/`catch` works for MinGW-built programs (tested by `cxxtest`) and should for MSVC-built ones (their
  `vcruntime140.dll` brings `__CxxFrameHandler`; not tested with a real MSVC program yet).
- Handlers are program code called from Willows' C code, which has no unwind tables. Each thread keeps a list of boundary records
  (in `TEB->NtTib.ExceptionList`, unused on x64): a stack walk that reaches Willows code continues from the context its record
  names, as Windows does with its dispatcher frames. Limit: exceptions do not cross Windows API callbacks (a C++ exception thrown in
  a window procedure does not reach a `catch` around the message loop).

## Windows, GDI and dialogs
- `src/wm.c` is the window manager: message queues per thread, window classes and atoms, `SetWindowPos` with the
  `WM_WINDOWPOSCHANGING/CHANGED` sequence, `WM_NCCALCSIZE`/`WM_NCHITTEST` (programs that draw their own title bar, like Firefox, get
  no Willows frame), `SendMessage` between threads of a program (the procedure runs in the window's thread when that one looks for messages,
  `send_to`; after 5 s without that, in the sender's), owned popups kept above their owner, right-clicks (`WM_RBUTTONDOWN/UP`, `WM_CONTEXTMENU`), maximize/minimize.
- Input for programs that are a little late: a `WM_MOUSEMOVE` nobody has read yet is changed to the newest position, `GetKeyState` answers
  for the message being handled (each message carries Shift, Ctrl and Alt), and `WM_CHAR` goes in front of the keys that came after.
- Vulkan: Willows has no graphics driver, but Google's SwiftShader (`vk_swiftshader.dll`, which draws on the CPU) works when it lies next to a
  program as `vulkan-1.dll`. Tried with PhotoCraft (Rust, egui and wgpu). It shows its pictures with `BitBlt` to a DC it got at the start,
  so a window's DC follows the window's size. Most of the time goes into its generated code, which it spreads over all cores: on one core
  PhotoCraft falls behind the mouse and fast typing, on 8 it keeps up (in QEMU). Mesa's Lavapipe (`vulkan_lvp.dll`) is much faster: painting
  in PhotoCraft at 1280x720 with 8 cores, 34 frames a second instead of 10. It is only a driver, without a `vulkan-1.dll`; the small
  `tools/dev/vulkan1.c` takes that place, for programs that look every Vulkan function up by name. It calls Lavapipe an integrated graphics chip:
  PhotoCraft warns about a CPU, and its "Keep Using CPU" makes it insist on Direct3D 12 from the next start on, so that it no longer started (the
  way out was deleting `PhotoCraftData`). It also sets `PHOTOCRAFT_CPU_CANVAS`, without which PhotoCraft then paints half as fast (15 frames, not 35).
- OpenGL (`src/opengl.inc`): the same way, with Mesa's `opengl32.dll` (llvmpipe, OpenGL 4.6 on the CPU; not part of Willows). It can lie next to
  the program, or serve all of them from `C:\Windows\System32` (64-bit) and `C:\Windows\SysWOW64` (32-bit). As on Windows, gdi32's `ChoosePixelFormat`,
  `SetPixelFormat`, `SwapBuffers` and so on only pass the call on to it. The window's format is remembered by Willows: Mesa asks for it itself while it
  handles such a call. Mesa follows a window's size with `SetWindowsHookEx(WH_CALLWNDPROC)`, the only kind of hook there is. Checked with
  `tools/dev/gltest.c`, as a 64-bit and a 32-bit program, and with the game Neverball 1.6 (32-bit, SDL 2).
- What games need besides: `SetCursorPos` and `ClipCursor` work for the program in front; DirectInput 8 exists but knows no devices (`di_methods` in
  `src/win32y.c`; its object is the only COM object that 32-bit programs can use, `di_object` in `src/wow.c`).
- Dialogs (`src/dialog.inc`, `src/dialog2.inc`): dialog templates from `.rsrc`, the standard controls (buttons, check/radio, group
  boxes, labels, edits, list and combo boxes, a tree view), Tab/Enter/Esc, modal dialogs. `MessageBox` and the Open / Save As
  window (`src/boxes.inc`) are modal dialogs too: whatever waits for the user must run a message loop, because a program whose call
  into the kernel never gives way for 40 s is closed (see [Kernel panics](#kernel-panics)).
- GDI (`src/gdi.inc`, `src/gdi2.inc`): per-DC state, memory DCs, DIB sections, pens/brushes/fonts, `ExtTextOut`, `DrawText`,
  `BitBlt`, `AlphaBlend`, `TransparentBlt`, `GradientFill`, shapes (`Ellipse`, `RoundRect`, `Polygon`, `Arc`/`Pie`, Béziers),
  rectangle regions and clipping. Not done: paths, complex regions, viewport transforms, `MaskBlt`.
- The common file dialogs exist both as `GetOpenFileName`/`GetSaveFileName` and as COM objects (`CoCreateInstance` of
  `FileOpenDialog`/`FileSaveDialog`, with `IShellItem`), all drawn by Willows' own dialog (`src/boxes.inc`), with the usual folders and the USB
  drives at its left. `SHBrowseForFolder` and `FOS_PICKFOLDERS` show the same window with folders only. Not done: file-type filters, several
  files at once, and the 32-bit `OPENFILENAME`.
- Text is UTF-8 in the kernel, in file names and in Willows' own programs; `src/string.c` converts to and from the programs' UTF-16 and
  compares names without regard to case (Latin, Greek and Cyrillic letters). The narrow (`...A`) functions speak UTF-8 too: the ANSI,
  OEM and console code pages are 65001, as Windows 10 allows. Programs can still ask for 1251, 1252 and 866 by number.
- Language (`src/lang.c`): the setting `language` (`en`, `ru`) decides Willows' own texts and the locale programs are told (many pick
  their language from it when they start). `tr("English text")` looks the translation up in `src/lang_ru.inc`; Willows' programs reach it
  as `T("...")` (`WillowsText` in kernel32). Tables whose texts reach `tr` later stand between `/* lang: NAME */` and `/* lang: end */`, so that
  `tools/dev/langcheck.py` finds them. The Terminal's texts, the installer, `wificon` and the browser's own messages are English only.
- Keyboard (`src/keyboard.c`): `layouts=us,fr,ru` is the list of layouts chosen in Settings, the first one in use after a start (the older keys `layout`
  and `russian` are still read). With more than one, Alt+Shift or a click on the letters beside the clock goes to the next; with one there are no
  letters and Alt+Shift does nothing. Ctrl shortcuts stay where they are on the Latin layout while Russian (ЙЦУКЕН) is in use.
- Text goes through one font API (`ui_text`, `ui_width`; `src/font.c`); `src/fontdata.c` holds Open Sans and Hack with three
  coverage values per pixel, one for each of its red, green and blue parts (`text_sharp`; Settings > Display > Soft averages them).
  `src/dwrite.c` serves DirectWrite to programs that use it. Regenerate the glyph bitmaps (needs FreeType) with
  `gcc -O2 -o build/mkfont tools/host/mkfont.c $(pkg-config --cflags --libs freetype2) -lm && build/mkfont > src/fontdata.c`.
- A frame is composed in `bb` and shown by `gfx_present` (`src/gfx.c`), which compares it with `front`, a copy of what is on the screen,
  and writes only what differs: video memory is slow. The mouse pointer is mixed in on the way there and moves on its own between
  frames, so it neither flickers nor waits for one. Icons in the dock and menus are drawn once at four times their size, shrunk and
  kept (`smooth()` in `src/wm.c`). The restart, shutdown and USB icons are pictures, `files/System/Icons/*.png` (white; `pic_icon` colours and
  shrinks them, `src/png.c` reads them with the browser's PNG code).

## Desktop and apps
- The desktop is 1280x720 by default. Settings > Display chooses another size for the next start (`src/screen.c`): only GRUB can set it, so the
  choice is kept in sector 2045 of the disk, where GRUB's configuration reads it. A new size is on trial until "Keep" is pressed; without an
  answer the next start is the old one. The GRUB menu (Esc during the first 2 seconds) has one entry per size too (`tools/patchres.py` patches
  the Multiboot header).
- The taskbar (the dock): Start button, the pinned programs, one button per window, programs' tray icons, network and clock. `src/bar.inc` knows where
  it is and how it looks: Settings > Taskbar writes `taskbar_pos` (bottom, top, left, right), `_size`, `_full` (edge to edge instead of floating), `_align`,
  `_round`, `_color`, `_glass` (how see-through, in %) and `_blur`. Everything that needs the free part of the screen asks `work_area`, never
  the screen's height: maximized windows, `SPI_GETWORKAREA`, `GetMonitorInfo`, `SHAppBarMessage`. Menus and panels open beside the bar (`pop_area`).
  The Start menu lists the built-in programs, the installed ones, "Get LibreWolf" while it is not installed, and Restart / Shut down.
- Starting a program file (`starts` in `src/launch.inc`): a click only puts it on a list, and its icon bounces in the dock until a window of it, or of
  a program it started (`proc.launch`), is there. The main loop reads the file in small pieces (`fs_load_some`) and starts it, so that a program of
  hundreds of megabytes does not hold up the desktop. Clicking the same thing again meanwhile only shows a message. Programs started by other
  programs or in the Terminal do not go through this.
- Programs get into them as on Windows (`src/launch.inc`, `src/notify.inc`, `src/shellapi.cpp`):
  - Start menu: the shortcuts (`.lnk`, `.url`) in `AppData\Roaming\Microsoft\Windows\Start Menu\Programs`, the same folder in `ProgramData`, and the
    folders in them, except `Startup`; also `C:\System\shortcuts.cfg` (`Name|C:\path\program.exe` per line, `getlibrewolf`). Installers save
    shortcuts with `IShellLink` / `IPersistFile`.
  - Dock: pinned programs are shortcuts in `...\Quick Launch\User Pinned\TaskBar`, made by a right click (dock, Start menu, desktop) or
    `ShellExecute` with the verb `taskbarpin`. `ITaskbarList` 1 to 4: progress bar, a small picture on the button, hidden buttons; `FlashWindow`.
    Not there: thumbnail buttons, a button per document, jump lists.
  - Tray: `Shell_NotifyIcon` with tooltips, mouse messages and balloons, which appear above the clock.
- Icons (`src/icons.inc`): `HICON`s are 0x70000 + 4 x their number. `file_icon` finds and keeps the icon of a program or `.ico` file (of a program over 16 MB only the resources are read, `big_exe`); a window shows
  what it was given (`WM_SETICON`, its class), then its program's icon, then one Willows draws. `src/rust/src/shell.rs` reads `.lnk` files and icon
  resources, as both come from strangers.
- The desktop shows the `Desktop` folder as icons, with a right-click menu (add a program, new folder, new text document, open terminal,
  rename, delete). "Add to the desktop" in the right-click menus of the Start menu, the dock and Files saves a shortcut there (`wm_to_desktop`;
  Files asks for it with `ShellExecute` and a verb of our own, `willows.desktop`). Shortcuts to folders and documents look like what they open.
- Built-in apps (all ordinary Windows programs in `apps/`): **Files** (file manager: path bar, search, list/grid views, sorting,
  context menu), **Terminal** (shell with pipes, redirection, history, Tab completion; `help` lists the commands), **Notes**,
  **Settings** (wallpaper, colours, brightness, text, volume, mouse, touchpad, keyboard, clock, power button, CPU cores, system info),
  **Browser** (Willows' own web engine, below), plus demos and tests under "Demos & tests". Files and Settings draw with `apps/draw.h`.
- Settings are `key=value` lines in `System\settings.cfg` (`src/settings.c`). A change goes to the part of the kernel that knows the key
  (`wm_setting`, `mouse_setting`, `kb_setting`, `power_setting`), applies at once and is saved 0.7 s after the last one. To add one,
  handle its key there and give it a line in `opt[]` and on a page of `apps/settings.c`. The user's own wallpaper is
  `System\wallpaper.bin`: "WWP1", width, height and the pixels, made by the Settings app (theme 100).
- `getlibrewolf` (Terminal, or Start → Get LibreWolf) downloads the newest official LibreWolf portable build, checks its published
  SHA-256, unpacks it to `C:\Programs\LibreWolf` and adds a shortcut.

## Saving to a USB stick
Writes to a stick go into a queue in memory (`usb_disk_write` in `src/usb.c`) and `usb_write_pump`, called wherever the kernel waits,
sends them one step at a time, in order. Waiting for the stick instead froze everything for 2 seconds at every save on a real stick.
The stick is told to empty its own cache at most every 10 seconds; turning off or restarting waits until the queue and that cache are
empty (`usb_disk_drain`). A new save starts only when the previous one is on the stick, and a write that fails makes the next save write
everything again. SATA drives work the same way with a small ring of buffers the drive reads by itself (`ahci_pump` in `src/ahci.c`),
because a sleeping hard disk needs seconds to spin up, and so do IDE ones. Only when an IDE drive's DMA does not work does the CPU carry the data itself, and everything waits.

Reads go before the writes in the queue: a read waits only for the write under way, then takes what is still queued for those sectors
from memory (a write that has waited a second gets its turn in between). Programs wait for that in `wait_disk` (`src/fs.c`), which asks
`disk_ready` and lets everything else run, not inside `disk_read`, where the whole system would stand still.

## Installing and updating
`src/install.c` copies a Willows disk to another drive and `apps/winstall.c` is its window (`winstall -list` and `winstall -update` in the
Terminal do without one). The kernel makes the rules: only drives inside the PC can be written to, only the disk the PC was started
from can be installed, erasing needs the word ERASE, and the program asks for the work one step (1 MB) at a time.
- The system part (sectors 0 to 122879) is read into memory whole before anything is written, stamped with the drive's number, written
  without its boot sector, read back and compared; the boot sector comes last. Interrupted before that, the drive simply does not start.
- With "bring my files along", the saved-data area is copied as it is on the disk; saving pauses meanwhile (`fs_hold`).
- An update copies the system part only, from the newest other Willows disk. The running system can update itself: everything it uses is
  in memory.
- Updates from the internet (`src/update.c`, `apps/update.h`, made by `tools/release.sh`) are two files of a GitHub release: a small
  signed one with the version, the news, the SHA-256 and the names of what is in it, and the packed system part. The program downloads and
  unpacks; the kernel checks the signature (ECDSA P-256, `src/updatekey.h`), that it is newer, and the checksum of what it writes. Only
  pieces that differ are written, the version (sector 2046) and the boot sector last, so an update that was cut off can be done again.
  If its program is closed or the PC is turned off in the usual way meanwhile, the kernel finishes it (`install_finish`). Programs and
  files of the system partition that the update does not have move to the saved files first (`C:\System\Kept` for programs, which are
  registered from there at every start).
- What is on a drive is read by `src/rust/src/parts.rs` (partition tables and file systems, untrusted data).
- The UEFI partition has GRUB twice, as `EFI/BOOT/BOOTX64.EFI` and as `EFI/Microsoft/Boot/bootmgfw.efi`: some laptops only try the
  second path on a built-in drive.

## Networking and HTTPS
- `src/nic.c` picks the network card's driver: `src/e1000.c` (Intel, QEMU's default) or `src/rtl8168.c` (Realtek RTL8168/8111,
  in most laptops with a network port). The Realtek driver has only run on the pretend chip of `tools/dev/rtltest.c`, not on a real
  card yet, and the Intel one's part for ports in the chipset (ICH9, ICH10: 82566, 82567) only on that of `tools/dev/e1000test.c`. The cable is checked twice a second: DHCP starts again when it is plugged in, the address goes when it is pulled out.
- Wi-Fi (`src/wifi.c`): the Qualcomm QCA9377 (PCI 168c:0042). Listing networks (`wifi` in the Terminal) and connecting
  (`wifi connect NAME`) work on a real card (Acer Aspire E 15); `tools/dev/wifitest.c` has a pretend chip and access point. The comment at the top of the file explains the chip's layers. The chip is only started when a program
  asks for something, in that program's thread, and is switched off before a restart.
  - Connecting: WPA2 with a password (AES for our traffic; broadcasts in AES or TKIP), or no password. Not WPA3, WEP, the first WPA or
    company accounts. The key exchange is in `wifi.c`, its arithmetic in `src/wpa.c`; the chip does the encryption itself. We join as
    an 802.11a/g station: up to 54 Mbit/s, none of the faster 802.11n/ac ways yet.
  - The network is remembered in `C:\System\wifi.cfg`: its name, the key computed from the password, and the last channel. That key is
    as good as the password for getting on that network, so do not share the file. `apps/wificon.c -auto`, started at boot when the
    file exists, connects and reconnects; `wifi forget` removes it.
  - `src/nic.c` uses Wi-Fi while no cable is plugged in; `src/net.c` then asks for a new address.
  - Beacons and key messages come from anyone nearby, so they are read in Rust (`src/rust/src/wifi.rs`).
  - The firmware is not in the repository: `tools/wififw.sh` takes it from the building PC's `linux-firmware` package and the image
    has it in `C:\System\firmware\qca9377`. The `[wifi]` lines of the System log show how far a start or a connection got; they
    leave out the networks' names.
- An IPv4 stack: ARP, ICMP, UDP, DHCP, DNS, TCP (client and server, sliding window with retransmission, window scaling,
  selective acknowledgements, non-blocking connect, loopback connections). `tools/dev/tcptest.c` runs it against Linux's TCP.
- Winsock 2 (`ws2_32`, plus `wsock32` with its own ordinals), `select`, `getaddrinfo`, the ICMP API and the iphlpapi queries that
  browsers make. The taskbar shows the IP address. In QEMU the host is 10.0.2.2.
- TLS 1.2 through [BearSSL](https://bearssl.org) (`third_party/bearssl`) with Mozilla's root certificates built in
  (`src/trust_anchors.h`; `tools/mkcerts.sh` regenerates it). Certificates are verified: chain, host name and dates. Programs get it
  through WinINet (`InternetOpenUrl`, `InternetReadFile`, `HttpQueryInfo`; redirects, chunked) and URLMon. Programs that bring their
  own TLS (Firefox) use `BCryptGenRandom` and friends.
- Windows' own encryption, which git and curl use: Schannel through SSPI (`src/schannel.c`, `secur32`) runs BearSSL's engine on the
  program's buffers, and `src/crypt32.c` has certificates, stores, chains and the name check. Certificates come from strangers, so
  their fields are read in Rust (`src/rust/src/cert.rs`); whether one is trusted is BearSSL's decision. An expired, unknown or
  wrong-name certificate is refused unless the program asked to check by itself. Only TLS 1.2, only the client side, no client
  certificates, no PFX files, no renegotiation, only for 64-bit programs. Nobody looks up whether a certificate was revoked.
- Not supported: TLS 1.3 in the built-in client, IPv6, other network and Wi-Fi cards, WPA3, IP fragments, DHCP renewal.

## Willows' own browser
`apps/browser.c` with its engine in `apps/web/` (plain C, no OS calls, so it can be tested on the host): an HTML parser, CSS (cascade,
`@media`, `var()`, `calc()`, grid, flex, floats, tables), PNG/JPEG/GIF decoders, forms, history, and JavaScript through QuickJS-ng
(`apps/qjs`) with a DOM, events, timers, `fetch`/`XMLHttpRequest`, `URL` and storage built in `apps/web/prelude.js`. Not supported:
ES modules, Web Workers, canvas, media, iframes.

## Win32 coverage, by area
- **Registry** (`src/registry.cpp`, C++): a hive behind the `Reg*` and native `Nt*Key` functions, seeded at each boot with the values
  programs usually read. What programs create or change is saved to `C:\System\registry.dat` (a second after the last change, and at
  shutdown) and applied over the seed at the next boot; volatile keys and `HKLM\HARDWARE` are not saved, as on Windows. The Terminal's
  `reg query|add|delete` works like Windows' `reg.exe`.
- **Synchronization** (`src/thread.c`, `src/win32y.c`): threads with their own stack, TEB, TLS and FLS; fibers; events, mutexes, semaphores,
  waitable timers, I/O completion ports, critical sections, SRW locks, condition variables, `InitOnce`, `WaitOnAddress`, APCs,
  `RegisterWaitForSingleObject`.
- **Virtual memory** (`src/vmem.c`): `VirtualAlloc`/`Free`/`Query`/`Protect` and the `Nt*` versions, reserve/commit at any address.
- **IPC** (`src/ipc.c`): anonymous and named pipes with overlapped I/O and completion ports, `CreateProcess` with redirected
  handles, file mappings shared between processes.
- **C runtime** (`src/ucrt.c`, `src/crtfloat.c`): stdio on Win32 handles, printf/scanf with floating point and wide strings,
  environment, locale, per-thread `errno`; musl's math library.
- **COM/OLE and shell** (`src/win32y.c`): `CoInitializeEx`, `CoTaskMem*`, GUIDs, BSTRs, variants, the file dialog objects,
  `SHGetKnownFolderPath`, `ShellExecute(Ex)`, `CommandLineToArgvW`, shlwapi paths.
- **Security** (`src/security.c`): real SIDs, ACLs, security descriptors and token queries; no access checks are enforced.
- **System queries** (`src/nt.c`): `NtQuerySystemInformation`, `NtQueryInformationProcess/Token`, `NtQueryObject`, version queries.

## Test programs
`apitest`, `apitest2`, `apitest3` (Start → Demos & tests; `-v` lists every check) cover batches of the Win32 layer: 43, 33 and 72
checks. `cxxtest` (built with MinGW-w64 when it is installed) checks C++ exceptions: 8 checks. `shelltest` (MinGW-w64 too) checks shortcuts, icons, the
tray, the taskbar and what installers, git and Firefox Portable need: 40 checks; `shelltest gui` shows the first ones, to click on. `wowtest` (MinGW-w64 for i686) is a 32-bit program: 64 checks.
`tlstest` (MinGW-w64) checks Windows' encryption, certificates, socket events and what git's helpers need, with github.com; `tlstest local` also with
`tools/dev/tls_server.py` on the PC that runs the VM: 31 checks. `nettest` checks HTTP, `dlltest`
the DLL loader, `jstest "1+2"` QuickJS.

## Languages in the kernel
The kernel is mostly C, and can also have C++ and Rust code:
- **C++**: `.cpp` files in `src/` that include `src/cxx.h`. Freestanding (no exceptions, RTTI or standard library); classes,
  templates, virtual functions, lambdas and `new`/`delete` on the kernel heap work, and global constructors run at boot
  (`src/cxxrt.cpp`, the `.init_array` section in `linker.ld`). `kern::vec` and `kern::unique` stand in for `std::vector` and
  `std::unique_ptr`.
- **Rust**: the `no_std` crate in `src/rust` is built for `x86_64-unknown-none` and linked in as a static library. `Box`, `Vec`
  and `String` use the kernel heap; a panic stops the kernel with its message. Export functions with
  `#[no_mangle] pub extern "C" fn`, declare them in `src/kernel.h`. Without the Rust toolchain, `src/rust/none.c` stands in.
- Both follow the kernel's rules: no floating point or SSE, never block except through the kernel's wait helpers. The boot log
  (serial) checks both with a self-test: `Languages: C++ ok, Rust ok`.

## Kernel panics
`kernel_panic(fmt, ...)` (printf-style, `src/panic.c`) stops the kernel. The panic path itself is Rust (`src/rust/src/panic.rs`):
it disables interrupts, writes a report to the serial log and draws a panic screen (or prints the report on the text console
when there is no framebuffer), then halts. The report names the reason, the program that was running, the fault and registers
for a CPU fault, and the code addresses found on the stack: program addresses as `xul.dll+1234`, kernel addresses with their
function name from `C:\System\kernel.sym` (written by the Makefile from the kernel's symbols, `src/rust/src/symbols.rs`).
It is reached from C, from a CPU fault in the kernel's own context (a fault in a program, even inside a Windows API call, ends
only that program), from a fatal C++ error (`cxx_fatal`) and from Rust's `panic!`. It uses no heap, and a panic while panicking
halts at once. Rust code prints with `kprint!`, `kprintln!` and `kdbg!` (`src/rust/src/log.rs`).
A **freeze** ends there too: kernel code is never preempted, so an endless loop in it stops everything except the timer interrupt,
which notices that `schedule()` has not been called (`freeze_check` in `src/proc.c`). After 5 seconds the log says where the kernel
is (`[freeze]`); after 40 a program whose Windows call never ends is closed, and a loop in the kernel's own context panics. Drivers
that wait for slow hardware call `kernel_alive()` whenever an answer came. A loop with interrupts off is not noticed.

**Ctrl+Alt+Shift+F12** panics at once (`panic_wanted` in `src/proc.c`): the report names what was running, for a PC that hangs without
panicking by itself. The keyboard driver only notes the keys; the timer interrupt does the rest, so it works as long as interrupts do.
A page fault in the kernel that is repaired and comes back 10,000 times with interrupts off, which nothing else could notice, panics too.

Test it with `panic c`, `panic rust`, `panic fault` or `panic hang` in the Terminal (this really halts the machine; `panic hangcall`
only closes the Terminal). `tools/dev/mktest.sh` runs them headless (see
[AGENTS.md](../AGENTS.md#testing)).
