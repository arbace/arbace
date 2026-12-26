#!/usr/bin/env bash
# rv64i's Linux layer, its programs (RV7; bin/rv64i linux-check): test/asm/rv64i/linux-*.s assembled by Arbace's riscv64
# assembler (bin/repr-asm --arch riscv64 object, RV64GC) and linked by its linker (arbace.asm.riscv64.link), run on rv64i and
# judged by each program's stated exit status (its "# exit: N" line); then the controls, each a program run under an injected
# fault, RV64I_LINUX_INJECT=FAULT (signal.go's injLinux) or EMU_INJECT=FAULT (emu's injEmu, emu-protect-1223), which must not end
# with its stated status:
#   linux-signal under nodeliver (no signal delivered), linux-clone under notls (clone ignores CLONE_SETTLS), linux-prot-hole under
#   hole (mprotect over a hole changes nothing), linux-prot-efault under unchecked (the kernel's own write ignores the page's
#   protection), linux-shared-end and linux-host-map under private (a shared mapping of a file mapped MAP_PRIVATE,
#   emu-host-map-1225), linux-shared-atomic under torn (an atomic instruction a load and a store, emu-shared-atomics-1225). Each states the status it must end with (fail-open-2-1222, the sweep's item 4), the number of the step its fault
#   undoes (rv64i's runs of 2026-12-22, of 2026-12-23 for the two of emu-protect-1223): linux-signal 2 (the signal sent by kill
#   never runs its handler), linux-clone 3 (the child's tp not the tls), linux-prot-hole 4 (the first page still writable),
#   linux-prot-efault 6 (readlinkat writes into a read-only page), linux-shared-end 5 (its first child's byte is not in the file), linux-host-map 7 (the
#   mapping does not show a pwrite64), linux-shared-atomic 4 (additions of two processes lost),
#   linux-file-advice, under private, 9 (MADV_REMOVE refused);
#   any other status fails the control (a hang, a crash, another step: another fault than the one injected).
# Every run's /tmp is WORK/tmp (RV64I_TMPDIR, emu.MapTmp), as in check.bash: without it linux-tmp left its file in the host's /tmp, by which
# check.bash then failed it (2026-12-25). linux-tmp's file must be found there, else its status is 99.
#   linux_programs.bash ROOT RV64I_EXE
set -uo pipefail
root=$1 exe=$2
. "$root/bin/lib/tools.bash"
export REPR_ASM_RISCV64_TABLE=$root/asm/riscv64/table.edn
w=$root/.tmp/rv64i/linux; mkdir -p "$w/tmp"; rm -f "$w/tmp/rv64i-tmp-probe"
export RV64I_TMPDIR=$w/tmp
bad=0 n=0 ok=0
want() { sed -n 's/^# exit: \([0-9]*\)$/\1/p' "$1" | head -1; }
for s in "$root"/test/asm/rv64i/linux-*.s; do
  p=${s##*/}; p=${p%.s}; n=$((n + 1)); rm -f "$w/$p.o" "$w/$p"
  if ! "$root/bin/repr-asm" --arch riscv64 object "$s" "$w/$p.o" -mattr=+m,+a,+f,+d,+c > "$w/$p.obj.log" 2>&1; then
    echo "FAIL: rv64i linux-check: $p: assemble: $(grep -v 'boxing\|recur arg' "$w/$p.obj.log" | tail -2 | tr '\n' ' ')"; bad=1; continue
  fi
  if ! arbace_tool -m arbace.asm.riscv64.link link "$w/$p.o" -o "$w/$p" > "$w/$p.link.log" 2>&1 || [ ! -s "$w/$p" ]; then
    echo "FAIL: rv64i linux-check: $p: link: $(grep -v 'boxing\|recur arg' "$w/$p.link.log" | tail -2 | tr '\n' ' ')"; bad=1; continue
  fi
  chmod +x "$w/$p"
  st=0; (cd "$w" && timeout 60 "$exe" run --stats "./$p" > "$p.out" 2> "$p.err") || st=$?
  if [ "$p" = linux-tmp ] && [ "$(cat "$w/tmp/rv64i-tmp-probe" 2>/dev/null)" != ok ]; then st=99; fi
  if [ "$st" != "$(want "$s")" ]; then echo "FAIL: rv64i linux-check: $p: status $st, stated $(want "$s") $(tail -2 "$w/$p.err" | tr '\n' ' ')"; bad=1; continue; fi
  ok=$((ok + 1)); echo "rv64i linux-check: $p: status $st as stated ($(tail -1 "$w/$p.err" | sed 's/^rv64i: //'))"
done
echo "rv64i linux-check: $ok of $n programs by their stated status"
for c in "linux-signal RV64I_LINUX_INJECT=nodeliver 2" "linux-clone RV64I_LINUX_INJECT=notls 3" "linux-prot-hole EMU_INJECT=hole 4" "linux-prot-efault EMU_INJECT=unchecked 6" "linux-shared-end EMU_INJECT=private 5" "linux-host-map EMU_INJECT=private 7" "linux-shared-atomic EMU_INJECT=torn 4" "linux-file-advice EMU_INJECT=private 9"; do
  set -- $c
  [ -x "$w/$1" ] || continue
  st=0; (cd "$w" && env "$2" timeout 60 "$exe" run "./$1" > "$1.${2#*=}.out" 2> "$1.${2#*=}.err") || st=$?
  if [ "$st" = "$(want "$root/test/asm/rv64i/$1.s")" ]; then echo "FAIL: control $1 under $2: status $st passes"; bad=1
  elif [ "$st" != "$3" ]; then echo "FAIL: control $1 under $2: status $st, not its stated $3 $(tail -2 "$w/$1.${2#*=}.err" | tr '\n' ' ')"; bad=1
  else echo "control $1 under $2: fails as it must (status $st, as stated)"; fi
done
exit $bad
