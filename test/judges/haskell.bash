#!/bin/bash
# repr/haskell's round-trip judges held to queue 871's rules (test/judges/lib.bash; after-tag 212 and 214): the tree level
# (compare-module, GHC's trees: the oracle tier), the interface level (compare-iface-module), the native reader's tree level
# (compare-forms-module, the gate's), a CPP module's view at the text level, and the known rows of every level (cmd-compare's
# and the three others', the same rule). JUDGES_BASE=REV: the cases against REV's arbace/repr/haskell.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/haskell.ae
d=$scratch/hs; mkdir -p "$d/o" "$d/c" "$d/w/o" "$d/w/c" "$d/p/p.trees"
for f in o/M.tree c/M.tree o/M.lines c/M.lines o/M.iface c/M.iface o/M.ae c/M.ae M.hs M.hs.view; do : > "$d/$f"; done
printf '(ns hs.M)\n(hs/module M [])\n' > "$d/w/o/M.ae"; cp "$d/w/o/M.ae" "$d/w/c/M.ae"
printf 'HsModule\n  name M\n' > "$d/w/o/M.tree"; cp "$d/w/o/M.tree" "$d/w/c/M.tree"
st() { ae -e "(require 'arbace.repr.haskell) (prn (:status $1))" 2>&1 | tail -1; }
# rule 1: two empty sides
s=$(st "(arbace.repr.haskell/compare-module \"$d/o/M.tree\" \"$d/c/M.tree\" \"$d/o/M.lines\" \"$d/c/M.lines\")")
judge "rule 1, the tree level: two empty trees and lines are $s" "$([ "$s" != :ok ]; echo $?)"
s=$(st "(arbace.repr.haskell/compare-module \"$d/w/o/M.tree\" \"$d/w/c/M.tree\" \"$d/w/o/none.lines\" \"$d/w/c/none.lines\")")
judge "rule 1, the tree level: equal trees, both lines missing, is $s" "$([ "$s" != :ok ]; echo $?)"
s=$(st "(arbace.repr.haskell/compare-iface-module \"$d/o/M.iface\" \"$d/c/M.iface\" \"$d/M.hs\" nil \"M.hs\" :lines)")
judge "rule 1, the interface level: two empty interfaces are $s" "$([ "$s" != :ok ]; echo $?)"
s=$(st "(arbace.repr.haskell/compare-forms-module {:modules {\"p/M.hs\" {:out \"$d/o/M.ae\"}}} {:modules {\"p/M.hs\" {:out \"$d/c/M.ae\"}}} \"p/M.hs\")")
judge "rule 1, the native tree level: two reads with no forms are $s" "$([ "$s" != :ok ]; echo $?)"
s=$(st "(arbace.repr.haskell/compare-text \"$d/M.hs\" \"$d/M.hs.view\" nil nil nil nil)")
judge "rule 1, the text level: an empty print against an empty CPP view is $s" "$([ "$s" != :ok ]; echo $?)"
# the controls: equal sides with text still pass, and an empty source printed empty is an empty module's round trip
s=$(st "(arbace.repr.haskell/compare-forms-module {:modules {\"p/M.hs\" {:out \"$d/w/o/M.ae\"}}} {:modules {\"p/M.hs\" {:out \"$d/w/c/M.ae\"}}} \"p/M.hs\")")
judge "control: two equal reads are $s" "$([ "$s" = :ok ]; echo $?)"
# decision (c)'s guard (the user, 2026-12-21): a module's forms hold its ns and hs/module (the native reader gives both for every
# module, an empty or comment-only one too: hs/module nil, checked 2026-12-21); forms without them are no module's reading
mkdir -p "$d/nm/o" "$d/nm/c" "$d/ns/o" "$d/ns/c" "$d/em/o" "$d/em/c"
printf '(hs/data T [])
' > "$d/nm/o/M.ae"; cp "$d/nm/o/M.ae" "$d/nm/c/M.ae"
printf '(ns hs.M)
(hs/data T [])
' > "$d/ns/o/M.ae"; cp "$d/ns/o/M.ae" "$d/ns/c/M.ae"
printf '(ns hs.main.Empty (:require [arbace.haskell :as hs]))
(hs/module nil :file "Empty.hs" :positions :lines)
' > "$d/em/o/M.ae"; cp "$d/em/o/M.ae" "$d/em/c/M.ae"
fm() { st "(arbace.repr.haskell/compare-forms-module {:modules {\"p/M.hs\" {:out \"$d/$1/o/M.ae\"}}} {:modules {\"p/M.hs\" {:out \"$d/$1/c/M.ae\"}}} \"p/M.hs\")"; }
s=$(fm nm)
judge "(c), the native tree level: two equal reads with no ns nor hs/module are $s" "$([ "$s" = :original-no-module ]; echo $?)"
s=$(fm ns)
judge "(c), the native tree level: two equal reads with an ns and no hs/module are $s" "$([ "$s" = :original-no-module ]; echo $?)"
s=$(fm em)
judge "control: an empty module's two reads (ns and hs/module nil, as the native reader gives them) are $s" "$([ "$s" = :ok ]; echo $?)"
s=$(st "(arbace.repr.haskell/compare-text \"$d/M.hs\" \"$d/o/M.tree\" nil nil nil nil)")
judge "control: an empty source printed empty is $s" "$([ "$s" = :ok ]; echo $?)"
# rule 2 holds: every level's rows are the corpus's planned modules. M's trees are equal; N's job left nothing: a failing row
echo '{:packages [{:name "p" :modules {M "M.hs" N "N.hs"}}]}' > "$d/corpus2.edn"
mkdir -p "$d/r2/o/p" "$d/r2/c/p.trees"; cp "$d/w/o/M.tree" "$d/r2/o/p/M.hs.tree"; cp "$d/w/o/M.tree" "$d/r2/c/p.trees/M.hs.tree"
printf 'M 1 1\n' > "$d/r2/o/p/M.hs.lines"; cp "$d/r2/o/p/M.hs.lines" "$d/r2/c/p.trees/M.hs.lines"
ae -m arbace.repr.haskell compare --corpus "$d/corpus2.edn" --orig "$d/r2/o" --cand "$d/r2/c" --known "$d/none" > "$d/out2" 2>&1; s=$?
judge "rule 2 (held): a planned module whose job left no tree fails the run (exit $s: $(grep -o '[0-9]* modules, [0-9]* equal' "$d/out2"))" "$([ $s = 1 ] && grep -q '2 modules, 1 equal' "$d/out2"; echo $?)"
# rule 3: a known row names its status. Module p/M.hs: no trees at all (:no-original, a death before the helper wrote them)
echo '{:packages [{:name "p" :modules {M "M.hs"}}]}' > "$d/corpus.edn"
cmp_known() { # KNOWN-VALUE: cmd-compare's exit status with p/M.hs listed so
  echo "{\"p/M.hs\" $1}" > "$d/known.edn"
  ae -m arbace.repr.haskell compare --corpus "$d/corpus.edn" --orig "$d/none" --cand "$d/none" --known "$d/known.edn" > "$d/out" 2>&1
  echo $?
}
judge "rule 3: a row listed by its reason alone (no status) does not hide :no-original" "$([ "$(cmp_known '"the reason"')" = 1 ]; echo $?)"
judge "rule 3: a row known as :differs does not hide :no-original" "$([ "$(cmp_known '{:status :differs :reason "r"}')" = 1 ]; echo $?)"
judge "control: a row known as :no-original passes" "$([ "$(cmp_known '{:status :no-original :reason "r"}')" = 0 ]; echo $?)"
# F4 (queue 871's round 3, item 300; decision (a)'s addition, the user 2026-12-21): a known row may name the result's :detail
# (a regular expression), and every "known" line prints the result's detail. Module p/M.hs's conversion in mode :full refuses
# with a NEW error (the review's p300 reproduction: the text level's :convert row, which no other level covers at the gate)
d4=$scratch/hs-f4; mkdir -p "$d4/src/p" "$d4/cand/p" "$d4/views" "$d4/trees"
echo 'module M where' > "$d4/src/p/M.hs"; cp "$d4/src/p/M.hs" "$d4/cand/p/M.hs"
echo '{:packages [{:name "p" :dir "p" :modules {M "M.hs"}}]}' > "$d4/corpus.edn"
echo '{:modules {"p/M.hs" {:status :error :error "a NEW failure: the converter drops a deriving clause and its check throws"}}}' > "$d4/forms.edn"
text_known() { # KNOWN-VALUE: compare-text's exit status with p/M.hs listed so, its output in $d4/out
  echo "{\"p/M.hs\" $1}" > "$d4/known.edn"
  ae -m arbace.repr.haskell compare-text --corpus "$d4/corpus.edn" --src "$d4/src" --views "$d4/views" --cand "$d4/cand" \
    --trees "$d4/trees" --known "$d4/known.edn" --forms-report "$d4/forms.edn" > "$d4/out" 2>&1
  echo $?
}
judge "F4: a row known as :error with the old error's :detail does not hide a new error of that status" \
  "$([ "$(text_known '{:status :error :reason "r" :detail "the module.s text is another file.s"}')" = 1 ] && grep -q '^KNOWN WITH :detail' "$d4/out"; echo $?)"
judge "F4: the known line prints the result's detail (a row known by its status alone)" \
  "$([ "$(text_known '{:status :error :reason "r"}')" = 0 ] && grep -q '^known p/M.hs .*a NEW failure: the converter drops' "$d4/out"; echo $?)"
judge "control: a row whose :detail the new error matches passes" \
  "$([ "$(text_known '{:status :error :reason "r" :detail #"^a NEW failure"}')" = 0 ]; echo $?)"
judges_end
