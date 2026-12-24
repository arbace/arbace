#!/bin/bash
# wai's essential checks can fail (fail-open-1222, main's rule: every step of the final proof must be able to fail), each cure with a
# planted control on stubs, never the testsuite or Go's tree. The step: wasm-essential (`bin/wai essential`, `bin/wai go
# --essential`, `bin/wai aot-essential`).
#  - bin/wai check --only judges the list's scripts as the plan (REPR_WASM_ONLY_SCRIPTS, queue 871's): a listed script with no row
#    fails ("no line"), a recorded row of a listed script the run lacks fails ("recorded, not run"); until now the record was cut
#    to the scripts the run's own rows named, so both passed
#  - bin/wai go --list/--essential the same by ids (REPR_WASM_ONLY_IDS)
#  - test/wasm/judge.ae: a run of no row fails
#  - a control whose subject (go) or other script (check) the run planned but did not run fails; one the list leaves out is left
# Seconds, no build, no gate run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-wai-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-wai-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
root=$here; . "$here/bin/lib/tools.bash"
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }

eval "$(fn judge "$here/bin/wai")"
echo '[]' > "$t/classes.edn"
printf '["testsuite/a.wast#1" :pass ""]\n["testsuite/a.wast#2" :pass ""]\n["testsuite/b.wast#1" :pass ""]\n["testsuite/c.wast#1" :pass ""]\n' > "$t/rec.edn"
printf 'a.wast\nb.wast\n' > "$t/list"
j() { (cd "$here" && "$@") > "$t/j.out" 2>&1; }
# the run as recorded: passes
printf '["testsuite/a.wast#1" :pass ""]\n["testsuite/a.wast#2" :pass ""]\n["testsuite/b.wast#1" :pass ""]\n' > "$t/rows.edn"
REPR_WASM_ONLY_SCRIPTS=$t/list j judge "$t/rec.edn" "$t/rows.edn" "$t/classes.edn" "" "testsuite" eval \
  && ok "check --only: the listed scripts' rows as recorded pass" || no "check --only: a whole run failed: $(tail -3 "$t/j.out")"
# b.wast wrote no row
printf '["testsuite/a.wast#1" :pass ""]\n["testsuite/a.wast#2" :pass ""]\n' > "$t/rows.edn"
REPR_WASM_ONLY_SCRIPTS=$t/list j judge "$t/rec.edn" "$t/rows.edn" "$t/classes.edn" "" "testsuite" eval
grep -q 'FAIL: no line: testsuite/b.wast' "$t/j.out" && grep -q 'FAIL: recorded, not run: testsuite/b.wast#1' "$t/j.out" \
  && ok "check --only: a listed script with no row fails by name" || no "check --only: a silent script passed: $(tail -3 "$t/j.out")"
# a.wast lost one of its rows
printf '["testsuite/a.wast#1" :pass ""]\n["testsuite/b.wast#1" :pass ""]\n' > "$t/rows.edn"
REPR_WASM_ONLY_SCRIPTS=$t/list j judge "$t/rec.edn" "$t/rows.edn" "$t/classes.edn" "" "testsuite" eval
grep -q 'FAIL: recorded, not run: testsuite/a.wast#2' "$t/j.out" && ok "check --only: a recorded row of a listed script not run fails" \
  || no "check --only: a lost row passed: $(tail -3 "$t/j.out")"
# no row at all
: > "$t/rows.edn"
j judge "$t/rec.edn" "$t/rows.edn" "$t/classes.edn" "" "testsuite" eval
grep -q 'FAIL: no row: the run judged nothing' "$t/j.out" && ok "judge: a run of no row fails" || no "judge: an empty run: $(tail -3 "$t/j.out")"
# go --list: ids as the plan
printf '["go/x.go" :pass ""]\n["go/y.go" :pass ""]\n' > "$t/grec.edn"; printf 'go/x.go\ngo/y.go\n' > "$t/ids"
printf '["go/x.go" :pass ""]\n' > "$t/grows.edn"
REPR_WASM_ONLY_IDS=$t/ids j judge "$t/grec.edn" "$t/grows.edn" "$t/classes.edn" "" "" go
grep -q 'FAIL: recorded, not run: go/y.go' "$t/j.out" && ok "go --list: a listed program with no row fails by name" || no "go --list: $(tail -3 "$t/j.out")"
grep -q 'REPR_WASM_ONLY_SCRIPTS=$only judge "$res" "$work/rows.edn" "$cls" "" "$ids" "$kind"' "$here/bin/wai" \
  && grep -q 'REPR_WASM_ONLY_IDS=$gorun_work/ids judge "$src"' "$here/bin/lib/wai/go-run.bash" \
  && ok "bin/wai check --only and go --list judge their lists as the plan" || no "bin/wai: the lists are not the plan"

# gorun_controls_run: a planned subject with no run fails; one outside the plan is left
eval "$(fn gorun_controls_run "$here/bin/lib/wai/go-run.bash")"
gorun_work=$t/gw; mkdir -p "$gorun_work/run"; gorun_controls=$t/gctl
printf '_control/p-vs-q p.go vs q.go\n_control/r-vs-q r.go vs q.go\n' > "$gorun_controls"
printf 'go/p.go\ngo/q.go\n' > "$gorun_work/ids"   # p planned, never run; r not planned
gorun_controls_run > "$t/c.out" 2>&1 && no "go controls: a planned subject that did not run passed" \
  || { grep -q 'FAIL: control _control/p-vs-q: its subject go/p.go was planned and not run' "$t/c.out" && grep -q 'control _control/r-vs-q: left' "$t/c.out" \
         && ok "go controls: a planned subject with no run fails, one outside the plan is left" || no "go controls: $(cat "$t/c.out")"; }
awk '/its other script \$op was not planned/ { f = 1 } END { exit !f }' "$here/bin/wai" \
  && ok "check's controls: a listed other script not planned fails" || no "check's controls: an unplanned other script is left"

echo "fail-open-wai-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
