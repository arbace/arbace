#!/bin/bash
# needs: exe
# Every *-test.bash of test/ has a step that runs it (gate-steps-1223; the coordinator, 2026-12-23): one outside test/gate/ (bin/gate-tests
# runs those) is named by a step's command in the gate's table, or has a row in test/gate/elsewhere.txt saying what runs it. The rows
# `here` and `untraced` are run by this test, one after another.
#   1. the list: a test with neither, a row of a file that is not there, a row of one a step names already, two rows of one, and a
#      `by SCRIPT` whose script does not name the test outside its comments, a `hand` with no reason, each fail; the controls: each fault in a made-up tree
#   2. the runs: each `here` and `untraced` test's status 0, one copy of a row at a time in the checkout (the lock ROW.lock of .tmp/elsewhere-test/):
#      three of them have one fixed directory under .tmp/, and the gate's tests run nested beside themselves (gate-reads-test,
#      gate-tests-test); the control: two copies at once of a made-up test with a fixed directory, with the lock and without
# Usage: test/gate/elsewhere-test.bash [list]      (list: 1 alone)
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/core/ask.bash" # out_lacks, sift
w=$(mktemp -d "$TMPDIR/elsewhere-test.XXXXXX"); trap 'rm -rf "$w"' EXIT
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
# faults ROOT: the list's faults against the tree ROOT, a line each
faults() (
  cd "$1" || exit 1
  rows=$(grep -vE '^(;|$)' test/gate/elsewhere.txt)
  cmds=$(cat test/gate/steps.edn test/gate/crops/*.edn | sed 's/^ *;.*//' | grep -oE ':(audit-)?cmd "([^"\\]|\\.)*"')
  awk '{ if (n[$1]++) print $1 ": two rows" } NF < 2 || ($2 != "here" && $2 != "untraced" && !($2 == "by" && NF == 3) && !($2 == "hand" && NF > 5)) { print $1 ": a row that says neither here, untraced, by SCRIPT nor hand WHY" }' <<< "$rows"
  find test -name '*-test.bash' -type f ! -path 'test/gate/*' | LC_ALL=C sort | while read -r f; do
    row=$(awk -v f="$f" '$1 == f { print $2; exit }' <<< "$rows")
    case $cmds in
      *"$f"*) [ -z "$row" ] || echo "$f: a step's command names it, and it has a row" ;;
      *) [ -n "$row" ] || echo "$f: no step runs it (a step's command, or a row of test/gate/elsewhere.txt)" ;;   # MUTANT:unlisted
    esac
  done
  while read -r f how by; do
    [ -f "$f" ] || echo "$f: a row, and no such file"
    [ "$how" != by ] || { [ -f "$by" ] && [ -n "$(grep -v '^ *#' "$by" | grep -F -- "${f##*/}")" ]; } || echo "$f: $by does not run it"
  done <<< "$rows"
)
got=$(faults "$root")
[ -z "$got" ] && ok "every test outside test/gate/ has what runs it ($(grep -cvE '^(;|$)' "$root/test/gate/elsewhere.txt") rows)" || { bad "the list and the tree:"; sed 's/^/     /' <<< "$got"; }
t=$w/tree; mkdir -p "$t"/test/gate/crops "$t"/test/{a,b} "$t/bin"
for f in a/named a/listed a/inner a/orphan b/both b/commented b/hand; do : > "$t/test/$f-test.bash"; done; : > "$t/test/gate/own-test.bash"
printf '[{:name s :cmd "env X=1 test/a/named-test.bash && test/b/both-test.bash"\n  ;; :cmd "test/b/commented-test.bash"\n  :inputs ["test/a/orphan-test.bash"]}]\n' > "$t/test/gate/steps.edn"; echo '[]' > "$t/test/gate/crops/x.edn"
printf '# test/b/commented-test.bash\n"$root/test/a/inner-test.bash"\n' > "$t/bin/run"
printf ';; rows\ntest/a/listed-test.bash here\ntest/a/inner-test.bash by bin/run\ntest/b/both-test.bash here\ntest/b/commented-test.bash by bin/run\ntest/a/gone-test.bash here\ntest/a/listed-test.bash here\ntest/b/hand-test.bash hand\n' > "$t/test/gate/elsewhere.txt"
want="test/a/gone-test.bash: a row, and no such file
test/a/listed-test.bash: two rows
test/a/orphan-test.bash: no step runs it (a step's command, or a row of test/gate/elsewhere.txt)
test/b/both-test.bash: a step's command names it, and it has a row
test/b/commented-test.bash: bin/run does not run it
test/b/hand-test.bash: a row that says neither here, untraced, by SCRIPT nor hand WHY"
got=$(faults "$t" | LC_ALL=C sort)
[ "$got" = "$want" ] && ok "controls: a test nothing runs, one named in a comment, a row too many, two rows, a row of no file, one by hand with no reason, each said" || bad "the made-up tree's faults: $got"
# run_row ROOT ROW LOG TMP: ROOT's test ROW, its output in LOG; the status its own. The lock is a leaf: whoever holds one waits for the row
# alone, and no row runs this test or bin/gate-tests (held below), so no two can wait for each other. The row does not inherit it (9>&-)
run_row() (
  mkdir -p "$1/.tmp/elsewhere-test" "$4" && exec 9>> "$1/.tmp/elsewhere-test/${2//\//,}.lock" && touch "$1/.tmp/elsewhere-test" && flock 9 || { echo "no lock for $2" > "$3"; exit 2; }   # MUTANT:lock
  # (the gate gives its steps JDK, the platform's jdk26u: beside the tree a test makes up, Java's judges refuse two)
  env -u JDK -u JDK_SRC TMPDIR="$4" bash "$1/$2" > "$3" 2>&1 9>&-
)
mkdir -p "$t/test/fx"; printf '%s\n' 'w=$(cd "$(dirname "$0")/../.." && pwd)/.tmp/fx' 'mkdir "$w" || exit 1; sleep 1; rmdir "$w"' > "$t/test/fx/two-test.bash"; mkdir -p "$t/.tmp"
two() { "$1" "$t" test/fx/two-test.bash "$w/l1" "$w/t1" & local p=$! b; "$1" "$t" test/fx/two-test.bash "$w/l2" "$w/t2"; b=$?; wait "$p"; echo "$? $b"; rm -rf "$t/.tmp/fx"; }
[ "$(two run_row)" = "0 0" ] && ok "two copies at once of a row with a fixed directory: one after the other" || bad "two copies at once: $(cat "$w/l1" "$w/l2")"
eval "$(declare -f run_row | sed 's/^run_row/unlocked/; s/flock 9/true/')"
[ "$(two unlocked)" != "0 0" ] && ok "control: without the lock they meet" || bad "control: without the lock two copies passed, so the case shows nothing"
got=$(while read -r f how _; do case $how in here|untraced) out_lacks -E 'elsewhere-test|gate-tests' -- sift -vE '^ *#' "$root/$f" || echo "$f" ;; esac; done < <(grep -vE '^(;|$)' "$root/test/gate/elsewhere.txt"))
[ -z "$got" ] && ok "no row runs this test or bin/gate-tests: a lock's holder waits for no other" || bad "a row that could wait for a lock held above it: $got"
if [ "${1:-}" != list ]; then
  # traced (the audit's strace, or gate-reads-test's), an `untraced` one is not run, and said; under a tracer that is neither that is a fault
  tracer=$(sed -n 's/^TracerPid:[[:space:]]*//p' /proc/self/status)
  while read -r f how _; do
    case $how in
      here) ;;
      untraced) if [ "${tracer:-0}" != 0 ]; then
          if [ "${GATE_AUDITED:-}" = 1 ] || [ -n "${GATE_TESTS_IN_NESTED:-}" ]; then echo "not judged: elsewhere-traced: $f"; else bad "$f: not run, traced by $tracer, and no audit holds this run"; fi
          continue
        fi ;;
      *) continue ;;
    esac
    t0=$SECONDS; run_row "$root" "$f" "$w/log" "$w/tmp"; st=$?
    if [ $st = 0 ]; then ok "$f ($((SECONDS - t0)) s)"; grep -a '^not judged: ' "$w/log"; else bad "$f: status $st"; tail -20 "$w/log"; fi
  done < <(grep -vE '^(;|$)' "$root/test/gate/elsewhere.txt")
fi
[ $fail = 0 ] && echo "elsewhere-test: passed"
exit $fail
