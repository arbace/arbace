#!/bin/bash
# repr/c's round-trip judges held to queue 871's rules (test/judges/lib.bash): C23's conformance judges (arbace.repr.c.c23check,
# the essential c-c23 step's, and test/c/c23records.ae, its records mode) and the corpora's round trip (arbace.repr.c.rtcheck,
# c-roundtrip's). JUDGES_BASE=REV: the cases against REV's files.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/c/c23check.ae test/c/c23records.ae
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
judges_end
