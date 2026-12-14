#!/bin/bash
# bin/jvmi three-ways' negative control on fabricated rows (window2-1210, 2026-12-11): the control rests on the routes' outputs
# (a subject's run judged as a reference whose stdout differs: test/java/controls.edn's rows cNNNNN, run by bin/jvmi check), not
# on failures. Each case gives test/jvm/three_ways.ae a results file, a forms record (--forms) and a controls file (--controls):
#
#  1. a corpus that passes everywhere, its control run judged differ: the control passes (the old control, each test's result
#     against the next test's, found no disagreement there and failed with "the comparison cannot tell"; printed for information)
#  2. the old control was vacuous: a judge that passes every run (the control row pass), one test failing both ways. The old
#     control found its disagreement in the failing test and passed. The new control fails: the control run agrees with the
#     reference's verdict.
#  3. no control run in the results: the new control fails ("the comparison cannot tell")
#  4. b2j's column: the same control on b2j's control rows against the class files' verdict of the reference (passes, then fails
#     with a b2j judge that passes every run)
#
# No build, no run of a program: the judge alone on stage 0 (ARBACE_HOST_EXE, else the checkout's). Seconds.
#
# Usage: test/jvm/three-ways-control-test.bash
set -u
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
S=$(mktemp -d "$TMPDIR/three-ways-control-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$S"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
tw() { arbace_tool test/jvm/three_ways.ae "$@" --forms "$S/forms.edn" --controls "$S/controls.edn" > "$S/out" 2>&1; }
# expect NAME STATUS TEXT...: three_ways' exit status (0 or 1) and each text in its output
expect() {
  local name=$1 want=$2 st=$3 t; shift 3
  if [ "$st" != "$want" ]; then no "$name: status $st, expected $want"; sed 's/^/     /' "$S/out" | grep -v '^     Reflection'; return; fi
  for t in "$@"; do grep -qF -- "$t" "$S/out" || { no "$name: no \"$t\""; sed 's/^/     /' "$S/out" | grep -v '^     Reflection'; return; }; done
  ok "$name"
}

printf '[["t90001" "a" :pass ""]\n ["t90002" "b" :pass ""]\n ["t90003" "c" :pass ""]]\n' > "$S/forms.edn"
printf '[{:id "c90001" :subject "t90001" :reference "t90002" :levels [:interp]}\n {:id "c90003" :subject "t90003" :inverted true :levels [:interp]}]\n' > "$S/controls.edn"

# 1. everything passes; the control run differs as it must
printf 't90001\tjava\tpass\t\nt90002\tjava\tpass\t\nt90003\tjava\tpass\t\nc90001\tjava\tdiffer\tstdout differs (12 bytes, the reference'"'"'s 9)\nc90003\tjava\tfail\tstatus 0 (expected a failure: the verdict inverted, a control)\n' > "$S/pass.tsv"
tw "$S/pass.tsv"; st=$?
expect "1. a corpus that passes everywhere: the output control bites" 0 $st \
  "the class files' negative control: 1 control runs" "1 disagreeing" "(information) each test's class files' result against the next test's forms', 0 disagreeing" "jvmi three-ways: passed"

# 2. a judge that passes every run (the control row pass), and t90003 failing from its class files and from its forms
printf '[["t90001" "a" :pass ""]\n ["t90002" "b" :pass ""]\n ["t90003" "c" :fail "status 1"]]\n' > "$S/forms.edn"
printf 't90001\tjava\tpass\t\nt90002\tjava\tpass\t\nt90003\tjava\tfail\tstatus 1\nc90001\tjava\tpass\t\n' > "$S/vacuous.tsv"
tw "$S/vacuous.tsv"; st=$?
expect "2. a judge that passes every run: the old control found a disagreement (vacuous), the new one fails" 1 $st \
  "(information) each test's class files' result against the next test's forms', 2 disagreeing" \
  "FAIL the class files' negative control: c90001 (judged as t90002) agrees with the forms' verdict of t90002" "1 failing"

# 3. no control run at all
printf '[["t90001" "a" :pass ""]\n ["t90002" "b" :pass ""]\n ["t90003" "c" :pass ""]]\n' > "$S/forms.edn"
printf 't90001\tjava\tpass\t\nt90002\tjava\tpass\t\nt90003\tjava\tpass\t\n' > "$S/nocontrol.tsv"
tw "$S/nocontrol.tsv"; st=$?
expect "3. no control run: the comparison cannot tell" 1 $st "0 control runs" "(the comparison cannot tell)"

# 4. b2j's column: its control rows against the class files' verdict of the reference
cp "$S/pass.tsv" "$S/b2j.tsv"
tw "$S/pass.tsv" --b2j "$S/b2j.tsv"; st=$?
expect "4a. b2j's output control bites" 0 $st "b2j's negative control: 1 control runs" "jvmi three-ways: passed"
sed 's/^c90001\tjava\tdiffer\t.*/c90001\tjava\tpass\t/' "$S/pass.tsv" > "$S/b2j-vacuous.tsv"
tw "$S/pass.tsv" --b2j "$S/b2j-vacuous.tsv"; st=$?
expect "4b. a b2j judge that passes every run: b2j's control fails" 1 $st \
  "FAIL b2j's negative control: c90001 (judged as t90002) agrees with the class files' verdict of t90002"

echo "three-ways-control-test: $n cases, $bad failing"
[ "$bad" = 0 ]
