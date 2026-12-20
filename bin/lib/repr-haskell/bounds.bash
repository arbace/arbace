# bin/repr-haskell bounds (sourced by bin/repr-haskell; queue 847, after-tag 74): the reader's nesting bound,
# test/haskell/bounds_test.ae (per kind L levels read under a bound of L and refused under L - 1, the stack one entry past
# 8 times it, 600 flat elements read, 1,000,000 refused, 900 read with the same tree, REPR_HASKELL_MAX_NEST validated, the bound
# lifted the controls), then the variable through the environment: abc and 0 refused by name at the namespace's load, 20 taken. Seconds; run by haskell-read-essential.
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
if [ $st = 0 ]; then echo "repr-haskell bounds: the environment's 3 cases, 0 failing"; else echo "repr-haskell bounds: FAIL"; fi
[ $st = 0 ]
