#!/bin/bash
# repr/c's round-trip judges held to queue 871's rules (test/judges/lib.bash): C23's conformance judges (arbace.repr.c.c23check,
# the essential c-c23 step's, and test/c/c23records.ae, its records mode) and the corpora's round trip (arbace.repr.c.rtcheck,
# c-roundtrip's). JUDGES_BASE=REV: the cases against REV's files.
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
    if [ $# = 0 ] || printf '%s\n' "$@" | grep -qxF "$f"; then printf '%s\tok\tequal\tequal\t-\tequal\n' "$f" >> "$w/c23/forms.tsv"; fi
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
judges_end
