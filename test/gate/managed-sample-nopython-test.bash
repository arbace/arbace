#!/bin/bash
# The gate's step core-managed-sample runs no host python3 (CLAUDE.md, the crops' contract: no host toolchain at check time;
# queue 748, the fourth merge rehearsal's finding): a python3 (and python) stand-in first on PATH, recording each call and
# exiting 99, then bin/lib/core/managed-sample --units-only, the part of the step that ran python3 before (the controls'
# mutations of managed-oneshot.core, and tools/oneshot/gen-core.py's units, now tools/oneshot/gen_core.ae's on stage 0): it
# must make every unit (4 mutated samples, 8 one-shot units, one per grid shape) with no call recorded. Its control: the
# stand-in itself, called once, must be recorded and exit 99. Its scope (queue 779, L4): the units, the one part that ran
# python3; the rest of the step (bin/si light, the managed-build, the runs: a build and a minute, too heavy for gate-tests) is
# held by a static check instead: bin/si, bin/lib/core/managed-build and bin/lib/core/managed-sample name python on no line
# but a comment. Seconds, no build. Usage: test/gate/managed-sample-nopython-test.bash
# needs: exe (gen_core.ae on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/managed-sample-nopython-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }
mkdir -p "$t/bin"
for p in python3 python; do
  printf '#!/bin/sh\necho "%s $*" | tr "\\n" " " | cut -c1-200 >> "%s/calls"\nexit 99\n' "$p" "$t" > "$t/bin/$p"
  chmod +x "$t/bin/$p"
done
: > "$t/calls"
# the control: the stand-in is the python3 PATH finds, and it is recorded
PATH="$t/bin:$PATH" python3 -c 'print(1)' > /dev/null 2>&1; rc=$?
if [ $rc = 99 ] && [ "$(wc -l < "$t/calls")" = 1 ]; then ok "control: the stand-in python3 is found first on PATH, recorded, status 99"
else no "control: the stand-in python3 not recorded (status $rc, $(wc -l < "$t/calls") calls)"; fi
: > "$t/calls"
PATH="$t/bin:$PATH" MANAGED_SAMPLE_WORK=$t/work "$here/bin/lib/core/managed-sample" --units-only > "$t/out" 2>&1; rc=$?
n=$(wc -l < "$t/calls")
if [ "$n" = 0 ]; then ok "managed-sample --units-only: no python3 call"
else no "managed-sample --units-only: $n python3 calls: $(head -3 "$t/calls" | tr '\n' ';')"; fi
g=$( [ -s "$t/work/grid-names" ] && wc -w < "$t/work/grid-names" || echo 0)
made=0
for f in twice no-after force-value set-immutable retain-switch retain-switchc retain-switchw pool poolmax killpool passthru lastco \
         $( [ -s "$t/work/grid-names" ] && sed 's/[^ ][^ ]*/grid-&/g' "$t/work/grid-names"); do
  [ -s "$t/work/$f.core" ] && made=$((made + 1))
done
if [ $rc = 0 ] && [ "$g" -gt 0 ] && [ $made = $((12 + g)) ]; then ok "managed-sample --units-only: status 0, $made units (12 and $g grid shapes)"
else no "managed-sample --units-only: status $rc, $made units of $((12 + g)) ($(tail -2 "$t/out" | tr '\n' ' '))"; fi
# the rest of the step, statically: no line but a comment names python in the scripts it runs
for f in bin/si bin/lib/core/managed-build bin/lib/core/managed-sample; do
  l=$(grep -n -i 'python' "$here/$f" | grep -v '^[0-9]*:[[:space:]]*#' | head -1)
  if [ -z "$l" ]; then ok "$f: python named on no line but a comment"
  else no "$f: python named outside a comment: $(cut -c1-120 <<< "$l")"; fi
done
[ $bad = 0 ] && echo "managed-sample-nopython-test: passed" || echo "managed-sample-nopython-test: $bad failed"
[ $bad = 0 ]
