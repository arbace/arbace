#!/bin/bash
# Two runs that die alike are no equal runs (gate-asked-0102): bin/core-kernel compared a program's run on the evaluator with ci's or
# with its machine code's by status, output and fault line, and two runs killed for memory, or both out of time, with the same empty
# output, were equal. Now a run that did not end by itself is equal to no other (run_died, in flat_one's and nat_one's rows), and a
# corpus program's two rows are equal only with a status it is to end with: gcc's recorded one, its own first line's, or ci's own
# recorded one (flat_want, run_pair). bin/core-kernel's own functions, over a stand-in for the evaluator and a toy of the records.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-pairs-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
. "$here/bin/lib/budget-run.bash"
for f in run_died flat_want run_pair flat_one flat_row nat_one; do
  x=$(sed -n "/^$f() {/,/^}/p" "$here/bin/core-kernel"); [ -n "$x" ] || { echo "FAIL no $f in bin/core-kernel"; exit 1; }; eval "$x"
done
# the stand-in: what it does is its last argument's first line (a unit's file) or the argument itself
flat_exe=$t/flat
cat > "$flat_exe" <<'X'
#!/bin/bash
for a; do :; done; [ ! -f "$a" ] || a=$(head -1 "$a")
case $a in
  kill) kill -9 $$ ;; spin) exec sleep 30 ;;
  internal) echo "flatrun: internal: no entry" >&2; exit 70 ;;
  panic) echo "panic: runtime error: index out of range" >&2; exit 2 ;;
  fault) echo "flatrun: fault: store to 0x0 in main" >&2; exit 139 ;;
  say) echo "$RANDOM$RANDOM$RANDOM"; exit 0 ;;
  *) exit "$a" ;;
esac
X
chmod +x "$flat_exe"
pair() { [ "$(nat_one "${2:-20}" "$1" | cut -f1-4)" = "$(nat_one "${2:-20}" "$1" | cut -f1-4)" ]; }
for c in 0 7 124 137 fault; do if pair $c; then ok "nat_one: two runs that end by themselves alike ($c): equal"; else no "nat_one $c: unequal: $(nat_one 20 $c)"; fi; done
for c in kill internal panic; do if pair $c; then no "nat_one: two runs that die alike ($c): equal"; else ok "nat_one: two runs that die alike ($c): unequal: $(nat_one 20 $c | cut -f1,4 | tr '\t' ' ')"; fi; done
if pair spin 1; then no "nat_one: two runs out of time: equal"; else ok "nat_one: two runs out of time: unequal"; fi
(flat_exe=$t/none; pair 0); [ $? != 0 ] && ok "nat_one: no program to run, twice: unequal" || no "nat_one: no program to run, twice: equal"
(run_died() { :; }; pair kill) && ok "control: without the question two killed runs are equal" || no "control: two killed runs unequal without the question"
# the corpora's rows: a toy of the records, flat_row's own row
root=$t/root fw=$t/fw; mkdir -p "$root/test/c/run" "$fw/nodes/mir" "$fw/nodes/ci-run" "$fw/nodes/gcc"
ci_budget() { echo 5; }
e=$(sha256sum < /dev/null | cut -c1-64)
cat > "$root/test/c/ref-gcc15.edn" <<X
{:id "mir/zero.c" :status 0 :stdout "$e" :bytes 0 :first ""}
{:id "mir/faults.c" :status 139 :stdout "$e" :bytes 0 :first ""}
{:id "gcc/known.c" :status 0 :stdout "$e" :bytes 0 :first ""}
{:id "gcc/none.c" :status :no-build :error "x"}
X
printf '["gcc/known.c" :fail "known fenv: a word (differ status 134 (gcc 0) uses-long-double)"]\n["mir/zero.c" :pass ""]\n' > "$root/test/c/check-linux-amd64.edn"
printf '/* ci-run verdict: exit 142. the alarm */\nint main(void) { return 0; }\n' > "$root/test/c/run/alarm.c"
# row ID CI CORE VERDICT WHAT: flat_row's verdict for a program whose two runs do CI and CORE
row() {
  local r; echo "$2" > "$fw/nodes/$1.nodes"; echo "$3" > "$fw/nodes/$1.core"; r=$(flat_row "$1")
  if [ "$(cut -f2 <<< "$r")" = "$4" ] && { [ "$4" = equal ] || grep -qF -- "${6:-}" <<< "$r"; }; then ok "$5: $4"; else no "$5: $(tr '\t' ' ' <<< "$r")"; fi
}
row mir/zero.c 0 0 equal "the status gcc's record has"
row mir/faults.c fault fault equal "a fault gcc's record has"
row ci-run/alarm.c 142 142 equal "the status the program's own first line says"
row gcc/known.c 134 134 equal "the status ci's own record has beside gcc's"
row mir/zero.c 0 7 differs "two statuses"
row mir/zero.c kill kill differs "both killed" "killed, signal 9"
row mir/zero.c 1 1 differs "both end with 1, gcc's record has 0" "both ended alike, with status 1, 0 wanted"
row mir/faults.c 0 0 differs "both end with 0, gcc's record has 139" "139 wanted"
row gcc/known.c 133 133 differs "both end with a status neither record has" "0 134 wanted"
row gcc/none.c 0 0 differs "a program no record says a status of" "none recorded wanted"
row mir/zero.c say say differs "two outputs"
echo "fail-open-pairs-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
