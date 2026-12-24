#!/bin/bash
# rsi's runtime for ci can fail on compiler_builtins' lowering (fail-open-1222, main's rule: every step of the final proof must be able
# to fail). The step rsi-runtime (`bin/rsi runtime-ci`), and the rsi and cppi steps that read it. Until now lower-list's status
# was dropped (`|| true`) and every unit without lowered.c went to OUT/ci/cb/left.tsv, the key written after: a lowering that
# died on every unit was taken, and kept at its key. rsi_cb_left_check, run before the key is written: a unit left out must have
# its refusal and module asm in its IR (global_asm!: probestack's, the one the reader does not take, doc/rust/EVAL.md §9);
# any other fails by name. Planted units in a made-up OUT, no lowering run.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-rsi-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
root=$here
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }
eval "$(fn rsi_cb_left_check "$here/bin/rsi")"

o=$t/out; c=$o/ci/cb-src
unit() { # NAME lowered|asm|refused|died
  mkdir -p "$c/$1"; printf 'define void @f() {\n  ret void\n}\n' > "$c/$1.ll"
  case $2 in
    lowered) echo 'int x;' > "$c/$1/lowered.c" ;;
    asm) printf 'module asm ".globl __rust_probestack"\n' >> "$c/$1.ll"; printf 'read-error\tmodule asm\n' > "$c/$1/lower.refused" ;;
    refused) printf 'unsupported\tan instruction\n' > "$c/$1/lower.refused" ;;
    asm-other) printf 'module asm ".globl __rust_probestack"\n' >> "$c/$1.ll"; printf 'unsupported\tfloat-type half\n' > "$c/$1/lower.refused" ;;
    died) ;;
  esac
  printf '%s\t%s\t%s\n' "$1" "$c/$1.ll" "$c/$1" >> "$c/lower.tsv"
}
mkdir -p "$c"; : > "$c/lower.tsv"; unit u0 lowered; unit u9 asm
rsi_cb_left_check "$o" 2> "$t/e" && ok "the lowered units and probestack's module asm unit pass" || no "a sound lowering failed: $(cat "$t/e")"
unit u3 refused
rsi_cb_left_check "$o" 2> "$t/e" && no "a refused unit without module asm passed" \
  || { grep -q "compiler_builtins' u3: refused (unsupported" "$t/e" && ok "a refused unit without module asm fails by name" || no "not named: $(cat "$t/e")"; }
rm -rf "$c"; mkdir -p "$c"; : > "$c/lower.tsv"; unit u0 died; unit u1 died
rsi_cb_left_check "$o" 2> "$t/e" && no "a lowering that died on every unit passed" \
  || { [ "$(grep -c 'not lowered and no refusal' "$t/e")" = 2 ] && ok "a lowering that died (no refusal) fails, each unit by name" || no "died: $(cat "$t/e")"; }
# (main's review, finding 4) a module-asm unit refused for another reason, an empty compiler_builtins directory, none lowered
rm -rf "$c"; mkdir -p "$c"; : > "$c/lower.tsv"; unit u0 lowered; unit u9 asm-other
rsi_cb_left_check "$o" 2> "$t/e" && no "a module-asm unit refused for another reason passed" \
  || { grep -q "u9: refused for another reason than its module asm (unsupported" "$t/e" && ok "a module-asm unit refused for another reason fails by name" || no "asm-other: $(cat "$t/e")"; }
rm -rf "$c"; mkdir -p "$c"; : > "$c/lower.tsv"; unit u9 asm
rsi_cb_left_check "$o" 2> "$t/e" && no "a compiler_builtins with no unit lowered passed" \
  || { grep -q 'no unit lowered' "$t/e" && ok "a compiler_builtins with no unit lowered fails" || no "none lowered: $(cat "$t/e")"; }
rm -rf "$o"; mkdir -p "$o/ci/cb-src" "$t/ir/compiler_builtins"; : > "$o/ci/cb-src/lower.tsv"
rsi_cb_left_check "$o" "$t/ir" 2> "$t/e" && no "an empty compiler_builtins directory passed" \
  || { grep -q 'holds no unit (.ll) to lower' "$t/e" && ok "an IR tree's empty compiler_builtins directory fails" || no "empty dir: $(cat "$t/e")"; }
rm -rf "$t/ir/compiler_builtins"
rm -rf "$o"; rsi_cb_left_check "$o" "$t/ir" && ok "no compiler_builtins (std-assemble --no-builtins) passes" || no "no compiler_builtins failed"
awk '/rsi_cb_left_check "\$out" "\$sb\/ir" \|\| exit 1/ { c = NR } /echo "\$k" > "\$out\/ci\/key"/ && c && NR > c { f = 1 } END { exit !f }' "$here/bin/rsi" \
  && ok "runtime-ci checks the units left out before it writes its key" || no "runtime-ci writes its key without the check"

echo "fail-open-rsi-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
