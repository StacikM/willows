#!/bin/sh
# buildssh.sh app.c out.exe  -- like buildc.sh, but also links BearSSL (third_party/bearssl) built for programs (Microsoft ABI):
# the SSH client and server (apps/ssh.c, apps/sshd.c) use its X25519, ECDSA, RSA, AES and SHA-2 code. The library is compiled
# once into an archive in build/; the linker takes only the parts a program uses.
set -e
SRC=$1; OUT=$2; D=$(cd "$(dirname "$0")/.." && pwd); T=$(mktemp -d)
F="-m64 -mabi=ms -ffreestanding -fPIE -fvisibility=hidden -fno-stack-protector -fno-asynchronous-unwind-tables -mno-red-zone -O2 -nostdinc -isystem $(gcc -print-file-name=include)"
B="$D/third_party/bearssl"; LIB="$D/build/bearssl-app.a"
mkdir -p "$D/build"
if [ ! -f "$LIB" ] || [ -n "$(find "$B/src" "$B/inc" -newer "$LIB" -name '*.[ch]' | head -1)" ]; then
  mkdir -p "$T/br"; rm -f "$LIB"
  for f in $(find "$B/src" -name '*.c'); do
    gcc $F -w -I"$D/third_party/shim" -I"$B/inc" -I"$B/src" -DBR_AES_X86NI=0 -DBR_SSE2=0 -DBR_RDRAND=0 -DBR_USE_UNIX_TIME=0 -DBR_USE_WIN32_TIME=0 \
      -DBR_USE_URANDOM=0 -DBR_USE_WIN32_RAND=0 -DBR_POWER8=0 -DBR_INT128=0 -DBR_UMUL128=0 -c "$f" -o "$T/br/$(echo "$f" | sed "s|$B/src/||; s|/|_|g; s|\.c$|.o|")"
  done
  ar rcs "$LIB" "$T"/br/*.o
fi
gcc $F -I"$D/apps/shim" -I"$D/apps" -I"$B/inc" -c "$SRC" -o "$T/prog.o"
gcc $F -I"$D/apps/shim" -c "$D/apps/shim/shim.c" -o "$T/shim.o"
ld -m elf_x86_64 -r "$T/prog.o" "$T/shim.o" "$LIB" -o "$T/all.o"
mkdir -p "$(dirname "$OUT")"
python3 -I "$D/tools/mkpe.py" "$T/all.o" "$OUT"
rm -rf "$T"
