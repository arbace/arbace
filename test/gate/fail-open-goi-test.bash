#!/bin/bash
# goi-check's essential subset holds each listed program to :pass (fail-open-2-1222, the sweep's item 1; main's rule: every step of
# the final proof must be able to fail). `bin/goi check --essential` judged its run by regressions against the reference's :pass
# rows and missing rows only: a test/goi/essential.txt program the reference records known, skip or fail passed with any result
# (only the whole check's divergences held it). essential_held, on planted lists, results and reference; and the real list
# against the real record (each of test/goi/essential.txt recorded :pass, so the step does not fail on main for it).
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-goi-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
eval "$(sed -n '/^essential_held() {/,/^}/p' "$here/bin/goi")"
printf 'a.go\nb.go\n' > "$t/list"; printf 'a.go\nb.go\nc.go\n' > "$t/refpass"
printf 'a.go\tpass\t\nb.go\tpass\t\n' > "$t/res"
[ -z "$(essential_held "$t/list" "$t/res" "$t/refpass")" ] && ok "essential_held: listed programs recorded :pass pass" || no "essential_held: a sound list: $(essential_held "$t/list" "$t/res" "$t/refpass")"
printf 'a.go\nb.go\nk.go\n' > "$t/list"; printf 'a.go\tpass\t\nb.go\tpass\t\nk.go\tknown\tspeed: slow\n' > "$t/res"
out=$(essential_held "$t/list" "$t/res" "$t/refpass")
[ "$out" = "   regression: k.go: essential, not recorded :pass (its result known speed: slow)" ] \
  && ok "essential_held: a listed program not recorded :pass is a regression line, by name" || no "essential_held: '$out'"
printf '%s\n' "$out" | sed -nE 's/^   regression: ([^ :]+): .*/\1/p' | grep -qx k.go && ok "its line is one failing() names (a list run's caller reads it)" || no "failing() would not name it"
grep -q 'ess=$(essential_held "$list" "$cwork/results.tsv" "$cwork/ref-pass.txt")' "$here/bin/goi" && ok "bin/goi check --essential runs essential_held before its verdict" || no "bin/goi: no essential_held"
sed -n 's/^ *\["\([^"]*\)" :pass.*/\1/p' "$here/test/goi/check-linux-amd64.edn" > "$t/rp"; grep -v '^#' "$here/test/goi/essential.txt" | grep . > "$t/ess"
printf '' > "$t/none"; out=$(essential_held "$t/ess" "$t/none" "$t/rp")
[ -z "$out" ] && ok "test/goi/essential.txt: each of its $(wc -l < "$t/ess") programs recorded :pass" || no "essential.txt not :pass: $(printf '%s\n' "$out" | head -3)"
echo "fail-open-goi-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
