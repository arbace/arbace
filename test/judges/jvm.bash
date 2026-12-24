#!/bin/bash
# repr/jvm's round trip (test/jvm/roundtrip.ae, judged by test/jvm/judge.ae) against queue 871's rules (test/judges/lib.bash):
# it holds all three, so its cases are caught at the base and here alike, and nothing changed. Rule 1: an empty class file is no
# class file (:unreadable), and the judge compares in one process the source's bytes with their print. Rule 2: a corpus's entry
# (its files, passes and the SHA-256 of the passing names) must be the record's: a lost row fails. Rule 3: a non-pass must be
# the record's [NAME RESULT REASON]: another result fails.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/jvm.ae
d=$scratch/jvm; mkdir -p "$d"; cd "$here" || exit 2
s=$(ae -e "(require 'arbace.repr.jvm) (prn (first (arbace.repr.jvm/roundtrip (byte-array 0))))" 2>&1 | tail -1)
judge "rule 1: an empty class file is $s" "$([ "$s" != :pass ]; echo $?)"
echo '[{:id :printer :title "t" :kind :deferred :results ["print-differs" "unreadable"] :match [#"."]}]' > "$d/classes.edn"
: > "$d/controls.tsv"
printf 'c/a.class\tpass\t\t10\t\nc/b.class\tprint-differs\tthe printed bytes differ\t20\t\nc/c.class\tpass\t\t30\t\n' > "$d/whole.tsv"
printf 'c/a.class\tpass\t\t10\t\nc/b.class\tprint-differs\tthe printed bytes differ\t20\t\n' > "$d/part.tsv"
printf 'c/a.class\tpass\t\t10\t\nc/b.class\tunreadable\ttruncated\t20\t\nc/c.class\tpass\t\t30\t\n' > "$d/other.tsv"
jj() { ae test/jvm/judge.ae "$1" "$d/controls.tsv" "$d/records.edn" "$d/classes.edn" "$d/attrs.txt" "${@:2}" c > "$d/out" 2>&1; echo $?; }
jj "$d/whole.tsv" --record > /dev/null
judge "rule 2: c/c.class recorded, the run has no line for it" "$([ "$(jj "$d/part.tsv")" != 0 ]; echo $?)"
judge "rule 3: c/b.class recorded :print-differs, now :unreadable (classed alike)" "$([ "$(jj "$d/other.tsv")" != 0 ]; echo $?)"
judge "control: the run as recorded passes" "$([ "$(jj "$d/whole.tsv")" = 0 ]; echo $?)"
# memo-sweep-1224: a class b2j found absent and defined since is the world's
judge "b2j: a class defined after b2j asked for it is no more absent" "$([ "$(ae -e "(require '[arbace.jvm.b2j.code :as code])
(binding [code/*peers* (constantly nil)] (let [a (code/absent? \"zz/Late\")] (eval '(defclass zz.Late (method ^:static ^int f [] (return 7)))) (prn a (code/absent? \"zz/Late\") (code/absent? \"zz/Never\"))))" 2>/dev/null | tail -1)" = "true false true" ]; echo $?)"
judges_end
