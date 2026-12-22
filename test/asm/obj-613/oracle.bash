#!/bin/bash
# The oracle tier's probe of review 613's fixes in the riscv64 object assembler (doc/asm/RISCV64-SURVEY.md, "As built: 613's fixes
# (line table, Zcd, EI_OSABI, CFA folding)"), by hand: each probe of this directory, and RV9's IFUNC test
# test/asm/lld-riscv64/ifunc-static.s, assembled by the host's llvm-mc (LLVM 23.1.7, MC's code at these places as 23.1.5's) and by
# Arbace under each of its options, the objects compared byte for byte; the F4 probes also linked by the host's ld.lld and by
# Arbace, their EI_OSABI compared, without -m and with it. Every comparison must say "same". Its control: the same run on a
# checkout before the fixes (asm-rv-1207 7dd78c2e4) differs at F2's, F3's, F4's and F5's probes (ARBACE_CHECKOUT=that checkout).
set -u
here=$(cd "$(dirname "$0")" && pwd)
co=${ARBACE_CHECKOUT:-$(cd "$here/../../.." && pwd)}
export TMPDIR=${TMPDIR:-$co/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$co; . "$root/bin/lib/repr-llvm/llvm-pin.bash"; llvm_pin_path --oracle # the user, 2026-12-10: LLVM 23.1.5 at its pin (queue 764: the host's by its apk, this oracle's alone)
L=${REPR_ASM_LLVM:-${REPR_LLVM_BIN:-/usr/lib/llvm23/bin}}; d=$co/.tmp/repr-asm/obj-613; mkdir -p "$d"; bad=0
root=$co; . "$co/bin/lib/tools.bash"
probe() { # FILE TRIPLE MATTR
  local f=$1 t=$2 m=$3 b; b=$d/$(basename "$f" .s).$t.${m//[,+]/_}
  "$L/llvm-mc" -triple "$t" -mattr="$m" -filetype=obj "$f" -o "$b.mc.o" || { echo "$f $t $m: llvm-mc failed"; bad=1; return; }
  "$co/bin/repr-asm" --arch riscv64 object "$f" "$b.ours.o" -triple "$t" -mattr="$m" > /dev/null 2>&1 || { echo "$(basename "$f") $t $m: Arbace failed"; bad=1; return; }
  if cmp -s "$b.mc.o" "$b.ours.o"; then echo "$(basename "$f") $t $m same"; else echo "$(basename "$f") $t $m DIFFERS"; bad=1; fi
}
for f in dl1 dl2 dl3 dl6 cfa1 cfa3 cfa7 z5 z6 z2; do for m in +relax +relax,+c -relax; do probe "$here/$f.s" riscv64 "$m"; done; done
for f in dl4 dl5; do for m in +relax,+c -relax; do probe "$here/$f.s" riscv64 "$m"; done; done
# (z9 on riscv32, an rv64 string on an rv32 target, differs in its mapping symbol and attribute alone, RVS96: not probed)
probe "$here/z8.s" riscv32 +relax
for f in z8 z9; do probe "$here/$f.s" riscv64 +relax; done
probe "$here/cfa1.s" riscv64 +relax,+c,+zbb
for f in sti-imac sti-exact sti-attr; do probe "$here/$f.s" riscv64 +relax,+c; done
# F4: the objects' and the executables' EI_OSABI
for f in "$here/osr.s" "$co/test/asm/lld-riscv64/ifunc-static.s"; do
  probe "$f" riscv64 +relax
  b=$d/$(basename "$f" .s).riscv64._relax
  for k in mc ours; do
    for em in "" "-m elf64lriscv"; do
      ld.lld $em -static "$b.$k.o" -o "$b.$k.lld" || bad=1
      arbace_tool -m arbace.asm.riscv64.link link $em "$b.$k.o" -o "$b.$k.arb" > /dev/null 2>&1 || bad=1
      x=$(od -An -tx1 -j7 -N1 "$b.$k.lld") y=$(od -An -tx1 -j7 -N1 "$b.$k.arb")
      if [ "$x" = "$y" ]; then echo "$(basename "$f") $k ${em:-(no -m)} EI_OSABI$x same"; else echo "$(basename "$f") $k ${em:-(no -m)} EI_OSABI lld$x Arbace$y DIFFERS"; bad=1; fi
    done
  done
done
[ $bad = 0 ] && echo "obj-613: ok" || { echo "obj-613: FAILED"; exit 1; }
