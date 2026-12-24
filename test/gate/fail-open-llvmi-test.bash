#!/bin/bash
# llvmi's check can fail (fail-open-1222, main's rule: every step of the final proof must be able to fail), its cures each with a
# planted control on stubs, never the corpora:
#  - bin/llvmi's only_whole: an id of the --only (--essential) list in no corpus of the run fails by name (only_filter dropped it
#    unsaid), and so does a run of no module
#  - arbace.llvm.check judge: no module judged fails; a negative control whose subject is in the run's list but has no run fails
#    (it was skipped, so a run that built nothing held every control); one a subset leaves out is counted, not failed; in a whole
#    run every control's subject must be in it
# Seconds, no build, no gate run. Steps: llvm-essential (bin/llvmi check --essential), llvmi-check, llvmi-aot.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-llvmi-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-llvmi-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
root=$here; . "$here/bin/lib/tools.bash"
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }

# ---- only_whole
eval "$(fn only_whole "$here/bin/llvmi")"
w=$t/w; mkdir -p "$w"
printf 'a\t/x/a.ll\tS\nb\t/x/b.ll\tS\n' > "$w/modules.tsv"
printf '# a list\na\nb\n' > "$t/list"
only_whole "$w" "$t/list" 2> "$t/e" && ok "only_whole: every listed id in the run passes" || no "only_whole: a whole list failed: $(cat "$t/e")"
printf 'a\nb\ngone\n' > "$t/list"
only_whole "$w" "$t/list" 2> "$t/e" && no "only_whole: a listed id in no corpus passed" \
  || { grep -q ' gone$' "$t/e" && ok "only_whole: a listed id in no corpus fails by name" || no "only_whole: not named: $(cat "$t/e")"; }
: > "$w/modules.tsv"
only_whole "$w" "" 2> "$t/e" && no "only_whole: a run of no module passed" || ok "only_whole: a run of no module fails"
grep -q 'only_filter "$work" "$only"; only_whole "$work" "$only" || exit 1' "$here/bin/llvmi" \
  && ok "bin/llvmi check calls only_whole after only_filter, and fails on it" || no "bin/llvmi check does not call only_whole"

# ---- arbace.llvm.check judge on a made-up work directory: the subject c1 against the reference r1, a recorded lli run
# (run in a planted directory: the judge's files, which it names relative to its own, empty: the cases hold none of the recorded modules)
mkdir -p "$t/at/test/llvm"; echo '[]' > "$t/at/test/llvm/divergences-eval.edn"
judge() { (cd "$t/at" && arbace_tool -m arbace.llvm.check judge "$1" eval "$t/ref.edn" "$t/rec.edn" "$t/controls.edn") > "$t/j.out" 2>&1; }
printf '[{:id "r1" :ir "S" :status 0 :stdout "x"}]\n' > "$t/ref.edn"; echo '[]' > "$t/rec.edn"
printf '[{:subject "c1" :reference "r1"}]\n' > "$t/controls.edn"
w=$t/j1; mkdir -p "$w/c"; : > "$w/modules.tsv"
judge "$w" && no "judge: no module judged passed" \
  || { grep -q '^FAIL no module judged' "$t/j.out" && ok "judge: no module judged fails" || no "judge: $(tail -3 "$t/j.out")"; }
w=$t/j2; mkdir -p "$w/c"; printf 'c1\t/x/c1.ll\tS\n' > "$w/modules.tsv"   # c1 listed, nothing lowered, built or run
judge "$w"; grep -q '^FAIL the negative control did not run: c1 against r1: the subject has no run' "$t/j.out" \
  && ok "judge: a control whose subject is listed but has no run fails" || no "judge: a dead control not failed: $(grep -i control "$t/j.out")"
w=$t/j3; mkdir -p "$w/c"; printf 'o1\t/x/o1.ll\tS\n' > "$w/modules.tsv"; echo "list eval" > "$w/subset"   # a subset without c1
judge "$w"; { ! grep -q 'did not run' "$t/j.out" && grep -q '1 not in this run.s list' "$t/j.out"; } \
  && ok "judge: a control a subset leaves out is counted, not failed" || no "judge: subset: $(grep -i control "$t/j.out")"
rm -f "$w/subset"   # the same run, whole: c1 must be in it
judge "$w"; grep -q '^FAIL the negative control did not run: c1 against r1: the subject is in no corpus of the run' "$t/j.out" \
  && ok "judge: in a whole run, a control's subject in no corpus fails" || no "judge: whole: $(grep -i control "$t/j.out")"

echo "fail-open-llvmi-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
