#!/bin/bash
# The derived installation and ci's outputs (decision 94 (b), the user 2026-12-21; queue 889): `bin/repr-haskell target derive`
# makes a tree that holds no member of the pack (no BORROWED, no hsc/, no DerivedConstants.h), the same byte for byte whether
# ci's outputs (`target hsc`: hsc/PKG/, hsc/PKG.key, constants/) are there or not (after-tag 192: no step's inputs depend on the
# order); a native read takes an .hsc module's hsc2hs output from ci's outputs in place, and with them absent it is refused by
# name (REPR_HASKELL_HSC=made), never served the pack's.
#
# The test runs in a target store of its own (REPR_HASKELL_TARGET_STORE, a directory under .tmp/tmp made for the run and removed
# after), so it never reads or writes the shared .tmp/repr-haskell/target, whatever another run does there (192's review, M2):
# ci's outputs are stood in for by a marked module at a key of the test's own (REPR_HASKELL_HSC_KEY, honored only with a store of
# its own; `target hsc` itself takes 46 minutes). Its read is hpc's (4 modules, one .hsc, Trace/Hpc/Reflect.hsc): it rewrites the
# native reads' shared dumps as any read does (.tmp/repr-haskell/ndumps, nforms) and puts the stand-in into the extracted tree,
# removed after. The extracted sources are the shared ones. Writes no tracked file. Run by haskell-read-essential after
# `bin/repr-haskell bounds`. Usage, from the checkout: test/haskell/target-order-test.bash; status 1 when a check fails, 2 when it
# cannot run.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
[ -d "$root/.tmp" ] && [ "$root" != / ] || { echo "target-order-test: no checkout at $root" >&2; exit 2; }
rh=$root/bin/repr-haskell
mkdir -p "$root/.tmp/tmp"
t=$(mktemp -d "$root/.tmp/tmp/target-order-test.XXXXXX") || exit 2
x=$root/.tmp/repr-haskell/corpus/ghc-9.14.1/libraries/hpc/Trace/Hpc/Reflect.hs
trap 'rm -rf "${t:?}"; rm -f "$x"' EXIT
export REPR_HASKELL_TARGET_STORE=$t REPR_HASKELL_HSC_KEY=target-order-test
unset REPR_HASKELL_HSC REPR_HASKELL_INPUTS REPR_HASKELL_LIVE
failed=0 n=0
check() { n=$((n + 1)); if [ "$1" = 0 ]; then echo "ok:   $2"; else echo "FAIL: $2"; failed=$((failed + 1)); fi; }
tree_sum() { (cd "$1" && find . -type f | LC_ALL=C sort | xargs sha256sum | sha256sum | cut -c1-64); }
standins() {
  mkdir -p "$t/hsc/hpc/Trace/Hpc" "$t/constants"
  printf 'module Trace.Hpc.Reflect where\n\ntargetOrderTest889 :: Int\ntargetOrderTest889 = 889\n' > "$t/hsc/hpc/Trace/Hpc/Reflect.hs"
  printf '(hsdump/config {:hsc2hs {:command ["hsc2hs"] :version "0.68.10" :file "Trace/Hpc/Reflect.hsc" :input "sha256:%s" :output "sha256:%s"}})\n' \
    "$(printf '%064d' 0)" "$(sha256sum < "$t/hsc/hpc/Trace/Hpc/Reflect.hs" | cut -c1-64)" > "$t/hsc/hpc/Trace/Hpc/Reflect.hs.hspp.edn"
  echo "$REPR_HASKELL_HSC_KEY" > "$t/hsc/hpc.key"
  echo "/* target-order-test: ci's DerivedConstants.h stood in */" > "$t/constants/DerivedConstants.h"; echo "$REPR_HASKELL_HSC_KEY" > "$t/constants/key"
}
hpc_read() { REPR_HASKELL_HSC=made REPR_HASKELL_ONLY_PACKAGES=hpc REPR_HASKELL_JOBS=2 "$rh" read --reader native --corpus > "$t/read.out" 2>&1; }

d=$("$rh" target derive 2>"$t/err" | tail -1) && [ "$d" = "$t/derived" ] && [ -d "$d" ] \
  || { echo "target-order-test: target derive failed ($(tail -3 "$t/err"))" >&2; exit 2; }
s0=$(tree_sum "$d")
[ ! -e "$d/BORROWED" ] && [ ! -e "$d/hsc" ] && [ -z "$(find "$d" -name DerivedConstants.h)" ]
check $? "the derived tree holds no member of the pack (no BORROWED, no hsc/, no DerivedConstants.h)"
standins

d1=$("$rh" target derive 2>>"$t/err" | tail -1) && [ -n "$d1" ]; check $? "target derive with ci's outputs there"
[ "$d1" = "$d" ]; check $? "the same tree ($d1)"
[ "$(tree_sum "$d")" = "$s0" ]; check $? "the tree's files unchanged by ci's outputs being there"
hpc_read; check $? "hpc read with ci's outputs at their key, REPR_HASKELL_HSC=made ($(tail -1 "$t/read.out"))"
cmp -s "$t/hsc/hpc/Trace/Hpc/Reflect.hs" "$x"; check $? "the extracted tree's Trace/Hpc/Reflect.hs is ci's output"
grep -q '"targetOrderTest889"' "$root/.tmp/repr-haskell/ndumps/ghc-9.14.1/hpc/Trace/Hpc/Reflect.hs.edn" 2>>"$t/err"
check $? "the native read of Trace/Hpc/Reflect.hs took ci's output, read in place"
[ ! -e "$t/derived-ci" ] && [ ! -e "$d/hsc" ]; check $? "no copy of ci's outputs into a tree"
rm -rf "${t:?}/hsc" "$t/constants"
d2=$("$rh" target derive 2>>"$t/err" | tail -1) && [ "$d2" = "$d" ] && [ "$(tree_sum "$d")" = "$s0" ]
check $? "the tree the same once ci's outputs are gone"
hpc_read; [ $? != 0 ] && grep -q "ci's hsc2hs outputs of hpc not made at their key" "$t/read.out"
check $? "hpc read without ci's outputs refused by name (REPR_HASKELL_HSC=made), not served the pack's"
REPR_HASKELL_HSC=yes "$rh" target derive > "$t/refused.out" 2>&1
[ $? != 0 ] && grep -q 'REPR_HASKELL_HSC must be ci, made or unset, not "yes"' "$t/refused.out"; check $? "REPR_HASKELL_HSC=yes refused by name"
"$rh" target compare > "$t/refused.out" 2>&1
[ $? != 0 ] && grep -q 'bin/repr-haskell target hsc first' "$t/refused.out"; check $? "target compare refused without ci's outputs, by name"
echo "target-order-test: $n checks, $failed failed"
[ "$failed" = 0 ]
