#!/bin/bash
# c-c23's round trip counts (fail-open-2-1222, the sweep's item 2; main's rule: every step of the final proof must be able to
# fail). bin/lib/repr-c/c23check ran `roundtrip --corpus c23` and discarded its status in each mode, so a failing round trip
# (its own controls' among them) passed unless a judge after it took the same file. c23check, in a planted tree whose round
# trip, judges and libraries are stubs: a round trip that fails fails the check, in the default mode and the oracle's; one
# that passes leaves the judges' verdict.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-c23-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
T=$t/tree; mkdir -p "$T/bin/lib/repr-c" "$T/test/oracle-records" "$T/test/c/c23"
cp "$here/bin/lib/repr-c/c23check" "$T/bin/lib/repr-c/"
echo ': ${TMPDIR:=$root/.tmp/tmp}; export TMPDIR; mkdir -p "$TMPDIR"' > "$T/bin/lib/tmpdir.bash"
echo 'arbace_tool() { [ "${STUB_JUDGE:-0}" = 0 ] || { case " $* " in *" judge "*) return 1 ;; esac; }; return 0; }' > "$T/bin/lib/tools.bash"
echo 'oracle_verdict() { return 0; }' > "$T/test/oracle-records/oracle.bash"
cat > "$T/bin/lib/repr-c/roundtrip" <<'X'
#!/bin/bash
mkdir -p "$REPR_C_RT_WORK/c23"; printf 'a.c\tok\tequal\tequal\t-\tequal\n' > "$REPR_C_RT_WORK/c23/forms.tsv"
echo "roundtrip stub: status ${STUB_RT:-0}"; exit "${STUB_RT:-0}"
X
chmod +x "$T/bin/lib/repr-c/roundtrip" "$T/bin/lib/repr-c/c23check"
printf 'a.c\t0\t%s\n' "$(printf 'int x;\n' | tee "$T/test/c/c23/a.c" | sha256sum | cut -c1-64)" > "$T/test/c/c23/ref-syntax-gcc15.tsv"
run() { (export REPR_C_C23_WORK=$t/w; "$T/bin/lib/repr-c/c23check" "$@") > "$t/out" 2>&1; echo $?; }
[ "$(STUB_RT=0 run)" = 0 ] && ok "a round trip that passes, judges that pass: 0" || no "the sound run: $(tail -3 "$t/out")"
[ "$(STUB_RT=1 run)" = 1 ] && grep -q '^FAIL: c23: the round trip failed' "$t/out" && ok "a failing round trip fails the check, said" || no "a failing round trip passed: $(tail -3 "$t/out")"
[ "$(STUB_RT=1 ARBACE_C_JUDGE=gcc run)" = 1 ] && ok "the records' mode (ARBACE_C_JUDGE=gcc): a failing round trip fails" || no "records mode passed: $(tail -3 "$t/out")"
[ "$(STUB_RT=0 STUB_JUDGE=1 run)" = 1 ] && ok "a passing round trip leaves a failing judge's verdict" || no "a failing judge passed"
grep -qx 2 <<< "$(grep -c '> "$work.rt.log" 2>&1 || status=1$' "$here/bin/lib/repr-c/c23check")" && ok "c23check: both round trips' statuses kept (the oracle's and the default)" || no "c23check: a round trip's status discarded"
echo "fail-open-c23-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
