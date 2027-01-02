#!/bin/bash
# repr/scheme's round trip held to queue 871's rules (test/judges/lib.bash): arbace.repr.scheme roundtrip over a fabricated
# prepared directory (files-x.txt, the planned files, as bin/repr-scheme prepare writes it). The judge held the three at 871,
# but for --only-list (the review's F7): rule 1 is exempt by design (the text read, written as .ae, read back and printed in
# one process, both sides made from the source: an empty source is an empty program); rule 2, the rows are the planned files,
# read in the judge's process, a file it cannot read ends the run with a failure, and a key of --only-list that names no file
# fails; rule 3, the round trip has no known file: every failure fails. JUDGES_BASE=REV: the cases against REV's
# arbace/repr/scheme.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/scheme.ae
d=$scratch/scm; mkdir -p "$d/w/probes" "$d/src"
printf '(define x 1)\n' > "$d/src/a.scm"; printf '(display "b")\n' > "$d/src/b.scm"; : > "$d/src/empty.scm"
rt_rc() { printf '%s\n' "$@" > "$d/w/files-x.txt"; ae -m arbace.repr.scheme roundtrip "$d/w" > "$d/out" 2>&1; echo $?; }
judge "control: two files round trip" "$([ "$(rt_rc "$d/src/a.scm" "$d/src/b.scm")" = 0 ]; echo $?)"
judge "rule 1 (exempt): an empty source is an empty program, its round trip judged and passing" "$([ "$(rt_rc "$d/src/a.scm" "$d/src/empty.scm")" = 0 ]; echo $?)"
judge "rule 2: a planned file the run cannot read (its reading lost) fails the run" "$([ "$(rt_rc "$d/src/a.scm" "$d/src/gone.scm")" != 0 ] && grep -qF "$d/src/gone.scm (No such file" "$d/out"; echo $?)"
# rule 3: every corpus file round trips, so the failure is planted: b.scm's round trip reported failing (roundtrip-file redefined
# for that text alone), the run's exit status that of the judge with no known file
printf '%s\n' "$d/src/a.scm" "$d/src/b.scm" > "$d/w/files-x.txt"
r=$(ae -e "(require 'arbace.repr.scheme) (let [orig @#'arbace.repr.scheme/roundtrip-file]
  (prn (with-redefs [arbace.repr.scheme/roundtrip-file (fn ([t] (if (= t \"(display \\\"b\\\")\n\") {:full {:at 0}} (orig t))) ([t a] (orig t a)))]
         (#'arbace.repr.scheme/cmd-roundtrip [\"$d/w\"]))))" 2>&1 | tail -1)
judge "rule 3: a failing file fails the run (no known file to hide it)" "$([ "$r" = 1 ]; echo $?)"
# rule 2 at the partial path (--only-list, the gate's rotation; the review of 871, F7): a listed key that names no file of the
# prepared directory fails by name (FAILED KEY), as a failing file does; the base dropped it without a word
only_rc() { printf '%s\n' "$d/src/a.scm" "$d/src/b.scm" > "$d/w/files-x.txt"; printf '%s\n' "$@" > "$d/only"
  ARBACE_ROOT=$here ae -m arbace.repr.scheme roundtrip --only-list "$d/only" "$d/w" > "$d/out" 2>&1; echo $?; }
judge "control: --only-list names a.scm, which round trips" "$([ "$(only_rc "$d/src/a.scm")" = 0 ]; echo $?)"
judge "rule 2: --only-list names a.scm and a key with no file" "$([ "$(only_rc "$d/src/a.scm" "x/gone.scm")" != 0 ] && grep -qx 'FAILED x/gone.scm' "$d/out"; echo $?)"
judge "rule 2: --only-list names only a key with no file (no file run)" "$([ "$(only_rc "x/gone.scm")" != 0 ]; echo $?)"
judge "control: a key of a corpus the run does not hold (bin/repr-scheme's --corpus) is left, by name" "$([ "$(only_rc "$d/src/a.scm" "racket-r6rs/zz.sls")" = 0 ] && grep -q '^LEFT racket-r6rs/zz.sls' "$d/out"; echo $?)"
judges_end
