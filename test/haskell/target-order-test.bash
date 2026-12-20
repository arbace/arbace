#!/bin/bash
# The derived installation does not depend on step order (after-tag 192): `bin/repr-haskell target derive` gives the same tree
# whether ci's outputs (`target hsc`: .tmp/repr-haskell/target/hsc, hsc.key, DerivedConstants.h) are there or not, and only
# REPR_HASKELL_HSC=ci gives the tree with them (target/derived-ci, a copy of its own).
#
# ci's outputs are stood in for by marked files at their key (`target hsc` itself takes 46 minutes): written into this checkout's
# .tmp/repr-haskell/target and removed at the end, with the copy the test made. Refused when this checkout holds real ones (they
# would be overwritten). Writes no tracked file. Usage, from the checkout: test/haskell/target-order-test.bash; status 1 when a
# check fails, 2 when it cannot run.
set -u
root=$(cd "$(dirname "$0")/../.." && pwd)
t=$root/.tmp/repr-haskell/target rh=$root/bin/repr-haskell
[ -d "$root/.tmp" ] && [ "$root" != / ] || { echo "target-order-test: no checkout at $root" >&2; exit 2; }
for f in hsc hsc.key hsc.failed DerivedConstants.h DerivedConstants.key derived-ci derived-ci.key; do
  [ ! -e "$t/$f" ] || { echo "target-order-test: $t/$f exists (ci's own outputs, or a run that died): not overwritten; refused" >&2; exit 2; }
done
failed=0
check() { if [ "$1" = 0 ]; then echo "ok:   $2"; else echo "FAIL: $2"; failed=$((failed + 1)); fi; }
tree_sum() { (cd "$1" && find . -type f | LC_ALL=C sort | xargs sha256sum | sha256sum | cut -c1-64); }
cleanup() { rm -rf "${t:?}/hsc" "$t/hsc.key" "$t/DerivedConstants.h" "$t/DerivedConstants.key" "$t/derived-ci" "$t/derived-ci.key"; }
trap cleanup EXIT

d=$("$rh" target derive | tail -1) && [ -d "$d" ] || { echo "target-order-test: target derive failed" >&2; exit 2; }
s0=$(tree_sum "$d")
k=$("$rh" target hsc-key | tail -1)
[ ${#k} = 64 ] || { echo "target-order-test: no hsc key ($k)" >&2; exit 2; }
mkdir -p "$t/hsc/order-test"
echo "-- target-order-test: ci's output stood in" > "$t/hsc/order-test/X.hs"
echo "/* target-order-test: ci's DerivedConstants.h stood in */" > "$t/DerivedConstants.h"
echo "$k" > "$t/hsc.key"; echo "$k" > "$t/DerivedConstants.key"

d1=$("$rh" target derive | tail -1)
check $? "target derive with ci's outputs there"
[ "$d1" = "$d" ]; check $? "the same tree ($d1)"
[ "$(tree_sum "$d")" = "$s0" ]; check $? "the tree's files unchanged by ci's outputs being there"
c=$(REPR_HASKELL_HSC=ci "$rh" target derive | tail -1)
check $? "REPR_HASKELL_HSC=ci target derive"
[ "$c" != "$d" ] && [ "$c" = "$t/derived-ci" ]; check $? "REPR_HASKELL_HSC=ci: the copy of its own ($c)"
cmp -s "$t/hsc/order-test/X.hs" "$c/hsc/order-test/X.hs" && [ ! -d "$c/hsc/base" ]; check $? "the copy's hsc/ is ci's"
dc=$(cd "$c" && ls -d sysroot/usr/lib/ghc-*/lib/*-ghc-*/rts-*/include)/DerivedConstants.h
cmp -s "$t/DerivedConstants.h" "$c/$dc"; check $? "the copy's DerivedConstants.h is ci's"
! grep -q '^hsc/\|DerivedConstants.h$' "$c/BORROWED" 2>"$root/.tmp/target-order-test.err"; check $? "the copy borrows neither"
[ "$(tree_sum "$d")" = "$s0" ]; check $? "the tree's files unchanged after the copy"
cleanup
d2=$("$rh" target derive | tail -1) && [ "$d2" = "$d" ] && [ "$(tree_sum "$d")" = "$s0" ]; check $? "the tree the same once ci's outputs are gone"
REPR_HASKELL_HSC=ci "$rh" target derive > "$root/.tmp/target-order-test.out" 2>&1
[ $? != 0 ]; check $? "REPR_HASKELL_HSC=ci refused without ci's outputs"
echo "target-order-test: $failed failed"
[ "$failed" = 0 ]
