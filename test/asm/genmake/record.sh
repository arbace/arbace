#!/bin/bash
# record.sh SRC BUILD SAID, by hand (bin/repr-asm genmake-check --record SRC BUILD; korc-1226, nkt-1228): what the kernel's own scripts and its conf (BUILD/scripts/kconfig/conf) write of the inputs here. In their own words
# it stays outside git: sums.txt says its digest and its lines alone. In ours (SAID: the scripts with the sentences of said/ in the place of theirs, asm.said-tree's) it is want/. CC: the compiler of conmakehash.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); src=$(cd "$1" && pwd); build=$(cd "$2" && pwd); said=$(cd "$3" && pwd); all=$(mktemp -d "${TMPDIR:?}/genmake.XXXXXX")
files="ticks.txt timeconst-1.h timeconst-300.h inat-tables.c consolemap_deftbl.c config auto.conf autoconf.h rustc_cfg cpufeaturemasks.h cpufeaturemasks-none.h compile.h compile-round.h utsversion.h utsversion-rt.h utsversion-dynamic.h utsrelease.h version.h"
version=$(sed -n 's/^\(VERSION\|PATCHLEVEL\|SUBLEVEL\) = //p' "$src/Makefile" | paste -s -d .)
# what make says by the recipe NAME of the makefile FILE, with the variables that follow
by_make() {
  local name=$1 file=$2; shift 2
  { for v; do printf '%s\n' "$v"; done; printf 'pound := \\#\n'; awk -v n="$name" '$0 == "define " n { on = 1 } index($0, n " =") == 1 { on = 2 } on { print } on == 1 && /^endef/ { on = 0 } on == 2 && !/\\$/ { on = 0 }' "$file"
    printf 'all:\n\t@$(%s)\n' "$name"; } > recipe.mk
  LC_ALL=C make -s -rR -f recipe.mk all
}
answers() { # the scripts' tree, the makefiles' tree, conmakehash, the second line of a heading (empty: conf's own)
  local s=$1 m=$2 chars=$3 line=$4 hz v
  cp -r "$here/tree" "$here/features.h" "$here/opcodes.txt" "$here/font.uni" .
  for hz in $(cat "$here/ticks.in"); do echo "$hz" | bc -q "$s/kernel/time/timeconst.bc" | awk -v "hz=$hz" '/^#define [HMUN]/ { s = s " " $3 } END { print hz s }'; done > ticks.txt
  for hz in 1 300; do echo "$hz" | bc -q "$s/kernel/time/timeconst.bc" > "timeconst-$hz.h"; done
  awk -f "$s/arch/x86/tools/gen-insn-attr-x86.awk" opcodes.txt > inat-tables.c
  "$chars" font.uni > consolemap_deftbl.c
  mkdir -p bin tree/include/config tree/include/generated
  # a linker that says no more than its name, for the script that asks it
  printf '#!/bin/sh\necho "GNU ld (GNU Binutils) 2.45.1"\n' > bin/ld; chmod +x bin/ld
  for v in --olddefconfig --syncconfig; do
    (cd tree && env -i PATH="$PATH" srctree="$PWD" ARCH=x86_64 SRCARCH=x86 KERNELVERSION=1.2.300 "$build/scripts/kconfig/conf" "$v" Kconfig) >> conf.out
  done
  cp tree/.config config; cp tree/include/config/auto.conf tree/include/generated/autoconf.h tree/include/generated/rustc_cfg .
  [ -z "$line" ] || for v in config auto.conf autoconf.h; do awk -v w="$line" 'NR == 2 { print (/^#/ ? "#" : " *") " " w; next } { print }' "$v" > one; mv one "$v"; done
  awk -f "$s/arch/x86/tools/cpufeaturemasks.awk" features.h config > cpufeaturemasks.h
  echo "#" > none; awk -f "$s/arch/x86/tools/cpufeaturemasks.awk" features.h none > cpufeaturemasks-none.h
  KBUILD_BUILD_USER=nobody KBUILD_BUILD_HOST=nowhere sh "$s/scripts/mkcompile_h" x86_64 "gcc (ours) 15.2.0" "$PWD/bin/ld" > compile.h
  sed 's/2\.45\.1/2.46/' bin/ld > bin/ld-round; chmod +x bin/ld-round
  KBUILD_BUILD_USER=nobody KBUILD_BUILD_HOST=nowhere sh "$s/scripts/mkcompile_h" x86_64 "gcc (ours) 15.2.0" "$PWD/bin/ld-round" > compile-round.h
  by_make filechk_uts_version "$m/init/Makefile" "build-version = 7" "smp-flag-y = SMP" "preempt-flag-y = PREEMPT" "build-timestamp = Thu Jan  1 00:00:00 UTC 1970 and some more words than fit in" \
    'about = $(pound)7 SMP PREEMPT Thu Jan  1 00:00:00 UTC 1970 and some more words than fit in' > utsversion.h
  # how the processor is shared: the word is the one the sources' makefile takes
  for v in "rt PREEMPT_RT PREEMPT_DYNAMIC PREEMPT_BUILD" "dynamic PREEMPT_DYNAMIC PREEMPT_BUILD"; do
    { for o in ${v#* }; do echo "CONFIG_$o := y"; done; grep '^preempt-flag-' "$src/init/Makefile"; printf 'all:\n\t@echo $(preempt-flag-y)\n'; } > flags.mk; word=$(LC_ALL=C make -s -rR -f flags.mk all)
    by_make filechk_uts_version "$m/init/Makefile" "build-version = 1" "smp-flag-y =" "preempt-flag-y = $word" "build-timestamp = a day" "about = \$(pound)1 $word a day" > "utsversion-${v%% *}.h"
  done
  # (the release: the build's directory has localversion-a, the sources' localversion-b)
  mkdir -p rel/include/config rel-src; echo "CONFIG_LOCALVERSION=-ours" > rel/include/config/auto.conf; echo -a > rel/localversion-a; echo -b > rel-src/localversion-b
  v=$(cd rel && env -i PATH="$PATH" KERNELVERSION=1.2.300 srctree="$PWD/../rel-src" sh "$src/scripts/setlocalversion" "$PWD/../rel-src")
  by_make filechk_utsrelease.h "$m/Makefile" "KERNELRELEASE = $v" "uts_len = 64" > utsrelease.h
  by_make filechk_version.h "$m/Makefile" "VERSION = 1" "PATCHLEVEL = 2" "SUBLEVEL = 300" > version.h
}
mkdir "$all/real" "$all/ours"
(cd "$all/real" && answers "$src" "$src" "$build/drivers/tty/vt/conmakehash" "")
"${CC:?the compiler of conmakehash.c}" -w -o "$all/conmakehash" "$said/drivers/tty/vt/conmakehash.c"
line=$(sed -n 's/.*"%s \([^%]*\)\\n", decoration);/\1/p' "$here/said/scripts/kconfig/confdata.c")
(cd "$all/ours" && answers "$said" "$here/said" "$all/conmakehash" "${line:?}")
{ echo "# What the scripts of Linux $version write of the inputs here, by record.sh: FILE, sha256, lines. genmake-check --tree SRC holds ours to it."
  for f in $files; do echo "$f $(sha256sum < "$all/real/$f" | cut -d ' ' -f 1) $(wc -l < "$all/real/$f")"; done; } > "$here/sums.txt"
for f in $files; do cp "$all/ours/$f" "$here/want/$f"; done
echo "genmake: recorded; the answers in their own words are in $all"
