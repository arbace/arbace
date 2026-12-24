#!/bin/bash
# repr/python's round-trip judge held to queue 871's rules (test/judges/lib.bash): arbace.repr.python compare, levels 1-3 over the
# native reader's dumps of two files (a.py, b.py) and fabricated rows of the dumps' TSVs (REL STATUS AST CODE MARSHAL SHA: the
# levels' digests), as records mode with pyi's own levels (--own, the essential step's). No CPython. JUDGES_BASE=REV: the cases
# against REV's arbace/repr/python.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/python.ae
d=$scratch/py; mkdir -p "$d/src"
printf 'x = 1\n' > "$d/src/a.py"; printf 'y = 2\n' > "$d/src/b.py"; printf 'a.py\nb.py\n' > "$d/list"
ae -m arbace.repr.python.parsecheck dump --base "$d/src" --list "$d/list" --out "$d/orig" > /dev/null 2>&1 || exit 2
cp -r "$d/orig" "$d/cand"
printf 'a.py\tok\n' > "$d/ct"; printf 'b.py\tok\n' >> "$d/ct"
rows() { # FILE ROW...: a TSV of the rows (tab-separated words)
  local f=$1; shift; : > "$f"; local r; for r in "$@"; do echo "$r" | tr ' ' '\t' >> "$f"; done
}
rows "$d/oa" "a.py ok A1 C1 - S1" "b.py ok A2 C2 - S2"
known() { echo "{:classes {} :roundtrip {:samples {$1}}}" > "$d/known.edn"; }
cmp_rc() { # ORIG-DIR CAND-DIR ORIG-TSV CAND-TSV [ARG...]: compare's exit status
  local o=$1 c=$2 ot=$3 pt=$4; shift 4
  ae -m arbace.repr.python compare --corpus samples --orig "$o" --cand "$c" --orig-tsv "$ot" --cand-tsv "$pt" --convert-tsv "$d/ct" \
    --known "$d/known.edn" --own "$@" > "$d/out" 2>&1
  echo $?
}
known ""
judge "control: both files equal at the three levels pass" "$([ "$(cmp_rc "$d/orig" "$d/cand" "$d/oa" "$d/oa" --list "$d/list")" = 0 ]; echo $?)"
# rule 1: a planned file whose two dumps are empty (the read and the reread each died as it wrote)
mkdir -p "$d/e/orig" "$d/e/cand"; : > "$d/e/orig/a.py.ae"; : > "$d/e/cand/a.py.ae"; rows "$d/e/oa" "a.py ok A1 C1 - S1"
judge "rule 1: two empty dumps are no equal pair (the dump's reader refuses an empty text)" "$([ "$(cmp_rc "$d/e/orig" "$d/e/cand" "$d/e/oa" "$d/e/oa")" != 0 ]; echo $?)"
# rule 1, the judge goes on (the review of 871, F9): a.py's dump of the original empty (the read died as it wrote it) is
# a.py's :unreadable alone; b.py is judged and the summary printed
mkdir -p "$d/u/orig"; : > "$d/u/orig/a.py.ae"; cp "$d/orig/b.py.ae" "$d/u/orig/"
judge "rule 1: an empty dump is that file's :unreadable, and the judge prints its summary" "$([ "$(cmp_rc "$d/u/orig" "$d/cand" "$d/oa" "$d/oa" --list "$d/list")" = 1 ] && grep -q '^FAIL samples/a.py.*:unreadable' "$d/out" && grep -q '^roundtrip samples: 2 files: level 1 (forms, the print read natively) 1,' "$d/out"; echo $?)"
# rule 2: the read died before b.py (the dump's TSV has a.py's row alone)
rows "$d/oa1" "a.py ok A1 C1 - S1"
judge "rule 2: a planned file with no row of the original's dump fails" "$([ "$(cmp_rc "$d/orig" "$d/cand" "$d/oa1" "$d/oa1" --list "$d/list")" = 1 ]; echo $?)"
# rule 2, an empty plan (the review of 871, F7): the corpus's files absent, so its list names none and no dump was written
mkdir -p "$d/none/orig" "$d/none/cand"; : > "$d/none/oa"; : > "$d/empty.list"
judge "rule 2: an empty plan (--list names no file) fails" "$([ "$(cmp_rc "$d/none/orig" "$d/none/cand" "$d/none/oa" "$d/none/oa" --list "$d/empty.list")" != 0 ]; echo $?)"
judge "rule 2: an empty plan (--list names no file) fails, the dumps' rows present (the list lost)" "$([ "$(cmp_rc "$d/orig" "$d/cand" "$d/oa" "$d/oa" --list "$d/empty.list")" != 0 ]; echo $?)"
# rule 3: b.py known as :own-code-lines (level 3, the code: its ast equal), now different at level 2 (the ast)
known '"b.py" {:class :own-code-lines}'
rows "$d/ob-code" "a.py ok A1 C1 - S1" "b.py ok A2 C9 - S2"
rows "$d/ob-ast" "a.py ok A1 C1 - S1" "b.py ok A9 C2 - S2"
judge "control: b.py known as :own-code-lines and different at level 3 passes" "$([ "$(cmp_rc "$d/orig" "$d/cand" "$d/oa" "$d/ob-code")" = 0 ]; echo $?)"
judge "rule 3: b.py known as :own-code-lines (level 3) and different at level 2 fails" "$([ "$(cmp_rc "$d/orig" "$d/cand" "$d/oa" "$d/ob-ast")" = 1 ]; echo $?)"
# decision (e) (the user, 2026-12-21): a class's level is the known file's, each class's :levels (python.ae's class-levels
# table before); the known file's class stands over the writer's rule class of its name
knownc() { echo "{:classes {$1} :roundtrip {:samples {$2}}}" > "$d/known.edn"; }
knownc ':own-code-lines {:levels [:ast] :what "x"}' '"b.py" {:class :own-code-lines}'
judge "(e): the known file's :levels decide: b.py's class there naming level 2, different at level 2, passes" "$([ "$(cmp_rc "$d/orig" "$d/cand" "$d/oa" "$d/ob-ast")" = 0 ]; echo $?)"
knownc ':own-code-lines {:what "x"}' '"b.py" {:class :own-code-lines}'
judge "(e): a class of no :levels accounts for none: b.py, different at level 3, fails" "$([ "$(cmp_rc "$d/orig" "$d/cand" "$d/oa" "$d/ob-code")" = 1 ]; echo $?)"
# record keeps the :levels it does not write: compare --record into a scratch known file, its classes' :levels kept (the
# rule class's, given by hand, and a class of the file's own)
knownc ':own-code-lines {:levels [:code] :what "kept"} :hand {:levels [:ast :code] :what "a class of the file'"'"'s own"}' '"b.py" {:class :own-code-lines}'
rc=$(cmp_rc "$d/orig" "$d/cand" "$d/oa" "$d/ob-code" --record)
kept=$(ae -e "(prn (into (sorted-map) (for [[c v] (:classes (read-string (slurp \"$d/known.edn\")))] [c (:levels v)])))" 2>&1 | tail -1)
judge "(e): record keeps each class's :levels (a scratch known file recorded: $rc $kept)" "$([ "$rc" = 0 ] && [ "$kept" = '{:hand [:ast :code], :own-code-lines [:code]}' ]; echo $?)"
# memo-sweep-1224: a patched Lib module is compiled patched whatever was compiled before it (its mutant)
mkdir -p "$scratch/ircache"; PYI_ROOT=$here PYI_WORK=$scratch/ircache ARBACE_PATH=$here/test:$apath "$exe" -m python.libpatch-cache-test > "$scratch/ircache/out" 2>&1; rc=$?; grep '^FAIL' "$scratch/ircache/out"
judge "pyi's IR cache: a copy of a patched Lib module gives the module no unpatched code (python.libpatch-cache-test)" "$rc"
judges_end
