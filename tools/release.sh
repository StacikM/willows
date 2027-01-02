#!/bin/sh
# Make an update for "Check for updates" in Settings, from the last commit (not from the working folder): build/release/willows-latest.bin and
# willows-update.z. It is built in a clean copy of the repository, so that nothing that is not in it can get in: no programs from user/, no
# firmware, none of your files. It is signed with ~/.config/willows/update-key.pem. Whoever has that key can make updates, and without
# it nobody can: keep a copy in a safe place, and never in the repository.
#   tools/release.sh [NOTES.txt]     NOTES.txt: what is new, shown in Settings before updating
# Nothing is put online; the command that does is printed at the end.
set -e
cd "$(dirname "$0")/.."; ROOT=$PWD; NOTES=${1:+$(realpath "$1")}
[ -f "${UPDATE_KEY:-$HOME/.config/willows/update-key.pem}" ] || { echo "release: there is no signing key (src/updatekey.h says where)" >&2; exit 1; }
[ -z "$(git status --porcelain --untracked-files=no)" ] || echo "note: changes that are not committed are not in this update" >&2
mkdir -p build; W=$(mktemp -d -p build release-XXXXXX); trap 'rm -rf "$ROOT/$W"' EXIT; trap 'exit 130' INT TERM HUP
git clone -q --shared . "$W/src"; cd "$W/src"; export OURS_ONLY=1
echo "building $(git log -1 --format='%h %s')"; make -s -j"$(nproc)" all >"$ROOT/build/release.log" 2>&1 || { tail -20 "$ROOT/build/release.log"; exit 1; }
./tools/mkdisk.sh update.img >/dev/null
python3 "$ROOT/tools/mkupdate.py" update.img "$ROOT/build/release" $NOTES
cd "$ROOT"; ls -l build/release
echo "To put it online:  gh release create v$(date +%Y.%m.%d) build/release/willows-latest.bin build/release/willows-update.z --title 'Willows $(date +%Y.%m.%d)' --notes-file NOTES.txt"
