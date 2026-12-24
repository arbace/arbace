#!/bin/bash
# The sweep's lower items (fail-open-3-1222, item 7; main's rule: every step of the final proof must be able to fail):
# - bin/repr-scheme check/roundtrip --corpus PATTERN: a pattern matching no corpus ran nothing of its own and passed; now refused.
# - bin/lib/repr-js/page.bash: with no TypeScript module (an empty sc.list) the strips' control said it failed as it must; now n/a.
# - bin/repr-wasm roundtrip: a control whose subject's .ae or reference was missing was left even when the run held both; now fails.
# The blocks as written, on stubs.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-lower-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
s=$here/bin/repr-scheme
eval "$(sed -n '/^selected() {/p;/^sel_check() {/,/^}/p' "$s")"
sc() { ( sel=("$@"); sel_check chibi-r7rs srfi-1 srfi-13 probes scans 2>&1; echo "st=$?" ); }
[ "$(sc 'srfi-*' probes | tail -1)" = st=0 ] && ok "scheme --corpus: patterns that match pass" || no "scheme: $(sc 'srfi-*' probes)"
o=$(sc 'srfi-*' 'srif-*'); grep -q 'bin/repr-scheme: --corpus srif-\* matches no corpus' <<< "$o" && [ "$(tail -1 <<< "$o")" = st=2 ] && ok "scheme --corpus: a pattern matching none is refused" || no "scheme: $o"
[ "$(grep -c '|| sel_check $(check_ids) probes\( scans\)\? || exit 2' "$s")" = 2 ] && ok "scheme: check and roundtrip refuse it" || no "scheme: sel_check not wired"
# js page's strips control
p=$here/bin/lib/repr-js/page.bash
J=$(awk 'index($0, "  if [ ! -s \"$w/sc.list\" ]; then echo \"n/a") { on = 1 } on { print } on && index($0, "else ok \"the strips'"'"' control fails as it must\"; fi") { exit }' "$p")
js() { ( w=$t/js name=app root=$here; mkdir -p "$w"; printf '%s' "$1" > "$w/sc.list"; okc() { :; }
         ok() { echo "OK $1"; }; bad() { echo "BAD $1"; }; arbace_tool() { return "$STUB"; }; eval "$J" ); }
o=$(STUB=1 js ""); grep -q '^n/a  app: the strips. control: the app has no TypeScript module' <<< "$o" && ! grep -q '^OK' <<< "$o" && ok "js page: no TypeScript module, the strips' control n/a, not ok" || no "js empty: $o"
o=$(STUB=1 js "ts a b"); grep -qx "OK the strips' control fails as it must" <<< "$o" && ok "js page: a strips' control that fails holds" || no "js fails: $o"
o=$(STUB=0 js "ts a b"); grep -q "^BAD the strips' control (a perturbed digest) passes" <<< "$o" && ok "js page: a strips' control that passes is bad" || no "js passes: $o"
# wasm's roundtrip controls
eval "$(sed -n 's/^    \(wasm_held() {.*\)$/\1/p' "$here/bin/repr-wasm")"
wh() { ( ids=(spec wabt); only=$2; wasm_held "$1" && echo held || echo not ); }
printf 'spec/a.wasm\n' > "$t/only"
[ "$(wh spec/a.wasm "")" = held ] && [ "$(wh spec/a.wasm "$t/only")" = held ] && [ "$(wh spec/b.wasm "$t/only")" = not ] && [ "$(wh other/a.wasm "")" = not ] \
  && ok "wasm: a file is held when its corpus ran and --only-list (if any) names it" || no "wasm_held"
grep -q 'if wasm_held "$subj" && wasm_held "$ref"; then echo "FAIL: control $cid: left, its files in this run' "$here/bin/repr-wasm" && ok "wasm roundtrip: a held control's missing file fails it" || no "wasm: not wired"
echo "fail-open-lower-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
