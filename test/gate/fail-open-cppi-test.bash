#!/bin/bash
# cppi's checks can fail on what they did not run (fail-open-1222, main's rule: every step of the final proof must be able to fail).
# The steps cpp-check-essential (`bin/cppi check --only test/cpp/essential-check.txt`), cpp-check's parts and the --aot and
# sampled runs.
#  - bin/lib/cppi/lists.bash's cppi_only_whole, called by bin/lib/cppi/check and check-aot: an id the --only list names that is no
#    program of the run's plan (CORPUS/list.tsv) fails by name (the plan's awk dropped it unsaid)
#  - arbace.cpp.check/run-judge's controls: a :run control whose subject is in the run's list and was not built or not run is
#    :dead, a failure (it was left)
# Planted work directories and references, no program run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-cppi-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-cppi-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"; . "$here/bin/lib/cppi/lists.bash"

# ---- cppi_only_whole on a planted plan
mkdir -p "$t/w/samples" "$t/w/runtime"
printf 'samples/a.cpp\tc++23\t\tx\n' > "$t/w/samples/list.tsv"; printf 'runtime/b.cpp\tc++23\t\tx\n' > "$t/w/runtime/list.tsv"
printf '# the list\nsamples/a.cpp\nruntime/b.cpp\n' > "$t/only"
cppi_only_whole "$t/w" "$t/only" samples runtime 2> "$t/e" && ok "cppi_only_whole: a list the plan holds passes" || no "cppi_only_whole: $(cat "$t/e")"
printf 'samples/a.cpp\nruntime/b.cpp\nsamples/gone.cpp\n' > "$t/only"
cppi_only_whole "$t/w" "$t/only" samples 2> "$t/e" && no "cppi_only_whole: ids the plan lacks passed" \
  || { grep -q 'plans: runtime/b.cpp samples/gone.cpp$' "$t/e" && ok "cppi_only_whole: an id of a corpus not run and one the corpus lacks fail by name" \
         || no "cppi_only_whole: not named: $(cat "$t/e")"; }
# (main's review, finding 2) an empty plan: awk's first file would have been the --only list itself
: > "$t/w/samples/list.tsv"; : > "$t/w/runtime/list.tsv"; printf 'samples/a.cpp\n' > "$t/only"
cppi_only_whole "$t/w" "$t/only" samples runtime 2> "$t/e" && no "cppi_only_whole: an empty plan passed" \
  || { grep -q 'the run.s plan is empty' "$t/e" && ok "cppi_only_whole: an empty plan fails" || no "cppi_only_whole: empty: $(cat "$t/e")"; }
for f in check check-aot; do
  grep -q 'cppi_only_whole "$work" "$only" "${ids\[@\]}" || exit 1' "$here/bin/lib/cppi/$f" && ok "bin/lib/cppi/$f holds --only to the plan" || no "bin/lib/cppi/$f: no cppi_only_whole"
done

# ---- run-judge's controls on a planted work directory: _control/run/bitfields-vs-io's subject listed, built, not run
s=samples/bitfields.cpp
grep -q ":subject \"$s\" :reference \"samples/io.cpp\"" "$here/test/cpp/controls.edn" || { echo "fail-open-cppi-test: test/cpp/controls.edn has no control of $s" >&2; exit 2; }
mkdir -p "$t/j/samples"; echo '{:id "samples/io.cpp" :status 0 :stdout "0000"}' > "$t/ref.edn"
printf '%s\tc++23\t\tx\n' "$s" > "$t/j/samples/list.tsv"; printf '%s\tok\t\t\t\n' "$s" > "$t/j/samples/nodes.tsv"; : > "$t/j/samples/run.tsv"
rj() { (cd "$here" && CI_SUBSET=1 CPPI_RUN_REF=$t/ref.edn arbace_tool -m arbace.cpp.check run-judge "$t/j" eval samples) > "$t/j.out" 2>&1; }
rj; grep -q 'control _control/run/bitfields-vs-io (.*): NOT RUN' "$t/j.out" && grep -q 'FAIL.*_control/run/bitfields-vs-io\|_control/run/bitfields-vs-io.*control dead' "$t/j.out" \
  && ok "run-judge: a listed control subject with no run fails" || no "run-judge: not run: $(grep -i control "$t/j.out" | head -3; tail -3 "$t/j.out")"
: > "$t/j/samples/list.tsv"
rj; grep -q 'control _control/run/bitfields-vs-io (.*): left (not in the run)' "$t/j.out" \
  && ok "run-judge: a control subject outside the list is left" || no "run-judge: outside: $(grep -i control "$t/j.out" | head -3; tail -3 "$t/j.out")"
grep -q 'no program judged' "$t/j.out" && ok "run-judge: a run of no row fails (main's review, finding 2)" || no "run-judge: 0 rows: $(tail -3 "$t/j.out")"

# ---- runtime-build --update (small-cures-1222): a unit with no oracle IR leaves the committed record
printf 'u/a.cc\ta.cc\tc++20\t\nu/b.cc\tb.cc\tc++20\t\n' > "$t/units.tsv"
printf '00ff  u/a.cc\n11ee  u/b.cc\n' > "$t/ir"
cppi_update_whole "$t/units.tsv" "$t/ir" 2> "$t/e" && ok "cppi_update_whole: a record of every unit passes" || no "cppi_update_whole: $(cat "$t/e")"
printf '00ff  u/a.cc\n' > "$t/ir"
cppi_update_whole "$t/units.tsv" "$t/ir" 2> "$t/e" && no "cppi_update_whole: a short record passed" \
  || { grep -q 'for 1 unit(s).*: u/b.cc $' "$t/e" && ok "cppi_update_whole: a short record is refused, the unit named" || no "cppi_update_whole: $(cat "$t/e")"; }
: > "$t/units.tsv"
cppi_update_whole "$t/units.tsv" "$t/ir" 2> "$t/e" && no "cppi_update_whole: no units passed" || ok "cppi_update_whole: no units is refused"
grep -B1 'cp "$rt/ir.sha256" "$root/test/cpp/runtime/ir.sha256"' "$here/bin/cppi" | grep -q 'cppi_update_whole "$rt/units.tsv" "$rt/ir.sha256" || exit 1' \
  && ok "bin/cppi holds --update to every unit, before the copy" || no "bin/cppi: no cppi_update_whole before the copy"

echo "fail-open-cppi-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
