#!/bin/bash
# bin/arbace's .tmp/arbace/kept/, what the front ends made of a person's own files, is pruned by bin/arbace itself (a person who only
# runs their files never runs the gate's prune): the ARBACE_OWN_KEEP used last stay, what a run uses among them.
# On a made-up checkout under TMPDIR, with a stub for Arbace (no front end runs; `check` of one .py file builds no tool).
# Usage: test/gate/own-kept-test.bash   (seconds)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/own-kept.XXXXXX") || exit 2
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
r=$t/clone; mkdir -p "$r/arbace/kernel" "$r/arbace/python" "$r/arbace/repr/python"; cp -a "$here/bin" "$r/"
: > "$r/arbace/kernel/own.ae"; : > "$r/arbace/python.ae"; : > "$r/arbace/repr/python.ae"
git -C "$r" init -q
# the stub: `... -m arbace.kernel.own unit|join ...` done, nothing wrong found
printf '#!/bin/bash\nexit 0\n' > "$t/arbace"; chmod +x "$t/arbace"
check() { echo "x = $1" > "$t/p.py"; (cd "$r" && env ARBACE_HOST_EXE="$t/arbace" ARBACE_OWN_KEEP=8 bin/arbace check "$t/p.py") > "$t/out" 2>&1 || { bad "check $1: $(tail -3 "$t/out")"; exit 1; }; }
kept=$r/.tmp/arbace/kept
mkdir -p "$kept"
for i in $(seq 1 20); do mkdir "$kept/old$i"; touch -d "$i hours ago" "$kept/old$i"; done
check 1
n=$(ls "$kept" | wc -l)
[ "$n" = 8 ] && ok "8 stay of 22" || bad "$n directories kept, 8 wanted"
[ -d "$kept/old1" ] && [ ! -e "$kept/old20" ] && ok "the newest stay, the oldest went" || bad "old1 or old20: $(ls "$kept" | tr '\n' ' ')"
# a run's own two, however long ago they were made, are among the newest after it
mine=$(ls "$kept" | grep -v '^old')
for d in $mine; do touch -d '100 hours ago' "$kept/$d"; done
check 1
for d in $mine; do [ -d "$kept/$d" ] || bad "what the run uses was removed: $d"; [ $(( $(date +%s) - $(stat -c %Y "$kept/$d") )) -lt 60 ] || bad "a used directory is not made the newest: $d"; done
[ $fail = 0 ] && ok "what a run uses becomes the newest" && rm -rf "$t"
exit $fail
