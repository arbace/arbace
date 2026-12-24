#!/bin/bash
# repr-rust roundtrip's --only is held to the run's corpora (fail-open-1222, main's ruling on the review's finding 2): each
# alternative of the regex, its groups' alternatives one by one (arbace.repr.rust/regex-alternatives), matches a file of the
# corpora, else the run fails naming it before any level (only-check). Until then a renamed or dropped file left the run unsaid,
# and rust-read-essential's regex never selected its crossed control's pair (core/src/bool.rs against borrow.rs), so the control
# was left in every run; the step's regex now names them. Planted corpora and the real corpus file, only-check on stage 0.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-repr-rust-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-repr-rust-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"
oc() { (cd "$here" && arbace_tool -m arbace.repr.rust only-check --only "$1" --corpora "$2") > "$t/o.out" 2>&1; }
echo '{:name "a" :crates [{:name core :files ["core/src/ascii.rs" "core/src/bool.rs" "alloc/src/rc.rs"]}]}' > "$t/a.edn"
echo '{:name "b" :crates [{:name std :files ["std/src/env.rs"]}]}' > "$t/b.edn"
oc 'core/src/(ascii|bool)\.rs|alloc/src/rc\.rs' "$t/a.edn" && grep -q -- '--only: 3 alternatives, 3 matching' "$t/o.out" \
  && ok "only-check: every alternative of the groups matches, passes" || no "only-check: a whole regex: $(cat "$t/o.out")"
oc 'core/src/(ascii|bool|gone)\.rs|alloc/src/rc\.rs' "$t/a.edn" && no "only-check: a group's alternative matching nothing passed" \
  || { grep -qF 'alternative core/src/(gone)\.rs matches no file' "$t/o.out" && ok "only-check: a group's alternative matching nothing fails by name" || no "only-check: not named: $(cat "$t/o.out")"; }
oc 'core/src/ascii\.rs|std/src/env\.rs' "$t/a.edn" && no "only-check: a top-level alternative of another corpus passed" \
  || { grep -qF 'alternative std/src/env\.rs matches no file' "$t/o.out" && ok "only-check: a top-level alternative matching nothing fails by name" || no "only-check: $(cat "$t/o.out")"; }
oc 'core/src/ascii\.rs|std/src/env\.rs' "$t/a.edn,$t/b.edn" && ok "only-check: the run's corpora together hold every alternative" || no "only-check: two corpora: $(cat "$t/o.out")"
oc '(?<![\w.-])(?:\Qcore/src/bool.rs\E|\Qalloc/src/rc.rs\E|\Qa|b.rs\E)(?![\w/-])' "$t/a.edn" && no "only-check: --only-list's form, a missing name passed" \
  || { grep -qF 'alternative (?<![\w.-])(?:\Qa|b.rs\E)(?![\w/-]) matches no file' "$t/o.out" && grep -q -- '--only: 3 alternatives, 2 matching' "$t/o.out" \
         && ok "only-check: --only-list's form, each name an alternative (\\Q..\\E kept whole, the lookarounds kept)" || no "only-check: --only-list's form: $(cat "$t/o.out")"; }
# rust-read-essential's own regex against the real corpus, and its crossed control's pair in it
re=$(sed -n "s/.*bin\/repr-rust roundtrip --text --only '\([^']*\)' rustc-1.99.1.*/\1/p" "$here/test/gate/crops/llvm-rust.edn" | sed 's/\\\\/\\/g')
oc "$re" "$here/test/rust/corpus-rustc-1.99.1.edn" && grep -q -- '--only: 10 alternatives, 10 matching' "$t/o.out" \
  && ok "rust-read-essential: its 10 alternatives each match a file of rustc-1.99.1" || no "rust-read-essential's regex ($re): $(cat "$t/o.out")"
grep -q ':subject "core/src/bool.rs" :reference "core/src/borrow.rs"' "$here/test/rust/roundtrip-controls.edn" \
  && [ "$(printf 'core/src/bool.rs\ncore/src/borrow.rs\n' | grep -cE "$re")" = 2 ] \
  && ok "rust-read-essential: the crossed control's pair (bool.rs, borrow.rs) is in the run" || no "rust-read-essential: the control's pair not selected"
grep -q 'arbace_tool -m arbace.repr.rust only-check --only "$only"' "$here/bin/repr-rust" && ok "bin/repr-rust roundtrip holds --only before any level" || no "bin/repr-rust: no only-check"
cmp -s <(grep -o "repr-rust roundtrip --text --only '[^']*'" "$here/test/gate/crops/llvm-rust.edn") <(grep -o "repr-rust roundtrip --text --only '[^']*'" "$here/test/gate/steps.edn") \
  && ok "steps.edn and the rust fragment carry the same regex" || no "steps.edn and test/gate/crops/llvm-rust.edn differ"
echo "fail-open-repr-rust-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
