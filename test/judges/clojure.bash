#!/bin/bash
# repr/clojure's round trip held to queue 871's rules (test/judges/lib.bash): bin/repr-clojure roundtrip over fabricated trees.
# The judge already holds the three, no change: rule 1 is exempt by design (both halves translate in the judge's process, the
# original against the text that comes back: an empty source is an empty file's round trip); rule 2, the rows are the files the
# first half translated and its errors, and the file count is held to the known file's :counts (a lost file fails the count);
# rule 3, a known entry names its kind (:why), first differing line and name (known-matches?), so another kind of difference, a
# file that no longer comes back say, is new. test/repr/clojure/judge-test.bash's counts and known cases cover more of 2 and 3.
# JUDGES_BASE=REV: the in-process case against REV's arbace/repr/clojure.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/clojure.ae
d=$scratch/clj; mkdir -p "$d/two" "$d/empty1"
echo "(ns a.one) (def x 1)" > "$d/two/one.clj"; echo "(ns a.two) (def y 2)" > "$d/two/two.clj"; : > "$d/empty1/e.clj"
rt_rc() { "$here/bin/repr-clojure" roundtrip "$@" > "$d/out" 2>&1; echo $?; }
echo '{:c {} :counts {:c {:files 1 :one-way 0 :outside 0}}}' > "$d/k1.edn"
judge "rule 1 (exempt): an empty source comes back empty, an empty file's round trip" "$([ "$(rt_rc --known "$d/k1.edn" --corpus c "$d/empty1")" = 0 ]; echo $?)"
echo '{:c {} :counts {:c {:files 3 :one-way 0 :outside 0}}}' > "$d/k3.edn"
judge "rule 2: a file lost from the run (2 judged, 3 recorded) fails the count" "$([ "$(rt_rc --known "$d/k3.edn" --corpus c "$d/two")" = 1 ]; echo $?)"
r=$(ae -e "(require 'arbace.repr.clojure) (prn [(arbace.repr.clojure/known-matches? {:why :text :at \"line 2: a / b\"} {:why :text :at \"line 2: a / b\"})
  (arbace.repr.clojure/known-matches? {:why :text :at \"line 2: a / b\"} {:why :missing})
  (arbace.repr.clojure/known-matches? \"a bare reason\" {:why :missing})])" 2>&1 | tail -1)
judge "rule 3: a known :text entry excuses its difference and not the file missing; a bare reason excuses nothing ($r)" "$([ "$r" = '[true false false]' ]; echo $?)"
judges_end
