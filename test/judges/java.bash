#!/bin/bash
# repr/java's round-trip judge held to queue 871's rules (test/judges/lib.bash; after-tag 214 and 215): compare-forms (F1's
# converted files against F2's, the forms and ae levels), compare-text's record level, and -main's verdict against the
# reference (CORPUS.edn) and the known rows (CORPUS-known.edn); (c)'s guard, and the reader's unit form for every file
# (queue 871, item 324, ruled by the user 2026-12-21), with repr/java's read without javac and its printer on stage 0; the
# unnamed package's namespace file `_.ae` (item 338, ruled by the user 2026-12-21), its files loaded through it.
# JUDGES_BASE=REV: the cases against REV's arbace/repr/java/roundtrip.ae, names.ae (the unit form's writer), print.ae, convert.ae and
# arbace/repr/java.ae (write-output, which writes the namespace files).
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/java/{roundtrip,names,print,convert}.ae arbace/repr/java.ae
d=$scratch/java; mkdir -p "$d/e1" "$d/e2" "$d/f1" "$d/f2" "$d/g1" "$d/g2" "$d/full" "$d/lines"
printf ';; read from p/A.java\n' > "$d/e1/A.ae"; cp "$d/e1/A.ae" "$d/e2/A.ae"
printf ';; read from p/A.java\n(in-ns (quote p))\n(defclass A)\n' > "$d/f1/A.ae"; cp "$d/f1/A.ae" "$d/f2/A.ae"; cp "$d/f1/A.ae" "$d/g1/A.ae"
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
# (c)'s guard (item 324): the reader writes a unit form for every file (a package's (in-ns 'p), the unnamed package's
# (in-ns '_), a module's defmodule, a package's namespace file's ns), so a side without one is no reading, even equal to
# the other side (one process's sides)
mkdir -p "$d/n1" "$d/n2" "$d/p1" "$d/p2" "$d/nfull" "$d/nlines" "$d/u1"
printf ';; read from A.java\n(defclass A)\n' > "$d/n1/A.ae"
for x in n2 p2 nfull nlines; do cp "$d/n1/A.ae" "$d/$x/A.ae"; done
printf ';; read from A.java\n(in-ns (quote _))\n(defclass A)\n' > "$d/p1/A.ae"; cp "$d/p1/A.ae" "$d/u1/A.ae"
printf ';; read from module-info.java\n(defmodule m)\n' > "$d/u1/module-info.ae"
printf ';; the namespace of p\n(ns p)\n(load "p/A")\n' > "$d/u1/p.ae"
s=$(ev "(let [r (get (arbace.repr.java.roundtrip/compare-forms \"$d/n1\" \"$d/n2\") \"A.ae\")] [(:forms r) (:forms-why r)])")
judge "guard: F1 and F2 equal, with no unit form, are $s" "$([ "$s" = '[:fail :original-no-unit]' ]; echo $?)"
s=$(ev "(let [r (get (arbace.repr.java.roundtrip/compare-forms \"$d/p1\" \"$d/p2\") \"A.ae\")] [(:forms r) (:forms-why r)])")
judge "guard: F2 without the unit form F1 has is $s" "$([ "$s" = '[:fail :printed-no-unit]' ]; echo $?)"
s=$(ev "(:record (get (arbace.repr.java.roundtrip/compare-text \"$d/nfull\" \"$d/nlines\" \"$d/none\" \"$d/none\" nil) \"A.ae\"))")
judge "guard, the text level's record: two equal files with no unit form are $s" "$([ "$s" = :fail ]; echo $?)"
s=$(ev "(mapv (comp :forms val) (arbace.repr.java.roundtrip/compare-forms \"$d/u1\" \"$d/u1\"))")
judge "control: the unit forms (in-ns '_), defmodule and ns pass: $s" "$([ "$s" = '[:pass :pass :pass]' ]; echo $?)"
# item 324: an empty and a comment-only file of the unnamed package read to its unit form, and so does a class of it; each
# round-trips, at the forms level (read, print, read: the same forms) and at mode :full's text (the source byte for byte)
r=$d/r; mkdir -p "$r/src"
: > "$r/src/Empty.java"; printf '// a comment only\n/* a block */\n' > "$r/src/Comment.java"
printf 'class D {\n    int x;\n}\n' > "$r/src/D.java"
ae -m arbace.repr.java read --no-javac "$r/f1" "$r/src" > "$r/read-f1.log" 2>&1
ae -m arbace.repr.java.print --quiet --layout lines "$r/f1" "$r/java" > "$r/print-lines.log" 2>&1
ae -m arbace.repr.java read --no-javac "$r/f2" "$r/java" > "$r/read-f2.log" 2>&1
ae -m arbace.repr.java read --no-javac --full "$r/full" "$r/src" > "$r/read-full.log" 2>&1
ae -m arbace.repr.java.print --quiet "$r/full" "$r/fjava" > "$r/print-full.log" 2>&1
for n in Empty Comment D; do
  judge "item 324: $n.java reads to the unnamed package's unit form" "$(grep -qx "(in-ns '_)" "$r/f1/$n.ae"; echo $?)"
done
s=$(ev "(into (sorted-map) (for [[p r] (arbace.repr.java.roundtrip/compare-forms \"$r/f1\" \"$r/f2\")] [p (:forms r)]))")
judge "item 324: the three, and their namespace file _.ae (item 338), round-trip at the forms level: $s" \
  "$([ "$s" = '{"Comment.ae" :pass, "D.ae" :pass, "Empty.ae" :pass, "_.ae" :pass}' ]; echo $?)"
for n in Empty Comment; do
  judge "item 324: mode :full prints $n.java back byte for byte" "$(cmp -s "$r/src/$n.java" "$r/fjava/$n.java"; echo $?)"
done
judge "control: mode :full prints D.java back byte for byte" "$(cmp -s "$r/src/D.java" "$r/fjava/D.java"; echo $?)"
# item 338 (ruled by the user 2026-12-21, "A `_` namespace file"): the reader writes the unnamed package's namespace file,
# `_.ae` at the top, `(ns _)` then a load per file, as it writes a package's `p.ae`; so a file under `(in-ns '_)` loads
# through it with no `(ns _)` beforehand, as a package's file through its own (without it, "Unable to resolve symbol:
# defclass"). A file `_.java` of the unnamed package keeps its forms, `__class.ae` (the name taken, as out-file-name's
# `_class`); a module's file is of no package, and no namespace file loads it.
l=$d/l; mkdir -p "$l/src/p" "$l/m"
printf 'package p;\npublic class A {\n    public static int one() { return 1; }\n}\n' > "$l/src/p/A.java"
printf 'public class D {\n    public static int two() { return 2; }\n}\n' > "$l/src/D.java"
printf 'class U {\n    public static int three() { return 3; }\n}\n' > "$l/src/_.java"
printf 'module m {\n}\n' > "$l/m/module-info.java"
ae -m arbace.repr.java read --no-javac "$l/f" "$l/src" > "$l/read.log" 2>&1
ae -m arbace.repr.java read --no-javac "$l/fm" "$l/m" > "$l/read-m.log" 2>&1
# call NS CLASS METHOD: load-file of NS's namespace file in a fresh stage 0, the read's forms on the path, then the class
# NS maps called (a public static method without arguments, through reflection)
call() {
  ARBACE_PATH=$l/f:$apath "$exe" -e "(load-file \"$l/f/$1.ae\") (let [c (ns-resolve '$1 '$2)] (prn (if (class? c)
    (.invoke (.getMethod ^Class c \"$3\" (make-array Class 0)) nil (object-array 0)) [:unresolved c])))" 2>&1 | tail -1
}
s=$(call p A one)
judge "control: a package's file loads through its namespace file p.ae, with no (ns p) beforehand: A.one() is $s" \
  "$([ "$s" = 1 ]; echo $?)"
s=$(call _ D two)
judge "item 338: a file of the unnamed package loads through its namespace file _.ae, with no (ns _) beforehand: D.two() is $s" \
  "$([ "$s" = 2 ]; echo $?)"
s=$(call _ U three)
judge "item 338: a file _.java of the unnamed package keeps its forms, __class.ae, loaded by _.ae: U.three() is $s" \
  "$([ "$s" = 3 ]; echo $?)"
# load-java (arbace.repr.java.load: each package defined through its namespace file) of a file of the unnamed package:
# the namespaces it defined, and D.two()
mkdir -p "$l/tmp"
s=$(TMPDIR=$l/tmp ae -e "(require 'arbace.repr.java.load) (let [n (arbace.repr.java.load/load-java \"$l/src/D.java\")
  c (some-> (find-ns '_) (ns-resolve 'D))] (prn [n (when (class? c) (.invoke (.getMethod ^Class c \"two\" (make-array Class 0))
  nil (object-array 0)))]))" 2>&1 | tail -1)
judge "item 338: load-java of a file of the unnamed package defines its class through _.ae: $s" "$([ "$s" = '[[_] 2]' ]; echo $?)"
s=$(cd "$l/fm" && ls *.ae | tr '\n' ' ')
judge "control: a module's file alone gets no namespace file: $s" "$([ "$s" = 'module-info.ae ' ]; echo $?)"
# two files that go to one name: refused by name, nothing written (until then one was lost and `_.ae` loaded the other twice):
# `_.java` beside `__class.java`, and a file `p.java` of the unnamed package beside a package p, whose namespace file is p.ae
for t in one two; do
  mkdir -p "$l/$t/p"; printf 'class V {\n}\n' > "$l/$t/$([ $t = one ] && echo _ || echo p).java"
done
printf 'class W {\n}\n' > "$l/one/__class.java"; cp "$l/src/p/A.java" "$l/two/p/"
for t in one two; do
  ae -m arbace.repr.java read --no-javac "$l/f$t" "$l/$t" > "$l/read-$t.log" 2>&1; st=$?
  p=$([ $t = one ] && echo __class.ae || echo p.ae)
  judge "files that go to one name are refused by name, nothing written: $p ($st)" \
    "$([ $st != 0 ] && grep -q "files that go to one name: $p from .*$t/.* and " "$l/read-$t.log" && [ ! -e "$l/f$t" ]; echo $?)"
done
# `_` is a keyword since Java 9: no package's name and no type's (until then `package _;` became the unnamed package's form)
while IFS='|' read -r t what text; do
  mkdir -p "$l/$t"; printf '%b' "$text" > "$l/$t/K.java"
  ae -m arbace.repr.java read --no-javac "$l/f$t" "$l/$t" > "$l/read-$t.log" 2>&1; st=$?
  judge "_ as a name is refused by name: $what ($st)" \
    "$([ $st != 0 ] && grep -qF "$what: _ is a keyword, no name" "$l/read-$t.log" && [ ! -e "$l/f$t/K.ae" ] && [ ! -e "$l/f$t/a" ]; echo $?)"
done <<'NAMES'
k1|package _|package _;\nclass K {\n}\n
k2|package a._.b|package a._.b;\nclass K {\n}\n
k3|class _|class _ {\n}\n
k4|class _|class K {\n  interface _ {\n  }\n}\n
NAMES
# memo-sweep-1224: a class path's file rewritten between two runs of one process is read again; within a run the class keeps its symbol
judges_overlay arbace/repr/java/decls.ae
mkdir -p "$scratch/classpath"
cat > "$scratch/classpath.ae" <<'X'
(require '[arbace.repr.java.decls :as d] '[arbace.repr.jvm :as jvm])
(let [dir (first *command-line-args*)
      put (fn [super] (java.nio.file.Files/write (.toPath (java.io.File. (str dir "/A.class")))
                        ^bytes (jvm/assemble (list 'jvm/class {:minor 0 :major 52 :access 0x0021 :this "A" :super super :interfaces []}))
                        (make-array java.nio.file.OpenOption 0)))
      run (fn [] (d/registry {:class-dirs [dir]}))
      super-of (fn [reg] (:flat (:c (d/supertype (d/ctype (d/class-named reg "A"))))))
      r1 (do (put "java/lang/Object") (run)) a (super-of r1)
      _ (put "java/lang/Thread")]
  (println a (super-of r1) (super-of (run)))
  (flush) (System/exit 0))
X
ae "$scratch/classpath.ae" "$scratch/classpath" > "$scratch/classpath.out" 2>&1
judge "a class path's class rewritten between two runs answers as it was" \
  "$([ "$(tail -1 "$scratch/classpath.out")" = "java.lang.Object java.lang.Object java.lang.Thread" ]; echo $?)"
# java-marks-1224 (JF5 (b), the user 2026-12-24): a member of mode :full renamed from Aa to BB, names of one String.hashCode, prints
# as its form says, not as its recorded text; so does a class so renamed. Unedited, the file prints back byte for byte. The mutant is
# (Also a string whose lone surrogate alone is edited: UTF-8 writes ? for any.)
# the 32-bit mark of before: the edited file prints as the old text under it. A record with such marks (numbers) is no mark: its
# forms are printed anew, edited or not.
judges_overlay arbace/repr/java/full.ae
k=$d/kept; mkdir -p "$k/src"
printf 'class T {\n    static   int Aa = 0x1;\n    int  two() { return   2; }\n    static class   Aa { }\n    static   String lone = "\\ud800x";\n}\n' > "$k/src/T.java"
ae -m arbace.repr.java read --no-javac --full "$k/full" "$k/src" > "$k/read.log" 2>&1
cat > "$k/kept.ae" <<'X'
(require '[arbace.repr.java.full :as full] '[arbace.repr.java.print :as p] '[arbace.string :as str])
(let [[f src out] *command-line-args*
      t (slurp f) java (slurp src)
      edited (fn [t re to] (str/join "\n" (map #(if (str/includes? % ":java/file") % (str/replace % re to)) (str/split t #"\n" -1))))
      edit (fn [t] (edited t #"\bAa\b" "BB"))
      lone (edited t #"(?i)\\ud800" (str/re-quote-replacement "\\ud801"))
      n (atom 0)
      ;; the forms as read, each mark's 32-bit one; a text's marks replaced by those, written as W writes them
      ms (into {} (for [x (full/positioned (read-string (str "[" t "\n]")))]
                    [(nth (full/span x) 2) (binding [full/*fault* "hash32"] (full/form-mark x))]))
      old (fn [t w] (str/replace t #"\"sha256:[0-9a-f]{64}\"" (fn [m] (w (ms (read-string m))))))
      pr (fn [t] (let [d (str out "/" (swap! n inc))]
                   (.mkdirs (java.io.File. (str d "/in"))) (spit (str d "/in/T.ae") t)
                   (p/print-units (p/load-units [(str d "/in")]) [] (str d "/java") :quiet true)
                   (slurp (str d "/java/T.java"))))
      e (pr (edit t))
      hash (fn [t] (old t pr-str)) number (fn [t] (old t identity))
      anew (pr (number t)) anew-e (pr (number (edit t)))]
  (println (= java (pr t))
           (and (str/includes? e "BB = ") (str/includes? e "class BB") (not (str/includes? e "Aa")) (str/includes? e "int  two() { return   2; }"))
           (binding [full/*fault* "hash32"] (= java (pr (hash (edit t)))))
           (and (not= java anew) (str/includes? anew "Aa = ") (not (str/includes? anew "return   2")))
           (and (str/includes? anew-e "BB = ") (not (str/includes? anew-e "Aa")))
           (and (not= lone t) (boolean (re-find #"(?i)\\ud801x" (pr lone))))))
(flush) (System/exit 0)
X
ae "$k/kept.ae" "$k/full/T.ae" "$k/src/T.java" "$k/out" > "$k/kept.out" 2>&1
s=$(tail -1 "$k/kept.out")
judge "mode :full: as read; Aa edited to BB; the mutant's old text; old marks printed anew, as read and edited; a lone surrogate edited: $s" \
  "$([ "$s" = "true true true true true true" ]; echo $?)"
judges_end
