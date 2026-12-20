#!/bin/bash
# repr/rust's nesting bound (queue 845, after-tag 72; test/rust/bounds_test.ae): seconds, on stage 0, no rustc. Then
# REPR_RUST_MAX_NEST in the environment: abc and 0 refused by name, the variable named, at the namespace's load; 20 the bound.
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
root=$src; . "$src/bin/lib/tools.bash"
arbace_tool -p "$src/test" -m rust.bounds-test; rc=$?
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
# the dump and trees verbs' memory (queue 861, after-tag 185; test/rust/dump_memory_test.ae): their texts are the forms', and
# under ulimit -v 3 GiB (stage 0 itself reserves about 2) each verb writes a file whose forms or whose text, held whole, run
# out of memory (the controls)
arbace_tool -p "$src/test" -m rust.dump-memory-test || rc=1
mem=$(mktemp -d "$TMPDIR/dump-memory.XXXXXX"); trap 'rm -rf "$mem"' EXIT
echo 'fn f() {}' > "$mem/small.rs"
awk 'BEGIN { for (i = 0; i < 2777; i++) printf "fn g%d(a: u32) -> u32 { a + %d * 2 - 1 }\n", i, i }' > "$mem/functions.rs"
awk 'BEGIN { printf "m! { "; for (j = 0; j < 75000; j++) printf "a , "; print "}" }' > "$mem/body.rs"
awk 'BEGIN { printf "fn f() { let _ = "; for (i = 0; i < 3000; i++) printf "m!("; printf "x"; for (i = 0; i < 3000; i++) printf ")"; print "; }" }' > "$mem/nested.rs"
# (the collector's settings fixed: under a caller's GOMEMLIMIT, the gate's, it works harder and a control could get through)
capped() { (ulimit -v 3145728; export GOMEMLIMIT=off GOGC=200 GOMAXPROCS=4; arbace_tool "$@") > "$mem/log" 2>&1; }
verb() { capped -m arbace.repr.rust.native "$1" --pin "$src/tools/rsdump/RUSTC_VERSION" -o "$mem/out" --edition 2024 "$mem/$2"; }
memfail=0
while read -r v f ext what; do
  verb "$v" "$f"; r=$?
  if [ "$r" = 0 ] && [ -s "$mem/out/$mem/$f.$ext" ]; then echo "ok   the $v verb under ulimit -v 3 GiB: $what"
  else echo "FAIL the $v verb under ulimit -v 3 GiB: $what: rc $r, $(grep -m1 -i 'memory\|exception\|error' "$mem/log" | cut -c1-160)"; memfail=$((memfail + 1)); fi
done <<'CASES'
dump small.rs edn one function (the cap leaves stage 0 room)
dump functions.rs edn 2,777 functions, 50,000 tokens
dump body.rs edn one macro call of 150,000 tokens in braces
tree nested.rs tree `m!(` nested 3,000 deep, indented
CASES
while read -r m f what; do
  capped -p "$src/test" -m rust.dump-memory-test "$m" "$mem/$f"; r=$?
  if [ "$r" != 0 ] && grep -qi 'out of memory' "$mem/log"; then echo "control $what under ulimit -v 3 GiB fails as it must"
  else echo "FAIL control $what under ulimit -v 3 GiB: rc $r, not out of memory"; memfail=$((memfail + 1)); fi
done <<'CONTROLS'
forms functions.rs the 2,777 functions' dump made as forms
forms body.rs the macro call's dump made as forms
trees nested.rs the 3,000-deep tree text made as one string
CONTROLS
echo "bounds-test: the memory's 4 cases and 3 controls, $memfail failing"
fail=$((fail + memfail))
[ "$rc" = 0 ] && [ "$fail" = 0 ]
