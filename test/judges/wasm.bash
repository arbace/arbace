#!/bin/bash
# repr/wasm's judge (test/wasm/judge.ae: bin/repr-wasm roundtrip and wast, bin/wai's checks) held to queue 871's rules
# (test/judges/lib.bash): rule 2, `wast --only LIST` holds the run to LIST's scripts (each writes rows, their recorded rows
# run); rule 3, a recorded non-pass keeps its result and class. Rule 1 does not apply: check-one and judge-module compare in
# one process the module's bytes or text with its print (no side another step wrote), and an empty .wasm has no magic: it is
# malformed. JUDGES_BASE=REV: REV's judge.ae, and REV's bin/repr-wasm's way of judging an --only run.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judge_file=$(base_file test/wasm/judge.ae)
d=$scratch/wasm; mkdir -p "$d"
cat > "$d/classes.edn" <<'X'
[{:id :messages :match [#"^message: "]} {:id :internal :match [#"^internal: "]}]
X
cat > "$d/results.edn" <<'X'
[["msg/a.wast#1" :fail "message: expected 'x', got 'y'"]
["print/a.wast#0" :pass ""]
["print/b.wast#0" :pass ""]
["testsuite/a.wast#0" :pass ""]
["testsuite/a.wast#1" :pass ""]
["testsuite/b.wast#0" :pass ""]]
X
cat > "$d/rows-a.edn" <<'X'
["testsuite/a.wast#0" :pass ""]
["print/a.wast#0" :pass ""]
["testsuite/a.wast#1" :pass ""]
["msg/a.wast#1" :fail "message: expected 'x', got 'y'"]
X
sed 's/"message: expected .x., got .y."/"internal: boom"/' "$d/rows-a.edn" > "$d/rows-other.edn"
printf 'a.wast\nb.wast\n' > "$d/ab.txt"; printf 'a.wast\nc.wast\n' > "$d/ac.txt"; printf 'a.wast\n' > "$d/a.txt"
main() { # RESULTS ROWS: the judge's exit status, as bin/repr-wasm's judge calls it
  ae -e "(do (load-file \"$judge_file\") nil)" -e "(wasm.judge/main \"t\" \"wast\" \"$1\" \"$2\" \"$d/classes.edn\" \"\" \"\")" > "$d/out" 2>&1
  echo $?
}
only() { # LIST ROWS: an --only run's judgment, as the revision's bin/repr-wasm makes it
  if [ -n "${JUDGES_BASE:-}" ]; then
    local work=$d root=$d line
    line=$(grep -F 'arbace_tool -e "(let [run (set (map' "$(base_file bin/repr-wasm)" | sed "s|\$root/test/wasm/wast-results.edn|$d/results.edn|; s|\$work/rows.edn|$2|")
    arbace_tool() { ae "$@"; }
    eval "$line"
    main "$d/old.edn" "$2"
  else
    REPR_WASM_ONLY_SCRIPTS=$1 main "$d/results.edn" "$2"
  fi
}
judge "rule 2: --only lists b.wast, the run wrote no row of it (its 2 recorded rows)" "$([ "$(only "$d/ab.txt" "$d/rows-a.edn")" != 0 ]; echo $?)"
judge "rule 2: --only lists c.wast, recorded nowhere, the run wrote no row of it" "$([ "$(only "$d/ac.txt" "$d/rows-a.edn")" != 0 ]; echo $?)"
judge "control: --only lists a.wast, its rows as recorded" "$([ "$(only "$d/a.txt" "$d/rows-a.edn")" = 0 ]; echo $?)"
judge "rule 3: msg/a.wast#1 recorded :fail :messages fails now as :fail :internal" "$([ "$(only "$d/a.txt" "$d/rows-other.edn")" != 0 ]; echo $?)"
# roundtrip --only-list (REPR_WASM_ONLY_IDS): a listed module recorded nowhere, the run with no line for it
printf '["go/a.wasm" :pass ""]\n' > "$d/rt-rows.edn"; echo '[["go/a.wasm" :pass ""]]' > "$d/rt-results.edn"; printf 'go/a.wasm\ngo/b.wasm\n' > "$d/ids.txt"
rtj() { REPR_WASM_ONLY_IDS=$1 ae -e "(do (load-file \"$judge_file\") nil)" -e "(wasm.judge/main \"t\" \"roundtrip\" \"$d/rt-results.edn\" \"$d/rt-rows.edn\" \"$d/classes.edn\" \"\" \"go\")" > "$d/out" 2>&1; echo $?; }
judge "rule 2: roundtrip --only-list names go/b.wasm, recorded nowhere, no line for it" "$([ "$(rtj "$d/ids.txt")" != 0 ]; echo $?)"
printf 'go/a.wasm\n' > "$d/ids-a.txt"
judge "control: roundtrip --only-list names go/a.wasm, its row as recorded" "$([ "$(rtj "$d/ids-a.txt")" = 0 ]; echo $?)"
judges_end
