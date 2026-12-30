#!/bin/sh
# bin/repr-asm nm-check --record, by hand: llvm-mc's (REPR_ASM_MC, 23.1.5) objects for x86-64 of quay.s and pier.s, in hexadecimal; what GNU nm 2.45.1 says of quay.o, by names and
# by values; and what the shell makes of each line of commands.txt.
set -eu
here=$(cd "$(dirname "$0")" && pwd) work=$(mktemp -d "${TMPDIR:?}/nm.XXXXXX"); export LC_ALL=C
mc=${REPR_ASM_MC:?llvm-mc}
[ "$("$mc" --version | grep -c ' 23\.1\.5$')" != 0 ] && [ "$(nm --version | sed -n 1p | grep -c ' 2\.45\.1$')" = 1 ] || { echo "record.sh: not llvm-mc 23.1.5 and GNU nm 2.45.1" >&2; exit 2; }
cd "$work"
for n in quay pier; do "$mc" --triple=x86_64-linux-gnu -filetype=obj -o $n.o "$here/$n.s"; od -An -v -tx1 $n.o | tr -d ' ' > "$here/$n.txt"; done
nm quay.o > "$here/names.txt"; nm -n quay.o > "$here/values.txt"
while IFS= read -r l; do echo "== $l"; sh -c "$l"; done < "$here/commands.txt" > "$here/want.txt"
