#!/bin/bash
# repr/java's forms say nothing of the text's layout, and Java printed anew says what the forms say (java-layout-1224):
#   1. test/repr/java/java/sample/OnceElse.java with two comments a line, and on one line, gives the forms of
#      test/repr/java/expected (its once labels are decided on its tokens, not on its text);
#   2. test/repr/java/layout/lay/Esc.java, its words and numbers in Unicode escapes, gives the forms of the text decoded;
#   3. Num.java, Lng.java and Lit.java (constants that keep their types), Qual.java and Hide.java (a static after a statement)
#      and Tr.java there, printed anew and read again, give the same forms; Box.java (operands that are boxes) and Ovl.java
#      (what chooses an overload) too (java-layout-2-1224; their values: test/j2g/fixtures/java/Fx{BoxedOperands,OverloadChoice}),
#      and Gen.java (constructors of generic and local classes); Cast.java and VarArity.java (casts to a supertype), and
#      test/j2g/fixtures/java/FxFlowScope.java (pattern variables in scope past a loop or in a case's body, whose holders the
#      printed text must not show) and FxEmptyBody.java (java-refs-1224); Guard.java, a guard's pattern with more conditions
#      after it, and it printed back byte for byte in mode :full (class-ordinary-1225).
# Usage: test/repr/java/layout.bash [WORK-DIR] (default .tmp/repr-java-layout); on javac's tool executable (bin/repr-java).
# Exit status: 0 when all hold.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
cd "$root" || exit 2
. bin/lib/root-guard.bash
work=$(arbace_work_dir REPR_JAVA_LAYOUT_WORK "${1:-.tmp/repr-java-layout}") || exit 2
rm -rf "${work:?}" && mkdir -p "$work/v/bc/sample" "$work/v/one/sample" "$work/esc/lay" "$work/dec/lay" || exit 2
status=0; n=0
src=test/repr/java/java/sample/OnceElse.java
sed 's|^ *//.*||; s|^.*$|/* a comment before the line, " */&/* and one after it, { */|' "$src" > "$work/v/bc/sample/OnceElse.java"
sed 's|^ *//.*||; s|^  *||' "$src" | tr '\n' ' ' > "$work/v/one/sample/OnceElse.java"
cp test/repr/java/layout/lay/Esc.java "$work/esc/lay/"
perl -pe 's/\\u+([0-9a-fA-F]{4})/chr hex $1/ge' test/repr/java/layout/lay/Esc.java > "$work/dec/lay/Esc.java"
read_forms() { # NAME SRC-DIR
  bin/repr-java read --front both "$work/f/$1" "$2" > "$work/$1.log" 2>&1
  [ "$(grep -c ' 0 failed, 0 javac errors' "$work/$1.log")" = 2 ] || { echo "layout: $1: not read ($work/$1.log)"; status=1; return 1; }
}
same() { # NAME A B: the forms of two files, but the first line (which names the source)
  n=$((n + 1))
  if ! diff <(tail -n +2 "$2") <(tail -n +2 "$3") > "$work/$1.diff" || [ ! -s "$2" ]; then
    echo "layout: $1: the forms differ ($work/$1.diff):"; head -20 "$work/$1.diff"; status=1
  fi
}
for v in bc one; do
  read_forms "$v" "$work/v/$v" && for f in "$v" "$v.native"; do
    same "OnceElse-$f" test/repr/java/expected/java/sample/OnceElse.ae "$work/f/$f/sample/OnceElse.ae"; done
done
read_forms esc "$work/esc" && read_forms dec "$work/dec" && for f in "" .native; do
  same "Esc$f" "$work/f/dec$f/lay/Esc.ae" "$work/f/esc$f/lay/Esc.ae"; done
if read_forms lay "$root/test/repr/java/layout"; then
  bin/repr-java print --quiet --layout lines "$work/f/lay" "$work/p" > "$work/print.log" 2>&1 ||
    { echo "layout: not printed ($work/print.log)"; status=1; }
  read_forms again "$work/p" && for f in Box Cast Gen Guard Hide Lit Lng Num Ovl Qual Tr VarArity; do same "anew-$f" "$work/f/lay/lay/$f.ae" "$work/f/again/lay/$f.ae"; done
  # the forms themselves: m(int, int) and m(long, int), of which the bare (Lit/m 1 1) is the first
  for p in '(^[long int] Lit/m 1 1)' '(^[long int] Lit/m (if a 1 2) 1)'; do
    n=$((n + 1)); grep -qF -- "$p" "$work/f/lay/lay/Lit.ae" && grep -qF -- "$p" "$work/f/lay.native/lay/Lit.ae" ||
      { echo "layout: Lit: no $p in the forms"; status=1; }
  done
  # a Long beside a float is a float; +B of a Byte its int; an int's shift by a Long an int distance; an Object local its tag
  while IFS='|' read -r f p; do
    n=$((n + 1)); grep -qF -- "$p" "$work/f/lay/lay/$f.ae" && grep -qF -- "$p" "$work/f/lay.native/lay/$f.ae" ||
      { echo "layout: $f: no $p in the forms"; status=1; }
  done <<'EOF'
Box|(== (unchecked-float (.longValue L)) f)
Box|(< f (unchecked-float (.longValue L)))
Box|(Box/k (int (.byteValue B)))
Box|(unchecked-int (.longValue w))
Cast|^CharSequence w "v"
Cast|l6 ^Collection l
Gen|^Object v1 "v"
VarArity|^{:varargs String}
VarArity|^{:varargs CharSequence} ^{:type-args [CharSequence]} VarArity/arr
Ovl|^Object a (if y "a" "b")
Ovl|^Object b (if y (Long/valueOf 1) (Long/valueOf 2))
EOF
fi
mkdir -p "$work/fx/j2g/fixtures"; cp test/j2g/fixtures/java/Fx{FlowScope,EmptyBody}.java "$work/fx/j2g/fixtures/"
if read_forms fx "$work/fx"; then
  bin/repr-java print --quiet --layout lines "$work/f/fx" "$work/fxp" > "$work/fxprint.log" 2>&1 ||
    { echo "layout: not printed ($work/fxprint.log)"; status=1; }
  read_forms fxagain "$work/fxp" && for f in FxFlowScope FxEmptyBody; do
    same "anew-$f" "$work/f/fx/j2g/fixtures/$f.ae" "$work/f/fxagain/j2g/fixtures/$f.ae"; done
  n=$((n + 1)); grep -q '(set! held-' "$work/f/fx/j2g/fixtures/FxFlowScope.ae" && ! grep -q 'held\|MatchException' "$work/fxp/j2g/fixtures/FxFlowScope.java" ||
    { echo "layout: FxFlowScope: no holder in the forms, or one in the printed text"; status=1; }
fi
# mode :full gives a file back whose guard keeps a value for its case's body (a holder): the member is its record's text
n=$((n + 1)); mkdir -p "$work/g/lay"; cp test/repr/java/layout/lay/Guard.java "$work/g/lay/"
bin/repr-java read --full "$work/f/g" "$work/g" > "$work/g.log" 2>&1 && bin/repr-java print --quiet "$work/f/g" "$work/gp" >> "$work/g.log" 2>&1 &&
  grep -q '(set! held-' "$work/f/g/lay/Guard.ae" && cmp "$work/g/lay/Guard.java" "$work/gp/lay/Guard.java" ||
  { echo "layout: Guard: not given back byte for byte, or no holder in its forms ($work/g.log)"; status=1; }
[ "$n" = 35 ] || { echo "layout: $n of 35 comparisons made"; status=1; }
[ $status = 0 ] && echo "layout: $n comparisons, 0 differ"
exit $status
