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
#   hs-fallbacks (queue 796) haskell-run's hs_fallbacks, its census and its record: every closure a run entered and left to hsi's
#                interpreter counted once by CLASS/CONSTRUCT (the evaluator's refusal, module/CLASS, absent/package,
#                absent/noshape; nolog, nolist), an equal row with one refused fallback:CLASS, the record's :fallbacks
#   records      ocaml-run's and go-run's record checks: a program the record holds equal that is now refused or timeout fails
#   ocaml-fallbacks (queue 794) ocaml-run's ocaml_fallbacks and its census and record: every unit a run left to oi (CORE_OCAML_LOG's
#                "oi NAME CLASS OP WHY", a missing log one nolog) counted by its class and operation, and written in the record
#                by row and class (794c)
#   ocaml-row-class (queue 794c) ocaml-run's ocaml_row_class: a run that left a library unit to oi is lib-CLASS, never core;
#                no log nolog; a refused unit its refusal's class (the evaluator's or the lowering's); under CORE_OCAML_FIBERS=core a
#                run ended by a library unit left to oi before its own loaded is lib-CLASS (the review's F3), without the switch absent
#   ocaml-lib-key (queue 794c) ocaml-run's ocaml_lib_key: another tool host or a unit renamed moves the library cache's key;
#                (after-tag item 1) the key is the lowering's loaded closure's (ns-closure): a file in it moves it, one outside not
#   streams      (after-tag item 2) ocaml-run's ocaml_pair and go-run's go_pair: each row run apart first, merged once more only
#                when a side wrote to both streams; every fixture judged as the merged runs and the channels apart judged it before;
#                (review R1) one side alone writing both streams makes the merged runs too
#   streams-decided (review R2) ocaml_pair and go_pair make no merged runs for a row they cannot change, though both sides wrote
#                to both streams: both sides past the limit (a timeout), the evaluator's log not its own (a refused row)
#   run-record   (queue 754) run-record's writer and check, python --run's and haskell --run's records: a slice's block written,
#                another slice's kept and a slice written again in place; a row recorded equal in any block now refused, timeout
#                or lost fails, a row of no block passes; py_record and hs_record normalize their rows (a refused row's class:
#                python's OWN-STATE, a lib-test row's its module's, haskell's detail's first word)
#   fallbacks    (queue 795, 795c) python-run's py_fallbacks: the logs' "execs" and "toloop" lines summed (each process's,
#                by operation), "-" for a run that logged no start, uncounted for a start with no end or a garbled count (M2), a
#                trace class when tracing was seen (H2); py_fallback_check (an operation outside python-fallback-classes.txt
#                fails, CR11-P-D6); the record's :fallbacks by row and class (M3), a block with it twice failing, the check
#                against the run's own slice printing a rise, a new class or a row no longer counted (L3); own-off's control
#                comparing the whole stderr and requiring each own operation, the probe failing a run with no log (L2)
#   ocaml-fibers-env (CR11-O29 (a)) ocaml-run's ocaml_one: the caller's CORE_OCAML_FIBERS reaches the evaluator's side alone
#                (with the units and the log), never the reference's; another CORE_OCAML_* reaches neither
#   hs-control-edit (the final proofs, 2026-12-26) haskell-run's hs_control_edit: a control's place named by its function and what
#                stands there, found when every value number and :id moved; no place, one place too many, a function the unit lacks
#                and a change that changes nothing each refused by name, the unit left as it was
#   hs-aot-fn    (H42's fix round, O2) haskell-run's hs_aot_fn: hsi aot's keys unquoted from Go's %q (\\ and \")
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

# fallbacks (queue 795, 795c)
case_fallbacks() {
  local d=$T/fallbacks got out
  mkdir -p "$d"
  declare -F py_fallbacks > /dev/null || { bad "fallbacks: no py_fallbacks (bin/lib/core/python-run)"; return; }
  printf 'start 1\ncore <module> aaaa\nexec <module> aaaa match-class*2,format*1\nstart 2\nexecs 7 match-class*5,format*2\ntoloop 0\ntframes 0\ntraced 0\nend 2\nexecs 3 match-class*1,with-enter*2\ntoloop 4\ntframes 3\ntraced 1\nend 1\n' > "$d/two.log"
  printf 'start 1\ncore <module> aaaa\nstats native 1 loop 2\n' > "$d/lost.log"
  printf 'core <module> aaaa\n' > "$d/none.log"
  printf 'start 1\nexecs x match-class*1\ntoloop 0\ntraced 0\nend 1\n' > "$d/garbled.log"
  printf 'start 1\nexecs 3 match-class*1\ntoloop 0\ntraced 0\nend 1\n' > "$d/short.log"
  printf 'start 1\nexecs 0 \ntoloop 0\ntraced 1\nend 1\n' > "$d/traced.log"
  got=$(py_fallbacks "$d" two); [ "$got" = "$(printf '17\ttrace*7,match-class*6,format*2,with-enter*2')" ] \
    && ok "fallbacks: two processes' execs, hand-overs and traced frames summed, by operation, the most first" || bad "fallbacks: two gave '$got'"
  got=$(py_fallbacks "$d" none); [ "$(cut -f1 <<< "$got")" = - ] \
    && ok "fallbacks: a log with no start line is -, not 0" || bad "fallbacks: none gave '$got'"
  got=$(py_fallbacks "$d" lost); [ "$(cut -f1 <<< "$got")" = uncounted ] \
    && ok "fallbacks (M2): a process's start with no end is uncounted, not 0" || bad "fallbacks: lost gave '$got'"
  got=$(py_fallbacks "$d" garbled); got2=$(py_fallbacks "$d" short)
  [ "$(cut -f1 <<< "$got")" = uncounted ] && [ "$(cut -f1 <<< "$got2")" = uncounted ] \
    && ok "fallbacks (M2): an execs line not a number, or whose parts do not sum to it, is uncounted" || bad "fallbacks: garbled gave '$got', short '$got2'"
  got=$(py_fallbacks "$d" traced); [ "$got" = "$(printf '0\ttrace*0')" ] \
    && ok "fallbacks (H2): a process that saw a tracing tool set has a trace class, with no hand-over too" || bad "fallbacks: traced gave '$got'"
  # the class list (CR11-P-D6): an operation outside it, or an uncounted run, fails
  declare -F py_fallback_check > /dev/null || { bad "fallbacks: no py_fallback_check"; return; }
  printf 'p/a\tx\t\t\t\t\t\t0\t0\t0\t0\t\t0\t0\tok\t1\ttrace*1\n' > "$d/runs-ok.tsv"
  printf 'p/a\tx\t\t\t\t\t\t0\t0\t0\t0\t\t0\t0\tok\t3\ttrace*2,new-op*1\np/b\t0\t\t\t\t\t\t0\t0\t0\t0\t\t0\t0\tok\tuncounted\t\n' > "$d/runs-bad.tsv"
  if py_fallback_check "$d/runs-ok.tsv" 16 17 > /dev/null && out=$(py_fallback_check "$d/runs-bad.tsv" 16 17); then bad "fallbacks: the class check passed new-op and an uncounted run"
  elif grep -q 'p/a: the fallback new-op is in no class' <<< "$out" && grep -q 'p/b: its fallbacks to pyi not counted' <<< "$out"; then
    ok "fallbacks (CR11-P-D6, M2): an operation outside python-fallback-classes.txt and an uncounted run fail; listed ones pass"
  else bad "fallbacks: the class check: $(tr '\n' ';' <<< "$out")"; fi
  # the record (M3, L3)
  declare -F run_record_write > /dev/null || { bad "fallbacks: no run_record_write"; return; }
  printf 'p/a\trefused\tfallback:match-class\tmatch-class*2,format*1\np/b\tequal\t-\t\np/c\trefused\tnocore\t-\n' > "$d/n1"
  printf 'p/b\tequal\t-\t\np/a\trefused\tfallback:yield-from\tyield-from*9\n' > "$d/n0"
  run_record_write "$d/r.edn" aot "a test record" "$d/n1" && run_record_write "$d/r.edn" essential "a test record" "$d/n0"
  grep -q '^  :fallbacks {$' "$d/r.edn" && grep -q '^   "p/a" {"match-class" 2 "format" 1}}$' "$d/r.edn" && ! grep -q '"p/b" {' "$d/r.edn" && ! grep -q '"p/c" {' "$d/r.edn" \
    && ok "fallbacks (M3): :fallbacks maps a row with any to its classes' counts, no row without, no total beside" || bad "fallbacks: the record: $(tr '\n' ';' < "$d/r.edn")"
  printf 'p/a\trefused\tfallback:match-class\tmatch-class*5,with-enter*1\np/b\tequal\t-\t\n' > "$d/n2"
  out=$(run_record_check "$d/r.edn" "$d/n2" aot); rc=$?
  if [ $rc = 0 ] && grep -q "more fallbacks than the record's block aot: p/a 6 (recorded 3)" <<< "$out" && grep -q "classes the record's block aot does not hold: p/a: with-enter" <<< "$out" && ! grep -q 'p/b' <<< "$out" && ! grep -q 'recorded 9' <<< "$out"; then
    ok "fallbacks (L3, CR11-P-D4): a rise and a new class printed against the run's own slice (not essential's 9), the check passing"
  else bad "fallbacks: the check: rc $rc $(tr '\n' ';' <<< "$out")"; fi
  printf 'p/a\trefused\tfallback:uncounted\t-\n' > "$d/n3"
  out=$(run_record_check "$d/r.edn" "$d/n3" aot); grep -q "fallbacks not counted, the record's block aot holding 3: p/a" <<< "$out" \
    && ok "fallbacks (L3): a row recorded with fallbacks and now not counted printed" || bad "fallbacks: the uncounted row: $(tr '\n' ';' <<< "$out")"
  awk '{ print } /^  :fallbacks \{$/ && !x { print "   \"p/z\" {\"x\" 1}}"; print "  :fallbacks {"; x = 1 }' "$d/r.edn" > "$d/r2.edn"
  if out=$(run_record_check "$d/r2.edn" "$d/n1" aot); then bad "fallbacks (M3): a block with :fallbacks twice passed the check"
  elif grep -q 'has :fallbacks twice' <<< "$out"; then ok "fallbacks (M3): a block with :fallbacks twice fails the check"
  else bad "fallbacks: the twice check: $(tr '\n' ';' <<< "$out")"; fi
  # the own operations' control (L2): the whole stderr compared, each of the own operations required
  declare -F py_own_off > /dev/null || { bad "fallbacks: no py_own_off"; return; }
  local o=$d/own; mkdir -p "$o"
  for x in ownoff.core own.loop; do printf '0' > "$o/$x.rc"; printf 'out\n' > "$o/$x.out"; printf 'warning\nlast\n' > "$o/$x.err"; done
  { echo "start 1"; grep -v '^;;' "$root/test/core/kernel/python-run-own.txt" | awk 'NF { print "exec q" NR " h " $1 "*1" }'; echo "end 1"; } > "$o/ownoff.core.log"
  py_own_off "$o" > /dev/null && ok "fallbacks (L2): own-off with each operation found and equal outputs passes" || bad "fallbacks: own-off's pass case: $(py_own_off "$o")"
  printf 'other\nlast\n' > "$o/ownoff.core.err"
  out=$(py_own_off "$o") && bad "fallbacks (L2): own-off passed a stderr differing above its last line" || ok "fallbacks (L2): own-off fails a stderr differing above its last line"
  printf 'warning\nlast\n' > "$o/ownoff.core.err"; grep -v 'unpack-ex' "$o/ownoff.core.log" > "$o/l" && mv "$o/l" "$o/ownoff.core.log"
  out=$(py_own_off "$o"); grep -q 'does not find unpack-ex' <<< "$out" && ok "fallbacks (L2): own-off fails when one own operation is not found left to pyi" || bad "fallbacks: own-off with one missing: $out"
  out=$(py_own_probe "$o" ownoff.core speed.core); grep -q '^no-log speed.core' <<< "$out" && ok "fallbacks (L2): the probe fails a run with no log (the speed program's)" || bad "fallbacks: the probe with no speed log: $out"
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
  # queue 795c (CR11-P-D6): an equal test of a module whose run fell back to pyi is refused fallback:NAME, its record row the
  # module's fallbacks by class
  printf '%s\t0\ts\te\t0\ts\te\t10\t10\t5\t0\t\t5\t0\tok\t3\timport-name*2,match-class*1\n' test_e > "$w/runs.tsv"
  printf '%s\t0\ts\te\t0\ts\te\t10\t10\t5\t0\t\t5\t0\tok\t0\t\n' test_f >> "$w/runs.tsv"
  printf 'test_e/t1\tequal\tok\tok\tpass\ntest_f/t1\tequal\tok\tok\tpass\n' > "$w/lt.tsv"
  out=$(py_report "$w" lib-test 2>&1); rc=$?
  local r0=$root; root=$T/lib-test-root; mkdir -p "$root/test/core/kernel" "$root/bin/lib/core"; cp "$lib/run-record" "$root/bin/lib/core/"
  py_record "$w" lib-test "" > /dev/null; root=$r0
  grep -q '^test_e/t1	refused	' "$w/lt.tsv" && grep -q '^test_f/t1	equal	' "$w/lt.tsv" \
    && [ "$(grep '^test_e/t1' "$w/norm.tsv")" = "$(printf 'test_e/t1\trefused\tfallback:import-name\timport-name*2,match-class*1')" ] \
    && ok "lib-test (CR11-P-D6): an equal test of a module with fallbacks refused fallback:import-name, its row's classes in NORM; none: equal" \
    || bad "lib-test: fallbacks: $(tr '\n' ';' < "$w/lt.tsv") / $(tr '\n' ';' < "$w/norm.tsv" 2>&1)"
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

# hs-fallbacks (queue 796): no closure left to hsi's interpreter silent
case_hs_fallbacks() {
  local w=$T/hs-fallbacks x got
  mkdir -p "$w/log" "$w/entered" "$w/idx"
  declare -F hs_fallbacks > /dev/null && declare -F hs_fallback_census > /dev/null || { bad "hs-fallbacks: no hs_fallbacks or hs_fallback_census in $lib/haskell-run"; return; }
  x=$w/idx/p.tsv
  printf 'mod\tmain:Main\t/u.core\nfn\tmain:Main main\t0x11\nfn\tmain:Main f\t0x12\nmod\tbase:B\t/b.core\nfn\tbase:B g\t0x13\nfn\tbase:B h\t0x14\n' > "$x"
  printf 'p\t%s\n' "$x" > "$w/map.tsv"; printf 'p\tmain:Main\tunit\n' > "$w/units.tsv"
  printf 'base:B\tunit\nbase:C\trefused\tjoin-group: a group of 2 recursive join points\n' > "$w/libmods.tsv"
  printf 'core main:Main main\nhsi main:Main f ffi ffi a foreign call\nhsi base:B g case case on an unevaluated scrutinee\ncore base:B h\n' > "$w/log/p"
  printf 'main:Main main\nmain:Main f\nbase:B g\nbase:B h\nbase:C k\nbase:B z\ntext:T t\nmain:Main f\n' > "$w/entered/p"
  got=$(hs_fallbacks "$w" p)
  [ "$got" = "5 absent/noshape:1,absent/package:1,case/case:1,ffi/ffi:1,module/join-group:1" ] \
    && ok "hs-fallbacks: a run's closures on hsi's interpreter by class and construct ($got)" || bad "hs-fallbacks: $got"
  printf 'core main:Main main\n' > "$w/log/q"; printf 'main:Main main\nmain:Main main\n' > "$w/entered/q"; printf 'q\t%s\n' "$x" >> "$w/map.tsv"
  got=$(hs_fallbacks "$w" q); [ "$got" = "0 -" ] && ok "hs-fallbacks: none in a run whole on the evaluator" || bad "hs-fallbacks: a clean run gave $got"
  got=$(hs_fallbacks "$w" r); [ "$got" = "1 nolog/-:1" ] && ok "hs-fallbacks: a run with no log counted (nolog)" || bad "hs-fallbacks: no log gave $got"
  : > "$w/log/s"; got=$(hs_fallbacks "$w" s); [ "$got" = "1 nolist/-:1" ] && ok "hs-fallbacks: a run with no list of the closures entered counted (nolist)" || bad "hs-fallbacks: no list gave $got"
  got=$(hs_fallback_class "absent/package:1,ffi/ffi:2,module/join-group:1"); [ "$got" = ffi ] && ok "hs-fallbacks: the commonest class ($got)" || bad "hs-fallbacks: the commonest class $got"
  printf 'a\tequal\tpass\tpass\tpass\t3\t0\t\t1\t-\t0\nb\trefused\tpass\tpass\tpass\t3\t1\tfallback:ffi 3 closures\t1\tffi/ffi:2,module/join-group:1\t3\n' > "$w/rows.tsv"
  got=$(hs_fallback_census "$w/rows.tsv"); grep -q '3 closures on hsi.s interpreter in 1 rows' <<< "$got" && grep -q 'ffi/ffi 2' <<< "$got" && grep -q 'module/join-group 1' <<< "$got" \
    && ok "hs-fallbacks: the census counts the rows' closures on hsi's interpreter" || bad "hs-fallbacks: census $got"
  local r0=$root; root=$w/root; mkdir -p "$root/test/core/kernel" "$root/bin/lib/core"; cp "$lib/run-record" "$root/bin/lib/core/"
  hs_record "$w" "samples,synthetic" 1 > /dev/null; got=$root/test/core/kernel/haskell-run-results.edn
  # (queue 796c: the format every crop's record shares, row, then class, then count; the equal row with none absent)
  grep -q '^   "b" {"ffi/ffi" 2 "module/join-group" 1}}$' "$got" && grep -q '^  :fallbacks {$' "$got" && ! grep -q '"a" {' "$got" && grep -q ':refused {"fallback:ffi" 1}$' "$got" \
    && ok "hs-fallbacks: the record maps each row with any to its classes' counts (:fallbacks)" || bad "hs-fallbacks: record $(tr '\n' ';' < "$got" 2>&1)"
  root=$r0
  # (queue 796c, L2) a module whose unit the index withholds (its fn lines kept, no mod line: corehs registers none of it):
  # absent/module, never aot-shape; hs_shapes logs none of its closures
  x=$w/idx/p2.tsv; printf 'mod	main:Main	/u.core
fn	main:Main main	0x11
fn	main:Main k	0x15
fn	base:D q	0x16
' > "$x"
  printf 'p2	%s
' "$x" >> "$w/map.tsv"; printf 'p2	main:Main	unit
' >> "$w/units.tsv"; printf 'base:D	unit
' >> "$w/libmods.tsv"
  printf 'core main:Main main
' > "$w/log/p2"; printf 'main:Main main
base:D q
main:Main k
' > "$w/entered/p2"
  hs_shapes "$w" p2 "$w"
  if grep -q 'base:D q' "$w/log/p2"; then bad "hs-fallbacks: hs_shapes logged a closure of a withheld module aot-shape ($(grep 'base:D q' "$w/log/p2"))"
  else ok "hs-fallbacks: hs_shapes logs no closure of a module the index withholds"; fi
  got=$(hs_fallbacks "$w" p2)
  [ "$got" = "2 absent/module:1,aot-shape/closure:1" ] \
    && ok "hs-fallbacks: a withheld module's closure absent/module, a registered one never installed aot-shape ($got)" || bad "hs-fallbacks: withheld module gave $got"
  # (queue 796c, L8) a refusal the log names for a closure hsi's list lacks is counted all the same
  printf 'core main:Main main
hsi text:T u ffi ffi a foreign call
hsi text:T v read closure its unit unread
' > "$w/log/p8"; printf 'main:Main main
' > "$w/entered/p8"
  printf 'p8	%s
' "$x" >> "$w/map.tsv"
  got=$(hs_fallbacks "$w" p8)
  [ "$got" = "2 ffi/ffi:1,read/closure:1" ] && ok "hs-fallbacks: the log's refusals of closures the list lacks counted ($got)" || bad "hs-fallbacks: the log beyond the list gave $got"
}

# hs-lkey (queue 796c, H1): the lowering's key is its loaded closure's: in a scratch checkout (bin/lib and the closure's files of
# arbace.kernel.haskell), an edit to arbace/kernel.ae alone (no file of arbace/kernel/) moves the key, and hs_units lowers its
# module again (the lowering a stub counting its runs); a lowering that loaded a namespace beyond the key fails the step
case_hs_lkey() {
  local kr=$T/lkey/root exe n0 n1 n2 k1 k2 got
  exe=$(. "$here/bin/lib/host.bash"; arbace_host_exe 2> /dev/null) || { bad "hs-lkey: no tools host"; return; }
  rm -rf "$T/lkey"; mkdir -p "$kr/bin" "$kr/m/p" "$T/lkey/w"; cp -r "$here/bin/lib" "$kr/bin/lib"; cp "$lib"/* "$kr/bin/lib/core/"; : > "$kr/VERSION"
  (cd "$here" && . bin/lib/core/ns-closure && ns_closure_files "$exe" "$here" arbace.kernel.haskell) > "$T/lkey/files" || { bad "hs-lkey: no closure"; return; }
  (cd "$here" && tar -cf - -T "$T/lkey/files") | tar -xf - -C "$kr"
  printf '(stg/module {:unit "main" :module "Main"})\n' > "$kr/m/p/Main.stg.ae"
  got=$( ARBACE_HOST_EXE=$exe; CORE_HASKELL_LIB_PKGS=none; HS_AOT_EXE=/bin/false; HS_EXE=/bin/false; HS_LIBS=/nonexistent; HS_IMAGE=/nonexistent
    . "$lib/haskell-run" || exit 1; root=$kr
    # the stub lowering: one unit a module, its run counted, the namespaces it loaded those of the key (LKEY_EXTRA one more)
    arbace_tool() { local o=$4 l=$5 id f; echo x >> "$T/lkey/runs"
      { sed 's/\.ae$//; s,/,.,g; s/_/-/g' "$T/lkey/files"; [ -z "${LKEY_EXTRA:-}" ] || echo "$LKEY_EXTRA"; } > "${CORE_HASKELL_LOADED:-/dev/null}"
      while IFS=$'\t' read -r id f; do : > "$o/u.core"; printf '%s\tunit\t%s\n' "$id" "$o/u.core"; done < "$l"; }
    hs_store=$T/lkey/store; : > "$T/lkey/runs"
    hs_units "$T/lkey/w" <<< "p	$kr/m/p" > /dev/null 2>&1; k1=${HS_LKEY:-$(hs_lkey)}; n0=$(wc -l < "$T/lkey/runs")
    hs_units "$T/lkey/w" <<< "p	$kr/m/p" > /dev/null 2>&1; n1=$(wc -l < "$T/lkey/runs")
    echo ';; an edit' >> "$kr/arbace/kernel.ae"; unset HS_LKEY
    hs_units "$T/lkey/w" <<< "p	$kr/m/p" > /dev/null 2>&1; k2=${HS_LKEY:-$(hs_lkey)}; n2=$(wc -l < "$T/lkey/runs")
    echo ';; another' >> "$kr/arbace/kernel.ae"; unset HS_LKEY; e=0
    printf '(ns arbace.lkey-extra)\n' > "$kr/arbace/lkey_extra.ae"; LKEY_EXTRA=arbace.lkey-extra
    hs_units "$T/lkey/w" <<< "p	$kr/m/p" > /dev/null 2> "$T/lkey/extra.err" || e=1
    echo "$n0 $n1 $n2 $([ "$k1" != "$k2" ] && echo moved || echo same) $e $(grep -c 'outside its key' "$T/lkey/extra.err")" )
  [ "$got" = "1 1 2 moved 1 1" ] && ok "hs-lkey: an edit to arbace/kernel.ae alone moves the key and lowers again; a namespace beyond the key fails" \
    || bad "hs-lkey: runs, key, beyond the key: $got (want 1 1 2 moved 1 1)"
}

# hs-libidx (queue 796c, L4): the library index made of a generator that succeeded and wrote no shape is refused, never kept
# (it would stand for every later run at its key); a lowering that wrote fewer lines than its list's modules fails
case_hs_libidx() {
  local d=$T/libidx got
  rm -rf "$d"; mkdir -p "$d/libs/p" "$d/w" "$d/store"
  printf '(stg/module {:unit "p" :module "A"})\n' > "$d/libs/p/A.stg.ae"; printf '(stg/module {:unit "p" :module "B"})\n' > "$d/libs/p/B.stg.ae"
  printf 'arbace/kernel/haskell.ae\n' > "$d/files"; printf '#!/bin/sh\nexit 0\n' > "$d/hscore"; chmod +x "$d/hscore"
  printf 'x\t%s\n' "$d" > "$d/w/progs.tsv"
  got=$( HS_EXE=$d/hscore HS_LIBS=$d/libs HS_IMAGE=/nonexistent CORE_HASKELL_LIB_PKGS=p
    . "$lib/haskell-run" || exit 1
    hs_store=$d/store; HS_LKEY=libidx-test; HS_LKEY_FILES=$d/files
    arbace_tool() { local o=$4 l=$5 id f; echo arbace.kernel.haskell > "${CORE_HASKELL_LOADED:-/dev/null}"
      while IFS=$'\t' read -r id f; do [ -n "${LIBIDX_SHORT:-}" ] && [ "${f##*/}" = B.stg.ae ] && continue
        : > "$o/${f##*/}.core"; printf '%s\tunit\t%s\n' "$id" "$o/${f##*/}.core"; done < "$l"; }
    LIBIDX_SHORT=1 hs_libidx "$d/w" > /dev/null 2> "$d/short.err"; a=$?
    hs_libidx "$d/w" > /dev/null 2> "$d/empty.err"; b=$?
    echo "$a $b $(find "$d/store" -name '*.idx' -path '*/lib/*' | wc -l) $(grep -c 'not its list' "$d/short.err") $(grep -c 'no index kept' "$d/empty.err")" )
  [ "$got" = "1 1 0 1 1" ] && ok "hs-libidx: an index of no shape refused and not kept; a lowering short of its list fails" \
    || bad "hs-libidx: short, empty, kept, said: $got (want 1 1 0 1 1)"
}

# hs-cix (review 810): the closure index of a crafted unit. M1: a unit hs_cix cannot index (a ; comment holding a bracket) gets
# no index, hs_cix fails, and the libraries' index lists it without a fourth field (corehs reads it whole); M2: an index another
# maker wrote is made again, not kept; L3: a unit without a final newline is indexed at its own size
case_hs_cix() {
  local d=$T/cix got a b c x
  rm -rf "$d"; mkdir -p "$d"
  { printf '(core/unit {:next-id 9 :source {:crop :haskell :unit "lib/p/A"}})\n(type-alias-def "any" (dialect-type "obj" "any" {}))\n'
    printf '(op [] unit.haskell [] :regions [\n(region\n(block nil [] :id 2\n'
    printf '(op [%%0] lazy.thunk [] :regions [\n(region\n(block nil [] :id 4\n(op [%%1] unit.global-get [] :attrs {:name "p:A/x(]"} :id 5)\n(op [] core.return [%%1] :id 6)\n)\n)\n] :attrs {:free [] :update true} :id 3)\n'
    printf '(op [] unit.global-set [%%0] :attrs {:name "p:A/f" :reps :L} :id 7)\n)\n)\n] :id 1)\n'; } > "$d/u.core"
  { sed -n 1,3p "$d/u.core"; printf ';; a comment with a ( in it\n'; sed -n '4,$p' "$d/u.core"; } > "$d/c.core"
  head -c -1 "$d/u.core" > "$d/n.core"
  hs_cix "$d/c.core"; a=$?
  [ "$a" != 0 ] && [ ! -e "$d/c.cix" ] && ok "hs-cix: a unit it cannot index (a ; comment with a bracket) fails, no index (M1)" || bad "hs-cix: the unindexable unit gave rc $a, index $(ls "$d"/c.cix* 2>&1 | tr '\n' ' ')"
  hs_cix "$d/u.core"; b=$(head -1 "$d/u.cix" 2>/dev/null); x=$(sed -n 2p "$d/u.cix" 2>/dev/null)
  printf 'cix 1 %s\np:A/f\t0\t9\t0\t9\n' "$(wc -c < "$d/u.core")" > "$d/u.cix"
  hs_cix "$d/u.core"; c=$(sed -n 2p "$d/u.cix")
  [ -n "$x" ] && [ "$c" = "$x" ] && ok "hs-cix: an index another maker wrote is made again, not kept (M2)" || bad "hs-cix: the planted index kept: [$c] where [$x]"
  hs_cix "$d/n.core"; got=$(head -1 "$d/n.cix" 2>/dev/null | cut -d' ' -f1-3)
  [ "$got" = "cix 1 $(wc -c < "$d/n.core")" ] && ok "hs-cix: a unit without a final newline indexed at its size ($got) (L3)" || bad "hs-cix: no final newline: header [$got], the unit $(wc -c < "$d/n.core") bytes"
}

# hs-control-edit: a control's place in a unit (haskell-run-controls.txt's FIND), the unit's numbers as lowered and all moved by 100
case_hs_control_edit() {
  local d=$T/hs-control-edit why= m n u; mkdir -p "$d"
  declare -F hs_control_edit > /dev/null || { bad "hs-control-edit: no hs_control_edit in $lib/haskell-run"; return; }
  printf '%s\n' '(op [%9] obj.closure [] :regions [' '(op [%1] core.const [] :attrs {:datum (int 2)} :id 2)' \
    '(op [%10] core.call-indirect [%1 %10 %1] :id 3)' '] :id 1)' '(op [] unit.global-set [%9] :attrs {:name "f" :reps :L} :id 4)' \
    '(op [%11] obj.closure [] :regions [' '(op [%12] core.const [] :attrs {:datum (int 2)} :id 6)' \
    '(op [%13] core.const [] :attrs {:datum (int 2)} :id 7)' '] :id 5)' '(op [] unit.global-set [%11] :attrs {:name "g" :reps :L} :id 8)' > "$d/low"
  perl -pe 's/%(\d+)/"%" . ($1 + 100)/ge; s/:id (\d+)/":id " . ($1 + 100)/ge' "$d/low" > "$d/moved"
  # LINE the place's line, WANT the line's text after the change, on both units
  while IFS='|' read -r find repl n want; do
    for u in low moved; do
      cp "$d/$u" "$d/u"; m=$(hs_control_edit "$find" "$repl" "$d/u") || { why+=" [$find on $u: refused: $m]"; continue; }
      [ "$(diff "$d/$u" "$d/u" | grep -c '^>')" = 1 ] && grep -qF -- "$want" <<< "$(sed -n "${n}p" "$d/u" | sed 's/%1\([0-9][0-9]\)/%\1/g; s/%0/%/g')" ||
        why+=" [$find on $u: $(diff "$d/$u" "$d/u" | tr '\n' ' ')]"
    done
  done <<'EOF'
in f: core.const [] :attrs {:datum (int 2)}|core.const [] :attrs {:datum (int 3)}|2|(int 3)
in g 2/2: core.const [] :attrs {:datum (int 2)}|core.const [] :attrs {:datum (int 3)}|8|(int 3)
core.call-indirect [%a %b %a]|core.call-indirect [%b %a %a]|3|[%10 %1 %1]
EOF
  while IFS='|' read -r find repl want; do
    cp "$d/low" "$d/u"
    if m=$(hs_control_edit "$find" "$repl" "$d/u"); then why+=" [$find: changed, not refused]"
    elif [[ $m != *"$want"* ]] || ! cmp -s "$d/low" "$d/u"; then why+=" [$find: $m, not $want]"; fi
  done <<'EOF'
(op [%12] core.const [] :attrs {:datum (int 2)} :id 19)|x|no (op [%12]
core.const [] :attrs {:datum (int 2)}|x|3 places, not 1
in g: core.const [] :attrs {:datum (int 2)}|x|2 places, not 1
in g 1/3: core.const [] :attrs {:datum (int 2)}|x|2 places, not 3
in h: core.const [] :attrs {:datum (int 2)}|x|no function h
in f: core.const [] :attrs {:datum (int 4)}|x|no core.const
core.call-indirect [%a %a %b]|x|no core.call-indirect
in f: core.const [] :attrs {:datum (int 2)}|core.const [] :attrs {:datum (int 2)}|changes nothing
in f: core.const [] :attrs {:datum (int 2)}|%z|%z of the replacement
EOF
  if [ -z "$why" ]; then ok "hs-control-edit: three places found with the numbers as lowered and moved; nine that must be refused refused by name, the unit as it was"
  else bad "hs-control-edit:$why"; fi
}

# hs-aot-fn (H42's fix round, O2): hsi aot's registrations made the index's fn lines with each key unquoted from Go's %q as hsi's
# aotKey spells it: a `\\` operator's key with two backslashes (the sed before it wrote four, never looked up), \" a quote, UTF-8
# kept, a key with another escape left out
case_hs_aot_fn() {
  local d=$T/aot-fn got
  mkdir -p "$d"
  declare -F hs_aot_fn > /dev/null || { bad "hs-aot-fn: no hs_aot_fn in $lib/haskell-run"; return; }
  { printf '%s\n' 'func init() { hs.AOTRegister("ghc-internal:GHC.Internal.Data.OldList ghc-internal:GHC.Internal.Data.OldList/\\\\", 0x25f65dd882a3d92a, aot_a) }'
    printf '%s\n' 'func init() { hs.AOTRegister("m:A a\"b", 0x1, aot_b) }' 'func init() { hs.AOTRegister("m:A tab\tx", 0x2, aot_c) }'
    printf '%s\n' 'func init() { hs.AOTRegister("m:A λ", 0x3, aot_d) }' '// a line of its comment'; } > "$d/in.go"
  printf 'fn\t%s\t%s\n' 'ghc-internal:GHC.Internal.Data.OldList ghc-internal:GHC.Internal.Data.OldList/\\' 0x25f65dd882a3d92a 'm:A a"b' 0x1 'm:A λ' 0x3 > "$d/want"
  hs_aot_fn < "$d/in.go" > "$d/got" 2> "$d/err"
  if cmp -s "$d/got" "$d/want" && grep -q 'left out: m:A tab\\tx$' "$d/err"; then ok "hs-aot-fn: a key unquoted as hsi spells it (\\\\ one backslash, \\\" a quote), another escape left out by name"
  else bad "hs-aot-fn: [$(tr '\t\n' ' |' < "$d/got")] where [$(tr '\t\n' ' |' < "$d/want")], stderr [$(head -c 160 "$d/err")]"; fi
}

# hs-judge (queue 796c, L6): CR11-H27 end to end, hs_judge on a fake hscore whose two sides print alike and whose core side left a
# closure to hsi's interpreter: the row is refused fallback:CLASS, never equal
case_hs_judge() {
  local w=$T/judge f=$T/judge-hscore got
  rm -rf "$w"; mkdir -p "$w/la" "$w/res" "$w/idx"
  printf '#!/bin/sh
if [ -n "$CORE_HASKELL_UNITS" ]; then
  echo "core main:Main main" >> "$CORE_HASKELL_LOG"
  printf "main:Main main\\nbase:B g\\n" >> "$HSI_AOT_MODULES"
fi
printf "Hello, world!\\n"
' > "$f"; chmod +x "$f"
  printf 'samples/Hello\037%s\037Hello.hs\037-\037-\037Hello\037-\037plain\037-\037-\037-\037-\037-\n' "$root/test/haskell/eval/samples" > "$w/plan.tsv"
  : > "$w/la/samples_Hello"
  printf 'mod\tmain:Main\t/x.core\nfn\tmain:Main main\t0x1\n' > "$w/idx/p.tsv"
  printf 'samples/Hello\t%s\n' "$w/idx/p.tsv" > "$w/map.tsv"; printf 'samples/Hello\tmain:Main\tunit\n' > "$w/units.tsv"; : > "$w/libmods.tsv"
  ( HS_EXE=$f HS_LIBS=/nonexistent HS_IMAGE=/nonexistent HS_PROGS=/nonexistent HSI_TIMEOUT=10 HSI_CPU_CAPS=""; hs_judge "$w" 1 > /dev/null 2>&1 )
  got=$(cut -f1,2,8,10 "$w/rows.tsv" 2>/dev/null)
  [ "$(cut -f2 <<< "$got")" = refused ] && grep -q $'\tfallback:absent 1 closures' <<< "$got" && grep -q $'\tabsent/package:1$' <<< "$got" \
    && ok "hs-judge: a row alike on both sides with a closure on hsi's interpreter refused fallback:absent, not equal" || bad "hs-judge: $(tr '\t\n' ' ;' <<< "$got")"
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

# run-record (queue 754): the slices' record of python --run and haskell --run
case_run_record() {
  local d=$T/run-record rf out
  mkdir -p "$d"
  declare -F run_record_write > /dev/null && declare -F run_record_check > /dev/null || { bad "run-record: no run_record_write or run_record_check (bin/lib/core/run-record)"; return; }
  printf 'p/a\tequal\t-\np/b\trefused\tnoattach\np/c\tdifferent\t-\n' > "$d/n1"
  printf 'm/t1\tequal\t-\nm/t2\tlost\t-\n' > "$d/n2"
  run_record_write "$d/r.edn" aot "a test record" "$d/n1" && run_record_write "$d/r.edn" lib-test "a test record" "$d/n2" \
    && run_record_write "$d/r.edn" aot "a test record" "$d/n1"
  [ "$(grep -c '^;; slice ' "$d/r.edn")" = 2 ] && grep -q '^ "aot" {:rows 3 :outcomes {"different" 1 "equal" 1 "refused" 1} :refused {"noattach" 1}$' "$d/r.edn" \
    && grep -q '^ "lib-test" {:rows 2 :outcomes {"equal" 1 "lost" 1} :refused {}$' "$d/r.edn" && [ "$(tail -1 "$d/r.edn")" = "}" ] \
    && ok "run-record: two slices' blocks, the first written again in place, counts and classes" || bad "run-record: $(tr '\n' ';' < "$d/r.edn")"
  printf 'p/a\ttimeout\t-\nm/t1\trefused\tnocore\np/z\tdifferent\t-\n' > "$d/n3"
  if out=$(run_record_check "$d/r.edn" "$d/n3"); then bad "run-record: the check passed recorded equals now timeout and refused"
  elif grep -q 'now timeout) p/a' <<< "$out" && grep -q 'now refused nocore) m/t1' <<< "$out" && ! grep -q p/z <<< "$out"; then
    ok "run-record: a row recorded equal in either slice now timeout or refused fails; a row of no block does not"
  else bad "run-record: the check: $(tr '\n' ';' <<< "$out")"; fi
  run_record_check "$d/r.edn" "$d/n1" > /dev/null && ok "run-record: the recorded rows again pass" || bad "run-record: the recorded rows fail their own record"
  # (review 810) no record: nothing judged, failed by name, never passed
  if out=$(run_record_check "$d/absent.edn" "$d/n1"); then bad "run-record: no record passed ($out)"
  elif grep -q "NOTHING JUDGED: no record $d/absent.edn (run with --record)" <<< "$out"; then ok "run-record: no record fails by name (NOTHING JUDGED)"
  else bad "run-record: no record failed without its name: $out"; fi
  # py_record and hs_record: the rows normalized
  mkdir -p "$d/py" "$d/hs"
  printf 'p/a\trefused\tx\tx\tx\tx\tx\t0\t0\t\t0\t-\tnounit:control\n' > "$d/py/rows.tsv"
  root=$d/root; mkdir -p "$root/test/core/kernel" "$root/bin/lib/core"; cp "$lib/run-record" "$root/bin/lib/core/"
  py_record "$d/py" aot "" > /dev/null; [ "$(cat "$d/py/norm.tsv")" = "$(printf 'p/a\trefused\tnounit:control\t-')" ] \
    && ok "run-record: py_record's row: a refused program's class its OWN-STATE" || bad "run-record: py_record: $(cat "$d/py/norm.tsv")"
  printf 'p/a\trefused\tx\tx\tx\tx\tx\t0\t0\t\t0\t-\tfallback:match-class\t3\tmatch-class*2,format*1\np/b\tequal\tx\tx\tx\tx\tx\t0\t0\t\t0\t-\tok\t0\t\n' > "$d/py/rows.tsv"
  py_record "$d/py" aot "" > /dev/null; [ "$(cat "$d/py/norm.tsv")" = "$(printf 'p/a\trefused\tfallback:match-class\tmatch-class*2,format*1\np/b\tequal\t-\t')" ] \
    && ok "run-record: py_record's rows: a row refused for its fallbacks, its classes' counts; a row with none, empty" || bad "run-record: py_record fallbacks: $(tr '\n' ';' < "$d/py/norm.tsv")"
  printf 'h/a\trefused\tpass\tpass\t-\t0\t0\tcover:nocore the run hsi'"'"'s alone\nh/b\trefused\t-\t-\t-\t0\t0\tunrecorded h/b: no STG\n' > "$d/hs/rows.tsv"
  hs_record "$d/hs" "samples,synthetic" 1 > /dev/null; grep -q '^ "samples,synthetic" {:rows 2 :outcomes {"refused" 2} :refused {"cover:nocore" 1 "unrecorded" 1}$' "$root/test/core/kernel/haskell-run-results.edn" \
    && ok "run-record: hs_record's block: cover:CLASS and the inputs' class" || bad "run-record: hs_record: $(tr '\n' ';' < "$root/test/core/kernel/haskell-run-results.edn" 2>&1)"
  root=$here
}

load python-run && { case_py_logs; case_lib_test; }
load haskell-run && { case_hs_cover; case_hs_summary; case_hs_fallbacks; case_hs_judge; case_hs_lkey; case_hs_libidx; case_hs_cix; case_hs_control_edit; case_hs_aot_fn; }
if [ -f "$lib/run-record" ]; then load run-record; fi
case_run_record
# ocaml-fallbacks (queue 794): no fallback to oi silent
case_ocaml_fallbacks() {
  local d=$T/ocaml-fallbacks got
  mkdir -p "$d"
  declare -F ocaml_fallbacks > /dev/null && declare -F ocaml_fallback_census > /dev/null || { bad "ocaml-fallbacks: no ocaml_fallbacks or ocaml_fallback_census in $lib/ocaml-run"; return; }
  printf 'core Main\noi Stdlib absent - not given\noi Stdlib__List absent - not given\noi Stdlib__Effect effects resume an effect: resume\n' > "$d/log"
  got=$(ocaml_fallbacks "$d/log"); [ "$got" = "3 absent/-:2,effects/resume:1" ] && ok "ocaml-fallbacks: a log's units on oi by class and operation ($got)" || bad "ocaml-fallbacks: $got"
  printf 'core Main\n' > "$d/clean"; got=$(ocaml_fallbacks "$d/clean"); [ "$got" = "0 -" ] && ok "ocaml-fallbacks: none in a run whole on the evaluator" || bad "ocaml-fallbacks: a clean log gave $got"
  got=$(ocaml_fallbacks "$d/none"); [ "$got" = "1 nolog/-:1" ] && ok "ocaml-fallbacks: a run with no log counted (nolog)" || bad "ocaml-fallbacks: no log gave $got"
  printf 'a\tequal\tcore\tpass\tpass\tagrees\t1\t1\t-\t-\t0\nb\trefused\tlib-absent\tpass\tpass\tagrees\t1\t1\tx\tabsent/-:2,effects/resume:1\t3\n' > "$d/rows"
  got=$(ocaml_fallback_census "$d/rows"); grep -q '3 units on oi in 1 rows' <<< "$got" && grep -q 'absent/- 2' <<< "$got" && grep -q 'effects/resume 1' <<< "$got" \
    && ok "ocaml-fallbacks: the census counts the rows' units on oi" || bad "ocaml-fallbacks: census $got"
  ocaml_run_record_write "$d/rec.edn" "$d/rows"
  # (queue 794c, CR11-O27 (a)) the record's :fallbacks ROW -> CLASS -> N, a row only when it left a unit to oi, no totals beside
  grep -q ':fallbacks { *"b" {"absent" 2 "effects" 1}}' <<< "$(tr '\n' ' ' < "$d/rec.edn")" && ! grep -q '"a" {' "$d/rec.edn" && ! grep -q ':fallback-rows' "$d/rec.edn" \
    && grep -q ':refused {:lib-absent 1}' "$d/rec.edn" \
    && ok "ocaml-fallbacks: the record counts them by row and class (:fallbacks {ROW {CLASS N}}, the clean row absent)" || bad "ocaml-fallbacks: record $(tr '\n' ';' < "$d/rec.edn")"
}

# ocaml-row-class (queue 794c, the review's L1): CR11-O23 (a)'s rule, a run that left a unit to oi is never the evaluator's
case_ocaml_row_class() {
  local d=$T/ocaml-row-class got
  mkdir -p "$d"
  declare -F ocaml_row_class > /dev/null || { bad "ocaml-row-class: no ocaml_row_class in $lib/ocaml-run"; return; }
  printf 'p\t-\teffects\tan effect: perform\tperform\n' > "$d/raw"
  printf 'core Main\ncore Stdlib\n' > "$d/whole"
  got=$(ocaml_row_class "$d/whole" Main id "$d/raw" | cut -f1,3); [ "$got" = "core	0" ] && ok "ocaml-row-class: every unit on the evaluator: core" || bad "ocaml-row-class: a whole run gave $got"
  printf 'core Main\noi Stdlib absent - not given\noi Stdlib__List absent - not given\noi Stdlib__Effect effects resume an effect\n' > "$d/lib"
  got=$(ocaml_row_class "$d/lib" Main id "$d/raw" | cut -f1,3); [ "$got" = "lib-absent	3" ] && ok "ocaml-row-class: its own unit on the evaluator, library units on oi: refused lib-absent, never core" || bad "ocaml-row-class: a library fallback gave $got"
  got=$(ocaml_row_class "$d/none" Main id "$d/raw" | cut -f1); [ "$got" = nolog ] && ok "ocaml-row-class: no log: nolog" || bad "ocaml-row-class: no log gave $got"
  printf 'oi Main op obj.tagx obj.tagx is no operation\n' > "$d/refused"
  got=$(ocaml_row_class "$d/refused" Main id "$d/raw" | cut -f1); [ "$got" = op ] && ok "ocaml-row-class: its unit refused by the evaluator: the refusal's class" || bad "ocaml-row-class: a refusal gave $got"
  printf 'oi Main effects perform an effect: perform\n' > "$d/lowered"
  got=$(ocaml_row_class "$d/lowered" Main p "$d/raw" | cut -f1); [ "$got" = effects ] && ok "ocaml-row-class: its unit refused by the lowering: the lowering's class" || bad "ocaml-row-class: a lowering's refusal gave $got"
  # CR11-O29's guard (the review's F3): the run ends at the library's unit left to oi, its own unit never loaded
  printf 'fibers core\ncore Stdlib\noi Stdlib__X absent - not given\n' > "$d/guarded"
  got=$(ocaml_row_class "$d/guarded" Main id "$d/raw" | cut -f1,2,3)
  [ "$got" = "lib-absent	refused under CORE_OCAML_FIBERS=core before its unit loaded (status 125)	1" ] \
    && ok "ocaml-row-class: under CORE_OCAML_FIBERS=core, a library unit left to oi before its own loaded: lib-absent, the guard named" \
    || bad "ocaml-row-class: a guarded run gave $got"
  tail -n +2 "$d/guarded" > "$d/unguarded"
  got=$(ocaml_row_class "$d/unguarded" Main id "$d/raw" | cut -f1); [ "$got" = absent ] && ok "ocaml-row-class: the same log without the switch's line: absent" || bad "ocaml-row-class: the unguarded log gave $got"
}

# ocaml-lib-key (queue 794c, the review's L3; after-tag item 1): the library cache's key moves with the tool host and a unit's
# name, and it is the lowering's loaded closure's (bin/lib/core/ns-closure): in a scratch checkout of arbace.kernel.ocaml's
# closure, the key is the digest of exactly ns_closure_files' list (recomputed here apart), an edit to arbace/kernel/control.ae (in
# the closure, not in the hand list before) moves it, and an edit to arbace/kernel/haskell.ae (outside it) does not
case_ocaml_lib_key() {
  local d=$T/ocaml-lib-key kr=$T/ocaml-lib-key/root exe k0 k1 k2 k3 k4 want
  mkdir -p "$d/oi/lib"
  declare -F ocaml_lib_key > /dev/null || { bad "ocaml-lib-key: no ocaml_lib_key in $lib/ocaml-run"; return; }
  exe=$(. "$here/bin/lib/host.bash"; arbace_host_exe 2> /dev/null) || { bad "ocaml-lib-key: no tools host"; return; }
  mkdir -p "$kr/bin" "$kr/arbace/kernel"; cp -r "$here/bin/lib" "$kr/bin/lib"; cp "$lib"/* "$kr/bin/lib/core/"; : > "$kr/VERSION"
  (cd "$here" && . bin/lib/core/ns-closure && ns_closure_files "$exe" "$here" arbace.kernel.ocaml) > "$d/files" || { bad "ocaml-lib-key: no closure"; return; }
  (cd "$here" && tar -cf - -T "$d/files") | tar -xf - -C "$kr"; cp "$here/arbace/kernel/haskell.ae" "$kr/arbace/kernel/"
  printf 'A\nB\n' > "$d/oi/lib/order.txt"; echo same > "$d/oi/lib/A.ae"; echo same > "$d/oi/lib/B.ae"; echo C > "$d/oi/lib/C.ae"
  # two tool hosts: the same executable run, other bytes
  printf '#!/bin/sh\n# host1\nexec %s "$@"\n' "$exe" > "$d/host1"; printf '#!/bin/sh\n# host2\nexec %s "$@"\n' "$exe" > "$d/host2"; chmod +x "$d/host1" "$d/host2"
  key() { (root=$kr; OI_DIR=$d/oi ARBACE_HOST_EXE=$d/${1:-host1} ocaml_lib_key); }
  k0=$(key); k1=$(key host2)
  want=$( { printf 'closure %s\n' "$(. "$here/bin/lib/core/ns-closure"; ns_closure_digest "$d/host1" "$kr" "$d/files")"
            printf 'A %s\nB %s\n' "$(sha256sum < "$d/oi/lib/A.ae" | cut -c1-64)" "$(sha256sum < "$d/oi/lib/B.ae" | cut -c1-64)"; } | sha256sum | cut -c1-64)
  echo ';; an edit' >> "$kr/arbace/kernel/haskell.ae"; k3=$(key)
  echo ';; an edit' >> "$kr/arbace/kernel/control.ae"; k4=$(key)
  printf 'A\nC\n' > "$d/oi/lib/order.txt"; echo same > "$d/oi/lib/C.ae"; k2=$(key)
  [ -n "$k0" ] && [ "$k0" = "$want" ] && ok "ocaml-lib-key: the key is the closure's $(wc -l < "$d/files") files' digest (ns_closure_files, arbace/kernel/control.ae among them), the host's and the units'" \
    || bad "ocaml-lib-key: the key is not the closure's ($k0, the closure's $want)"
  [ -n "$k0" ] && [ "$k0" != "$k1" ] && ok "ocaml-lib-key: another tool host, another key" || bad "ocaml-lib-key: the host left the key ($k0 $k1)"
  [ -n "$k3" ] && [ "$k0" = "$k3" ] && ok "ocaml-lib-key: an edit outside the closure (arbace/kernel/haskell.ae) leaves the key" || bad "ocaml-lib-key: a file outside the closure moved the key ($k0 $k3)"
  [ -n "$k4" ] && [ "$k3" != "$k4" ] && ok "ocaml-lib-key: an edit to arbace/kernel/control.ae (in the closure) moves the key" || bad "ocaml-lib-key: an edit in the closure left the key ($k3 $k4)"
  [ -n "$k2" ] && [ "$k4" != "$k2" ] && ok "ocaml-lib-key: a unit renamed with the same bytes, another key" || bad "ocaml-lib-key: a renamed unit left the key ($k4 $k2)"
}

# streams (after-tag item 2, O26's doubled cost): ocaml-run's ocaml_pair and go-run's go_pair run each side apart first (stdout
# and stderr each a file) and once more merged only when a side wrote to both; the row judged as 794c's runs judged it (merged,
# with ocaml_channels' or go_channels' runs apart after an equal one), here beside it on a fake executable that counts its runs:
# out (stdout alone on both sides: equal, one run a side), both (stdout and stderr on both, alike: equal, merged once more),
# swap (one line, stdout on oi's side and stderr on the evaluator's: equal merged, different apart), order (stdout and stderr
# alike apart, interleaved otherwise: different merged, which only the merged runs show), half (review R1: oi's or goi's side alone
# writes both streams, out1, err1 to stderr, out2, the evaluator's the three lines to stdout: merged once more, different apart;
# a condition reading the evaluator's side alone takes stdout then stderr for oi's merged stream, different merged in 2 runs)
case_streams() {
  local d=$T/streams crop k exe got want nr no
  mkdir -p "$d"
  declare -F ocaml_pair > /dev/null && declare -F go_pair > /dev/null || { bad "streams: no ocaml_pair or go_pair in $lib"; return; }
  cat > "$d/fake" <<'FAKE'
#!/bin/sh
# the evaluator's side: ocaml's with CORE_OCAML_UNITS, go's run as -m arbace.kernel.corego; one line a run in $FAKE_COUNT
side=ref; [ -n "${CORE_OCAML_UNITS:-}" ] && side=core; [ "${2:-}" = arbace.kernel.corego ] && side=core
echo "$side" >> "$FAKE_COUNT"
[ "$side" = core ] && [ -n "${CORE_OCAML_LOG:-}${CORE_GO_LOG:-}" ] && echo "core Main" >> "${CORE_OCAML_LOG:-$CORE_GO_LOG}"
case $FAKE_KIND:$side in
  out:*) echo one; echo two ;;
  both:*) echo out1; echo err1 >&2; echo out2 ;;
  swap:core) echo one >&2 ;; swap:ref) echo one ;;
  order:core) echo err1 >&2; echo out1 ;; order:ref) echo out1; echo err1 >&2 ;;
  half:core) echo out1; echo err1; echo out2 ;; half:ref) echo out1; echo err1 >&2; echo out2 ;;
esac
exit 0
FAKE
  chmod +x "$d/fake"
  # judge DIR CS OS CSA OSA REF: 794c's rule, merged equal (the status and the stream, hence the own verdicts) and then apart
  judge() { if [ "$2" = "$3" ] && cmp -s "$1/core.out" "$1/$6.out"; then
              [ "$(if [ "$6" = oi ]; then ocaml_apart_diff "$1" "$4" "$5"; else go_apart_diff "$1" "$4" "$5"; fi)" = same ] && echo equal || echo different-apart
            else echo different-merged; fi; }
  for crop in ocaml go; do
    for k in out both swap order half; do
      local n=$d/$crop-$k o=$d/$crop-$k-old cs os csa osa cb ob m r
      mkdir -p "$n" "$o"; : > "$n/count"; : > "$o/count"
      if [ $crop = ocaml ]; then
        read -r cs os csa osa cb ob m <<< "$(FAKE_KIND=$k FAKE_COUNT=$n/count ocaml_pair "$d/fake" "$d" "$n" Main "$d/units" 5 1)"
        got="$(judge "$n" "$cs" "$os" "$csa" "$osa" oi) $(wc -l < "$n/count")"
        # before: the merged runs, then ocaml_channels on an equal one
        r=$(FAKE_KIND=$k FAKE_COUNT=$o/count ocaml_one "$d/fake" "$d" "$o" Main "$d/units" "$o/core.out" 5); cs=${r%% *}
        r=$(FAKE_KIND=$k FAKE_COUNT=$o/count ocaml_one "$d/fake" "$d" "$o" Main "" "$o/oi.out" 5); os=${r%% *}
        if [ "$cs" = "$os" ] && cmp -s "$o/core.out" "$o/oi.out"; then
          [ "$(FAKE_KIND=$k FAKE_COUNT=$o/count ocaml_channels "$d/fake" "$d" "$o" Main "$d/units" 5)" = same ] && want=equal || want=different-apart
        else want=different-merged; fi
      else
        read -r cs os csa osa cb ob m <<< "$(FAKE_KIND=$k FAKE_COUNT=$n/count go_pair "$d/fake" "$d" go.test.x "$d/unit.core" "$n" 5 1)"
        got="$(judge "$n" "$cs" "$os" "$csa" "$osa" goi) $(wc -l < "$n/count")"
        r=$(FAKE_KIND=$k FAKE_COUNT=$o/count go_one "$d/fake" "$d" go.test.x "$d/unit.core" "$o/core.out" 5); cs=${r%% *}
        r=$(FAKE_KIND=$k FAKE_COUNT=$o/count go_one "$d/fake" "$d" go.test.x "" "$o/goi.out" 5); os=${r%% *}
        if [ "$cs" = "$os" ] && cmp -s "$o/core.out" "$o/goi.out"; then
          [ "$(FAKE_KIND=$k FAKE_COUNT=$o/count go_channels "$d/fake" "$d" go.test.x "$d/unit.core" "$o" 5)" = same ] && want=equal || want=different-apart
        else want=different-merged; fi
      fi
      case $k in out|swap) nr=2 ;; *) nr=4 ;; esac
      no=$(wc -l < "$o/count")
      if [ "$got" = "$want $nr" ] && [ -s "$n/core.$( [ $crop = ocaml ] && echo log || echo out.log)" ]; then
        ok "streams: $crop $k judged $want as before, in $nr runs (before $no)"
      else bad "streams: $crop $k: judged and runs '$got', before '$want', want $nr runs (the row's log kept: $(ls "$n" | tr '\n' ' '))"; fi
    done
  done
}

# streams-decided (review R2): a row both sides of which wrote to both streams runs merged once more only when that can change it:
# not when both sides ran past the limit (slow: the row a timeout), nor when the evaluator's log makes it refused (nolog: no log,
# ocaml_row_class's nolog, go_log_class's no-log); each judged by its two runs apart alone, no merged run (before, four runs)
case_streams_decided() {
  local d=$T/streams-decided crop k n got cs os csa osa cb ob m
  mkdir -p "$d"; : > "$d/raw"
  declare -F ocaml_pair > /dev/null && declare -F go_pair > /dev/null || { bad "streams-decided: no ocaml_pair or go_pair in $lib"; return; }
  cat > "$d/fake" <<'FAKE'
#!/bin/sh
# both sides write to both streams; slow then runs past its CPU limit, nolog's evaluator writes no log
side=ref; [ -n "${CORE_OCAML_UNITS:-}" ] && side=core; [ "${2:-}" = arbace.kernel.corego ] && side=core
echo "$side" >> "$FAKE_COUNT"
[ "$side" = core ] && [ "$FAKE_KIND" != nolog ] && [ -n "${CORE_OCAML_LOG:-}${CORE_GO_LOG:-}" ] && echo "core Main" >> "${CORE_OCAML_LOG:-$CORE_GO_LOG}"
echo out1; echo err1 >&2
[ "$FAKE_KIND" = slow ] && while :; do :; done
exit 0
FAKE
  chmod +x "$d/fake"
  for crop in ocaml go; do
    for k in slow nolog; do
      n=$d/$crop-$k; mkdir -p "$n"; : > "$n/count"
      if [ $crop = ocaml ]; then
        read -r cs os csa osa cb ob m <<< "$(FAKE_KIND=$k FAKE_COUNT=$n/count ocaml_pair "$d/fake" "$d" "$n" Main "$d/units" 1 1 p "$d/raw")"
      else
        read -r cs os csa osa cb ob m <<< "$(FAKE_KIND=$k FAKE_COUNT=$n/count go_pair "$d/fake" "$d" go.test.x "$d/unit.core" "$n" 1 1)"
      fi
      got="$m $(wc -l < "$n/count")"
      if [ "$got" = "0 2" ] && { [ $k = nolog ] || { [ "$csa" = limit ] && [ "$osa" = limit ]; }; }; then
        ok "streams-decided: $crop $k: no merged run, its two runs apart alone (statuses $csa $osa)"
      else bad "streams-decided: $crop $k: merged $m in $(wc -l < "$n/count") runs, statuses apart $csa $osa (want no merged run, 2 runs)"; fi
    done
  done
}

# ocaml-fibers-env (CR11-O29 (a)): the switch of the effects' fibers passes to the evaluator's run, and to nothing else
case_ocaml_fibers_env() {
  local d=$T/ocaml-fibers-env
  mkdir -p "$d"
  declare -F ocaml_one > /dev/null || { bad "ocaml-fibers-env: no ocaml_one in $lib/ocaml-run"; return; }
  printf '#!/bin/sh\nenv | grep "^CORE_OCAML_" | sed "s/=.*//" | sort\n' > "$d/exe"; chmod +x "$d/exe"
  ( export CORE_OCAML_FIBERS=core CORE_OCAML_STRAY=1
    ocaml_one "$d/exe" L "$d" U "$d/units.list" "$d/core" 5 > /dev/null; ocaml_one "$d/exe" L "$d" U "" "$d/ref" 5 > /dev/null )
  [ "$(tr '\n' ' ' < "$d/core")" = "CORE_OCAML_FIBERS CORE_OCAML_LOG CORE_OCAML_UNITS " ] && [ ! -s "$d/ref" ] \
    && ok "ocaml-fibers-env: CORE_OCAML_FIBERS reaches the evaluator's run alone, a stray CORE_OCAML_* neither" \
    || bad "ocaml-fibers-env: the evaluator's run got [$(tr '\n' ' ' < "$d/core")], the reference's [$(tr '\n' ' ' < "$d/ref")]"
}

case_fallbacks
for f in ocaml-run go-run; do load $f; done
case_ocaml_fibers_env
case_ocaml_fallbacks
case_ocaml_row_class
case_ocaml_lib_key
case_streams
case_streams_decided
declare -F ocaml_run_record_check > /dev/null && declare -F go_run_record_check > /dev/null || bad "records: no ocaml_run_record_check or go_run_record_check in $lib"
case_records
[ $fail = 0 ] && echo "run-judging-test: ok" || echo "run-judging-test: FAILED"
exit $fail
