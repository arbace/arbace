# bin/repr-haskell bounds (sourced by bin/repr-haskell; queue 847, after-tag 74): the reader's nesting bound,
# test/haskell/bounds_test.ae (per kind L levels read under a bound of L and refused under L - 1, the stack one entry past
# 8 times it, 600 flat elements read, 1,000,000 refused, 900 read with the same tree, REPR_HASKELL_MAX_NEST validated, the bound
# lifted the controls), then the variable through the environment: abc and 0 refused by name at the namespace's load, 20 taken;
# then the real tool (bin/repr-haskell read --reader native) on 999-deep lambdas and forall types, and on 1,000 lambdas;
# a job of two modules, a head of 3,900 arrows refused with GHC's message and a plain module read (after-tag 207), and
# read-files over a module whose read overflows the stack, that module's failure by name and the next one read;
# then the walks after the parse, each on a tree 12,000 levels deep made by the test (queue 859, test/haskell/walks_test.ae);
# then the real tool in mode :full at the bound of 1,000 (the user's ruling), four modules read and printed back byte for byte:
# lambdas with a LINE pragma, the -haddock forall chain and arrows, constructor patterns. Under a minute; run by
# haskell-read-essential.
# bounds --at-2000 (the step haskell-bounds-2000, outside the essential tier): the same at REPR_HASKELL_MAX_NEST=2000, every kind
# of bounds_test.ae as deep as that bound takes, and nothing else. Scratch: .tmp/repr-haskell/bounds, bounds-2000.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
rep() { local i s=; for ((i = 0; i < $2; i++)); do s+=$1; done; printf '%s' "$s"; }
# w2 NAME LINE...: the module NAME of the lines, in $b2/hs; w2line NAME LINE...: the same with a LINE pragma before them;
# w2hdk NAME LINE...: the same under -haddock
w2() { local n=$1; shift; { echo "module $n where"; echo; printf '%s\n' "$@"; } > "$b2/hs/$n.hs"; }
w2line() { local n=$1; shift; w2 "$n" '{-# LINE 10 "other.y" #-}' "$@"; }
w2hdk() { local n=$1; shift; w2 "$n" "$@"; sed -i '1i {-# OPTIONS_GHC -haddock #-}' "$b2/hs/$n.hs"; }
# full_and_back BOUND: the modules of $b2/hs read by the real tool in mode :full at the bound (the dump's walks, the Haddock
# pass, the converter, the writer and its check, full-forms and the printer's tokens), then printed back, each byte for byte its
# source; one conversion at a time (a core each takes 3.6 GiB at 2,000, past the step's :mem-gib)
full_and_back() {
  local n2 rc=0 out same=0 f
  n2=$(ls "$b2/hs" | wc -l)
  out=$(REPR_HASKELL_MAX_NEST=$1 REPR_HASKELL_JOBS=1 "$root/bin/repr-haskell" read --reader native --full -o "$b2/out" "$b2"/hs/*.hs 2>&1) || rc=$?
  if [ $rc = 0 ] && grep -q -F "repr-haskell read: $n2 dumps, $n2 converted, 0 misread, 0 failed" <<< "$out"; then
    echo "ok   at a bound of $1, the real tool: $n2 modules as deep as the bound takes, read in mode :full, rc 0"
  else
    echo "FAIL at a bound of $1, the real tool on the $n2 modules (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing|^read ' <<< "$out" | tail -4)"; st=1
  fi
  rc=0; out=$("$root/bin/repr-haskell" print -o "$b2/printed" "$b2"/out/forms/hs/*.ae 2>&1) || rc=$?
  for f in "$b2"/hs/*.hs; do cmp -s "$f" "$b2/printed/$(basename "$f")" && same=$((same + 1)); done
  if [ $rc = 0 ] && [ $same = "$n2" ]; then
    echo "ok   at a bound of $1, the $n2 modules printed back byte for byte"
  else
    echo "FAIL at a bound of $1, $same of $n2 modules printed back byte for byte (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing' <<< "$out" | tail -3)"; st=1
  fi
}
st=0
if [ "${1:-}" = --at-2000 ]; then
  # the 2,000 control (queue 859, after-tag 168): each kind of bounds_test.ae as deep as a bound of 2,000 takes (the PV kinds at
  # 2,000 levels; the M1 chains, their deep element second or parentheses around; type arrows to the stack's 16,000 entries; under
  # -haddock, a documented forall chain and 7,993 documented arrows; lambdas with a LINE pragma). Before the red zones of queue 859
  # the converter died of StackOverflowError on the forall chains, the Haddock pass on the arrows and the spans' remap on the LINE
  # pragma's module, the job with each.
  b2=.tmp/repr-haskell/bounds-2000; rm -rf "${root:?}/$b2"; mkdir -p "$root/$b2/hs"; cd "$root"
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
  w2line LineLams1999 "x = $(rep '\y -> ' 1999)a"
  w2hdk HdkForallChain1999 '-- | a chain' "x :: $(rep 'forall a. a -> ' 1999)a" 'x = x'
  w2hdk HdkArrows7993 '-- | arrows' 'x :: a -- ^ an argument' "$(rep $'  -> a -- ^ an argument\n' 7992)  -> a -- ^ an argument" 'x = x'
  full_and_back 2000
  if [ $st = 0 ]; then echo "repr-haskell bounds --at-2000: 2 cases, 0 failing"; else echo "repr-haskell bounds --at-2000: FAIL"; fi
  [ $st = 0 ]
  return
fi
[ $# = 0 ] || { echo "repr-haskell: bounds [--at-2000]" >&2; return 2; }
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
# a job outlives one module's failure (after-tag 207): a head of 3,900 arrows, inside the bound (one level of parentheses; the
# arrows a flat chain, 2 of the parser's 8,000 stack entries each), first, then a plain module: the first refused by name with
# GHC's message, the second read and converted, rc 1. Before 207 the message's layout overflowed (doc/one-liner) and the
# StackOverflowError ended the job; the layout is lazy now (doc.ae), the message GHC's staircase, 3,906 lines and 23 M
# characters in about a second. After-tag 411 (main's rule): the log shows its first 20 lines and `... (3886 more lines; the
# whole in OUT/FILE.errors)`, the log about 2 KB (23 MB before); the file holds it whole: GHC 9.14.1's own text, its SHA-256
# as GHC printed it for the same module named TArrows3900.hs (the main host, 2026-12-22 02:41 UTC, data/207), the path in the
# first line aside
{ echo 'module TArrows3900 where'; echo; echo "type (a$(rep ' -> a' 3900)) = b"; } > "$bw/TArrows3900.hs"
{ echo 'module Plain where'; echo; echo 'x :: Int'; echo 'x = 1'; } > "$bw/Plain.hs"
{ echo 'module Overflow where'; echo; echo 'y = 2'; } > "$bw/Overflow.hs"
rc=0; "$root/bin/repr-haskell" read --reader native -o "$bw/job" "$bw/TArrows3900.hs" "$bw/Plain.hs" > "$bw/job.log" 2>&1 || rc=$?
ghc3900=0d1ab0975a3e640674ce2a3fc3dc6c6f8a1f0c6236651057377c33246238ce2a
if [ $rc != 0 ] && grep -q -x -F "repr-haskell: native read: $bw/TArrows3900.hs: rejected" "$bw/job.log" \
  && grep -q -x -F '    Malformed head of type or class declaration: (a' "$bw/job.log" \
  && grep -q -x -F "... (3886 more lines; the whole in $bw/job/$bw/TArrows3900.hs.errors)" "$bw/job.log" \
  && [ "$(wc -c < "$bw/job.log")" -lt 20000 ] \
  && [ "$(sed "1s|^$bw/||" "$bw/job/$bw/TArrows3900.hs.errors" | sha256sum | cut -c1-64)" = $ghc3900 ] \
  && grep -q -x -F "read $bw/Plain.hs" "$bw/job.log" && grep -q -F 'repr-haskell read: 1 dumps, 1 converted, 0 misread, 0 failed' "$bw/job.log" \
  && [ -f "$bw/job/forms/hs/Plain.ae" ] && [ ! -e "$bw/job/$bw/Plain.hs.errors" ]; then
  echo "ok   the real tool: a job of two modules, the first refused by name with GHC's message (a head of 3,900 arrows: the log its first lines and the named cut, the file GHC's text), the second read, rc $rc"
else
  echo "FAIL the real tool on the job of two modules (rc $rc, the log $(wc -c < "$bw/job.log") bytes): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing|^ *-> a' "$bw/job.log" | cut -c1-300 | tail -4)"; st=1
fi
# and a module whose read overflows the stack (thrown in its read-text, as the 3,900 arrows' message did before) is that
# module's failure by name, the next module read: read-files itself, in one process
native_env
rc=0; out=$(arbace_tool -e "(require '[arbace.repr.haskell.native :as nv] '[arbace.repr.haskell.cpp :as cpp])
  (let [rt nv/read-text]
    (with-redefs [nv/read-text (fn [t f & more] (if (= f \"$bw/Overflow.hs\") (throw (StackOverflowError.)) (apply rt t f more)))]
      (binding [cpp/*sysroot* \"$nsysroot\"]
        (println \"read-files:\" (nv/read-files \"$bw/sim\" [] [\"$bw/Overflow.hs\" \"$bw/Plain.hs\"] :libdir \"$libdir\")))))" 2>&1) || rc=$?
if [ $rc = 0 ] && grep -q -F "repr-haskell: native read: $bw/Overflow.hs: java.lang.StackOverflowError" <<< "$out" \
  && grep -q -x -F "read $bw/Plain.hs" <<< "$out" && grep -q -x -F 'read-files: 1' <<< "$out" && [ -f "$bw/sim/$bw/Plain.hs.edn" ]; then
  echo "ok   read-files: a module whose read overflows is that module's failure by name, the next one read"
else
  echo "FAIL read-files on a module whose read overflows (rc $rc): $(grep -v -E '^Reflection warning|recur arg|^Auto-boxing' <<< "$out" | cut -c1-300 | tail -3)"; st=1
fi
# the walks after the parse, each past the evaluator's depth (queue 859: one red zone removed fails here by name)
arbace_tool -p "$root/test" -m haskell.walks-test 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing' || st=1
# the bound of 1,000 through the real tool in mode :full (queue 859's review, F1 and F4)
b2=$bw/full; mkdir -p "$b2/hs"
w2line LineLams999 "x = $(rep '\y -> ' 999)a"
w2 ConPats499 "f $(rep '(Just ' 499)a$(rep ')' 499) = a"
w2hdk HdkForallChain999 '-- | a chain' "x :: $(rep 'forall a. a -> ' 999)a" 'x = x'
w2hdk HdkArrows3993 '-- | arrows' 'x :: a -- ^ an argument' "$(rep $'  -> a -- ^ an argument\n' 3992)  -> a -- ^ an argument" 'x = x'
full_and_back 1000
if [ $st = 0 ]; then echo "repr-haskell bounds: the environment's 3 cases, the real tool's 3, read-files' 1 and mode :full's 2, 0 failing"; else echo "repr-haskell bounds: FAIL"; fi
[ $st = 0 ]
