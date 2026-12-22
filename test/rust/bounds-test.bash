#!/bin/bash
# repr/rust's nesting bound (queue 845, after-tag 72; test/rust/bounds_test.ae): seconds, on stage 0, no rustc. Then
# REPR_RUST_MAX_NEST in the environment: abc and 0 refused by name, the variable named, at the namespace's load; 20 the bound.
# And the read path's cases (queue 851: the converter's and printer's walks at the default bound), about 4 minutes.
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$src; . "$src/bin/lib/tools.bash"
arbace_tool -p "$src/test" -m rust.bounds-test; rc=$?
# the read path's cases, a process of their own (harmless: the 5 to 30 times slower one-process run was the machine's load,
# about 19; 851's review, at 7 to 10, saw none)
arbace_tool -p "$src/test" -m rust.bounds-test read-path || rc=1
fail=0
for v in abc 0; do
  out=$(REPR_RUST_MAX_NEST=$v arbace_tool -p "$src/test" -m rust.bounds-test env 2>&1); r=$?
  if [ "$r" != 0 ] && grep -qF "repr/rust: REPR_RUST_MAX_NEST must be a positive integer (decimal digits, 1 to 2^63-1), not \"$v\"" <<< "$out"; then
    echo "ok   REPR_RUST_MAX_NEST=$v in the environment: refused by name at the load (rc $r)"
  else echo "FAIL REPR_RUST_MAX_NEST=$v in the environment: rc $r, $(grep -m1 -i 'max.nest\|exception' <<< "$out" | cut -c1-160)"; fail=$((fail + 1)); fi
done
out=$(REPR_RUST_MAX_NEST=20 arbace_tool -p "$src/test" -m rust.bounds-test env 2>&1); r=$?
if [ "$r" = 0 ] && grep -qx 'max-nest 20' <<< "$out"; then echo "ok   REPR_RUST_MAX_NEST=20 in the environment: the bound 20"
else echo "FAIL REPR_RUST_MAX_NEST=20 in the environment: rc $r, $(tail -1 <<< "$out" | cut -c1-160)"; fail=$((fail + 1)); fi
echo "bounds-test: the environment's 3 cases, $fail failing"
[ "$rc" = 0 ] && [ "$fail" = 0 ]
