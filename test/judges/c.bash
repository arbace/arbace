#!/bin/bash
# repr/c's round-trip judges held to queue 871's rules (test/judges/lib.bash): C23's conformance judges (arbace.repr.c.c23check,
# the essential c-c23 step's, and test/c/c23records.ae, its records mode) and the corpora's round trip (arbace.repr.c.rtcheck,
# c-roundtrip's, and its driver bin/lib/repr-c/roundtrip, read for where it writes run.tsv). JUDGES_BASE=REV: the cases
# against REV's files.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/c/c23check.ae test/c/c23records.ae arbace/repr/c/rtcheck.ae
tpath=$here/test; [ -n "${JUDGES_BASE:-}" ] && tpath=$scratch/base/test:$here/test
c23() { # VERB WORK: the self judge (c23check) or the records' (records): its exit status
  case $1 in
    self) (cd "$here" && ae -m arbace.repr.c.c23check judge "$2") ;;
    records) (cd "$here" && ARBACE_PATH=$apath:$tpath "$exe" -m c.c23records judge "$2") ;;
  esac > "$2.out" 2>&1
  echo $?
}
# a whole run: every file of test/c/c23/ passes levels 1-2 and the fixpoint, the three expected files rejected by the reference
c23_work() { # DIR [NAME...]: DIR/c23's forms.tsv with the rows of NAME... (all files when none), syn.tsv and syn-print.tsv
  local w=$1 f; shift; mkdir -p "$w/c23"; : > "$w/c23/forms.tsv"; : > "$w/c23/syn.tsv"; : > "$w/c23/syn-print.tsv"
  for f in $( (cd "$here/test/c/c23" && ls -- *.c) ); do
    if [ $# = 0 ] || grep -qxF "$f" <<< "$(printf '%s\n' "$@")"; then printf '%s\tok\tequal\tequal\t-\tequal\n' "$f" >> "$w/c23/forms.tsv"; fi
    case $f in lib_memccpy.c|lib_strdup.c|lib_timegm.c) printf '%s\t1\n' "$f" ;; *) printf '%s\t0\n' "$f" ;; esac >> "$w/c23/syn.tsv"
    printf '%s\t0\n' "$f" >> "$w/c23/syn-print.tsv"
  done
}
for v in self records; do
  c23_work "$scratch/whole-$v"
  judge "control ($v judge): a whole run passes" "$([ "$(c23 $v "$scratch/whole-$v")" = 0 ]; echo $?)"
  mkdir -p "$scratch/none-$v/c23"
  judge "rule 2 ($v judge): a round trip that died before forms.tsv fails the count" "$([ "$(c23 $v "$scratch/none-$v")" = 1 ]; echo $?)"
  c23_work "$scratch/part-$v" alignas.c bool.c
  judge "rule 2 ($v judge): a forms.tsv with 2 of 68 rows fails the count" "$([ "$(c23 $v "$scratch/part-$v")" = 1 ]; echo $?)"
  # rule 3: lib_strdup.c is expected at judge 1 (the reference rejects it); here the reference accepts it and the read crashes
  c23_work "$scratch/st-$v"
  sed -i 's/^lib_strdup.c\tok\t.*/lib_strdup.c\tcrash\t-\t-\tStackOverflowError\t-/' "$scratch/st-$v/c23/forms.tsv"
  sed -i 's/^lib_strdup.c\t1$/lib_strdup.c\t0/' "$scratch/st-$v/c23/syn.tsv"
  judge "rule 3 ($v judge): a file expected at judge 1 that fails at judge 2 (a crash) fails" "$([ "$(c23 $v "$scratch/st-$v")" = 1 ]; echo $?)"
done
# the corpora's round trip (rtcheck's judge, c-roundtrip's): corpus sqlite, whose two files the known file lists as
# :objects-layout (their objects differ at level 3, the oracle tier's): shell.c and sqlite3.c
rt() { # WORK: (rtcheck/judge WORK "sqlite")'s value, in the checkout (the known file and corpora.edn)
  (cd "$here" && ae -e "(require 'arbace.repr.c.rtcheck) (println \"judge\" (arbace.repr.c.rtcheck/judge \"$1\" \"sqlite\"))") > "$1.out" 2>&1
  sed -n 's/^judge //p' "$1.out" | tail -1
}
rt_work() { # WORK SHELL-ROW: sqlite3.c read and equal at levels 1-2, its objects differing; shell.c's row as given
  mkdir -p "$1/sqlite"
  printf 'sqlite3.c\tok\tequal\tequal\t-\n%s\n' "$2" > "$1/sqlite/forms.tsv"
  printf 'sqlite3.c\t0\t0\tdiffer\nshell.c\t0\t0\tdiffer\n' > "$1/sqlite/obj.tsv"
}
rt_work "$scratch/rt-known" "$(printf 'shell.c\tok\tequal\tequal\t-')"
judge "control (corpora): both files known as :objects-layout at level 3" "$([ "$(rt "$scratch/rt-known")" = 0 ]; echo $?)"
rt_work "$scratch/rt-crash" "$(printf 'shell.c\tcrash\t-\t-\tStackOverflowError')"
judge "rule 3 (corpora): shell.c, known as :objects-layout, crashing in the read fails" "$([ "$(rt "$scratch/rt-crash")" = 1 ]; echo $?)"
# decision (e) (the user, 2026-12-21): a class's levels are the known file's, each class's :levels (rtcheck's table before);
# the judge run on a scratch copy of the known file (rtcheck/known-file redefined), the checkout's never written
rtk() { # WORK KNOWN-EDIT: rtcheck/judge WORK "sqlite" with the known file a copy of the checkout's, its :classes edited by the
  # expression KNOWN-EDIT of `c` (the classes)
  local k=$1.known.edn
  (cd "$here" && ae -e "(spit \"$k\" (pr-str (update (read-string (slurp \"test/repr/c/roundtrip-known.edn\")) :classes (fn [c] $2))))
    (require 'arbace.repr.c.rtcheck)
    (with-redefs [arbace.repr.c.rtcheck/known-file \"$k\"] (println \"judge\" (arbace.repr.c.rtcheck/judge \"$1\" \"sqlite\")))") > "$1.out" 2>&1
  sed -n 's/^judge //p' "$1.out" | tail -1
}
cp -r "$scratch/rt-crash" "$scratch/rt-e1"; cp -r "$scratch/rt-known" "$scratch/rt-e2"; cp -r "$scratch/rt-known" "$scratch/rt-e3"
judge "(e): the known file's :levels decide: shell.c's class there naming :read too, its crash known" "$([ "$(rtk "$scratch/rt-e1" '(assoc-in c [:objects-layout :levels] [:read :l3])')" = 0 ]; echo $?)"
judge "(e): a class of no :levels accounts for none: shell.c and sqlite3.c, their objects differing, fail" "$([ "$(rtk "$scratch/rt-e2" '(update c :objects-layout dissoc :levels)')" = 1 ]; echo $?)"
judge "(e): a class in the form before (its text alone, no :levels) accounts for none" "$([ "$(rtk "$scratch/rt-e3" '(update c :objects-layout :what)')" = 1 ]; echo $?)"
# record keeps the :levels it does not write: --record's writer (rtcheck/record) over the judged work, into a scratch copy
cp "$here/test/repr/c/roundtrip-known.edn" "$scratch/rec-known.edn"
rec=$(cd "$here" && ae -e "(require 'arbace.repr.c.rtcheck) (arbace.repr.c.rtcheck/record \"$scratch/rt-known\" [\"sqlite\"] \"$scratch/rec-known.edn\")
  (println \"kept\" (= (:classes (read-string (slurp \"test/repr/c/roundtrip-known.edn\"))) (:classes (read-string (slurp \"$scratch/rec-known.edn\"))))))" 2>&1 | sed -n 's/^kept //p' | tail -1)
judge "(e): record keeps each class's :levels (a scratch copy recorded)" "$([ "$rec" = true ] && grep -q ':objects-layout {:levels \[:l3\]' "$scratch/rec-known.edn"; echo $?)"
# rule 2 (corpora, levels 3-4: the oracle tier's gcc jobs, xargs' parts): corpus mir (no known entry), two files read, gcc3.list
# planning both; the job of new/b.c died before its obj line
rtm() { # WORK OBJ-ROWS: rtcheck/judge WORK "mir"
  mkdir -p "$1/mir"
  printf 'new/a.c\tok\tequal\tequal\t-\nnew/b.c\tok\tequal\tequal\t-\n' > "$1/mir/forms.tsv"
  printf 'new/a.c\tc99\t\t/x\tnew/a.c\nnew/b.c\tc99\t\t/x\tnew/b.c\n' > "$1/mir/gcc3.list"
  printf "$2" > "$1/mir/obj.tsv"
  (cd "$here" && ae -e "(require 'arbace.repr.c.rtcheck) (println \"judge\" (arbace.repr.c.rtcheck/judge \"$1\" \"mir\"))") > "$1.out" 2>&1
  sed -n 's/^judge //p' "$1.out" | tail -1
}
judge "control (corpora): both files' objects equal" "$([ "$(rtm "$scratch/mir-both" 'new/a.c\t0\t0\tequal\nnew/b.c\t0\t0\tequal\n')" = 0 ]; echo $?)"
judge "rule 2 (corpora): new/b.c planned at level 3 without its obj line fails" "$([ "$(rtm "$scratch/mir-died" 'new/a.c\t0\t0\tequal\n')" = 1 ]; echo $?)"
# rule 2 (corpora, level 4; the review of 871, F7): benchmarksgame, a :run corpus, both files' objects equal; level 4's
# run.tsv as the driver left it: both rows, none (every run job died: written, empty), or none written (level 4 not run)
rtb() { # WORK RUN-ROWS|-: rtcheck/judge WORK "benchmarksgame"; RUN-ROWS - writes no run.tsv
  mkdir -p "$1/benchmarksgame"
  printf 'x1.c\tok\tequal\tequal\t-\nx2.c\tok\tequal\tequal\t-\n' > "$1/benchmarksgame/forms.tsv"
  printf 'x1.c\tc11\t\t/x\tx1.c\nx2.c\tc11\t\t/x\tx2.c\n' > "$1/benchmarksgame/gcc3.list"
  printf 'x1.c\t0\t0\tequal\nx2.c\t0\t0\tequal\n' > "$1/benchmarksgame/obj.tsv"
  [ "$2" = - ] || printf "$2" > "$1/benchmarksgame/run.tsv"
  (cd "$here" && ae -e "(require 'arbace.repr.c.rtcheck) (println \"judge\" (arbace.repr.c.rtcheck/judge \"$1\" \"benchmarksgame\"))") > "$1.out" 2>&1
  sed -n 's/^judge //p' "$1.out" | tail -1
}
judge "control (corpora): level 4, both files' runs the same" "$([ "$(rtb "$scratch/bg-both" 'x1.c\t0\t0\tsame\nx2.c\t0\t0\tsame\n')" = 0 ]; echo $?)"
judge "control (corpora): level 4 not run (no run.tsv) leaves it unjudged" "$([ "$(rtb "$scratch/bg-norun" -)" = 0 ]; echo $?)"
judge "rule 2 (corpora): every level-4 job died (run.tsv written, empty) fails" "$([ "$(rtb "$scratch/bg-none" '')" = 1 ]; echo $?)"
roundtrip=$(base_file bin/lib/repr-c/roundtrip)
judge "rule 2 (corpora): the driver writes run.tsv only when level 4 runs" "$(grep -q '^  if \[ "$isrun" = 1 \]; then cat "$d"/run.part.\* .* > "$d/run.tsv"; else rm -f "$d/run.tsv"; fi$' "$roundtrip"; echo $?)"
judges_end
