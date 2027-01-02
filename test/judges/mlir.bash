#!/bin/bash
# repr/mlir's read and lexical levels' judge (test/mlir/read_judge.ae, bin/repr-mlir roundtrip and check) held to queue 871's
# rules (test/judges/lib.bash): rule 2, every planned section has its row (the --only list's, the run's list); rule 3, a
# recorded non-pass keeps its class. Rule 1 does not apply: check-section compares in one process the source section with
# its print and reread (no side another step wrote; an empty section is an empty program). JUDGES_BASE=REV: REV's judge
# and bytecode.ae (a REV's judge is given the plan when its signature takes one).
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judge_file=$(base_file test/mlir/read_judge.ae)
d=$scratch/mlir; mkdir -p "$d"
cat > "$d/classes.edn" <<'X'
[{:id :custom-syntax :match [#"^custom: "]} {:id :read-error :match [#"^read error at line "]}]
X
cat > "$d/results.edn" <<'X'
[["IR/a.mlir#0" :pass ""]
["IR/b.mlir#0" :fail "custom: foo.bar (dialect foo) at line 2:3"]
["IR/c.mlir#0" :pass ""]]
X
printf 'IR/a.mlir#0\tpass\t\nIR/b.mlir#0\tfail\tcustom: foo.bar (dialect foo) at line 2:3\nIR/c.mlir#0\tpass\t\n' > "$d/whole.tsv"
printf 'IR/a.mlir#0\tpass\t\nIR/b.mlir#0\tfail\tcustom: foo.bar (dialect foo) at line 2:3\n' > "$d/part.tsv"
printf 'IR/a.mlir#0\tpass\t\nIR/b.mlir#0\tfail\tread error at line 2:3: expected type\nIR/c.mlir#0\tpass\t\n' > "$d/other.tsv"
: > "$d/empty.tsv"
printf 'IR/a.mlir#0\nIR/b.mlir#0\nIR/c.mlir#0\n' > "$d/only.txt"
printf 'IR/a.mlir#0\tIR/a.mlir\nIR/b.mlir#0\tIR/b.mlir\nIR/c.mlir#0\tIR/c.mlir\nIR/d.mlir#0\tIR/d.mlir\n' > "$d/plan.tsv"
run() { # ROWS ONLY [PLAN]: the judge's exit status (the base's takes no plan: it cannot see one)
  local plan=""
  [ -n "${3:-}" ] && grep -q '^(defn main \[.* & \[plan\]\]' "$judge_file" && plan=" \"$3\""
  ae -e "(do (load-file \"$judge_file\") nil)" \
     -e "(mlir.read-judge/main \"t\" \"roundtrip\" \"$d/results.edn\" \"$1\" \"$d/classes.edn\" \"\" \"$2\"$plan)" > "$d/out" 2>&1
  echo $?
}
judge "rule 2: --only names IR/c.mlir#0, the run has no line for it" "$([ "$(run "$d/part.tsv" "$d/only.txt")" != 0 ]; echo $?)"
judge "rule 2: --only names three sections, the run wrote no row" "$([ "$(run "$d/empty.tsv" "$d/only.txt")" != 0 ]; echo $?)"
judge "rule 2: the run's list plans IR/d.mlir#0 (recorded nowhere), no line for it" "$([ "$(run "$d/whole.tsv" "" "$d/plan.tsv")" != 0 ]; echo $?)"
judge "rule 3: IR/b.mlir#0 recorded :custom-syntax fails now as :read-error" "$([ "$(run "$d/other.tsv" "")" != 0 ]; echo $?)"
judge "control: the run as recorded passes" "$([ "$(run "$d/whole.tsv" "$d/only.txt")" = 0 ]; echo $?)"
# the bytecode level (arbace/repr/mlir/bytecode.ae's judge, bin/repr-mlir bytecode roundtrip|runs|check): a whole run of a kind
# holds the record's rows of that kind (the base's judge took the run's rows alone, and has no plan argument)
judges_overlay arbace/repr/mlir/bytecode.ae
echo '[["mlirbc/a.mlirbc" :pass ""] ["mlirbc/b.mlirbc" :pass ""] ["text/samples/x#0" :pass ""]]' > "$d/bc-results.edn"; echo '[]' > "$d/bc-classes.edn"
bcj() { # ROWS: the count of the judge's failures, the run planned the kind mlirbc/
  local plan=' ["mlirbc/"]'; grep -q 'classes-path & \[kinds\]\]' "$scratch/base/arbace/repr/mlir/bytecode.ae" 2> /dev/null || [ -z "${JUDGES_BASE:-}" ] || plan=''
  ae -e "(require 'arbace.repr.mlir.bytecode) (prn (count (arbace.repr.mlir.bytecode/judge $1 \"$d/bc-results.edn\" \"$d/bc-classes.edn\"$plan)))" 2>&1 | tail -1
}
judge "rule 2: the bytecode level's whole run of mlirbc/ has no row of the recorded mlirbc/b.mlirbc" "$([ "$(bcj '[["mlirbc/a.mlirbc" :pass ""]]')" != 0 ]; echo $?)"
judge "control: the bytecode level's run as recorded (the other kinds' rows kept)" "$([ "$(bcj '[["mlirbc/a.mlirbc" :pass ""] ["mlirbc/b.mlirbc" :pass ""]]')" = 0 ]; echo $?)"
# the bytecode level's text verb under --only (the review of 871, F3): the run's plan is its own corpus's rows that the
# pattern finds; an unanchored pattern finds another corpus's row too, which the run neither planned nor may rewrite
printf '[["text/other/read-samples.mlir#0" :pass ""]\n ["text/samples/oracle-samples.mlir#0" :pass ""]\n ["text/samples/read-samples.mlir#0" :pass ""]]\n' > "$d/tx-results.edn"
echo '[]' > "$d/tx-controls.edn"
txj() { # RESULTS [OPTION...]: the text verb's exit status over samples, --only 'read-samples.mlir#0$' (unanchored)
  ARBACE_ROOT=$here ae -m arbace.repr.mlir.bytecode text samples --only 'read-samples.mlir#0$' --results "$1" \
    --classes "$d/bc-classes.edn" --controls "$d/tx-controls.edn" --threads 1 "${@:2}" > "$d/tx-out" 2>&1
  echo $?
}
judge "rule 2: text samples, an unanchored --only fails no other corpus's recorded row" "$([ "$(txj "$d/tx-results.edn")" = 0 ]; echo $?)"
cp "$d/tx-results.edn" "$d/tx-record.edn"
judge "rule 2: text samples --record, an unanchored --only keeps the other rows of the record" "$([ "$(txj "$d/tx-record.edn" --record)" = 0 ] && grep -q '"text/other/read-samples.mlir#0"' "$d/tx-record.edn" && grep -q '"text/samples/oracle-samples.mlir#0"' "$d/tx-record.edn" && grep -q '"text/samples/read-samples.mlir#0"' "$d/tx-record.edn"; echo $?)"
printf '[["text/samples/read-samples.mlir#0" :pass ""]\n ["text/samples/zz-read-samples.mlir#0" :pass ""]]\n' > "$d/tx-lost.edn"
judge "rule 2: text samples, an unanchored --only holds its own corpus's recorded row the run lacks" "$([ "$(txj "$d/tx-lost.edn")" != 0 ]; echo $?)"
# memo-sweep-1224: a form edited in mode :full prints as edited, also where the old print's 32-bit hash is the new one's (its mutant)
ARBACE_PATH=$here/test:$apath "$exe" -m mlir.kept-test > "$scratch/kept.out" 2>&1; rc=$?; grep '^FAIL' "$scratch/kept.out"
judge "mode :full: an edited form is not printed as its kept text (mlir.kept-test)" "$rc"
# memo-sweep-1224: the traits ODS derives are the asked registry's, in either order (its mutant)
ARBACE_PATH=$here/test:$apath "$exe" -m mlir.registry-memo-test > "$scratch/regmemo.out" 2>&1; rc=$?; grep '^FAIL' "$scratch/regmemo.out"
judge "an op's derived traits are those of the registry asked before (mlir.registry-memo-test)" "$rc"
# silent-judges-0102: the catches that took a fault of ours for a verdict (judges.faults mlir; doc/core/SPEC.md §66), each planted and heard
ARBACE_PATH=$here/test:$apath "$exe" -m judges.faults mlir "$scratch/faults" > "$scratch/faults.out" 2>&1; rc=$?; grep '^caught\|^MISSED' "$scratch/faults.out" || { rc=1; tail -3 "$scratch/faults.out"; }
judge "a fault of ours is no verdict (judges.faults mlir)" "$rc"
judges_end
