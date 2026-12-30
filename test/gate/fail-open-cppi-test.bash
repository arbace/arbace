#!/bin/bash
# cppi's checks can fail on what they did not run (fail-open-1222, main's rule: every step of the final proof must be able to fail).
# The steps cpp-check-essential (`bin/cppi check --only test/cpp/essential-check.txt`), cpp-check's parts and the --aot and
# sampled runs.
#  - bin/lib/cppi/lists.bash's cppi_only_whole, called by bin/lib/cppi/check and check-aot: an id the --only list names that is no
#    program of the run's plan (CORPUS/list.tsv) fails by name (the plan's awk dropped it unsaid)
#  - arbace.cpp.check/run-judge's controls: a :run control whose subject is in the run's list and was not built or not run is
#    :dead, a failure (it was left)
#  - arbace.cpp.check/inputs-lost (cpp-inputs-held-1224): a program or a runtime unit the inputs record has as our generator's own IR and the
#    run made of the pack's fails by name (it passed on the pack's IR unsaid)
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
root=$here; . "$here/bin/lib/tools.bash"; . "$here/bin/lib/cppi/lists.bash"; . "$here/bin/lib/core/ask.bash"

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

# ---- whose IR a program ran on, held to the inputs record (cpp-inputs-held-1224)
p=samples/planted.cpp q=samples/other.cpp; d=$t/j/files/$p; mkdir -p "$d" "$t/j/files/$q"
printf '[["%s" {:ir :own, :ci-target :own}] ["%s" {:ir "pack: x", :ci-target :own}]]\n' "$p" "$q" > "$t/inputs.edn"
printf '%s\tc++23\t\tx\n%s\tc++23\t\tx\n' "$p" "$q" > "$t/j/samples/list.tsv"
echo clang > "$t/j/files/$q/route"; echo 0 > "$t/j/files/$q/ir.status"; echo 0 > "$d/ir.status"
rl() { (cd "$here" && CI_SUBSET=1 CPPI_INPUTS_REF=$t/inputs.edn CPPI_ROUTE=${1:-} CPPI_RUN_REF=$t/ref.edn arbace_tool -m arbace.cpp.check run-judge "$t/j" eval samples) > "$t/j.out" 2>&1; }
echo clang > "$d/route"; printf 'call\tcodegen: no operator()\n' > "$d/gen.refused"
rl auto; grep -q "^FAIL $p inputs: recorded as our generator's own IR, now pack: .*our route refused it (call)" "$t/j.out" \
  && ok "run-judge: the pack's IR where the record says ours fails, our refusal's class named" || no "run-judge: inputs: $(tail -3 "$t/j.out")"
grep -q "$q inputs:" "$t/j.out" && no "run-judge: a program recorded on the pack's IR held as ours" || ok "run-judge: a program recorded on the pack's IR is not held"
rl clang; grep -q 'inputs: recorded' "$t/j.out" && no "run-judge: held under CPPI_ROUTE=clang" \
  || { grep -q 'not held to the record: the route asked for is clang' "$t/j.out" && ok "run-judge: under CPPI_ROUTE=clang nothing is held, and it says so" || no "run-judge: clang: $(tail -3 "$t/j.out")"; }
echo ours > "$d/route"; rm "$d/gen.refused"
rl auto; grep -q 'inputs: recorded' "$t/j.out" && no "run-judge: our own IR told as lost" || ok "run-judge: our own IR where the record says so is no loss"
# the same of the runtime's units, by runtime-judge
mkdir -p "$t/r/units/u/a.cc"; printf 'u/a.cc\ta.cc\tc++20\t\n' > "$t/r/units.tsv"; u=$t/r/units/u/a.cc
echo 0 > "$u/ir.status"; echo ok > "$u/rt.status"; echo same > "$u/object"; echo 0 > "$u/gcc.status"; echo '[["u/a.cc" {:ir :own}]]' > "$t/inputs.edn"
ru() { (cd "$here" && CPPI_INPUTS_REF=$t/inputs.edn arbace_tool -m arbace.cpp.check runtime-judge "$t/r") > "$t/r.out" 2>&1; }
echo ours > "$u/route"; ru && ok "runtime-judge: a unit of our own IR passes" || no "runtime-judge: ours: $(tail -3 "$t/r.out")"
echo clang > "$u/route"; mkdir "$u/ours"; printf 'pp\tno header\n' > "$u/ours/gen.refused"
ru && no "runtime-judge: a unit of the pack's IR recorded as ours passed" \
  || { grep -q "failing: u/a.cc inputs: recorded as our generator's own IR, now the pack's; our route refused it: pp" "$t/r.out" && ok "runtime-judge: a unit of the pack's IR recorded as ours fails by name" \
         || no "runtime-judge: $(tail -3 "$t/r.out")"; }

# a loss is said by the commands that record it: runtime-inputs --record and inputs, in a planted directory
mkdir -p "$t/c/test/cpp/runtime"; echo '[["u/a.cc" {:ir :own}]]' > "$t/c/test/cpp/runtime/inputs-linux-amd64.edn"
(cd "$t/c" && arbace_tool -m arbace.cpp.check runtime-inputs "$t/r" auto --record) > "$t/r.out" 2>&1
grep -q "recorded anew as lost: u/a.cc inputs: recorded as our generator's own IR, now pack" "$t/r.out" && ok "runtime-inputs --record: a loss is said" || no "runtime-inputs --record: $(tail -3 "$t/r.out")"
printf '[["%s" {:ir :own, :ci-target :own}]]\n' "$p" > "$t/c/test/cpp/eval-inputs-linux-amd64.edn"; echo clang > "$d/route"
(cd "$t/c" && arbace_tool -m arbace.cpp.check inputs "$t/j" eval samples) > "$t/r.out" 2>&1
grep -q "recorded anew as lost: $p inputs: recorded as our generator's own IR, now pack" "$t/r.out" && ok "inputs: a loss is said" || no "inputs: $(tail -3 "$t/r.out")"

# ---- runtime-ci stops where runtime_build fails (cpp-inputs-held-1224's review): bin/cppi's own text of both over stubs, FAIL the step that
# ends with 1; before, `( runtime_build "$out" ) || exit 1` went on after its judge, wrote the key and ended with 0
b=$t/b; mkdir -p "$b/bin" "$b/test/cpp/runtime"; : > "$b/test/cpp/runtime/ir.sha256"
{ cat <<'S'
#!/bin/bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
arbace_tool() { [[ " $* " != *" ${FAIL:-none} "* ]]; }
cpr_gcc() { false; }; runtime_key() { echo k; }; disk_ok() { :; }; rt_route() { echo clang; }; rt_closure() { : > "$2"; }; rt_closure_lines() { :; }
rt_two() { [ "${FAIL:-}" != rt_two ]; }; export -f rt_two; export FAIL
runtime_ir() { mkdir -p "$rt/units/u/a.cc"; printf 'u/a.cc\ta.cc\tc++20\t\n' > "$rt/units.tsv"; }
runtime_key_check() { return 1; }; c_sysroot() { echo "went on"; exit 0; }
S
  sed -n '/^runtime_build() {/,/^}/p; /^runtime_ci() {/,/^}/p' "$here/bin/cppi"
  printf '%s\n' 'v=$1; shift; case $v in runtime-build) runtime_build "$@" ;; runtime-ci) runtime_ci "$@" ;; held) runtime_ci "$@" || exit 1 ;; esac'
} > "$b/bin/cppi"; chmod +x "$b/bin/cppi"
rb() { rm -rf "$b/out"; FAIL=$2 "$b/bin/cppi" "$1" "$b/out" > "$t/b.out" 2>&1; }
rb runtime-ci none && grep -q 'went on' "$t/b.out" && [ -s "$b/out/key.records" ] && ok "runtime-ci: a build that passes writes its key and goes on" || no "runtime-ci: passing: $(tail -3 "$t/b.out")"
for v in runtime-ci held; do for f in runtime-judge lower-list lower-rt rt_two; do
  if rb $v $f; then no "runtime-ci ($v): $f failed and it ended with 0"
  elif [ -e "$b/out/key.records" ]; then no "runtime-ci ($v): $f failed and the key was written"
  else ok "runtime-ci ($v): $f failing ends it, no key written"; fi
done; done

# ---- runtime-build --update (small-cures-1222): a unit with no oracle IR leaves the committed record
printf 'u/a.cc\ta.cc\tc++20\t\nu/b.cc\tb.cc\tc++20\t\n' > "$t/units.tsv"
printf '00ff  u/a.cc\n11ee  u/b.cc\n' > "$t/ir"
cppi_update_whole "$t/units.tsv" "$t/ir" 2> "$t/e" && ok "cppi_update_whole: a record of every unit passes" || no "cppi_update_whole: $(cat "$t/e")"
printf '00ff  u/a.cc\n' > "$t/ir"
cppi_update_whole "$t/units.tsv" "$t/ir" 2> "$t/e" && no "cppi_update_whole: a short record passed" \
  || { grep -q 'for 1 unit(s).*: u/b.cc $' "$t/e" && ok "cppi_update_whole: a short record is refused, the unit named" || no "cppi_update_whole: $(cat "$t/e")"; }
: > "$t/units.tsv"
cppi_update_whole "$t/units.tsv" "$t/ir" 2> "$t/e" && no "cppi_update_whole: no units passed" || ok "cppi_update_whole: no units is refused"
out_has 'cppi_update_whole "$rt/units.tsv" "$rt/ir.sha256" || exit 1' -- grep -B1 'cp "$rt/ir.sha256" "$root/test/cpp/runtime/ir.sha256"' "$here/bin/cppi" \
  && ok "bin/cppi holds --update to every unit, before the copy" || no "bin/cppi: no cppi_update_whole before the copy"

echo "fail-open-cppi-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
