#!/bin/bash
# The native typer's integer literals (arbace.repr.ocaml.typer.typecore's int-literal, found by bin/core-kernel bound-diff, doc/core/SPEC.md
# §50): each of int, int32, int64 and nativeint at its minimum (the minus the constant's own), its maximum, max + 1 (allowed and wrapped
# to the minimum, ocamlc's Int_literal_converter, PR#4210), max + 2 and its negation (refused), the unsigned top of 0x (2 x max + 1,
# wrapped on purpose to -1) and one past it (refused), and 0o, 0b, 0u and underscores; each accepted with ocamlc's value or refused with
# ocamlc's message ("Integer literal exceeds the range of representable integers of type T"), the rule read from the pinned sources
# ocaml-5.5.0's utils/misc.ml and runtime/ints.c (parse_intnat, caml_int64_of_string). Then the minimum as an expression's and a
# pattern's -N through the whole typer (the parser's mkuminus). A modifier ocamlc has not (12g, 1.2g) refused with its message
# (typing/typecore.ml:344, :348, :8034). The controls: OCAML_TYPER_MUTANT=hex-signed (0x read as signed) and modifier-accept (the old
# reading of other modifiers) must each fail rows. One stage-0 process a run; no toolchain.
# Run: bash test/ocaml/int_literals_test.bash
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
W=$root/.tmp/w/int-literals; rm -rf "$W"; mkdir -p "$W"
# LITERAL SUFFIX WANT: WANT the value ocamlc gives the literal, "refused T" (out of T's range), or "unknown" (a modifier ocamlc has
# not: typing/typecore.ml:344 and :348, Unknown_literal, the message :8034's); f:LITERAL a float's
cat > "$W/rows" <<'EOF'
-4611686018427387904 - -4611686018427387904
4611686018427387903 - 4611686018427387903
4611686018427387904 - -4611686018427387904
4611686018427387905 - refused int
-4611686018427387905 - refused int
0x7fffffffffffffff - -1
0x8000000000000000 - refused int
0x3fffffffffffffff - 4611686018427387903
-0x1 - -1
0o777 - 511
0b1010 - 10
0u4611686018427387904 - -4611686018427387904
1_000_000 - 1000000
-2147483648 l -2147483648
2147483647 l 2147483647
2147483648 l -2147483648
2147483649 l refused int32
-2147483649 l refused int32
0xffffffff l -1
0x100000000 l refused int32
0x7fffffff l 2147483647
0u4294967295 l -1
-9223372036854775808 L -9223372036854775808
9223372036854775807 L 9223372036854775807
9223372036854775808 L -9223372036854775808
9223372036854775809 L refused int64
-9223372036854775809 L refused int64
0xffffffffffffffff L -1
0x10000000000000000 L refused int64
0x8000000000000000 L -9223372036854775808
1_0 L 10
-9223372036854775808 n -9223372036854775808
9223372036854775807 n 9223372036854775807
9223372036854775808 n -9223372036854775808
9223372036854775809 n refused nativeint
-9223372036854775809 n refused nativeint
0xffffffffffffffff n -1
0x10000000000000000 n refused nativeint
12 g unknown
1234567890_1234567890_1234567890_1234567890_1234567890 z unknown
0x32 g unknown
f:1.2 g unknown
f:1234567890_1234567890_1234567890_1234567890_1234567890. z unknown
f:1.2e3 - 1.2e3
EOF
# the rows through typecore's constant, a line each: the value, or "refused" and the message
cat > "$W/run.ae" <<'EOF'
(require 'arbace.repr.ocaml.typer.typecore)
(doseq [l (arbace.string/split-lines (slurp (first *command-line-args*)))
        :let [[s sfx] (arbace.string/split l #" ") fl (.startsWith ^String s "f:") s (if fl (subs s 2) s)]]
  (println (try (let [[[_ v]] (arbace.repr.ocaml.typer.typecore/constant {:pconst_desc [(if fl :Pconst_float :Pconst_integer) s (when (not= sfx "-") (first sfx))]})] (str v))
                (catch arbace.lang.ExceptionInfo e (str "refused " (.getMessage e))))))
EOF
cut -d' ' -f1-2 "$W/rows" > "$W/lits"
bad=0
judge() { # OUT: each row's outcome against the rows'; prints the rows that differ, status 1 if any
  local n=0 i=0 lit sfx want got msg
  while read -r lit sfx want && read -r got <&3; do
    i=$((i + 1))
    case $want in
      refused*) msg="refused Integer literal exceeds the range of representable integers of type ${want#refused }"
                [ "$got" = "$msg" ] || { echo "  row $i ($lit $sfx): want ocamlc's refusal ($msg), got $got"; n=$((n + 1)); } ;;
      unknown) msg="refused Unknown modifier $sfx for literal ${lit#f:}$sfx"
               [ "$got" = "$msg" ] || { echo "  row $i ($lit $sfx): want ocamlc's refusal ($msg), got $got"; n=$((n + 1)); } ;;
      *) [ "$got" = "$want" ] || { echo "  row $i ($lit $sfx): want $want, got $got"; n=$((n + 1)); } ;;
    esac
  done < "$W/rows" 3< "$1"
  [ "$i" = "$(grep -c '' "$W/rows")" ] || { echo "  $i outcome(s) for $(grep -c '' "$W/rows") rows"; n=$((n + 1)); }
  [ $n = 0 ]
}
arbace_tool "$W/run.ae" "$W/lits" > "$W/out" 2> "$W/err"
if judge "$W/out" > "$W/judge"; then echo "ok   $(grep -c '' "$W/rows") literals of int, int32, int64 and nativeint as ocamlc reads them"
else echo "FAIL the literals differ from ocamlc's:"; cat "$W/judge" "$W/err" | head -20; bad=1; fi
# the minimum through the whole typer: an expression's -N and a pattern's -N, the minus the constant's own (the parser's mkuminus)
ln -sfn "$root/test/core/bound/duo-stdlib" "$W/duo-stdlib"
printf 'let a = -9223372036854775808L\nlet b = -4611686018427387904\nlet f = function -9223372036854775808L -> 1 | _ -> 0\nlet g = function -2147483648l -> 1 | _ -> 0\n' > "$W/m.ml"
if (cd "$W" && arbace_tool -m arbace.repr.ocaml.typer lambda --simplify --stdlib duo-stdlib --file m.ml m.ml > m.ae 2> m.err) \
   && grep -q '(int64 "-9223372036854775808")' "$W/m.ae" && grep -q '(int -4611686018427387904)' "$W/m.ae" && grep -q '(int32 "-2147483648")' "$W/m.ae"; then
  echo "ok   the minimum as an expression's and a pattern's -N through the typer"
else echo "FAIL the minimum through the typer: $(grep -v '^$' "$W/m.err" | head -2)"; bad=1; fi
# the control: the unsigned prefixes read as signed must fail rows
OCAML_TYPER_MUTANT=hex-signed arbace_tool "$W/run.ae" "$W/lits" > "$W/out-mutant" 2> "$W/err-mutant"
if judge "$W/out-mutant" > "$W/judge-mutant"; then echo "FAIL the control hex-signed (0x read as signed) went unseen"; bad=1
else echo "ok   the control hex-signed found: $(grep -c 'row' "$W/judge-mutant") row(s) differ"; fi
# the control of the modifiers: the old reading (an integer's other modifier read as an int, a float's dropped) must fail rows
OCAML_TYPER_MUTANT=modifier-accept arbace_tool "$W/run.ae" "$W/lits" > "$W/out-mutant2" 2> "$W/err-mutant2"
if judge "$W/out-mutant2" > "$W/judge-mutant2"; then echo "FAIL the control modifier-accept (other modifiers accepted) went unseen"; bad=1
else echo "ok   the control modifier-accept found: $(grep -c 'row' "$W/judge-mutant2") row(s) differ"; fi
exit $bad
