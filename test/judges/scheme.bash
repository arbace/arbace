#!/bin/bash
# repr/scheme's round trip held to queue 871's rules (test/judges/lib.bash): arbace.repr.scheme roundtrip over a fabricated
# prepared directory (files-x.txt, the planned files, as bin/repr-scheme prepare writes it). The judge already holds the three:
# rule 1 is exempt by design (the text read, written as .ae, read back and printed in one process, both sides made from the
# source: an empty source is an empty program); rule 2, the rows are the planned files, read in the judge's process, and a file
# it cannot read ends the run with a failure; rule 3, the round trip has no known file: every failure fails. JUDGES_BASE=REV:
# the cases against REV's arbace/repr/scheme.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/scheme.ae
d=$scratch/scm; mkdir -p "$d/w/probes" "$d/src"
printf '(define x 1)\n' > "$d/src/a.scm"; printf '(display "b")\n' > "$d/src/b.scm"; : > "$d/src/empty.scm"
rt_rc() { printf '%s\n' "$@" > "$d/w/files-x.txt"; ae -m arbace.repr.scheme roundtrip "$d/w" > "$d/out" 2>&1; echo $?; }
judge "control: two files round trip" "$([ "$(rt_rc "$d/src/a.scm" "$d/src/b.scm")" = 0 ]; echo $?)"
judge "rule 1 (exempt): an empty source is an empty program, its round trip judged and passing" "$([ "$(rt_rc "$d/src/a.scm" "$d/src/empty.scm")" = 0 ]; echo $?)"
judge "rule 2: a planned file the run cannot read (its reading lost) fails the run" "$([ "$(rt_rc "$d/src/a.scm" "$d/src/gone.scm")" != 0 ]; echo $?)"
# rule 3: every corpus file round trips, so the failure is planted: b.scm's round trip reported failing (roundtrip-file redefined
# for that text alone), the run's exit status that of the judge with no known file
printf '%s\n' "$d/src/a.scm" "$d/src/b.scm" > "$d/w/files-x.txt"
r=$(ae -e "(require 'arbace.repr.scheme) (let [orig @#'arbace.repr.scheme/roundtrip-file]
  (prn (with-redefs [arbace.repr.scheme/roundtrip-file (fn ([t] (if (= t \"(display \\\"b\\\")\n\") {:full {:at 0}} (orig t))) ([t a] (orig t a)))]
         (#'arbace.repr.scheme/cmd-roundtrip [\"$d/w\"]))))" 2>&1 | tail -1)
judge "rule 3: a failing file fails the run (no known file to hide it)" "$([ "$r" = 1 ]; echo $?)"
judges_end
