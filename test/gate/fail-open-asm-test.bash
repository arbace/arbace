#!/bin/bash
# repr-asm's riscv64 steps can fail on what they did not judge (fail-open-1222, main's rule: every step of the final proof must be
# able to fail; the sweep's finds in the asm crop):
#  - object-verdict --only (step asm-riscv64-obj-essential, `--only test/asm/essential-objverdict-riscv64.txt`): a listed name the
#    corpus lacks fails by name, a selection of none fails (objv_only_whole); the partial judge's every selected file has its row
#    (objv_rows_whole). The awk filter dropped a missing name unsaid, and the partial judge judged what ran
#  - relax-check's controls (step asm-riscv64-essential): _control/relax-no-c and _control/relax-empty count as failing only by the
#    judge's own line (relax_differs: N stated targets, N > 0, fewer equal; "0 stated targets, 0 equal"), never by any non-zero exit
# Planted lists and outputs, no tool run.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-asm-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
f=$here/bin/repr-asm
eval "$(grep -E '^relax_differs\(\)' "$f")"
eval "$(sed -n '/^objv_only_whole() {/,/^}/p' "$f")"; eval "$(sed -n '/^objv_rows_whole() {/,/^}/p' "$f")"

# ---- relax_differs
echo 'relax long-conditional-jump.s rv64  CHECK-INST-C: 12 stated targets, 3 equal; ours (1) stated (2)' > "$t/r"
relax_differs "$t/r" && ok "relax_differs: N stated, fewer equal, differs" || no "relax_differs: a difference not seen"
echo 'relax long-conditional-jump.s rv64  CHECK-INST-C: 12 stated targets, 12 equal' > "$t/r"
relax_differs "$t/r" && no "relax_differs: all equal read as differing" || ok "relax_differs: all equal is no difference"
printf 'Execution error (NullPointerException) at arbace.repr.asm.riscv64.relax/main\nFull report at:\n/x.edn\n' > "$t/r"
relax_differs "$t/r" && no "relax_differs: a throw read as differing" || ok "relax_differs: a throw is no verdict"
grep -q 'elif relax_differs "$asm_tmp/relax-control.txt"; then' "$f" && grep -q "elif grep -q ': 0 stated targets, 0 equal' \"\$asm_tmp/relax-empty.txt\"" "$f" \
  && ok "relax-check: both controls held to the judge's line" || no "relax-check: a control on any non-zero exit"

# ---- objv_only_whole and objv_rows_whole
printf 'a\t/x/a.s\nb\t/x/b.s\n' > "$t/sel"; printf '# the list\na\nb\n' > "$t/only"
objv_only_whole "$t/only" "$t/sel" 2> "$t/e" && ok "objv_only_whole: a list the corpus holds passes" || no "objv_only_whole: $(cat "$t/e")"
printf 'a\ngone\n' > "$t/only"
objv_only_whole "$t/only" "$t/sel" 2> "$t/e" && no "objv_only_whole: a name the corpus lacks passed" \
  || { grep -q 'does not hold: gone$' "$t/e" && ok "objv_only_whole: a name the corpus lacks fails by name" || no "objv_only_whole: $(cat "$t/e")"; }
: > "$t/none"; printf '# nothing\n' > "$t/only"
objv_only_whole "$t/only" "$t/none" 2> "$t/e" && no "objv_only_whole: a selection of none passed" || ok "objv_only_whole: a selection of none fails"
echo '[["mc-riscv-obj/a" {:stated 1, :met 1, :by {}}] ["mc-riscv-obj/b" {:stated 2, :met 2, :by {}}]]' > "$t/res"
objv_rows_whole "$t/sel" "$t/res" > "$t/e" && ok "objv_rows_whole: every selected file with its row passes" || no "objv_rows_whole: $(cat "$t/e")"
echo '[["mc-riscv-obj/a" {:stated 1, :met 1, :by {}}]]' > "$t/res"
objv_rows_whole "$t/sel" "$t/res" > "$t/e" && no "objv_rows_whole: a selected file with no row passed" \
  || { grep -q 'no row in this run: b$' "$t/e" && ok "objv_rows_whole: a selected file with no row fails by name" || no "objv_rows_whole: $(cat "$t/e")"; }
grep -q 'objv_only_whole "$only" "$vl" || exit 1' "$f" && grep -q 'objv_rows_whole "$vl" "$work/objverdict.edn" || fails=$((fails + 1))' "$f" \
  && ok "object-verdict --only: both held" || no "object-verdict --only: not held"
# the essential list's names are rows of the record (so the step would not fail on main for it)
miss=$(grep -v '^#' "$here/test/asm/essential-objverdict-riscv64.txt" | grep . | while read -r x; do grep -qF "[\"mc-riscv-obj/$x\" " "$here/test/asm/objverdict-results-riscv64.edn" || printf ' %s' "$x"; done)
[ -z "$miss" ] && ok "essential-objverdict-riscv64.txt: every name a row of the record" || no "essential-objverdict-riscv64.txt: not recorded:$miss"

echo "fail-open-asm-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
