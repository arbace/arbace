#!/bin/bash
# record.sh SRC BUILD SAID, by hand (bin/repr-asm gentext-check --record SRC BUILD; khost-1226, nkt-1228): what the kernel's own scripts write of the inputs here by the commands of commands.txt; the preprocessor is the gcc $CC,
# usr/gen_init_cpio that of BUILD. In their own words it stays outside git: sums.txt says its digest and its lines alone. In ours (SAID: the scripts with the sentences of said/ in the place of theirs) it is want/.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); src=$(cd "$1" && pwd); build=$(cd "$2" && pwd); said=$(cd "$3" && pwd); all=$(mktemp -d "${TMPDIR:?}/gentext.XXXXXX")
files="num-wide.h small.h all.h table-wide.h table.h names.c traps.h root.cpio day.cpio berth-7b.2nd.h hash.h"
version=$(sed -n 's/^\(VERSION\|PATCHLEVEL\|SUBLEVEL\) = //p' "$src/Makefile" | paste -s -d .)
answers() {
  local s=$1 c; cp "$here"/*.* .; mkdir usr; cp "$build/usr/gen_init_cpio" usr/
  while read -r c; do case $c in *gen_initramfs*) c=${c//S\//$src/} ;; esac; CPP="${CC:?} -E" LINUXINCLUDE="-nostdinc -DWITH=1" TZ=UTC LC_ALL=C sh -c "${c//S\//$s/}" < /dev/null; done < <(sed "s: D/: $PWD/:g" "$here/commands.txt")
}
mkdir "$all/real" "$all/ours"; (cd "$all/real" && answers "$src"); (cd "$all/ours" && answers "$said")
{ echo "# What the scripts of Linux $version write of the inputs here, by record.sh: FILE, sha256, lines. gentext-check --tree SRC holds ours to it."
  for f in $files; do echo "$f $(sha256sum < "$all/real/$f" | cut -d ' ' -f 1) $(wc -l < "$all/real/$f")"; done; } > "$here/sums.txt"
for f in $files; do cp "$all/ours/$f" "$here/want/$f"; done
echo "gentext: recorded; the answers in their own words are in $all"
