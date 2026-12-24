#!/bin/bash
# repr/llvm's rules of llvm-verify-1224 (test/repr/llvm/rules_test.ae): the pack's 73 probes, each refusal LLVM's words by the
# verifier and by llvmi's road, its mutant and the road's control, and the planted crashes counted apart; then the verify
# families' records judge (bin/lib/repr-llvm/results verify) on a fixture row whose check crashed: :verifier-crash, a known
# file not hiding it, and its mutant (the crash rule taken out, the row as LLVM's refusal) caught. Seconds, on stage 0, no LLVM tool
set -uo pipefail
src=$(cd "$(dirname "$0")/../../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$src; . "$src/bin/lib/tools.bash"
cd "$src" || exit 2
arbace_tool -p "$src/test" -m repr.llvm.rules-test 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing|^Performance warning'
st=${PIPESTATUS[0]}
w=$(mktemp -d "$TMPDIR/rules-test.XXXXXX")
# verify.tsv's columns: NAME, the reference's verdict, Arbace's, same verdict, same message, the messages, whose reference
printf 'm-crash\tinvalid\tcrash\tsame\tsame\tLLVM says so\ta planted crash\town\n' > "$w/verify.tsv"
printf 'm-crash\town\n' > "$w/full.tsv"
printf 'm-crash\tsome-class\ta known difference\n' > "$w/known.tsv"
sed 's/\$3 == "crash"/0/g' "$src/bin/lib/repr-llvm/results" > "$w/results-mutant"
real=$("$src/bin/lib/repr-llvm/results" verify "$w" "$w/known.tsv")
mut=$(bash "$w/results-mutant" verify "$w")
case $real in *':verifier-crash '*) echo "ok   results: a crashed check is :verifier-crash, its known row not hiding it" ;;
  *) echo "FAIL results: a crashed check is $real"; st=1 ;; esac
case $mut in *':pass '*) echo "ok   results' mutant: the crash taken as LLVM's refusal ($mut), caught" ;;
  *) echo "FAIL results' mutant: not a pass ($mut): the mutant does not reach the rule"; st=1 ;; esac
rm -rf "$w"
exit "$st"
