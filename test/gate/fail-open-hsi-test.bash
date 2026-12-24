#!/bin/bash
# hsi's check can fail on what it did not run (fail-open-1222, main's rule: every step of the final proof must be able to fail). The
# steps hsi-essential (`bin/hsi check --corpus samples,synthetic,testsuite-core --only @test/haskell/hsi/essential.txt`) and the
# hsi-check parts.
#  - an id --only names that no corpus of the run plans fails by name (the filter dropped it unsaid; only a plan of none failed)
#  - a planned program with no line in results.edn (its job died) counts against the check, by name
#  - a control whose subject was planned and not run fails the controls; one outside the plan is "not run", as before
# Planted plans and results, no program run.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-hsi-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }
eval "$(grep -E '^hsi_(planned|noline)\(\)' "$here/bin/lib/hsi/check")"
us=$'\037'
printf 'samples/A%ssrc%smain\nsynthetic/b%ssrc%smain\n' "$us" "$us" "$us" "$us" > "$t/plan"
hsi_planned "$t/plan" samples/A && ! hsi_planned "$t/plan" samples/AB && ! hsi_planned "$t/plan" samples \
  && ok "hsi_planned: a planned id by its whole field" || no "hsi_planned misreads the plan"
printf ';; a header\n{:id "samples/A" :result :pass}\n' > "$t/out"
[ "$(hsi_noline "$t/plan" "$t/out")" = " synthetic/b" ] && ok "hsi_noline: a planned program with no line is named" || no "hsi_noline: '$(hsi_noline "$t/plan" "$t/out")'"
printf '{:id "synthetic/b" :result :skipped :dump 0 :run 0}\n' >> "$t/out"
[ -z "$(hsi_noline "$t/plan" "$t/out")" ] && ok "hsi_noline: every planned program with its line, none named" || no "hsi_noline: a whole run named some"
f=$here/bin/lib/hsi/check
grep -q 'hsi check: --only names programs no corpus of the run' "$f" && grep -q 'unclassed=0; \[ -z "$noline" \] || unclassed=$(wc -w <<< "$noline")' "$f" \
  && grep -q 'control $subj planned and not run"; cbad=1' "$f" \
  && ok "bin/lib/hsi/check: an --only id unplanned exits 1, a planned program with no line counts, a planned control not run fails" \
  || no "bin/lib/hsi/check: the plan is not held"
# the --only part run alone on a planted plan
only=,samples/A,gone,; plan=$t/plan; corpora=samples
( eval "$(sed -n '/^if \[ -n "\$only" \]; then$/,/^fi$/p' "$f" | head -8)" ) 2> "$t/e" && no "--only: a listed id no corpus plans passed" \
  || { grep -q 'plans: gone$' "$t/e" && ok "--only: a listed id no corpus plans fails by name" || no "--only: $(cat "$t/e")"; }

echo "fail-open-hsi-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
