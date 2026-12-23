#!/bin/bash
# oi's checks can fail on what they did not run (fail-open-1222, main's rule: every step of the final proof must be able to fail). The
# steps oi-essential (`bin/oi check --only-list test/ocaml/essential-check.txt`), oi-check (`bin/oi check {only}`) and oi-aot.
#  - bin/oi's need_selection: an id the --only-list names that the corpus no longer holds fails by name (select_from dropped it
#    unsaid; only an empty selection failed)
#  - test/ocaml/oi_check.ae and o2j_check.ae judge: a planned run program (the selection's, else the corpus's) with no row in
#    check.tsv fails ("MISSING"); until now a selection judged its runs' ids alone, so it passed; a run of nothing fails
#  - their controls: a control whose subject was planned and has no run fails ("control not run"); one outside the plan is left
# Planted corpus, check.tsv and references, no program run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-oi-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-oi-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }

# ---- need_selection
eval "$(fn die "$here/bin/oi")"; eval "$(fn need_selection "$here/bin/oi")"
printf 'a\trun\nb\trun\n' > "$t/sel.tsv"; printf '# a list\na\nb  # a note\n' > "$t/list"
(ONLY= ONLY_LIST=$t/list need_selection "$t/sel.tsv") 2> "$t/e" && ok "need_selection: a list the corpus holds passes" || no "need_selection: $(cat "$t/e")"
printf 'a\ngone\n' > "$t/list"
(ONLY= ONLY_LIST=$t/list need_selection "$t/sel.tsv") 2> "$t/e" && no "need_selection: a listed id the corpus lacks passed" \
  || { grep -q 'does not hold: gone$' "$t/e" && ok "need_selection: a listed id the corpus lacks fails by name" || no "need_selection: not named: $(cat "$t/e")"; }

# ---- the judges on a planted corpus: a and b to run, a has a row, b none
mk() { # DIR: corpus, references, results, classes, controls
  mkdir -p "$1"
  printf 'a\trun\nb\trun\nc\tclass\ta header class\n' > "$1/corpus.tsv"
  printf '[{:test "a" :ocamlc {:status "0" :sha256 "S"}} {:test "b" :ocamlc {:status "0" :sha256 "T"}}]\n' > "$1/refs.edn"
  printf '[["a" "pass" ""] ["b" "pass" ""] ["c" "class" "a header class"]]\n' > "$1/results.edn"
  echo '[]' > "$1/classes.edn"
  printf 'judge results.edn ctl-b b a\n' > "$1/controls.txt"
  printf 'a\trun\nb\trun\n' > "$1/selected.tsv"
}
judge() { # SCRIPT DIR MODE [OI-ROWS]
  (cd "$2" && env -u OI_OWN OI_SELECTED=$2/selected.tsv "$ARBACE_HOST_EXE" "$here/test/ocaml/$1" "$3" "$2/check.tsv" "$2/corpus.tsv" "$2/refs.edn" ${4:+"$4"} "$2/results.edn" "$2/classes.edn") > "$t/j.out" 2>&1
}
d=$t/oi; mk "$d"; printf 'a\t0\tS\t1\t0.1\t\n' > "$d/check.tsv"
judge oi_check.ae "$d" judge-only && no "oi_check: a selected program with no row passed" \
  || { grep -q '^MISSING b: to run' "$t/j.out" && ok "oi_check: a selected program with no row fails by name" || no "oi_check: $(tail -4 "$t/j.out")"; }
printf 'a\t0\tS\t1\t0.1\t\nb\t0\tT\t1\t0.1\t\n' > "$d/check.tsv"
judge oi_check.ae "$d" judge-only; { ! grep -q 'MISSING\|control not run\|Execution error' "$t/j.out" && grep -q 'control ctl-b (b against a' "$t/j.out"; } \
  && ok "oi_check: a selection with every row has no MISSING and its control is judged" || no "oi_check: a whole selection: $(tail -4 "$t/j.out")"
printf 'a\trun\n' > "$d/selected.tsv"; printf 'a\t0\tS\t1\t0.1\t\n' > "$d/check.tsv"
judge oi_check.ae "$d" judge-only; grep -q 'control ctl-b: left' "$t/j.out" && ! grep -q '^MISSING' "$t/j.out" \
  && ok "oi_check: a control whose subject the selection leaves out is left" || no "oi_check: outside the plan: $(tail -4 "$t/j.out")"
printf 'a\trun\nb\trun\n' > "$d/selected.tsv"; : > "$d/check.tsv"; : > "$d/selected.tsv"
judge oi_check.ae "$d" judge-only && no "oi_check: no program judged passed" \
  || { grep -q 'no program judged' "$t/j.out" && ok "oi_check: a run of nothing fails" || no "oi_check: empty: $(tail -4 "$t/j.out")"; }
d=$t/o2j; mk "$d"; printf 'a\t0\tS\t1\t0.1\t\n' > "$d/check.tsv"; cp "$d/check.tsv" "$d/oi.tsv"
judge o2j_check.ae "$d" judge-only "$d/oi.tsv" && no "o2j_check: a selected program with no row passed" \
  || { grep -q '^MISSING b: to run' "$t/j.out" && ok "o2j_check: a selected program with no row fails by name" || no "o2j_check: $(tail -4 "$t/j.out")"; }
grep -q 'controls-ok results-edn corp rf runs planned' "$here/test/ocaml/oi_check.ae" && grep -q 'controls-ok results-edn corp rf runs planned' "$here/test/ocaml/o2j_check.ae" \
  && grep -q '(contains? planned subject)) :dead' "$here/test/ocaml/oi_check.ae" \
  && ok "the controls: a planned subject with no run is :dead, a failure" || no "the controls are not held to the plan"

echo "fail-open-oi-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
