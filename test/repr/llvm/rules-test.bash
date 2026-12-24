#!/bin/bash
# repr/llvm's rules of llvm-verify-1224 (test/repr/llvm/rules_test.ae): the pack's 73 probes, each refusal LLVM's words by the
# verifier and by llvmi's road, its mutant and the road's control; about a minute, on stage 0, no LLVM tool
set -uo pipefail
src=$(cd "$(dirname "$0")/../../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$src; . "$src/bin/lib/tools.bash"
cd "$src" || exit 2
arbace_tool -p "$src/test" -m repr.llvm.rules-test 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing|^Performance warning'
exit "${PIPESTATUS[0]}"
