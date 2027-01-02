#!/bin/bash
# The essential step c2j-recur (the user, 2026-12-31; doc/GATE-DIET-SURVEY.md, its last section) as the planner decides it: test/gate/steps.edn's own
# declaration in a table of its own, the checkout's file names with made-up digests, a store of the test's own. With a pass at its key it
# is skipped; a file of arbace/c2j/ changed or added, or a form of jrt's changed, runs it; a file that it doesn't read
# (C's reader, a crop's, the document) leaves it skipped. Seconds, no build, no gate run. Usage: test/gate/c2j-recur-key-test.bash
# needs: exe (the planner on stage 0)
set -u
root=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$root/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$root/.tmp/tmp}/c2j-recur-key-test.XXXXXX") || exit 2
trap 'rm -rf "$t"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }
. "$root/bin/lib/tools.bash"
steps=$root/test/gate/steps.edn
{ echo '{:groups {'; grep -m1 '^  :lib-base \[' "$steps"; echo '} :steps ['
  awk '/^  \{:name c2j-recur /{on = 1} on {print} on && /\]\}$/ {exit}' "$steps"; echo ']}'; } > "$t/steps.edn"
grep -q ':phase :essential' "$t/steps.edn" && ok "c2j-recur is an essential step" || no "c2j-recur is not essential: $(head -5 "$t/steps.edn")"
grep -q 'recur-test' <<< "$(grep ':cmd ".*test/c2j/units-test.bash' "$steps")" && no "the weekly c2j-tests runs the recur test again" || ok "the weekly c2j-tests leaves it to c2j-recur"
z=$(printf '0%.0s' $(seq 64))
git -C "$root" ls-files | LC_ALL=C sort | sed "s|^|$z  |" > "$t/files.sha256"
printf '{:stage0 "%s"}\n' "$z" > "$t/hosts.edn"; : > "$t/ancestors.txt"
export GATE_STEPS=$t/steps.edn GATE_CANARY=0 GATE_LOADS=$t/no-loads.edn; unset GATE_MEM_BUDGET_GIB
store=$t/store; mkdir -p "$store/c2j-recur"
# plan CHANGED...: the plan's decision when each CHANGED file has another digest (one that isn't there: added)
plan() {
  local d=$t/p f; rm -rf "$d"; mkdir -p "$d"; cp "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  { awk -v ch=" $* " 'index(ch, " " substr($0, 67) " ") == 0' "$t/files.sha256"; for f; do echo "1${z:1}  $f"; done; } | LC_ALL=C sort -k2 > "$d/files.sha256"
  (cd "$root" && arbace_tool -p "$root/test" -m gate.plan plan "$root" "$d" "$store" essential) > "$d.out" 2>&1 || { echo "no plan: $(tail -3 "$d.out")"; return; }
  awk -F'\t' '$1 == "c2j-recur" {print $2}' "$d/plan.tsv"
}
x=$(plan); [ "$x" = run ] && ok "never passed: run" || no "never passed: $x"
k=$(awk -F'\t' '$1 == "c2j-recur" {print $3}' "$t/p/plan.tsv")
: > "$store/c2j-recur/$k.log"; cp "$t/p/plan/c2j-recur.inputs" "$store/c2j-recur/$k.inputs"
printf '{:step "c2j-recur" :key "%s" :commit "c" :worktree "t" :date "2026-12-31T00:00:00Z" :secs 69 :maxrss-kib 1 :tree-peak-kib 1 :log-sha256 "%s"}\n' "$k" "$(sha256sum < /dev/null | cut -c1-64)" > "$store/c2j-recur/$k.edn"
x=$(plan); [ "$x" = skip ] && ok "nothing changed: skipped by its key" || no "nothing changed: $x"
for f in arbace/c2j/emit.ae arbace/c2j/a_new_one.ae go/arbace/jrt/array.ae; do
  x=$(plan "$f"); [ "$x" = run ] && ok "$f changed: run" || no "$f changed: $x"
done
x=$(plan arbace/c/run.ae arbace/js.ae arbace/repr/c/parse.ae doc/LAYOUT.md test/c2j/units-test.bash)
[ "$x" = skip ] && ok "C's reader, a document and another test changed: skipped" || no "files it doesn't read changed: $x"
exit $((bad > 0))
