#!/bin/bash
# si's check can fail on what it did not run (fail-open-1222, main's review, finding 3; main's rule: every step of the final proof
# must be able to fail). The steps si-essential (`bin/si check --only test/scheme/essential-check.txt`), si-check, si-aot and its
# rotated parts (`check --aot --only LIST`).
#  - bin/si's si_only_whole: an --only id that is no program of test/scheme/si/programs.edn fails by name before any run
#    (check_runs skipped it unsaid)
#  - arbace.scheme.check's judge and compare (unjudged-code): such an id fails there too, and "0 of 0 programs" fails
# Planted run directories, no program run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-si-judge-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-si-judge-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }
eval "$(fn program_list "$here/bin/si")"; eval "$(fn si_only_whole "$here/bin/si")"
one=$(program_list | head -1 | cut -f1)
[ -n "$one" ] || { echo "fail-open-si-judge-test: program_list printed nothing" >&2; exit 2; }
si_only_whole "$one" 2> "$t/e" && ok "si_only_whole: a program of programs.edn passes ($one)" || no "si_only_whole: $(cat "$t/e")"
si_only_whole "$one" scheme/gone 2> "$t/e" && no "si_only_whole: an unknown id passed" \
  || { grep -q 'does not hold: scheme/gone$' "$t/e" && ok "si_only_whole: an unknown id fails by name" || no "si_only_whole: $(cat "$t/e")"; }
si_only_whole && ok "si_only_whole: no --only, nothing to hold" || no "si_only_whole: no list failed"
grep -q '^    si_only_whole ${only\[@\]+"${only\[@\]}"} || exit 1$' "$here/bin/si" && ok "bin/si check holds --only before any run" || no "bin/si check: no si_only_whole"
# compare: an unknown id, and a run of nothing (the only id listed is unknown: no row)
mkdir -p "$t/a" "$t/b"
(cd "$here" && arbace_tool -m arbace.scheme.check compare "$t/a" "$t/b" --only scheme/gone) > "$t/c.out" 2>&1; rc=$?
[ $rc = 1 ] && grep -q '^FAIL scheme/gone: listed (--only), no program' "$t/c.out" && grep -q '^FAIL no program judged' "$t/c.out" \
  && grep -q '^0 of 0 programs' "$t/c.out" && ok "compare: an unknown id and 0 of 0 programs fail" || no "compare: rc $rc, $(tail -4 "$t/c.out")"
grep -q '(unjudged-code only results)' "$here/arbace/scheme/check.ae" && ok "judge: the same rule (unjudged-code) on its results" || no "judge: no unjudged-code"
echo "fail-open-si-judge-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
