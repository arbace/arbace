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
# the dump and trees verbs' memory (queue 861, after-tag 185; test/rust/dump_memory_test.ae): their texts are the forms', and
# under ulimit -v (stage 0's executable, which is mapped whole, and 2,262 MiB: 3 GiB for the executable of 810 MiB the room was
# measured with) each verb writes a file whose forms or whose text, held whole, run
# out of memory (the controls)
arbace_tool -p "$src/test" -m rust.dump-memory-test || rc=1
mem=$(mktemp -d "$TMPDIR/dump-memory.XXXXXX"); trap 'rm -rf "$mem"' EXIT
echo 'fn f() {}' > "$mem/small.rs"
awk 'BEGIN { for (i = 0; i < 2777; i++) printf "fn g%d(a: u32) -> u32 { a + %d * 2 - 1 }\n", i, i }' > "$mem/functions.rs"
awk 'BEGIN { printf "m! { "; for (j = 0; j < 75000; j++) printf "a , "; print "}" }' > "$mem/body.rs"
awk 'BEGIN { printf "fn f() { let _ = "; for (i = 0; i < 3000; i++) printf "m!("; printf "x"; for (i = 0; i < 3000; i++) printf ")"; print "; }" }' > "$mem/nested.rs"
# (the collector's settings fixed: under a caller's GOMEMLIMIT, the gate's, it works harder and a control could get through)
hostexe=$(. "$src/bin/lib/host.bash" && arbace_host_exe) && cap=$(( $(stat -L -c %s "$hostexe") / 1024 + 2316416 )) || exit 1
capped() { (ulimit -v "$cap"; export GOMEMLIMIT=off GOGC=200 GOMAXPROCS=4; arbace_tool "$@") > "$mem/log" 2>&1; }
verb() { capped -m arbace.repr.rust.native "$1" --pin "$src/tools/rsdump/RUSTC_VERSION" -o "$mem/out" --edition 2024 "$mem/$2"; }
memfail=0
while read -r v f ext what; do
  verb "$v" "$f"; r=$?
  if [ "$r" = 0 ] && [ -s "$mem/out/$mem/$f.$ext" ]; then echo "ok   the $v verb under ulimit -v $cap: $what"
  else echo "FAIL the $v verb under ulimit -v $cap: $what: rc $r, $(grep -m1 -i 'memory\|exception\|error' "$mem/log" | cut -c1-160)"; memfail=$((memfail + 1)); fi
done <<'CASES'
dump small.rs edn one function (the cap leaves stage 0 room)
dump functions.rs edn 2,777 functions, 50,000 tokens
dump body.rs edn one macro call of 150,000 tokens in braces
tree nested.rs tree `m!(` nested 3,000 deep, indented
CASES
while read -r m f what; do
  capped -p "$src/test" -m rust.dump-memory-test "$m" "$mem/$f"; r=$?
  if [ "$r" != 0 ] && grep -qi 'out of memory' "$mem/log"; then echo "control $what under ulimit -v $cap fails as it must"
  else echo "FAIL control $what under ulimit -v $cap: rc $r, not out of memory"; memfail=$((memfail + 1)); fi
done <<'CONTROLS'
forms functions.rs the 2,777 functions' dump made as forms
forms body.rs the macro call's dump made as forms
trees nested.rs the 3,000-deep tree text made as one string
CONTROLS
echo "bounds-test: the memory's 4 cases and 3 controls, $memfail failing"
# a write that fails (861's review, F1 and F2): under a file-size limit (its signal ignored, so the write gives an error) the verb fails,
# the output of an earlier run stays as it was and nothing is left beside it: the dump's file refused, one of its side files (the macro
# arguments' forms, 13 KB, past the limit before the tree's 8 KB), the tree's text
awk 'BEGIN { printf "fn s() { m!(a"; for (i = 0; i < 59; i++) printf "+a"; print "); }" }' > "$mem/side.rs"
limfail=0
limited() { # VERB LIMIT OUT: the verb on side.rs into OUT, each file it writes at most LIMIT KiB
  (trap '' XFSZ; ulimit -f "$2"; arbace_tool -m arbace.repr.rust.native "$1" --pin "$src/tools/rsdump/RUSTC_VERSION" -o "$3" --edition 2024 "$mem/side.rs") 2>&1 | { head -c 4000 > "$mem/log"; cat > /dev/null; }
  return "${PIPESTATUS[0]}"
}
while read -r v lim files what; do
  o=$mem/lim-$v-$lim; d=$o$mem; mkdir -p "$d"
  for f in ${files//,/ }; do echo earlier > "$d/side.rs.$f"; done
  limited "$v" "$lim" "$o"; r=$?
  ok=1; [ "$(ls "$d" | wc -l)" = "$(wc -w <<< "${files//,/ }")" ] || ok=0
  if [ "$what" = whole ]; then
    [ "$r" = 0 ] || ok=0
    for f in ${files//,/ }; do [ -s "$d/side.rs.$f" ] && ! grep -qx earlier "$d/side.rs.$f" || ok=0; done
  else
    [ "$r" != 0 ] && grep -q 'IOException' "$mem/log" || ok=0
    for f in ${files//,/ }; do [ "$(cat "$d/side.rs.$f")" = earlier ] || ok=0; done
  fi
  if [ $ok = 1 ]; then echo "ok   the $v verb under a file-size limit of $lim KiB: $what"
  else echo "FAIL the $v verb under a file-size limit of $lim KiB: $what: rc $r, $(wc -c "$d"/* | awk '{ n = split($2, a, "/"); printf "%s %s, ", a[n], $1 }')"; limfail=$((limfail + 1)); fi
done <<'CASES'
dump 4 edn its file refused, the earlier dump stays
dump 12 edn a side file refused, the earlier dump stays
dump 64 edn whole
tree 1 tree,lines its text refused, the earlier trees stay
tree 64 tree,lines whole
CASES
echo "bounds-test: the failed writes' 3 cases and 2 controls, $limfail failing"
fail=$((fail + memfail + limfail))
[ "$rc" = 0 ] && [ "$fail" = 0 ]
