#!/bin/bash
# rv64i-torture's judge controls are found only by the judge's own verdict (fail-open-1222, main's rule: every step of the final proof
# must be able to fail). The step rv64i-torture (`bin/rv64i-torture verify && ... check && ... run`): until now the controls
# unclassed, foreign-record, run-regression, run-unclassed and triage-unclassed counted any non-zero status as "failed as it
# must", so a throw of the host held them with no judge deciding anything. rv_found: status 1 and the judge's own line; a throw,
# another status or the line missing is no find. Planted outputs, then the real judges on the controls' own planted rows (no
# pack, no run).
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-rv64i-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-rv64i-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
root=$here; . "$here/bin/lib/tools.bash"
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }
eval "$(fn rv_found "$here/bin/rv64i-torture")"
recdir=$here/test/asm/rv64i

printf 'Execution error (NullPointerException) at arbace.asm.riscv64.torture/judge (torture.ae:170).\n' > "$t/throw"
rv_found x 1 "$t/throw" 'unclassed failure: a' 2> "$t/e" && no "rv_found: a throw taken for a find" || ok "rv_found: a throw of the host (status 1) is no find"
printf 'unclassed failure: a :bogus\n' > "$t/line"
rv_found x 0 "$t/line" 'unclassed failure: a' 2> "$t/e" && no "rv_found: status 0 taken" || ok "rv_found: a control that passes is no find"
rv_found x 2 "$t/line" 'unclassed failure: a' 2> "$t/e" && no "rv_found: status 2 taken" || ok "rv_found: another status is no find"
printf 'programs: 0 linked\n' > "$t/other"
rv_found x 1 "$t/other" 'unclassed failure: a' 2> "$t/e" && no "rv_found: a failure for another reason taken" || ok "rv_found: status 1 without the judge's line is no find"
rv_found x 1 "$t/line" 'unclassed failure: a' > /dev/null 2>&1 && ok "rv_found: status 1 with the judge's line is the find" || no "rv_found: the find refused"

# the judges themselves give the lines the controls ask for (the controls' own planted rows)
cd "$here"
echo '["clang23-torture-O2/y" :fail :bogus "m"]' > "$t/j1.rows"
arbace_tool -m arbace.asm.riscv64.torture judge "$t/j1.rows" "$recdir/torture-divergences.edn" /nonexistent part > "$t/j1.out" 2>&1
rv_found unclassed $? "$t/j1.out" 'unclassed failure: clang23-torture-O2/y :bogus' > /dev/null 2>&1 && ok "torture judge: control unclassed found by its line" || no "unclassed: $(cat "$t/j1.out")"
echo '["clang23-torture-O2/x" :linked 100 "aaaa" 3]' > "$t/j2.rows"; echo '{:programs [["clang23-torture-O2/x" :pass 100 "bbbb" 3]] :units {}}' > "$t/j2.rec"
arbace_tool -m arbace.asm.riscv64.torture judge "$t/j2.rows" "$recdir/torture-divergences.edn" "$t/j2.rec" part > "$t/j2.out" 2>&1
rv_found foreign-record $? "$t/j2.out" 'differs from the record: clang23-torture-O2/x' > /dev/null 2>&1 && ok "torture judge: control foreign-record found by its line" || no "foreign-record: $(cat "$t/j2.out")"
echo '["clang23-torture-O2/x" :fail :abort "exit 134"]' > "$t/r1.rows"; echo '["clang23-torture-O2/x" :pass]' > "$t/r1.rec"
arbace_tool -m arbace.asm.riscv64.torture-run judge "$t/r1.rows" "$recdir/torture-run-divergences.edn" "$t/r1.rec" "$here/test/c/ref-gcc15.edn" part > "$t/r1.out" 2>&1
rv_found run-regression $? "$t/r1.out" 'differs from the record: clang23-torture-O2/x' > /dev/null 2>&1 && ok "torture-run judge: control run-regression found by its line" || no "run-regression: $(cat "$t/r1.out")"
echo '["clang23-torture-O2/x" :fail :abort "exit 134"]' > "$t/r3.rows"; echo '["clang23-torture-O2/x" 134 :bogus "a class no file names"]' > "$t/r3.triage"
arbace_tool -m arbace.asm.riscv64.torture-run judge "$t/r3.rows" "$recdir/torture-run-divergences.edn" /nonexistent "$here/test/c/ref-gcc15.edn" none "$t/r3.triage" > "$t/r3.out" 2>&1
rv_found triage-unclassed $? "$t/r3.out" 'unclassed failure: clang23-torture-O2/x :bogus' > /dev/null 2>&1 && ok "torture-run judge: control triage-unclassed found by its line" || no "triage-unclassed: $(cat "$t/r3.out")"
[ "$(grep -c 'rv_found ' "$here/bin/rv64i-torture")" -ge 5 ] && ! grep -q 'judge .*>/dev/null 2>&1; then echo "control' "$here/bin/rv64i-torture" \
  && ok "bin/rv64i-torture: the five judge controls go through rv_found" || no "bin/rv64i-torture: a judge control still counts any status"

echo "fail-open-rv64i-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
