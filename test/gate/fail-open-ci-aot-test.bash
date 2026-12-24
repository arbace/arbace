#!/bin/bash
# ci's check --aot under CI_AOT_NODES=1 fails when the interpreted runs' judge fails (fail-open-1222, main's review, finding 4: the
# interpreted judge's status was dropped, the compiled judge's alone the step's). The script's judging tail run alone with a stub
# arbace_tool: each judge failing in turn, and both passing. No program run.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-ci-aot-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
f=$here/bin/lib/ci/check-aot
sed -n '/^if \[ -n "${CI_AOT_NODES:-}" \] && \[ "$interp" = "$work\/interp" \]; then$/,/^exit /p' "$f" > "$t/tail.sh"
grep -q '^exit ' "$t/tail.sh" && grep -q 'arbace.c.run test/c/host judge' "$t/tail.sh" || { echo "fail-open-ci-aot-test: check-aot's judging tail not found" >&2; exit 2; }
tail_rc() { # INTERP-RC COMPILED-RC
  (export CI_AOT_NODES=1 IRC=$1 CRC=$2; work=$t/w interp=$t/w/interp runref=r record= ids=(c)
   arbace_tool() { case "$*" in *arbace.c.run*) return "$IRC" ;; *arbace.c.cf2g*) return "$CRC" ;; esac; }
   . "$t/tail.sh") > "$t/o" 2>&1
}
tail_rc 0 0; [ $? = 0 ] && ok "both judges pass: the step passes" || no "both pass: $(cat "$t/o")"
tail_rc 1 0; [ $? = 1 ] && grep -q "the interpreted runs' judge failed" "$t/o" && ok "the interpreted judge failing fails the step, said" || no "interpreted fails: $(cat "$t/o")"
tail_rc 0 1; [ $? = 1 ] && ok "the compiled judge failing fails the step" || no "compiled fails: $(cat "$t/o")"
echo "fail-open-ci-aot-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
