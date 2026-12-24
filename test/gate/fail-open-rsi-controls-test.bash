#!/bin/bash
# rsi's controls and lists can fail on what they did not run (fail-open-1222, main's rule: every step of the final proof must be able to fail):
# arbace.rust.check/run-judge's :run control whose subject is in the run's list (CORPUS/ids.txt) and was not built or not run is
# :dead, a failure (it was left); one outside the list is left. The steps rust-check-essential (`bin/rsi check --essential`), the
# rsi-check parts and --aot. Main's review (finding 1): bin/lib/rsi/check's rsi_only_whole holds the --only list (rsi-essential's
# test/rust/essential.txt) to the run's lists, an empty plan refused, and run-judge fails a run of no row. A planted work directory,
# the real judge on stage 0, no program run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-rsi-controls-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-rsi-controls-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"
s=test/rust/eval/std.rs
grep -q ":subject \"$s\"" "$here/test/rust/controls.edn" || { echo "fail-open-rsi-controls-test: test/rust/controls.edn has no control of $s" >&2; exit 2; }
mkdir -p "$t/j/samples"; echo "$s" > "$t/j/samples/ids.txt"; printf '%s\tok\t\t\t\n' "$s" > "$t/j/samples/nodes.tsv"; : > "$t/j/samples/run.tsv"
rj() { (cd "$here" && CI_SUBSET=1 RSI_JUDGE=rustc arbace_tool -m arbace.rust.check run-judge "$t/j" eval samples) > "$t/j.out" 2>&1; }
rj; grep -q 'control _control/run/std-vs-panics (.*): NOT RUN' "$t/j.out" && grep -q '_control/run/std-vs-panics.*control dead' "$t/j.out" \
  && ok "run-judge: a listed control subject with no run fails" || no "run-judge: not run: $(grep -i control "$t/j.out" | head -3; tail -3 "$t/j.out")"
: > "$t/j/samples/ids.txt"
rj; grep -q 'control _control/run/std-vs-panics (.*): left (not in the run)' "$t/j.out" \
  && ok "run-judge: a control subject outside the list is left" || no "run-judge: outside: $(grep -i control "$t/j.out" | head -3; tail -3 "$t/j.out")"
# (main's review, finding 1) the run of no row above fails, and the --only list is held to the run's lists
grep -q '^FAIL - no program judged' "$t/j.out" && ok "run-judge: a run of no row fails" || no "run-judge: 0 rows: $(tail -3 "$t/j.out")"
eval "$(sed -n '/^rsi_only_whole() {/,/^}/p' "$here/bin/lib/rsi/check")"
mkdir -p "$t/w/samples" "$t/w/synthetic"; echo test/rust/eval/std.rs > "$t/w/samples/ids.txt"; echo test/rust/synthetic/trap.rs > "$t/w/synthetic/ids.txt"
printf '# a list\ntest/rust/eval/std.rs\ntest/rust/synthetic/trap.rs\n' > "$t/only"
rsi_only_whole "$t/w" "$t/only" samples synthetic 2> "$t/e" && ok "rsi_only_whole: a list the run's lists hold passes" || no "rsi_only_whole: $(cat "$t/e")"
echo test/rust/synthetic/gone.rs >> "$t/only"
rsi_only_whole "$t/w" "$t/only" samples synthetic 2> "$t/e" && no "rsi_only_whole: a listed id no list holds passed" \
  || { grep -q 'plans: test/rust/synthetic/gone.rs$' "$t/e" && ok "rsi_only_whole: a listed id no list holds fails by name" || no "rsi_only_whole: $(cat "$t/e")"; }
: > "$t/w/samples/ids.txt"; : > "$t/w/synthetic/ids.txt"
rsi_only_whole "$t/w" "$t/only" samples synthetic 2> "$t/e" && no "rsi_only_whole: an empty plan passed (awk's first file)" \
  || { grep -q 'the run.s plan is empty' "$t/e" && ok "rsi_only_whole: an empty plan fails" || no "rsi_only_whole: empty: $(cat "$t/e")"; }
grep -q '^rsi_only_whole "$work" "${only:-}" "${ids\[@\]}" || exit 1$' "$here/bin/lib/rsi/check" && ok "bin/lib/rsi/check holds --only before run-judge" || no "bin/lib/rsi/check: no rsi_only_whole"
echo "fail-open-rsi-controls-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
