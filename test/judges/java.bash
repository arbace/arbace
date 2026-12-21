#!/bin/bash
# repr/java's round-trip judge held to queue 871's rules (test/judges/lib.bash; after-tag 214 and 215): compare-forms (F1's
# converted files against F2's, the forms and ae levels), compare-text's record level, and -main's verdict against the
# reference (CORPUS.edn) and the known rows (CORPUS-known.edn). JUDGES_BASE=REV: the cases against REV's
# arbace/repr/java/roundtrip.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/java/roundtrip.ae
d=$scratch/java; mkdir -p "$d/e1" "$d/e2" "$d/f1" "$d/f2" "$d/g1" "$d/g2" "$d/full" "$d/lines"
printf ';; read from p/A.java\n' > "$d/e1/A.ae"; cp "$d/e1/A.ae" "$d/e2/A.ae"
printf ';; read from p/A.java\n(defclass A)\n' > "$d/f1/A.ae"; cp "$d/f1/A.ae" "$d/f2/A.ae"; cp "$d/f1/A.ae" "$d/g1/A.ae"
printf ';; read from p/A.java\n' > "$d/full/A.ae"; cp "$d/full/A.ae" "$d/lines/A.ae"
ev() { ae -e "(require 'arbace.repr.java.roundtrip) (prn $1)" 2>&1 | tail -1; }
# rule 1: two converted files with no forms
s=$(ev "(:forms (get (arbace.repr.java.roundtrip/compare-forms \"$d/e1\" \"$d/e2\") \"A.ae\"))")
judge "rule 1, the forms level: two files with no forms are $s" "$([ "$s" != :pass ]; echo $?)"
s=$(ev "(:record (get (arbace.repr.java.roundtrip/compare-text \"$d/full\" \"$d/lines\" \"$d/none\" \"$d/none\" nil) \"A.ae\"))")
judge "rule 1, the text level's record: two files with no forms are $s" "$([ "$s" != :pass ]; echo $?)"
s=$(ev "(:forms (get (arbace.repr.java.roundtrip/compare-forms \"$d/f1\" \"$d/f2\") \"A.ae\"))")
judge "control: two files with the same forms are $s" "$([ "$s" = :pass ]; echo $?)"
run() { # F1 F2 REFERENCE-RESULTS KNOWN: compare's exit status
  printf '{:corpus "x" :summary {} :results [%s]}\n' "$3" > "$d/ref.edn"; printf '%s\n' "$4" > "$d/known.edn"
  ae -m arbace.repr.java.roundtrip compare --corpus x --f1 "$1" --f2 "$2" --out "$d/out.edn" --known "$d/known.edn" \
    --reference "$d/ref.edn" > "$d/log" 2>&1
  echo $?
}
# rule 2: the reference records A.ae and B.ae; the read (F1) left B.ae out
judge "rule 2: a file the reference records and the run lacks fails" \
  "$([ "$(run "$d/f1" "$d/f2" '[:file "A.ae" {:forms :pass :ae :pass}] [:file "B.ae" {:forms :pass :ae :pass}]' '')" = 1 ]; echo $?)"
judge "control: the run judges every file the reference records" \
  "$([ "$(run "$d/f1" "$d/f2" '[:file "A.ae" {:forms :pass :ae :pass}]' '')" = 0 ]; echo $?)"
# rule 3: A.ae known and recorded as :fail at both levels; now its print is missing (F2 lacks it)
judge "rule 3: a file known and recorded as :fail does not hide :missing" \
  "$([ "$(run "$d/g1" "$d/g2" '[:file "A.ae" {:forms :fail :ae :fail}]' '[:file "A.ae" [:forms :ae] "r"]')" = 1 ]; echo $?)"
judge "control: a file known and recorded as :missing passes" \
  "$([ "$(run "$d/g1" "$d/g2" '[:file "A.ae" {:forms :missing :ae :missing}]' '[:file "A.ae" [:forms :ae] "r"]')" = 0 ]; echo $?)"
# rule 1, the classes level (the review of 871, F8): javac's class files of the original (C1) and of the print (C2), two
# runs' files; two empty A.class are no equal pair
mkdir -p "$d/cf/p" "$d/c1/p" "$d/c2/p" "$d/k1/p" "$d/k2/p"
printf ';; read from p/A.java\n(in-ns (quote p))\n(defclass A)\n' > "$d/cf/p/A.ae"
: > "$d/c1/p/A.class"; : > "$d/c2/p/A.class"; printf '\312\376\272\276' > "$d/k1/p/A.class"; cp "$d/k1/p/A.class" "$d/k2/p/A.class"
s=$(ev "(:classes (get (arbace.repr.java.roundtrip/compare-classes \"$d/cf\" \"$d/c1\" \"$d/c2\" []) \"p/A.ae\"))")
judge "rule 1, the classes level: two empty class files are $s" "$([ "$s" = :fail ]; echo $?)"
s=$(ev "(:classes (get (arbace.repr.java.roundtrip/compare-classes \"$d/cf\" \"$d/k1\" \"$d/k2\" []) \"p/A.ae\"))")
judge "control: two equal class files with bytes are $s" "$([ "$s" = :pass ]; echo $?)"
judges_end
