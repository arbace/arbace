#!/bin/bash
# repr/ocaml's round-trip judges held to queue 871's rules (test/judges/lib.bash): the tree level (arbace.repr.ocaml compare: the
# original's dump, written by the native read, against the printed file's) and mode :full's text level (full), each over two files
# a.ml and b.ml read by the native reader. JUDGES_BASE=REV: the cases against REV's arbace/repr/ocaml.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/ocaml.ae
d=$scratch/oc; mkdir -p "$d/src"
printf 'let x = 1\n' > "$d/src/a.ml"; printf 'let y = 2\n' > "$d/src/b.ml"; printf 'a.ml\nb.ml\n' > "$d/list"
ae -m arbace.repr.ocaml.native read --root "$d/src" --list "$d/list" --out "$d/orig" > /dev/null 2>&1 || exit 2
ae -m arbace.repr.ocaml.native read --root "$d/src" --list "$d/list" --out "$d/layout" --mode tokens > /dev/null 2>&1 || exit 2
cp -r "$d/orig" "$d/cand"; cp -r "$d/src" "$d/printed"
cmp_rc() { ae -m arbace.repr.ocaml compare "$@" > "$d/out" 2>&1; echo $?; }
judge "control: the two files' dumps equal pass the tree level" "$([ "$(cmp_rc --orig "$d/orig" --cand "$d/cand" --list "$d/list")" = 0 ]; echo $?)"
# rule 1: two empty dumps (the read and the reread each died as it wrote)
mkdir -p "$d/e/orig" "$d/e/cand"; : > "$d/e/orig/a.ml.ae"; : > "$d/e/cand/a.ml.ae"
judge "rule 1: two empty dumps are no equal pair (the dump's reader refuses an empty text)" "$([ "$(cmp_rc --orig "$d/e/orig" --cand "$d/e/cand")" != 0 ]; echo $?)"
# rule 1, the judge goes on (the review of 871, F9): a.ml's dump of the original empty (the read died as it wrote it) is
# a.ml's :unreadable alone; b.ml is judged and the summary printed
mkdir -p "$d/u/orig"; : > "$d/u/orig/a.ml.ae"; cp "$d/orig/b.ml.ae" "$d/u/orig/"
judge "rule 1: an empty dump is that file's :unreadable, and the judge prints its summary" "$([ "$(cmp_rc --orig "$d/u/orig" --cand "$d/cand" --list "$d/list")" = 1 ] && grep -q '^DIFF a.ml {:class :unreadable' "$d/out" && grep -q '^compare: 2 files: 1 equal' "$d/out"; echo $?)"
# rule 2: the read died before b.ml's dump (the native read's failure is not fatal: bin/repr-ocaml's rt_one), the reread likewise
mkdir -p "$d/r2/orig" "$d/r2/cand"; cp "$d/orig/a.ml.ae" "$d/r2/orig/"; cp "$d/orig/a.ml.ae" "$d/r2/cand/"
judge "rule 2, the tree level: a planned file with no dump fails" "$([ "$(cmp_rc --orig "$d/r2/orig" --cand "$d/r2/cand" --list "$d/list")" = 1 ]; echo $?)"
full_rc() {
  ae -m arbace.repr.ocaml full --src "$d/src" --parse "$1" --layout "$d/layout" --out "$d/full" --known "$d/none.edn" --list "$d/list" > "$d/out" 2>&1
  echo $?
}
judge "control: mode :full prints both files back" "$([ "$(full_rc "$d/orig")" = 0 ]; echo $?)"
judge "rule 2, mode :full: a planned file with no parse dump fails" "$([ "$(full_rc "$d/r2/orig")" = 1 ]; echo $?)"
# rule 2, an empty plan (the review of 871, F7): the corpus's files absent, so its list names none and no dump was written
mkdir -p "$d/none/orig" "$d/none/cand"; : > "$d/empty.list"
judge "rule 2, the tree level: an empty plan (--list names no file) fails" "$([ "$(cmp_rc --orig "$d/none/orig" --cand "$d/none/cand" --list "$d/empty.list")" != 0 ]; echo $?)"
judge "rule 2, mode :full: an empty plan (--list names no file) fails" "$([ "$(ae -m arbace.repr.ocaml full --src "$d/src" --parse "$d/none/orig" --layout "$d/layout" --out "$d/full" --known "$d/none.edn" --list "$d/empty.list" > "$d/out" 2>&1; echo $?)" != 0 ]; echo $?)"
# rule 3: b.ml known as a tree difference; its print is now missing (the printer died): another status
mkdir -p "$d/r3/cand"; cp "$d/orig/a.ml.ae" "$d/r3/cand/"
echo '{"b.ml" {:class :diff :at [] :orig "x" :printed "y"}}' > "$d/known.edn"
judge "rule 3: a file known as :diff and now not printed fails" "$([ "$(cmp_rc --orig "$d/orig" --cand "$d/r3/cand" --known "$d/known.edn")" = 1 ]; echo $?)"
echo '{"b.ml" {:class :not-printed :message "no dump of the printed file (the printer failed)"}}' > "$d/known.edn"
judge "control: the same file known as :not-printed passes" "$([ "$(cmp_rc --orig "$d/orig" --cand "$d/r3/cand" --known "$d/known.edn")" = 0 ]; echo $?)"
# memo-sweep-1224: two programs typed in one process, each against its own directories' interfaces, with the old key's mutant
ARBACE_PATH=$here/test:$apath "$exe" -m ocaml.units-test "$d/units" > "$d/out" 2>&1; rc=$?; grep '^FAIL' "$d/out"
judge "the typer keeps no interface of another program's directories (ocaml.units-test)" "$rc"
ARBACE_PATH=$here/test:$apath "$exe" -m ocaml.literals-test > "$d/out" 2>&1; rc=$?; grep '^FAIL' "$d/out"
judge "the typer's integer literals as ocamlc reads them (ocaml.literals-test, bin/repr-ocaml literals)" "$rc"
judges_end
