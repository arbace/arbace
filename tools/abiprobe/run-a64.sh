#!/bin/bash
# run.sh [ID...]: the programs of this pack (bin/core-kernel c2r-abi-probe --a64 made it; doc/core/SPEC.md §15.47), all or those named, on an arm64 Linux: the
# C (c/ID.c, its harness c/ID.main.c, and c/ID.shim.c, the functions c2r refused) compiled by gcc, linked with the Rust objects as they come (o/ID.1.o at
# opt-level 1, o/ID.2.o at 2; rustc 1.99.1, aarch64-unknown-none-softfloat) and run. Out: out/ID.out, the lines of both, and out/result.tsv: ID, opt-level,
# `same` (status 0), `different` (1) or what failed, the last line. Exit 0: a program under control/ is `different` in the part control/ID.want names,
# and every other `same`. GCC, OBJCOPY, RUN (a word before the program: qemu-aarch64) name others. What it compiles is written over in out/work.
set -uo pipefail
cd "$(dirname "$0")" || exit 2
gcc=${GCC:-gcc} objcopy=${OBJCOPY:-objcopy} rc=0 o=out/work/p
export LC_ALL=C
mkdir -p out/work || exit 2
"$gcc" --version | head -1 > out/gcc.txt
: > out/result.tsv
build() { # ID: its C, and why where gcc refuses it
  local i=$1 opts
  read -ra opts < "c/$i.opts"
  "$gcc" "${opts[@]}" -x cpp-output -c "c/$i.c" -o $o.c.o 2> $o.err && "$objcopy" --redefine-syms="c/$i.C.syms" $o.c.o $o.C.o && "$gcc" -w -O1 -fno-pie -c "c/$i.main.c" -o $o.m.o 2>> $o.err ||
    { why="gcc: $(grep -m1 error $o.err)"; return 1; }
  objs=($o.m.o $o.C.o)
  [ -f "c/$i.shim.c" ] || return 0
  "$gcc" "${opts[@]}" -c "c/$i.shim.c" -o $o.s.o 2>> $o.err && "$objcopy" --redefine-syms="c/$i.S.syms" $o.s.o $o.S.o || { why="gcc, the shim: $(grep -m1 error $o.err)"; return 1; }
  objs+=($o.S.o)
}
one() { # ID LEVEL: 0 same, 1 different, 2 not run
  "$gcc" -static -no-pie "${objs[@]}" "o/$1.$2.o" -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all -o $o.exe 2> $o.err || { why="not linked: $(tail -1 $o.err)"; return 2; }
  timeout 300 ${RUN:-} $o.exe > $o.txt 2>&1; local r=$?
  cat $o.txt >> "out/$1.out"; why=$(tail -1 $o.txt)
  case $r in 0|1) return $r ;; *) why="the program did not end ($r): $why"; return 2 ;; esac
}
ids=("$@"); [ ${#ids[@]} -gt 0 ] || { for f in c/*.main.c; do f=${f#c/}; ids+=("${f%.main.c}"); done; }
for i in "${ids[@]}"; do
  : > "out/$i.out"; objs=() why=
  build "$i"; b=$?
  for l in 1 2; do
    if [ $b = 0 ]; then one "$i" $l; case $? in 0) w=same ;; 1) w=different ;; *) w=failed ;; esac; else w=failed; fi
    printf '%s\t%s\t%s\t%s\n' "$i" "$l" "$w" "$why" | tee -a out/result.tsv
    if [ -f "control/$i.want" ]; then [ $w = different ] && grep -q "^FAIL $(cat "control/$i.want") " "out/$i.out" || { echo "$i: a control that is not seen"; rc=1; }
    else [ $w = same ] || rc=1; fi
  done
done
exit $rc
