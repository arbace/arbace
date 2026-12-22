# bin/repr-haskell bounds (sourced by bin/repr-haskell; queue 847, after-tag 74): the reader's nesting bound,
# test/haskell/bounds_test.ae (per kind L levels read under a bound of L and refused under L - 1, the stack one entry past
# 8 times it, 600 flat elements read, 1,000,000 refused, 900 read with the same tree, REPR_HASKELL_MAX_NEST validated, the bound
# lifted the controls), then the variable through the environment: abc and 0 refused by name at the namespace's load, 20 taken;
# then the real tool (bin/repr-haskell read --reader native) on 999-deep lambdas and forall types, and on 1,000 lambdas.
# Seconds; run by haskell-read-essential.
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
if [ $st = 0 ]; then echo "repr-haskell bounds: the environment's 3 cases and the real tool's 2, 0 failing"; else echo "repr-haskell bounds: FAIL"; fi
[ $st = 0 ]
