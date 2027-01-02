#!/bin/bash
# repr/llvm's check (bin/repr-llvm check FAMILY, llvm-essential's: roundtrip-llvmtest and text-llvmtest --essential, the verify
# families) held to queue 871's rules (test/judges/lib.bash): its record check, the block of bin/repr-llvm that holds the run's
# rows (bin/lib/repr-llvm/results) to the family's record, run here as written in the script over fabricated rows, plan and
# record. Rule 1: the round trip compares in-process (the source read, printed and read again by one process; the verifier's
# verdicts, an absent print's `none`, are its guard), exempt as the source is. JUDGES_BASE=REV: REV's bin/repr-llvm.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
block=$(sed -n '/^    awk -v rec="\$record" -v fam=/,/"\$work\/rows.edn" || st=1$/p' "$(base_file bin/repr-llvm)")
[ -n "$block" ] || { echo "llvm.bash: no record check in bin/repr-llvm"; exit 2; }
# held DIR RECORD-ROWS PLAN-IDS RUN-ROWS [ESS]: the block's status (st) on a record, a plan (WORK/list) and the run's rows
held() {
  local w=$1; mkdir -p "$w"
  { echo ";; a record"; echo "["; printf '%s\n' "$2" | grep .; echo "]"; } > "$w/record.edn"
  printf '%s\n' $3 | awk 'NF { print $1 "\t/x/" $1 ".ll" }' > "$w/list"
  printf '%s\n' "$4" | grep . > "$w/rows.edn"
  ( record=$w/record.edn fam=roundtrip-llvmtest ess=${5:-} only= nctl=0 work=$w st=0
    eval "$block" > "$w/out" 2>&1; echo $st )
}
r1='["a" :pass ""]'; r2='["b" :pass ""]'; r3='["c" :pass ""]'
judge "control: every planned module with its row, as recorded, passes" "$([ "$(held "$scratch/whole" "$r1
$r2" "a b" "$r1
$r2")" = 0 ]; echo $?)"
judge "rule 2: a planned module without its row (a job that died) fails" "$([ "$(held "$scratch/died" "$r1
$r2
$r3" "a b c" "$r1
$r2")" = 1 ]; echo $?)"
judge "rule 2: a whole family's recorded module the plan lost fails" "$([ "$(held "$scratch/lost" "$r1
$r2
$r3" "a b" "$r1
$r2")" = 1 ]; echo $?)"
judge "control: an essential run plans part of the record and passes" "$([ "$(held "$scratch/ess" "$r1
$r2
$r3" "a b" "$r1
$r2" 1)" = 0 ]; echo $?)"
judge "rule 3: a recorded :fail that is now :known fails" "$([ "$(held "$scratch/st" "$r1
[\"b\" :fail \"forms differ\"]" "a b" "$r1
[\"b\" :known \"crash: StackOverflowError\"]")" = 1 ]; echo $?)"
# memo-sweep-1224: a form edited in mode :full prints as edited, also where the old print's 32-bit hash is the new one's (its mutant)
ARBACE_PATH=$here/test:$apath "$exe" -m repr.llvm.kept-test > "$scratch/kept.out" 2>&1; rc=$?; grep '^FAIL' "$scratch/kept.out"
judge "mode :full: an edited form is not printed as its kept text (repr.llvm.kept-test)" "$rc"
# silent-judges-0102: the catches that took a fault of ours for a verdict (judges.faults llvm; doc/core/SPEC.md §66), each planted and heard
ARBACE_PATH=$here/test:$apath "$exe" -m judges.faults llvm "$scratch/faults" > "$scratch/faults.out" 2>&1; rc=$?; grep '^caught\|^MISSED' "$scratch/faults.out" || { rc=1; tail -3 "$scratch/faults.out"; }
judge "a fault of ours is no verdict (judges.faults llvm)" "$rc"
judges_end
