#!/bin/bash
# repr-ocaml's --only-list and its tools' controls (fail-open-3-1222, the sweep's item 3; main's rule: every step of the final proof
# must be able to fail). The round trip's --only-list dropped an id of a run corpus its list lacks (a file gone or renamed: the run
# judged fewer and passed); ocamllex-check's and ocamlyacc-check's crossed controls "failed as they must" on a missing output or
# record (an empty digest differs from any). The blocks of bin/repr-ocaml, as written, on planted lists, outputs and records.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-repr-ocaml-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
blk() { awk -v a="$1" -v b="$2" 'index($0, a) { on = 1 } on { print } on && index($0, b) { exit }' "$here/bin/repr-ocaml"; }
# --only-list: corpus c's list a.ml b.ml; the ids c/a.ml c/gone.ml d/x.ml (d not run)
O=$(blk '    if [ -n "${ONLY_LIST:-}" ]; then' '[ -s "$list" ] || {')
printf 'a.ml\nb.ml\n' > "$t/c.list"
only() { ( f() { local list=$t/c.list bad=0 id=c; ONLY_LIST=$1; cp "$t/c.list.orig" "$list"; for _ in 1; do eval "$O
    fi"; done; echo "bad=$bad list=$(tr '\n' ' ' < "$list")"; }; f "$1" ) 2>&1; }
cp "$t/c.list" "$t/c.list.orig"
printf 'c/a.ml\nd/x.ml\n' > "$t/l1"; printf 'c/a.ml\nc/gone.ml\nd/x.ml\n' > "$t/l2"
o=$(only "$t/l1"); [ "$(tail -1 <<< "$o")" = "bad=0 list=a.ml " ] && ok "--only-list: the run corpus's listed ids, another corpus's left" || no "--only-list: $o"
o=$(only "$t/l2"); grep -q '^FAIL --only-list: 1 ids of c not in its list: c/gone.ml' <<< "$o" && grep -qx 'FAILED c/gone.ml' <<< "$o" && [ "$(tail -1 <<< "$o")" = "bad=1 list=a.ml " ] \
  && ok "--only-list: an id of a run corpus its list lacks fails, named for the rotation" || no "--only-list: $o"
# ocamllex-check's control: the record's lines ["F" "SHA-ML" "SHA-OUT"], W/nat/F.ml
L=$(blk '  local got line sm so rf ok=0 diff=0 missing=0 first="" second=""' '  echo "ocamllex-check: $ok of')
lex() { ( W=$t/lx bad=0 rec=$t/lx.rec; eval "$L"; echo "diff=$diff" ) 2>&1; }
mkdir -p "$t/lx/nat"; printf 'a.mll\nb.mll\n' > "$t/lx/list.txt"; echo nat > "$t/lx/nat.log"
for f in a b; do echo "rule $f" > "$t/lx/nat/$f.ml"; echo "out $f" > "$t/lx/nat/$f.ml.out"; done
sh() { sha256sum < "$1" | cut -d' ' -f1; }
printf '["a.mll" "%s" "%s"]\n["b.mll" "%s" "%s"]\n' "$(sh "$t/lx/nat/a.ml")" "$(sh "$t/lx/nat/a.ml.out")" "$(sh "$t/lx/nat/b.ml")" "$(sh "$t/lx/nat/b.ml.out")" > "$t/lx.rec"
o=$(lex); grep -q 'control a.mll against b.mll.s record fails as it must' <<< "$o" && grep -qx 'diff=0' <<< "$o" && ok "ocamllex-check: the control differs, judged" || no "ocamllex: $o"
mv "$t/lx/nat/a.ml" "$t/a.ml"; o=$(lex)
grep -q '^ocamllex-check: control not judged: a.mll' <<< "$o" && ok "ocamllex-check: the subject's output missing, the control fails (not judged)" || no "ocamllex missing output: $o"
mv "$t/a.ml" "$t/lx/nat/a.ml"; printf 'a.mll\n' > "$t/lx/list.txt"; o=$(lex)
grep -q '^ocamllex-check: control not judged: a.mll.s output or no second file' <<< "$o" && ok "ocamllex-check: one file only, no reference: the control fails" || no "ocamllex one file: $o"
# ocamlyacc-check's control: runs k1..k3, the record's manifests
eval "$(sed -n '/^yacc_manifest() {/,/^}/p' "$here/bin/repr-ocaml")"
Y=$(blk '  local ok=0 diff=0 k1="" key1="" key2="" i=0' '  echo "ocamlyacc-check: $ok of')
yacc() { ( W=$t/y bad=0 n=3 rec=$t/y.rec; eval "$Y"; echo "diff=$diff" ) 2>&1; }
mkdir -p "$t/y/nat"; : > "$t/y/list.txt"; echo nat > "$t/y/nat.log"
for k in 1 2 3; do d=$t/y/nat/k$k; mkdir -p "$d"; echo "p$k.mly" > "$d.in"; echo "%% $k" > "$d/p$k.mly"; echo "let x = $k" > "$d/p$k.ml"; echo out > "$d.out"; printf 'k%s\tp%s.mly\n' $k $k >> "$t/y/list.txt"; done
{ for k in 1 2 3; do echo " $(yacc_manifest "$t/y/nat/k$k" "p$k.mly")"; done; } > "$t/y.rec"
o=$(yacc); grep -q 'control p1.mly.s .ml against p3.mly.s record fails as it must' <<< "$o" && grep -qx 'diff=0' <<< "$o" && ok "ocamlyacc-check: the control differs, judged" || no "ocamlyacc: $o"
rm "$t/y/nat/k1/p1.ml"; { for k in 1 2 3; do echo " $(yacc_manifest "$t/y/nat/k$k" "p$k.mly")"; done; } > "$t/y.rec"; o=$(yacc)
grep -q '^ocamlyacc-check: control not judged: p1.mly' <<< "$o" && ok "ocamlyacc-check: the subject's .ml missing, the control fails (not judged)" || no "ocamlyacc missing .ml: $o"
echo "fail-open-repr-ocaml-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
