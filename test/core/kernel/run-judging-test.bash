#!/bin/bash
# CR11's run judging (queue 743, the review of 2026-12-18): the harnesses' shell judges fed tables made here, each case one way a
# run that was the interpreter's alone, or a run that stopped, came out "equal" or passed before. Seconds, no executable run: the
# functions of bin/lib/core/{python,haskell,ocaml,go}-run sourced and called on a scratch work directory under .tmp/.
#   py-logs      python-run's py_logs: a log whose own IR text had no unit (the unit withheld: nounit), was never attached
#                (aotAttach's count mismatch: no "mod" line), had every code object refused (nocore), or ran (ok), pyi's own
#                count of the code objects left to its loop summed from the "stats" lines
#   lib-test     python-run's py_report --lib-test: a test the loop reported and the evaluator's run did not (its module not
#                timed out on both sides) is lost and fails the run; a module whose two runs exit differently fails it; the
#                equal tests of a module whose own code objects were not on the evaluator are refused
#   hs-cover     haskell-run's hs_shapes and hs_cover: a closure entered and registered but named by no log line is logged as
#                refused for its shape (hsi's aotInstall, hs.AOTRefused only); a run with hscore aot failing (noaot), no
#                index (nounits) or every closure refused for its shape (aot-shape) is not the evaluator's
#   hs-summary   haskell-run's hs_summary counts the refusals by their class (the fourth word), not the closure's name
#   records      ocaml-run's and go-run's record checks: a program the record holds equal that is now refused or timeout fails
# RUN_JUDGING_LIB names another directory to source the four files from (the queue's demonstration: the files as before 743,
# where every case must fail). Usage: test/core/kernel/run-judging-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../../.." && pwd)
[ -n "$here" ] && [ -f "$here/VERSION" ] || { echo "run-judging-test: no checkout found from $0" >&2; exit 2; }
T=$here/.tmp/run-judging-test
case $T in "$here"/.tmp/?*) ;; *) echo "run-judging-test: the scratch tree $T is not under $here/.tmp" >&2; exit 2 ;; esac
rm -rf "$T"; mkdir -p "$T"
lib=${RUN_JUDGING_LIB:-$here/bin/lib/core}
root=$here; work=$T; main=$here
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
# load FILE: one harness's functions (each sourced in the test's own shell; their top-level lines only set variables)
load() { . "$lib/$1" || { bad "$1: not sourced from $lib"; return 1; }; }

# py-logs
case_py_logs() {
  local d=$T/py-logs got
  mkdir -p "$d"
  printf 'nounit aaaa control withheld\nstats native 0 loop 23\n' > "$d/withheld.log"
  printf 'nounit bbbb attach the unit has 22 code objects\nstats native 0 loop 23\n' > "$d/count.log"
  printf 'mod aaaa /p/s.py\npyi <module> stack the operand %%1 is on no slot\npyi f stack the operand %%2 is on no slot\nstats native 2 loop 40\n' > "$d/nocore.log"
  printf 'mod aaaa /p/s.py\ncore <module> aaaa\ncore f aaaa\npyi g handler-stack why\nstats native 3 loop 40\nstats native 1 loop 2\n' > "$d/ok.log"
  printf 'mod cccc /lib/test/test_x.py\ncore <module> cccc\nmod dddd /lib/libtest_run.py\ncore <module> dddd\n' > "$d/lt.log"
  got=$(py_logs "$d" withheld aaaa); [ "$(cut -f6 <<< "$got")" = nounit:control ] && [ "$(cut -f5 <<< "$got")" = 23 ] \
    && ok "py-logs: the unit withheld is nounit:control, 23 code objects on pyi's loop" || bad "py-logs: withheld gave '$got'"
  got=$(py_logs "$d" count aaaa); [ "$(cut -f6 <<< "$got")" = noattach ] \
    && ok "py-logs: a text never attached (no mod line) is noattach" || bad "py-logs: count gave '$got'"
  got=$(py_logs "$d" nocore aaaa); [ "$(cut -f6 <<< "$got")" = nocore ] && [ "$(cut -f2 <<< "$got")" = 2 ] \
    && ok "py-logs: every own code object refused is nocore" || bad "py-logs: nocore gave '$got'"
  got=$(py_logs "$d" ok aaaa); [ "$(cut -f6 <<< "$got")" = ok ] && [ "$(cut -f4 <<< "$got")" = 2 ] && [ "$(cut -f5 <<< "$got")" = 42 ] \
    && ok "py-logs: the own text on the evaluator is ok, its 2 code objects, the loop's 42 summed" || bad "py-logs: ok gave '$got'"
  got=$(py_logs "$d" lt dddd test_x); [ "$(cut -f6 <<< "$got")" = ok ] && [ "$(cut -f4 <<< "$got")" = 1 ] \
    && ok "py-logs: --lib-test's own text is the test module's, by its mod line" || bad "py-logs: lib-test gave '$got'"
  printf 'mod eeee /lib/test/test_cf/test_pool.py\ncore <module> eeee\n' > "$d/ltd.log"
  got=$(py_logs "$d" ltd dddd test.test_cf.test_pool); [ "$(cut -f6 <<< "$got")" = ok ] \
    && ok "py-logs: a dotted module id (test.test_cf.test_pool) found by its file, test_cf/test_pool.py" || bad "py-logs: dotted gave '$got'"
}

# lib-test: W/runs.tsv (ID CORE-RC CORE-SHA CORE-ERR LOOP-RC LOOP-SHA LOOP-ERR CORE-MS LOOP-MS CORE-N PYI-N REFUSALS OWN-N LOOP-N
# OWN-STATE) and W/lt.tsv (MODULE/TEST ROW CORE LOOP RECORDED)
case_lib_test() {
  local w=$T/lib-test out rc
  mkdir -p "$w"
  printf '%s\t0\ts\te\t0\ts\te\t10\t10\t5\t0\t\t5\t0\tok\n' test_a > "$w/runs.tsv"
  printf '%s\ttimeout\ts\te\ttimeout\ts\te\t10\t10\t5\t0\t\t5\t0\tok\n' test_b >> "$w/runs.tsv"
  printf '%s\t0\ts\te\t0\ts\te\t10\t10\t5\t0\t\t0\t9\tnoattach\n' test_c >> "$w/runs.tsv"
  printf 'test_a/t1\tequal\tok\tok\tpass\ntest_a/t2\tmissing\t-\tok\tpass\ntest_b/t1\tmissing\tok\t-\tpass\ntest_c/t1\tequal\tok\tok\tpass\n' > "$w/lt.tsv"
  out=$(py_report "$w" lib-test 2>&1); rc=$?
  { [ $rc = 1 ] && grep -q '^test_a/t2	lost	' "$w/lt.tsv"; } \
    && ok "lib-test: a test only the loop reported, its module not timed out on both sides, lost and the run failed" \
    || bad "lib-test: rc $rc, test_a/t2 $(grep '^test_a/t2' "$w/lt.tsv" | cut -f2): $(head -1 <<< "$out")"
  grep -q '^test_b/t1	missing	' "$w/lt.tsv" && ok "lib-test: a module timed out on both sides: missing, counted apart" \
    || bad "lib-test: test_b/t1 $(grep '^test_b/t1' "$w/lt.tsv" | cut -f2)"
  grep -q '^test_c/t1	refused	' "$w/lt.tsv" && ok "lib-test: an equal test of a module never attached: refused" \
    || bad "lib-test: test_c/t1 $(grep '^test_c/t1' "$w/lt.tsv" | cut -f2)"
  printf '%s\t1\ts\te\t0\ts\te\t10\t10\t5\t0\t\t5\t0\tok\n' test_d > "$w/runs.tsv"
  printf 'test_d/t1\tequal\tok\tok\tpass\n' > "$w/lt.tsv"
  out=$(py_report "$w" lib-test 2>&1); rc=$?
  [ $rc = 1 ] && ok "lib-test: a module whose runs exit 1 and 0, its tests equal, fails the run" || bad "lib-test: status 1/0 gave rc $rc"
}

# hs-cover: a work directory as hs_judge leaves it (units.tsv, map.tsv and its index, log/ID, entered/ID)
case_hs_cover() {
  local w=$T/hs-cover x got
  mkdir -p "$w/log" "$w/entered" "$w/idx"
  x=$w/idx/p.tsv
  printf 'mod\tmain:Main\t/u.core\nfn\tmain:Main main\t0x11\nfn\tmain:Main f\t0x12\nfn\tmain:Main g\t0x13\n' > "$x"
  printf 'p\t%s\n' "$x" > "$w/map.tsv"
  printf 'p\tmain:Main\tunit\nq\t-\tnoaot\thscore aot: failed\n' > "$w/units.tsv"
  printf 'core main:Main main\n' > "$w/log/p"
  printf 'base:GHC.Base id\nmain:Main main\nmain:Main f\nmain:Main g\n' > "$w/entered/p"
  hs_shapes "$w" p "$w"
  { grep -q '^hsi main:Main f aot-shape ' "$w/log/p" && grep -q '^hsi main:Main g aot-shape ' "$w/log/p" && [ "$(grep -c '^hsi ' "$w/log/p")" = 2 ]; } \
    && ok "hs-cover: two closures entered, registered and never installed logged as refused for their shape" \
    || bad "hs-cover: the log after hs_shapes: $(tr '\n' ';' < "$w/log/p")"
  got=$(hs_cover "$w" p); [ "$got" = ok ] && ok "hs-cover: main on the evaluator: ok" || bad "hs-cover: p gave '$got'"
  got=$(hs_cover "$w" q); [ "$got" = noaot ] && ok "hs-cover: hscore aot failed: noaot" || bad "hs-cover: q gave '$got'"
  printf 'nounits /x/r/stg\n' > "$w/log/r"; got=$(hs_cover "$w" r); [ "$got" = nounits ] && ok "hs-cover: no index: nounits" || bad "hs-cover: r gave '$got'"
  printf 's\t%s\n' "$x" >> "$w/map.tsv"; printf 's\tmain:Main\tunit\n' >> "$w/units.tsv"
  : > "$w/log/s"; printf 'main:Main main\nmain:Main f\n' > "$w/entered/s"; hs_shapes "$w" s "$w"
  got=$(hs_cover "$w" s); [ "$got" = aot-shape ] && ok "hs-cover: every closure entered refused for its shape: aot-shape" || bad "hs-cover: s gave '$got'"
}

# hs-summary: the classes of "hsi KEY CLASS WHY", KEY two words
case_hs_summary() {
  local w=$T/hs-summary out
  mkdir -p "$w/log"
  printf 'p\tequal\tpass\tpass\tpass\t1\t2\t\n' > "$w/rows.tsv"; printf 'p\t1\t1\n' > "$w/time.tsv"; : > "$w/units.tsv"
  printf 'core main:Main main\nhsi main:Main nfib_4 shape why\nhsi main:Main f_2 lift why\n' > "$w/log/p"
  out=$(hs_summary "$w")
  grep -q 'refused: 1 shape' <<< "$out" && grep -q 'refused: 1 lift' <<< "$out" \
    && ok "hs-summary: the refusals counted by class (shape 1, lift 1)" || bad "hs-summary: $(grep refused <<< "$out" | tr '\n' ';')"
}

# records: a record's :equals, rows now refused and timeout
case_records() {
  local d=$T/records l
  mkdir -p "$d"
  printf '{:programs 3 :equal 3 :different 0 :refused {}\n :differing []\n :equals [\n  "a"\n  "b"\n  "c"]}\n' > "$d/rec.edn"
  printf 'a\trefused\tload\nb\ttimeout\t-\nc\tequal\t-\n' > "$d/rows.tsv"
  for l in ocaml go; do
    if "${l}_run_record_check" "$d/rec.edn" "$d/rows.tsv" > "$d/$l.out" 2>&1; then bad "records: $l's check passed a recorded equal now refused and one now timeout"
    elif grep -q 'now refused) a' "$d/$l.out" && grep -q 'now timeout) b' "$d/$l.out"; then ok "records: $l's check fails a recorded equal now refused (a) or timeout (b)"
    else bad "records: $l's check: $(tr '\n' ';' < "$d/$l.out")"; fi
  done
}

load python-run && { case_py_logs; case_lib_test; }
load haskell-run && { case_hs_cover; case_hs_summary; }
for f in ocaml-run go-run; do load $f; done
declare -F ocaml_run_record_check > /dev/null && declare -F go_run_record_check > /dev/null || bad "records: no ocaml_run_record_check or go_run_record_check in $lib"
case_records
[ $fail = 0 ] && echo "run-judging-test: ok" || echo "run-judging-test: FAILED"
exit $fail
