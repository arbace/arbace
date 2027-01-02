#!/bin/bash
# test/judges/lib.bash (the essential *-rt-judges steps): a judge killed on a planted case is no "caught" (gate-asked-0102; each
# case asks a status that is not 0, and a killed run's is not). The executable is a stub that answers, refuses or dies.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR" "$here/.tmp"
t=$(mktemp -d "$TMPDIR/fail-open-judges-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1: $(tr '\n' ';' < "$t/out")"; }
cat > "$t/exe" <<'X'
#!/bin/bash
case $1 in yes) exit 0 ;; refuse) exit 1 ;; die) kill -9 $$ ;; panic) exit 2 ;; esac
X
chmod +x "$t/exe"
# crop ANSWER: a crop's judges script: a case the judge must refuse, answered ANSWER, and the control it must pass
crop() ( . "$here/test/judges/lib.bash"; trap 'rm -rf "$scratch"' EXIT; exe=$t/exe
  judge "the planted case" "$([ "$(ae "$1" > "$scratch/o" 2>&1; echo $?)" != 0 ]; echo $?)"
  judge "control" "$([ "$(ae yes; echo $?)" = 0 ]; echo $?)"
  judges_end ) > "$t/out" 2>&1
export ARBACE_HOST_EXE=$t/exe
if crop refuse; then ok "a case refused: caught"; else no "a case refused"; fi
if crop yes; then no "a case let pass"; else ok "a case let pass: missed"; fi
for a in die panic; do
  if crop $a; then no "a judge that $a: caught, status 0"
  elif grep -q '^FAIL a run that is no answer: status [0-9]*: '$a "$t/out"; then ok "a judge that ends by $a: the step fails by the run's name"
  else no "a judge that $a"; fi
done
echo "fail-open-judges-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
