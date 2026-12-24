#!/bin/bash
# repr-c's controls are not left on a subject the run holds (fail-open-3-1222, the sweep's item 1; main's rule: every step of the
# final proof must be able to fail). The token, tree and round-trip controls (arbace.repr.c.ppcheck, parsecheck, rtcheck) were
# :left, and passed, when the subject's dump, row or own reason was missing, its corpus in the run: a subject that no longer read,
# crashed or lost its row left its control unjudged for good. Now such a control is :unjudged and fails; one whose corpus is not in
# the run, or whose subject a partial run (--only) does not hold, stays left. And c-tokens-ref (REPR_C_PP_JUDGE=own): a known
# entry's :ref :differs passes by its class only where the reference ran. The judges on planted work directories (stage 0).
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-repr-c-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-repr-c-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"
# W: corpus a (in the run, the subject a/s.c missing from its lists and rows), corpus b (the reference's); P: a partial run of a
W=$t/w; P=$t/p
for d in "$W" "$P"; do mkdir -p "$d/a" "$d/b"; for c in a b; do echo '[]' > "$d/$c/files.edn"; : > "$d/$c/forms.tsv"; echo "$t" > "$d/$c/base.txt"; done; done
echo other.c > "$P/a/only.txt"
C='{:subject "a/s.c" :reference "b/r.c" :level :lex :id "x"}'
(cd "$here" && arbace_tool -e "(do (require 'arbace.repr.c.ppcheck 'arbace.repr.c.parsecheck 'arbace.repr.c.rtcheck)
  (let [tok (resolve 'arbace.repr.c.ppcheck/token-control-result) tree (resolve 'arbace.repr.c.parsecheck/tree-control-result)
        rt (resolve 'arbace.repr.c.rtcheck/roundtrip-control-result) tx (resolve 'arbace.repr.c.rtcheck/text-control-result)
        own (resolve 'arbace.repr.c.rtcheck/own-control-result) c $C]
    (doseq [[w ids tag] [[\"$W\" [\"a\" \"b\"] \"whole\"] [\"$P\" [\"a\" \"b\"] \"partial\"] [\"$W\" [\"b\"] \"notrun\"]]]
      (println tag \"tok\" (tok w ids #{\"lex\" \"pp\"} {} c))
      (println tag \"tree\" (tree w ids c))
      (println tag \"rt\" (rt w ids {} c))
      (println tag \"forms\" (tx w ids {} (assoc c :level :roundtrip-forms)))
      (println tag \"own\" (own w ids c)))))") > "$t/o" 2>&1
want="whole tok :unjudged
whole tree :unjudged
whole rt :unjudged
whole forms :unjudged
whole own :unjudged
partial tok :left
partial tree :left
partial rt :left
partial forms :left
partial own :left
notrun tok :left
notrun tree :left
notrun rt :left
notrun forms :left
notrun own :left"
got=$(grep -E '^(whole|partial|notrun) ' "$t/o")
[ "$got" = "$want" ] && ok "the five judges: a held subject missing is :unjudged; a partial run without it, or its corpus not run, :left" \
  || no "the judges: $(diff <(echo "$want") <(echo "$got") | head; grep -i 'error\|exception' "$t/o" | head -3)"
f=$here/arbace/repr/c
[ "$(grep -c ':when (#{:passes :not-judged :unjudged} v)' "$f/ppcheck.ae" "$f/rtcheck.ae" | awk -F: '{ s += $2 } END { print s }')" = 3 ] \
  && grep -q ':when (#{:passes :unmutated :unjudged} v)' "$f/rtcheck.ae" && ok "an :unjudged control is a failing row in control-rows, roundtrip-, text- and own-controls" \
  || no "an :unjudged control is not a failing row everywhere"
grep -q '(and k (ref-judge?) (nil? (ref-digest d nm base)))' "$f/ppcheck.ae" && grep -q '"the reference did not run: its :ref :differs not shown"' "$f/ppcheck.ae" \
  && ok "c-tokens-ref: a :ref :differs entry with no reference run differs" || no "c-tokens-ref: :ref :differs unchecked"
echo "fail-open-repr-c-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
