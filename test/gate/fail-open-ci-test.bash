#!/bin/bash
# ci's checks can fail on what they did not run (fail-open-1222, main's rule: every step of the final proof must be able to fail).
# The steps c-check-essential (`bin/ci check --only test/c/essential-check.txt`), c-aot-essential (`check --aot --only
# test/c/essential-aot.txt`) and the parts c-check.{part} and c-aot.{part}.
#  - bin/lib/ci/only-whole.bash's ci_only_whole: an id the --only list names that is no program of the run's plan
#    (CORPUS/list.tsv) fails by name, one gcc did not build said so (the plan's awk dropped both unsaid)
#  - arbace.c.run/control-result: a :run control whose subject is in the run's list and was not built or not run is :dead, a
#    failure (it was :left); controls-failing fails on it. Its unit case is test/c/judge_test.ae's run-controls.
# Planted work directories, no program run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-ci-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-ci-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"; . "$here/bin/lib/ci/only-whole.bash"

# ---- ci_only_whole on a planted plan
nb=$(grep -o '{:id "torture-execute/[^"]*" :status :no-build' "$here/test/c/ref-gcc15.edn" | head -1 | cut -d'"' -f2)
mkdir -p "$t/w/torture-execute" "$t/w/benchmarksgame"
printf 'torture-execute/a.c\tb\tc11\t\tx\n' > "$t/w/torture-execute/list.tsv"; printf 'benchmarksgame/f.c\tb\tc11\t\tx\n' > "$t/w/benchmarksgame/list.tsv"
printf '# the list\ntorture-execute/a.c\nbenchmarksgame/f.c  # a note\n' > "$t/only"
ci_only_whole "$t/w" "$t/only" torture-execute benchmarksgame 2> "$t/e" && ok "ci_only_whole: a list the plan holds passes" || no "ci_only_whole: $(cat "$t/e")"
ci_only_whole "$t/w" "" torture-execute 2> "$t/e" && ok "ci_only_whole: no --only, nothing to hold" || no "ci_only_whole: no list: $(cat "$t/e")"
printf 'torture-execute/a.c\ntorture-execute/gone.c\n%s\n' "$nb" > "$t/only"
ci_only_whole "$t/w" "$t/only" torture-execute benchmarksgame 2> "$t/e" && no "ci_only_whole: listed ids the plan lacks passed" \
  || { grep -q 'lists torture-execute/gone.c, which the run.s corpus does not hold' "$t/e" && grep -q "lists $nb, which gcc did not build" "$t/e" \
         && ok "ci_only_whole: an id the corpus lacks and one gcc did not build fail by name" || no "ci_only_whole: not named: $(cat "$t/e")"; }
# (main's review, finding 2) an empty plan: awk's first file would have been the --only list itself
: > "$t/w/torture-execute/list.tsv"; : > "$t/w/benchmarksgame/list.tsv"; printf 'torture-execute/a.c\n' > "$t/only"
ci_only_whole "$t/w" "$t/only" torture-execute benchmarksgame 2> "$t/e" && no "ci_only_whole: an empty plan passed" \
  || { grep -q 'the run.s plan is empty' "$t/e" && ok "ci_only_whole: an empty plan fails" || no "ci_only_whole: empty: $(cat "$t/e")"; }
for f in check check-aot; do
  grep -q 'ci_only_whole "$work" "${only:-}" "${ids\[@\]}" || exit 1' "$here/bin/lib/ci/$f" && ok "bin/lib/ci/$f holds --only to the plan" || no "bin/lib/ci/$f: no ci_only_whole"
done

# ---- control-result and controls-failing on a planted work directory
mkdir -p "$t/c/c"
printf 'c/a.c\tbase\tc11\t\tc/a.c\n' > "$t/c/c/list.tsv"; printf 'c/a.c\tok\t\t\t\n' > "$t/c/c/nodes.tsv"; : > "$t/c/c/run.tsv"
cr() { (cd "$here" && arbace_tool -e "(do (require 'arbace.c.run) (println (pr-str ((resolve 'arbace.c.run/control-result) \"$t/c\" {\"c/b.c\" {:id \"c/b.c\" :status 0}} [\"c\"] {:subject \"c/a.c\" :reference \"c/b.c\"}))) nil)") 2>&1 | tail -1; }
[ "$(cr)" = ":dead" ] && ok "control-result: a listed subject with no run is :dead" || no "control-result: $(cr)"
printf 'c/a.c\trefused\tclass\tno\t\n' > "$t/c/c/nodes.tsv"
[ "$(cr)" = ":dead" ] && ok "control-result: a listed subject not built is :dead" || no "control-result: not built: $(cr)"
: > "$t/c/c/list.tsv"
[ "$(cr)" = ":left" ] && ok "control-result: a subject outside the list is left" || no "control-result: outside: $(cr)"
grep -q ':when (#{:passes :not-judged :dead} v)' "$here/arbace/c/run.ae" && ok "controls-failing fails on :dead" || no "controls-failing does not fail on :dead"
# (main's review, finding 2) the judges of a run of no row fail: arbace.c.run's on a planted corpus of an empty list
mkdir -p "$t/z/zz"; : > "$t/z/zz/list.tsv"; : > "$t/z/zz/nodes.tsv"; : > "$t/z/zz/run.tsv"
(cd "$here" && arbace_tool -m arbace.c.run test/c/host judge "$t/z" test/c/ref-gcc15.edn test/c/divergences.edn "" zz) > "$t/z.out" 2>&1; zrc=$?
[ $zrc = 1 ] && grep -q 'no program judged' "$t/z.out" && ok "arbace.c.run judge: a run of no row fails" || no "arbace.c.run judge on no row: rc $zrc, $(tail -3 "$t/z.out")"
grep -q '(when (empty? rows) \[\["-" :fail "no program judged' "$here/arbace/c/cf2g.ae" && ok "cf2g's judge: a run of no row fails (the same row)" || no "cf2g's judge passes no row"

echo "fail-open-ci-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
