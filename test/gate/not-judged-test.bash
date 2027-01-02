#!/bin/bash
# What a check leaves unjudged is said by lines "not judged: ITEM: REASON" and named in test/gate/not-judged.txt (bin/lib/not-judged.bash, 2027-01-01):
# the function on made-up lists; then the committed list: each line
# has a reason, each check it names is one a script of bin/ asks, and each check asked has its lines.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/not-judged-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1: $(tail -2 "$t/out" | tr '\n' ' ')"; }
mkdir -p "$t/r/bin/lib" "$t/r/test/gate"; cp "$here/VERSION" "$t/r/"; cp "$here/bin/lib/root-guard.bash" "$t/r/bin/lib/"
known=$t/r/test/gate/not-judged.txt
nj() ( root=$t/r; . "$here/bin/lib/not-judged.bash" && not_judged "$@" ) > "$t/out" 2>&1
printf '# a note\nbake crust the oven is another house'"'"'s\nbake crumb the same\n' > "$known"
nj bake "crust crumb salt" "" && [ ! -s "$t/out" ] && ok "nothing left: nothing said" || no "nothing left"
nj bake "crust crumb salt" "crust" && grep -qxF "not judged: crust: the oven is another house's" "$t/out" && [ "$(wc -l < "$t/out")" = 1 ] && ok "one left and named: said, and passes" || no "one left and named"
nj bake "crust crumb salt" "crust salt" && no "one left and not named passed" || { grep -q '^FAIL: bake: salt is not judged' "$t/out" && ok "one left and not named: fails by name" || no "not named"; }
nj bake "crust salt" "crust" && no "a line of no item passed" || { grep -q '^FAIL: bake: .* names bake crumb, which' "$t/out" && ok "a line whose item the check has no more: fails by name" || no "stale"; }
nj boil "egg" "egg" && no "another check's lines took it" || ok "a check without a line: fails"
echo 'bake crust' > "$known"; nj bake "crust" "crust" && no "a line without a reason passed" || ok "a line without a reason: fails"
rm "$known"; nj bake "crust" "crust" && no "no list passed" || ok "no list: fails"
# lines a tool printed by itself
nl() ( root=$t/r; . "$here/bin/lib/not-judged.bash" && not_judged_lines "$@" ) > "$t/out" 2>&1
printf 'bake crust x\nbake salt y\n' > "$known"; printf '(println "not judged: crust: a")\n(println "not judged: salt: b")\n' > "$t/src"
printf 'not judged: crust: a\nok\n' > "$t/log"; nl bake "$t/log" "$t/src" && [ ! -s "$t/out" ] && ok "a tool's own line, in the list: passes, and is not said twice" || no "a tool's own line"
sed -i '/crust/d' "$known"; nl bake "$t/log" "$t/src" && no "a tool's own line that the list lacks passed" || ok "a tool's own line that the list lacks: fails"
printf 'bake crust x\nbake crumb y\n' > "$known"; nl bake "$t/log" "$t/src" && no "a stale line passed" || ok "a line the tool can't print any more: fails"
# bin/gate-tests: what a passing test leaves, in a checkout of two made-up tests
g=$t/g; mkdir -p "$g/test/gate" "$g/bin"; cp -r "$here/bin/lib" "$g/bin/lib"; cp "$here/bin/gate-tests" "$g/bin/"; cp "$here/VERSION" "$g/"
printf '#!/bin/bash\necho "not judged: oven-door: no door here"\n' > "$g/test/gate/a-test.bash"; printf '#!/bin/bash\necho traced; exit 77\n' > "$g/test/gate/b-test.bash"; chmod +x "$g"/test/gate/*
gt() ( cd "$g" && env -u TMPDIR HEAVY_LOCK_TEST_CGROUP=0 GATE_AUDITED=1 bin/gate-tests --no-exe ) > "$t/out" 2>&1
printf 'gate-tests oven-door a house without one\ngate-tests b-test-traced the audit\n' > "$g/test/gate/not-judged.txt"
gt && grep -qx 'not judged: oven-door: a house without one' "$t/out" && grep -qx 'not judged: b-test-traced: the audit' "$t/out" && ok "gate-tests says what its passing tests left" || no "gate-tests: what its tests left"
sed -i '/oven/d' "$g/test/gate/not-judged.txt"; gt && no "gate-tests passed with an item the list lacks" || { grep -q '^FAIL: gate-tests: oven-door is not judged' "$t/out" && ok "an item the list lacks fails gate-tests" || no "gate-tests: failed for another reason"; }
# the committed list
f=$here/test/gate/not-judged.txt
bad=$(awk '!/^#/ && NF && NF < 4' "$f"); [ -z "$bad" ] && ok "every line has its reason" || { echo "$bad" > "$t/out"; no "a line without a reason"; }
for s in $(awk '!/^#/ && NF { print $1 }' "$f" | sort -u); do
  if grep -rqE "not_judged(_lines)? $s " "$here/bin" "$here/test/haskell/hsi/pin-cwd-test.bash"; then ok "$s: a script of bin/ asks it"; else echo "$s" > "$t/out"; no "$s: no script of bin/ asks it"; fi
done
for s in $(grep -rhoE '&& not_judged [a-z0-9-]+' "$here/bin" | awk '{ print $3 }' | sort -u); do
  [ "$s" != goi-controls ] || continue   # (no line by right: every control's subject passes, and one that doesn't fails)
  grep -q "^$s " "$f" && ok "$s: the list has its lines" || { echo "$s" > "$t/out"; no "$s: asked, and the list has no line of it"; }
done
echo "not-judged-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
