#!/bin/bash
# repr/llvm's nesting bound and linear type printer (queue 842, after-tag 67 and 68; test/repr/llvm/bounds_test.ae): seconds, on
# stage 0, no LLVM tool. Then REPR_LLVM_MAX_NEST in the environment (842's review, L2): abc and 0 refused by name, the variable
# named, at the namespace's load; 20 the bound.
set -uo pipefail
src=$(cd "$(dirname "$0")/../../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$src; . "$src/bin/lib/tools.bash"
arbace_tool -p "$src/test" -m repr.llvm.bounds-test; rc=$?
fail=0
for v in abc 0; do
  out=$(REPR_LLVM_MAX_NEST=$v arbace_tool -p "$src/test" -m repr.llvm.bounds-test env 2>&1); r=$?
  if [ "$r" != 0 ] && grep -qF "llvm: REPR_LLVM_MAX_NEST must be a positive integer (decimal digits, 1 to 2^63-1), not \"$v\"" <<< "$out"; then
    echo "ok   REPR_LLVM_MAX_NEST=$v in the environment: refused by name at the load (rc $r)"
  else echo "FAIL REPR_LLVM_MAX_NEST=$v in the environment: rc $r, $(grep -m1 -i 'max.nest\|exception' <<< "$out" | cut -c1-160)"; fail=$((fail + 1)); fi
done
out=$(REPR_LLVM_MAX_NEST=20 arbace_tool -p "$src/test" -m repr.llvm.bounds-test env 2>&1); r=$?
if [ "$r" = 0 ] && grep -qx 'max-nest 20' <<< "$out"; then echo "ok   REPR_LLVM_MAX_NEST=20 in the environment: the bound 20"
else echo "FAIL REPR_LLVM_MAX_NEST=20 in the environment: rc $r, $(tail -1 <<< "$out" | cut -c1-160)"; fail=$((fail + 1)); fi
echo "bounds-test: the environment's 3 cases, $fail failing"
[ "$rc" = 0 ] && [ "$fail" = 0 ]
