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
# decision (c)'s guard (the user, 2026-12-21): a forms file holds its unit, the in-ns and the cpp/file (rc/unit-text writes both,
# an empty or comment-only source's too: checked 2026-12-21); two equal forms files with text and no unit are no reading
cpp_work "$scratch/nounit" '(c/var ^int x)' '(c/var ^int x)'; rt_judge "$scratch/nounit" > /dev/null
v=$(verdict "$scratch/nounit")
judge "(c): two equal forms files with no unit do not pass level 1 (verdict $v)" "$([ "$v" != pass ]; echo $?)"
cpp_work "$scratch/nofile" '(in-ns (quote cpp.a)) (c/var ^int x)' '(in-ns (quote cpp.a)) (c/var ^int x)'; rt_judge "$scratch/nofile" > /dev/null
v=$(verdict "$scratch/nofile")
judge "(c): two equal forms files with an in-ns and no cpp/file do not pass level 1 (verdict $v)" "$([ "$v" != pass ]; echo $?)"
e="(in-ns 'cpp.empty) (cpp/file \"empty.C\" :std :c++20)"
cpp_work "$scratch/emptyunit" "$e" "$e"
judge "control: an empty source's two forms files (its unit alone, as the native reader writes it) pass" "$([ "$(rt_judge "$scratch/emptyunit")" = 0 ] && [ "$(verdict "$scratch/emptyunit")" = pass ]; echo $?)"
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
# rule 2: samples, the essential step's second list, held to its record (own/samples.edn): roundtrip-corpus keys it. The script
# runs in a scratch root whose bin/cppi and bin/lib/repr-cpp/roundtrip are stubs (the list; the round trip's arguments)
sr=$scratch/root; mkdir -p "$sr/bin/lib/repr-cpp"
cp "$(base_file bin/lib/repr-cpp/roundtrip-corpus)" "$sr/bin/lib/repr-cpp/roundtrip-corpus"; echo ": # a stub: TMPDIR is set" > "$sr/bin/lib/tmpdir.bash"
printf '#!/bin/bash\necho "#part samples"; printf "samples/a.cpp\\tc++23\\t\\t/x\\n"\n' > "$sr/bin/cppi"
printf '#!/bin/bash\necho "$*" > "%s/args"\n' "$scratch" > "$sr/bin/lib/repr-cpp/roundtrip"
chmod +x "$sr/bin/cppi" "$sr/bin/lib/repr-cpp/roundtrip" "$sr/bin/lib/repr-cpp/roundtrip-corpus"
(unset REPR_CPP_JUDGE; TMPDIR=$scratch "$sr/bin/lib/repr-cpp/roundtrip-corpus" samples "$scratch/rc" --judge own) > /dev/null 2>&1
judge "rule 2: the own judge's samples run is keyed, held to its record ($(cat "$scratch/args" 2>/dev/null))" "$(grep -q -- '--corpus samples' "$scratch/args" 2>/dev/null; echo $?)"
(unset REPR_CPP_JUDGE; TMPDIR=$scratch "$sr/bin/lib/repr-cpp/roundtrip-corpus" samples "$scratch/rc" --judge clang) > /dev/null 2>&1
judge "control: clang's samples run stays keyless" "$(! grep -q -- '--corpus' "$scratch/args" 2>/dev/null; echo $?)"
# a keyed run lacking one of its record's files fails (rtcheck's held list, as before)
printf '{:key "x-essential"\n :files {\n  "x/a.C" :pass\n  "x/b.C" :pass\n }}\n' > "$scratch/res/own/x-essential.edn"
cpp_work "$scratch/held" "$f" "$f" x-essential
judge "rule 2: a keyed run lacking a recorded file fails" "$([ "$(rt_judge "$scratch/held" "$scratch/res")" = 1 ]; echo $?)"
# rule 1 in the crossed controls (the review of 871, F9): subject a.C against reference b.C at level 1 (the only level with
# both sides here); an empty side is no reading, so the control is left, not "fails as it must"
ctl_work() { # DIR FORMS2-OF-A FORMS-OF-B: two files read, a.C's forms again and b.C's forms as given
  local w=$1; mkdir -p "$w/forms" "$w/forms2"
  printf 'a.C\tc++20\t-\t%s\t\nb.C\tc++20\t-\t%s\t\n' "$w/a.C" "$w/b.C" > "$w/list.tsv"
  printf 'a.C\tok\t0\t{}\tsame\nb.C\tok\t0\t{}\tsame\n' > "$w/read.tsv"
  printf '%s' "$2" > "$w/forms2/a.C.ae"; printf '%s' "$3" > "$w/forms/b.C.ae"
  echo '[{:id "x" :subject "a.C" :reference "b.C"}]' > "$w/controls.edn"
  REPR_CPP_JUDGE=own ae -e "(require 'arbace.repr.cpp.rtcheck) (prn (arbace.repr.cpp.rtcheck/controls \"$w\" \"$w/controls.edn\" [\"a.C\" \"b.C\"] identity))" > "$w.out" 2>&1
}
g='(in-ns (quote cpp.b)) (cpp/file "b.C" :std :c++20)'
ctl_work "$scratch/ctl-empty" "" "$g"
judge "rule 1: a crossed control whose subject's forms are empty is left, not a difference" "$(grep -q '^control x left: .*an empty side at l1' "$scratch/ctl-empty.out" && ! grep -q 'fails as it must' "$scratch/ctl-empty.out"; echo $?)"
ctl_work "$scratch/ctl-both" "$f" "$g"
judge "control: a crossed control with two forms files that differ fails as it must" "$(grep -q '^control x fails as it must (l1 differ)' "$scratch/ctl-both.out"; echo $?)"
judges_end
