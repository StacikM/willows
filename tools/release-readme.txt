Willows - a small operating system that runs Windows programs
https://github.com/StacikM/willows

ON A REAL PC, FROM A USB STICK
  1. Write willows.img to a stick of 8 GB or more. THIS ERASES THE STICK.
     Windows, Mac or Linux: balenaEtcher (https://etcher.balena.io). On Windows, Rufus also works: choose "DD image" if it asks.
  2. Turn Secure Boot off in the PC's firmware settings.
  3. Start the PC from the stick. The key for that is usually F12, F11, F8 or Esc, right after turning it on.
  Willows saves your files on the stick and uses all of it. It leaves the PC's own drives alone, unless you choose "Install Willows"
  in the Start menu: THAT ERASES THE WHOLE DRIVE you pick.

IN A VIRTUAL PC
  With QEMU on Linux. The first command gives Willows room for files (the image is small to make the download small):
     qemu-img resize -f raw willows.img 8G
     qemu-system-x86_64 -enable-kvm -m 6144 -nic user,model=e1000 -drive file=willows.img,format=raw

GOOD TO KNOW
  - This is a hobby project, written entirely by AI. Do not keep your only copy of anything on it.
  - For a web browser: Start > Get LibreWolf. It needs the network and, in a virtual PC, 6 GB of memory. Its security sandbox is off
    in Willows, so do not log in to anything important.
  - Wi-Fi works with the Qualcomm QCA9377 only, and this download does not contain the firmware that card needs (it is Qualcomm's).
    Building Willows yourself on Linux adds it: see the README on GitHub.
  - New versions: Settings > Updates.

Willows is free software under the GNU GPL, version 3 (LICENSE.txt); the source is at the address above. Parts of other projects keep
their own licenses, which are listed there. The image starts with GNU GRUB (GPL, version 3: https://www.gnu.org/software/grub/).
