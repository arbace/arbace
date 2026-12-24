#!/bin/bash
# repr/llvm's parenthesized groups read as tokens (llvm-read-layout-1224; test/repr/llvm/layout_test.ae): seconds, on stage 0,
# no LLVM tool
set -uo pipefail
src=$(cd "$(dirname "$0")/../../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$src; . "$src/bin/lib/tools.bash"
arbace_tool -p "$src/test" -m repr.llvm.layout-test 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing'
exit "${PIPESTATUS[0]}"
