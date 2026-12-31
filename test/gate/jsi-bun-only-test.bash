#!/bin/bash
# gate-tests: light
# bin/jsi bun check --only LIST and its negative controls (small-tools-1230): a control compares its subject's own run, so with the subject
# left out of the list a _check/ was BROKEN and failed the run, and a _control/ was "held" though nothing had been compared. Both are left
# now, by name, and counted apart; in a whole run a subject that was not run is still BROKEN, and a control that does not hold is BROKEN
# in both. The two judges (arbace.js.buncheck, buncheck-aot) on one planted run of two files (stage 0, seconds).
# Usage: test/gate/jsi-bun-only-test.bash
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "jsi-bun-only-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/jsi-bun-only-test.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
fail=0
ok() { echo "ok   $*"; }
no() { fail=1; echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"
mkdir -p "$t/tree/test" "$t/w"
echo '{"dependencies": {}, "devDependencies": {}, "optionalDependencies": {}}' > "$t/tree/test/package.json"
ran() {  # DIR FILE RESULT: a run's report of one test
  mkdir -p "$t/w/$1"; echo 0 > "$t/w/$1/status"; : > "$t/w/$1/err"
  printf '1\t0\t5\t\n' > "$t/w/$1/counts" # (the AOT judge's: a process that ran nothing known at build on the machine)
  printf 'test/%s > (load)\tpass\t\ntest/%s > one\t%s\t\n' "$2" "$2" "$3" > "$t/w/$1/report"
}
ran runs/a.js a.js pass; ran runs/b.js b.js pass; ran ctl/a-self a.js pass; ran ctl/a-other a.js skip; ran ctl/z z.js pass
printf 'a.js\trun\nb.js\trun\n' > "$t/w/files.tsv"; : > "$t/w/expectations.tsv"
printf '[["a.js > (load)" :pass ""]\n ["a.js > one" :pass ""]\n ["b.js > (load)" :pass ""]\n ["b.js > one" :pass ""]]\n' > "$t/record.edn"; echo '[]' > "$t/classes.edn"
judge() {  # NS ONLY: the judge's lines into o, its status into st
  local a=("$t/w" "$t/tree" "$t/record.edn" "$t/classes.edn")
  [ "$1" = arbace.js.buncheck-aot ] && a+=("$t/record.edn" "$t/classes.edn")
  printf "(require '%s)\n(apply (resolve '%s) arbace.core/*command-line-args*)\n" "$1" "$1/$([ "$1" = arbace.js.buncheck ] && echo bun || echo judge)" > "$t/run.ae"
  (cd "$here" && arbace_tool -s arbace.js.buncheck -s arbace.js.buncheck-aot "$t/run.ae" "${a[@]}" check ${2:+only}) > "$t/o" 2>&1; st=$?
}
line() { grep -q "control $1 $2: " "$t/o" && ok "$who: $2 $1" || no "$who: $2 not $1: $(grep "control .* $2: " "$t/o" || grep -i -m2 'error\|exception' "$t/o")"; }
d=$t/w/ctl
for ns in arbace.js.buncheck arbace.js.buncheck-aot; do
  # the controls whose files ran, and those of z.js, which did not
  { printf '_check/self\ta.js\tself\t%s\n_control/other\ta.js\treplace\t%s\n_control/report\ta.js\tother-report\t%s\n' "$d/a-self" "$d/a-other" "$t/w/runs/z.js"
    printf '_check/z\tz.js\tself\t%s\n_control/z\tz.js\treplace\t%s\n' "$d/z" "$d/z"; } > "$t/w/controls.tsv"
  who="${ns#arbace.js.}, --only"; judge $ns only
  line held _check/self; line held _control/other; line left _control/report; line left _check/z; line left _control/z
  grep -q ':controls 5, :controls-held 2, :controls-left 3' "$t/o" && ok "$who: 2 held and 3 left are counted apart" || no "$who: the counts: $(grep -o ':controls .*' "$t/o")"
  [ $st = 0 ] && ok "$who: the run passes" || no "$who: status $st: $(tail -2 "$t/o")"
  who="${ns#arbace.js.}, a whole run"; judge $ns ""
  line held _check/self; line BROKEN _check/z; line BROKEN _control/z; line BROKEN _control/report
  [ $st = 1 ] && ok "$who: the run fails" || no "$who: status $st"
  # a control whose files ran and that does not hold, and a line the driver wrote BROKEN
  printf '_control/same\ta.js\treplace\t%s\n_control/none\t-\t-\tBROKEN: no list\n' "$d/a-self" > "$t/w/controls.tsv"
  who="${ns#arbace.js.}, --only"; judge $ns only
  line BROKEN _control/same; line BROKEN _control/none
  [ $st = 1 ] && ok "$who: a broken control fails the run" || no "$who: status $st"
done
[ $fail = 0 ] && echo "jsi-bun-only-test: ok" || echo "jsi-bun-only-test: FAILED"
exit $fail
