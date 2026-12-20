# bin/repr-haskell bounds (sourced by bin/repr-haskell; queue 847, after-tag 74): the reader's nesting bound,
# test/haskell/bounds_test.ae (per kind L levels read under a bound of L and refused under L - 1, the stack one entry past
# 8 times it, 600 flat elements read, 1,000,000 refused, 900 read with the same tree, REPR_HASKELL_MAX_NEST validated, the bound
# lifted the controls), then the variable through the environment: abc and 0 refused by name at the namespace's load, 20 taken;
# then the real tool (bin/repr-haskell read --reader native) on 999-deep lambdas and forall types, and on 1,000 lambdas;
# then the walks after the parse, each on a tree 12,000 levels deep made by the test (queue 859, test/haskell/walks_test.ae);
# then at REPR_HASKELL_MAX_NEST=2000 (queue 859) every kind as deep as that bound takes read in mode :full and printed back
# byte for byte (the Haddock pass, the converter, the writer, full-forms and the printer: each walk under the red zone).
# About two minutes; run by haskell-read-essential.
st=0
arbace_tool -p "$root/test" -m haskell.bounds-test 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing' || st=1
for v in abc 0 20; do
  rc=0; out=$(REPR_HASKELL_MAX_NEST=$v arbace_tool -p "$root/test" -m haskell.bounds-test bound 2>&1) || rc=$?
  case $v in
    20) want='repr-haskell bounds: the bound 20' ;;
    *) want="REPR_HASKELL_MAX_NEST must be a positive integer (decimal digits, 1 to 2^63-1), not \"$v\"" ;;
  esac
  if { [ $v = 20 ] && [ $rc = 0 ]; } || { [ $v != 20 ] && [ $rc != 0 ]; }; then
    if grep -q -F -e "$want" <<< "$out"; then echo "ok   REPR_HASKELL_MAX_NEST=$v through the environment"; continue; fi
  fi
  echo "FAIL REPR_HASKELL_MAX_NEST=$v through the environment (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing' <<< "$out" | head -3)"; st=1
done
# the real tool (queue 847's review, H2): 999 nested lambdas, a `forall a. a ->` chain and nested `forall a.` read and dumped
# by bin/repr-haskell read --reader native, rc 0; 1,000 lambdas refused by name, rc 1
# (the files under .tmp/repr-haskell/bounds, named from the checkout: the native read takes a path the checkout holds)
bw=.tmp/repr-haskell/bounds; rm -rf "${root:?}/$bw"; mkdir -p "$root/$bw"; cd "$root"
rep() { local i; for ((i = 0; i < $2; i++)); do printf '%s' "$1"; done; }
{ echo 'module Lam999 where'; echo; echo "x = $(rep '\y -> ' 999)a"; } > "$bw/Lam999.hs"
{ echo 'module ForallChain999 where'; echo; echo "x :: $(rep 'forall a. a -> ' 999)a"; echo 'x = x'; } > "$bw/ForallChain999.hs"
{ echo 'module ForallNest999 where'; echo; echo "x :: $(rep 'forall a. ' 999)a"; echo 'x = x'; } > "$bw/ForallNest999.hs"
{ echo 'module Lam1000 where'; echo; echo "x = $(rep '\y -> ' 1000)a"; } > "$bw/Lam1000.hs"
rc=0; out=$("$root/bin/repr-haskell" read --reader native "$bw/Lam999.hs" "$bw/ForallChain999.hs" "$bw/ForallNest999.hs" 2>&1) || rc=$?
if [ $rc = 0 ] && grep -q -F 'repr-haskell read: 3 dumps, 3 converted, 0 misread, 0 failed' <<< "$out"; then
  echo "ok   the real tool: 999 nested lambdas, a forall a. a -> chain and nested forall a. 999 deep read and dumped, rc 0"
else
  echo "FAIL the real tool on the 999 cases (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing' <<< "$out" | tail -3)"; st=1
fi
rc=0; out=$("$root/bin/repr-haskell" read --reader native "$bw/Lam1000.hs" 2>&1) || rc=$?
if [ $rc != 0 ] && grep -q -F 'haskell: the PV values nest 1001 deep, past MAX-NEST (1000)' <<< "$out"; then
  echo "ok   the real tool: 1,000 nested lambdas refused by name"
else
  echo "FAIL the real tool on 1,000 lambdas (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing' <<< "$out" | tail -3)"; st=1
fi
# the walks after the parse, each past the evaluator's depth (queue 859: one red zone removed fails here by name)
arbace_tool -p "$root/test" -m haskell.walks-test 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing' || st=1
# the 2,000 control (queue 859, after-tag 168): at REPR_HASKELL_MAX_NEST=2000 each kind of bounds_test.ae as deep as the
# bound takes (the PV kinds at 2,000 levels; the M1 chains, their deep element second or parentheses around; type arrows
# to the stack's 16,000 entries; under -haddock, a documented forall chain and 7,993 documented arrows), read by the real
# tool in mode :full (the dump's walks, the Haddock pass, the converter, the writer and its check, full-forms and the
# printer's tokens), then printed back, each module byte for byte its source. Before the red zones of queue 859 the
# converter died of StackOverflowError on the forall chains and the Haddock pass on the arrows (the job with it).
# One conversion at a time: 1.7 GiB in 56 s; a core each takes 3.6 GiB, past the step's :mem-gib.
b2=$bw/2000
mkdir -p "$b2/hs"
w2() { local n=$1; shift; { echo "module $n where"; echo; printf '%s\n' "$@"; } > "$b2/hs/$n.hs"; }
w2 Apps1999 "x = f$(rep ' a' 1999)"
w2 Ops1999 "x = a$(rep ' + a' 1999)"
w2 Parens1999 "x = $(rep '(' 1999)a$(rep ')' 1999)"
w2 Lists999 "x = $(rep '[' 999)a$(rep ']' 999)"
w2 Negs999 "x = $(rep 'negate (' 999)a$(rep ')' 999)"
w2 Lams1999 "x = $(rep '\y -> ' 1999)a"
w2 Lets1999 "x = $(rep 'let { y = 1 } in ' 1999)a"
w2 ConPats999 "f $(rep '(Just ' 999)a$(rep ')' 999) = a"
w2 TyArgs1999 "x :: T$(rep ' a' 1999)" "x = x"
w2 RecUpd1997 "x = r$(rep ' { a = 1 }' 1997)"
w2 ForallNest1999 "x :: $(rep 'forall a. ' 1999)a" "x = x"
w2 ForallChain1999 "x :: $(rep 'forall a. a -> ' 1999)a" "x = x"
w2 TyParens1999 "x :: $(rep '(' 1999)a$(rep ')' 1999)" "x = x"
w2 M1List1996 "x = [a, $(rep '(' 1996)a$(rep ')' 1996)]"
w2 M1Do1995 "x = do { a; $(rep '(' 1995)a$(rep ')' 1995) }"
w2 M1Case1992 "x = case a of { _ -> a; _ -> $(rep '(' 1992)a$(rep ')' 1992) }"
w2 M1Guards1990 "x = case a of { _ | a -> a | a -> $(rep '(' 1990)a$(rep ')' 1990) }"
w2 M1Around1996 "x = $(rep '(' 1996)[a, a]$(rep ')' 1996)"
w2 Arrows7993 "x :: a$(rep ' -> a' 7993)" "x = x"
{ echo '{-# OPTIONS_GHC -haddock #-}'; echo 'module HdkForallChain1999 where'; echo; echo '-- | a chain'
  echo "x :: $(rep 'forall a. a -> ' 1999)a"; echo 'x = x'; } > "$b2/hs/HdkForallChain1999.hs"
{ echo '{-# OPTIONS_GHC -haddock #-}'; echo 'module HdkArrows7993 where'; echo; echo '-- | arrows'
  echo 'x :: a -- ^ an argument'; rep $'  -> a -- ^ an argument\n' 7993; echo 'x = x'; } > "$b2/hs/HdkArrows7993.hs"
n2=$(ls "$b2/hs" | wc -l)
rc=0; out=$(REPR_HASKELL_MAX_NEST=2000 REPR_HASKELL_JOBS=1 "$root/bin/repr-haskell" read --reader native --full -o "$b2/out" "$b2"/hs/*.hs 2>&1) || rc=$?
if [ $rc = 0 ] && grep -q -F "repr-haskell read: $n2 dumps, $n2 converted, 0 misread, 0 failed" <<< "$out"; then
  echo "ok   at REPR_HASKELL_MAX_NEST=2000, the real tool: $n2 modules, each kind as deep as the bound takes, read in mode :full, rc 0"
else
  echo "FAIL at REPR_HASKELL_MAX_NEST=2000, the real tool on the $n2 modules (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing|^read ' <<< "$out" | tail -4)"; st=1
fi
rc=0; out=$("$root/bin/repr-haskell" print -o "$b2/printed" "$b2"/out/forms/hs/*.ae 2>&1) || rc=$?
same=0; for f in "$b2"/hs/*.hs; do cmp -s "$f" "$b2/printed/$(basename "$f")" && same=$((same + 1)); done
if [ $rc = 0 ] && [ $same = $n2 ]; then
  echo "ok   at REPR_HASKELL_MAX_NEST=2000, the $n2 modules printed back byte for byte"
else
  echo "FAIL at REPR_HASKELL_MAX_NEST=2000, $same of $n2 modules printed back byte for byte (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing' <<< "$out" | tail -3)"; st=1
fi
if [ $st = 0 ]; then echo "repr-haskell bounds: the environment's 3 cases, the real tool's 2 and the 2,000 control's 2, 0 failing"; else echo "repr-haskell bounds: FAIL"; fi
[ $st = 0 ]
