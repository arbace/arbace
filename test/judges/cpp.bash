#!/bin/bash
# repr/cpp's round-trip judge held to queue 871's rules (test/judges/lib.bash): arbace.repr.cpp.rtcheck's judge under the own
# verdict (REPR_CPP_JUDGE=own, the essential cpp-essential step's: gxx-dg-essential and samples). JUDGES_BASE=REV: the cases
# against REV's files.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/cpp/rtcheck.ae
# cpp_work DIR FORMS1 FORMS2 [KEY]: a run of one file x/a.C under DIR, read and read again (ok), mode :full the same, its forms
# files FORMS1 and FORMS2 (texts), the list keyed KEY (a recorded list) or keyless
cpp_work() {
  local w=$1; mkdir -p "$w/forms" "$w/forms2"
  printf 'a.C\tc++20\t-\t%s\t\n' "$w/a.C" > "$w/list.tsv"
  printf 'a.C\tok\t0\t{}\tsame\n' > "$w/read.tsv"; printf 'a.C\tok\t0\t{}\t-\n' > "$w/read2.tsv"
  printf '%s' "$2" > "$w/forms/a.C.ae"; printf '%s' "$3" > "$w/forms2/a.C.ae"
  rm -f "$w/list.key"; [ -z "${4:-}" ] || echo "$4" > "$w/list.key"
}
rt_judge() { # WORK [RESULTS-DIR]: the judge's exit status under the own verdict, no known entry for x/a.C
  echo '{:files {}}' > "$1.known.edn"
  REPR_CPP_JUDGE=own REPR_CPP_READER=native ae -m arbace.repr.cpp.rtcheck judge "$1" "$1.known.edn" no-objects "$1.no-oracle.edn" "${2:-}" check "" > "$1.out" 2>&1
  echo $?
}
verdict() { cut -f2 "$1/results.tsv"; }
f='(in-ns (quote cpp.a)) (cpp/file "a.C" :std :c++20)'
# rule 1: two empty forms files (a read and a reread that died as they wrote them)
cpp_work "$scratch/empty" "" ""; rt_judge "$scratch/empty" > /dev/null
v=$(verdict "$scratch/empty")
judge "rule 1: two empty forms files do not pass level 1 (verdict $v)" "$([ "$v" != pass ]; echo $?)"
cpp_work "$scratch/same" "$f" "$f"
judge "control: two equal forms files pass" "$([ "$(rt_judge "$scratch/same")" = 0 ] && [ "$(verdict "$scratch/same")" = pass ]; echo $?)"
# rule 3: the own judge invents a class (forms-differ) for a failing file no known row lists; a keyless run has no record to name it
cpp_work "$scratch/inv" "$f" "$f (c/var ^int x)"
judge "rule 3: a keyless run's forms that differ are not known by an invented class (exit status)" "$([ "$(rt_judge "$scratch/inv")" = 1 ]; echo $?)"
# the control: a keyed run whose record holds the file as [:known :forms-differ] keeps it known
mkdir -p "$scratch/res/own"
printf '{:key "x-essential"\n :files {\n  "x/a.C" [:known :forms-differ]\n }}\n' > "$scratch/res/own/x-essential.edn"
cpp_work "$scratch/rec" "$f" "$f (c/var ^int x)" x-essential
judge "control: a keyed run whose record holds [:known :forms-differ] passes" "$([ "$(rt_judge "$scratch/rec" "$scratch/res")" = 0 ]; echo $?)"
printf '{:key "x-essential"\n :files {\n  "x/a.C" [:known :full-differs]\n }}\n' > "$scratch/res/own/x-essential.edn"
judge "rule 3: a keyed run whose record holds [:known :full-differs] fails at forms-differ" "$([ "$(rt_judge "$scratch/rec" "$scratch/res")" = 1 ]; echo $?)"
judges_end
