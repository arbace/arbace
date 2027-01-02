#!/bin/bash
# go-smoke (bin/arbace-go --gate) fails when TLS is not asked (gate-asked-0102). Until 2027-01-01 a tools/tlsserver that did not build,
# or did not start, was a "skip" line: none of TLS's seven checks ran and the step passed. The smoke of bin/arbace-go with its
# helpers stubbed and its other checks taken for good, so that its status is TLS's alone; nothing of Arbace runs.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-smoke-tls-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
# smoke_of SCRIPT BUILD START: SCRIPT's smoke on an empty root, tools/tlsserver's build and start ending so; its output in $t/out
smoke_of() (
  root=$t/root arches=amd64 dir=$t discard=$t/discard smoke_rlwrap=; mkdir -p "$root/.tmp"
  run() { return 0; }; run_for() { return 0; }; store_checks() { :; }
  tls_build_server() { return "$b"; }; tls_server() { [ "$s" = 0 ] && TLS_SERVER_PID=1; return "$s"; }
  tls_server_stop() { :; }; tls_checks() { check "TLS asked" 1 1; }
  b=$2 s=$3
  eval "$(sed -n '/^smoke() {/,/^}/p' "$1" | sed 's/^      if \[ "\$2" = "\$3" \]; then/      if true; then/')"
  smoke
) > "$t/out" 2>&1
f=$here/bin/arbace-go
if smoke_of "$f" 0 0 && grep -q '^  ok   TLS asked' "$t/out"; then ok "the test server up: TLS asked, the smoke passes"; else no "the test server up: $(grep FAIL "$t/out" | head -3)"; fi
if smoke_of "$f" 1 0; then no "the test server not built: the smoke passes"; else grep -q '^  FAIL TLS' "$t/out" && ok "the test server not built: FAIL, the smoke fails" || no "not built: failed otherwise: $(tail -3 "$t/out")"; fi
if smoke_of "$f" 0 1; then no "the test server not started: the smoke passes"; else grep -q '^  FAIL TLS' "$t/out" && ok "the test server not started: FAIL, the smoke fails" || no "not started: failed otherwise: $(tail -3 "$t/out")"; fi
# the control: with the failure not counted, as it was, the smoke passes
sed '/FAIL TLS: tools\/tlsserver/,/fails=/s/fails=.*/:/' "$f" > "$t/was"
if cmp -s "$f" "$t/was"; then no "the control changed nothing"; elif smoke_of "$t/was" 1 0; then ok "control: the failure not counted: passed, as before"; else no "the control fails: $(grep FAIL "$t/out" | head -3)"; fi
echo "fail-open-smoke-tls-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
