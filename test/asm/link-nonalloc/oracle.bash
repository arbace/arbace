#!/bin/bash
# The oracle tier's probe of the static linker's non-allocated sections (review 613's F1, the user's (a) of 2026-12-07;
# doc/asm/RISCV64-SURVEY.md, "As built: RVS74, RVS75, RVS77"), by hand: for amd64 (x-), arm64 (a-) and riscv64 (r-, +relax) two
# objects, A with a line table, .debug_info, .debug_ranges, .debug_loc, .debug_names and a non-debug .comment.x referencing its
# code, a COMDAT function and an undefined weak symbol, B the same COMDAT (discarded) referenced from its own .debug_* sections:
# each pair assembled by the host's llvm-mc and by Arbace, each linked by the host's ld.lld and by Arbace (bin/repr-asm link),
# the non-allocated sections compared byte for byte and the line table's rows (llvm-dwarfdump). Every comparison must say "same".
# Its control: the same run on a checkout before the fix (asm-rv-1207 7dd78c2e4) differs at .debug_info and .debug_line.
set -u
cd "$(dirname "$0")/../../.."
export TMPDIR=${TMPDIR:-$PWD/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$PWD; . "$root/bin/lib/repr-llvm/llvm-pin.bash"; llvm_pin_path --oracle # the user, 2026-12-10: LLVM 23.1.5 at its pin (queue 764: the host's by its apk, this oracle's alone)
L=${REPR_ASM_LLVM:-${REPR_LLVM_BIN:-/usr/lib/llvm23/bin}}; t=test/asm/link-nonalloc; d=.tmp/repr-asm/link-nonalloc; mkdir -p $d; bad=0
for a in x a r; do
  case $a in x) tr=x86_64-linux-musl arch=amd64 m=elf_x86_64 mo=;; a) tr=aarch64-linux-musl arch=arm64 m=aarch64linux mo=;;
             r) tr=riscv64-linux-musl arch=riscv64 m=elf64lriscv mo=-mattr=+relax;; esac
  for f in a b; do
    $L/llvm-mc -triple $tr $mo -filetype=obj $t/$a-$f.s -o $d/$a-$f.mc.o || bad=1
    bin/repr-asm --arch $arch object $t/$a-$f.s $d/$a-$f.ours.o $mo > /dev/null 2>&1 || bad=1
  done
  for k in mc ours; do
    ld.lld -m $m -static $d/$a-a.$k.o $d/$a-b.$k.o -o $d/$a.$k.lld || bad=1
    bin/repr-asm --arch $arch link $d/$a-a.$k.o $d/$a-b.$k.o -o $d/$a.$k.arb > /dev/null 2>&1 || bad=1
    for s in .debug_info .debug_ranges .debug_loc .debug_names .debug_line .comment.x; do
      if [ "$($L/llvm-readelf -x $s $d/$a.$k.lld 2>&1 | tail -n +2)" = "$($L/llvm-readelf -x $s $d/$a.$k.arb 2>&1 | tail -n +2)" ]
      then echo "$arch $k $s same"; else echo "$arch $k $s DIFFERS"; bad=1; fi
    done
    if diff <($L/llvm-dwarfdump --debug-line $d/$a.$k.lld 2>/dev/null | grep "^0x0") <($L/llvm-dwarfdump --debug-line $d/$a.$k.arb 2>/dev/null | grep "^0x0") > /dev/null
    then echo "$arch $k line rows same"; else echo "$arch $k line rows DIFFER"; bad=1; fi
  done
done
[ $bad = 0 ] && echo "link-nonalloc: ok" || { echo "link-nonalloc: FAILED"; exit 1; }
