#!/bin/bash
# repr/llvm's nesting bound and linear type printer (queue 842, after-tag 67 and 68; test/repr/llvm/bounds_test.ae): seconds, on
# stage 0, no LLVM tool.
set -uo pipefail
src=$(cd "$(dirname "$0")/../../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$src; . "$src/bin/lib/tools.bash"
arbace_tool -p "$src/test" -m repr.llvm.bounds-test
