#!/bin/bash
# The derived installation does not depend on step order (after-tag 192): `bin/repr-haskell target derive` gives the same tree,
# byte for byte, whether ci's outputs (`target hsc`: hsc/, hsc.key, DerivedConstants.h and its key) are there or not, and only
# REPR_HASKELL_HSC=ci gives the tree with them (derived-ci, a copy of its own).
#
# The test runs in a target store of its own (REPR_HASKELL_TARGET_STORE, a directory under .tmp/tmp made for the run and removed
# after), so it never reads or writes the shared .tmp/repr-haskell/target, whatever another run does there (the review's M2):
# ci's outputs are stood in for by marked files at their key (`target hsc` itself takes 46 minutes). The extracted sources and the
# pack are the shared ones, read only. Writes no tracked file. Run by haskell-read-essential after `bin/repr-haskell bounds`.
# Usage, from the checkout: test/haskell/target-order-test.bash; status 1 when a check fails, 2 when it cannot run.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
[ -d "$root/.tmp" ] && [ "$root" != / ] || { echo "target-order-test: no checkout at $root" >&2; exit 2; }
rh=$root/bin/repr-haskell
mkdir -p "$root/.tmp/tmp"
t=$(mktemp -d "$root/.tmp/tmp/target-order-test.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
export REPR_HASKELL_TARGET_STORE=$t
unset REPR_HASKELL_HSC
failed=0 n=0
check() { n=$((n + 1)); if [ "$1" = 0 ]; then echo "ok:   $2"; else echo "FAIL: $2"; failed=$((failed + 1)); fi; }
tree_sum() { (cd "$1" && find . -type f | LC_ALL=C sort | xargs sha256sum | sha256sum | cut -c1-64); }
standins() {
  mkdir -p "$t/hsc/order-test"
  echo "-- target-order-test: ci's output stood in" > "$t/hsc/order-test/X.hs"
  echo "/* target-order-test: ci's DerivedConstants.h stood in */" > "$t/DerivedConstants.h"
  echo "$k" > "$t/hsc.key"; echo "$k" > "$t/DerivedConstants.key"
}

d=$("$rh" target derive 2>"$t/err" | tail -1) && [ "$d" = "$t/derived" ] && [ -d "$d" ] \
  || { echo "target-order-test: target derive failed ($(tail -3 "$t/err"))" >&2; exit 2; }
s0=$(tree_sum "$d")
k=$("$rh" target hsc-key 2>"$t/err" | tail -1)
[ ${#k} = 64 ] || { echo "target-order-test: no hsc key ($k)" >&2; exit 2; }
standins

d1=$("$rh" target derive 2>>"$t/err" | tail -1)
check $? "target derive with ci's outputs there"
[ "$d1" = "$d" ]; check $? "the same tree ($d1)"
[ "$(tree_sum "$d")" = "$s0" ]; check $? "the tree's files unchanged by ci's outputs being there"
c=$(REPR_HASKELL_HSC=ci "$rh" target derive 2>>"$t/err" | tail -1)
check $? "REPR_HASKELL_HSC=ci target derive"
[ "$c" = "$t/derived-ci" ]; check $? "REPR_HASKELL_HSC=ci: the copy of its own ($c)"
cmp -s "$t/hsc/order-test/X.hs" "$c/hsc/order-test/X.hs" && [ ! -d "$c/hsc/base" ]; check $? "the copy's hsc/ is ci's"
dc=$(cd "$c" && ls -d sysroot/usr/lib/ghc-*/lib/*-ghc-*/rts-*/include)/DerivedConstants.h
cmp -s "$t/DerivedConstants.h" "$c/$dc"; check $? "the copy's DerivedConstants.h is ci's"
! grep -q '^hsc/\|DerivedConstants.h$' "$c/BORROWED" 2>>"$t/err"; check $? "the copy borrows neither"
[ "$(tree_sum "$d")" = "$s0" ]; check $? "the tree's files unchanged after the copy"
rm -rf "${t:?}/hsc" "$t/hsc.key" "$t/DerivedConstants.h" "$t/DerivedConstants.key" "$t/derived-ci" "$t/derived-ci.key"
d2=$("$rh" target derive 2>>"$t/err" | tail -1) && [ "$d2" = "$d" ] && [ "$(tree_sum "$d")" = "$s0" ]
check $? "the tree the same once ci's outputs are gone"
REPR_HASKELL_HSC=ci "$rh" target derive > "$t/refused.out" 2>&1
[ $? != 0 ] && grep -q 'bin/repr-haskell target hsc first' "$t/refused.out"; check $? "REPR_HASKELL_HSC=ci refused without ci's outputs, by name"
REPR_HASKELL_HSC=yes "$rh" target derive > "$t/refused.out" 2>&1
[ $? != 0 ] && grep -q 'REPR_HASKELL_HSC must be ci or unset, not "yes"' "$t/refused.out"; check $? "REPR_HASKELL_HSC=yes refused by name"
"$rh" target compare > "$t/refused.out" 2>&1
[ $? != 0 ] && grep -q 'bin/repr-haskell target hsc first' "$t/refused.out"; check $? "target compare refused without ci's outputs, by name"
echo "target-order-test: $n checks, $failed failed"
[ "$failed" = 0 ]
