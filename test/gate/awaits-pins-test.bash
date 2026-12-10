#!/bin/bash
# Queue 649 (JV9's splice, the planner's third refusal): a pin not made yet, :awaits-pins (test/gate/plan.ae's header). On a
# made-up table and store:
#  (a) an :awaits-pins pin that is not one of the step's :pins: the table refused
#  (b) the awaited pin missing: the step absent ("pin PATH not made yet (awaited)"), no key, no .inputs; a step that needs it
#      still runs; the runner's absent status, no pass recorded
#  (c) the pin made: the step keyed and run as any other, its why "awaited pin PATH exists: drop :awaits-pins", the pin in its
#      material; gate.crops check reports the stale mark (control: no such problem while the pin is missing)
#  (d) control: a missing pin NOT listed in :awaits-pins is still refused ("is not a file")
# Seconds, no build, no gate run. Usage: test/gate/awaits-pins-test.bash
# needs: exe (the planner on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/awaits-pins-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
bad=0 n=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"

r=$t/root; mkdir -p "$r/test/gate" "$r/bin" "$r/pk"
printf '#!/bin/bash\nexit 0\n' > "$r/bin/tool"
echo 1 > "$r/test/gate/epoch"
echo "0000  other" > "$r/pk/other.sha256"
# table NAME AWAITS PINS: a table whose step w pins PINS and awaits AWAITS, and a step d that needs w
table() {
  cat > "$t/$1.edn" <<EOT
{:groups {}
 :steps
 [{:name w :mem-gib 1 :phase :essential :chain c :cmd "bin/tool" :inputs ["bin/tool"] :hosts [] :pins [$3]$2}
  {:name d :mem-gib 1 :phase :essential :chain c :needs [w] :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}]}
EOT
}
table good ' :awaits-pins ["pk/pack.sha256"]' '"pk/other.sha256" "pk/pack.sha256"'
table notpins ' :awaits-pins ["pk/pack.sha256"]' '"pk/other.sha256"'
table unlisted '' '"pk/other.sha256" "pk/pack.sha256"'
files() { (cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$t/files.sha256"; }
store=$t/store; mkdir -p "$store"
export GATE_CANARY=0; unset GATE_LOADS
plan() { local d=$t/$1; rm -rf "$d"; mkdir -p "$d"; cp "$t/files.sha256" "$d/"; : > "$d/ancestors.txt"
  echo '{:gate "g"}' > "$d/hosts.edn"
  (cd "$here" && GATE_STEPS=$t/$2.edn arbace_tool -p "$here/test" -m gate.plan plan "$r" "$d" "$store" essential) > "$d.out" 2>&1; }
col() { awk -F'\t' -v n="$2" -v c="$3" '$1 == n {print $c}' "$t/$1/plan.tsv" 2>/dev/null; }
problems() { (cd "$here" && arbace_tool -p "$here/test" -m gate.crops check "$r" "$t/$1.edn") > "$t/$2.crops" 2>&1; }

# ---- (a) not one of its :pins
files
plan a notpins; st=$?
[ $st != 0 ] && grep -q 'w: :awaits-pins pk/pack.sha256 is not one of its :pins' "$t/a.out" \
  && ok "(a) an awaited pin outside :pins: the table refused" || no "(a) status $st: $(head -5 "$t/a.out")"

# ---- (d) the control: a missing pin not listed
plan dd unlisted; st=$?
[ $st != 0 ] && grep -q 'w: pin pk/pack.sha256 is not a file' "$t/dd.out" \
  && ok "(d) control: a missing pin not in :awaits-pins still refused" || no "(d) status $st: $(head -5 "$t/dd.out")"

# ---- (b) the awaited pin missing
plan b good; st=$?
if [ $st = 0 ] && [ "$(col b w 2)" = absent ] && grep -q 'pin pk/pack.sha256 not made yet (awaited)' "$t/b/plan.tsv" \
   && [ ! -e "$t/b/plan/w.inputs" ]; then ok "(b) the pin missing: w absent, its why the awaited pin, no key"
else no "(b) status $st, w $(col b w 2): $(head -5 "$t/b.out")"; fi
[ "$(col b d 2)" = run ] && ok "(b) d, which needs w, still runs" || no "(b) d: $(col b d 2)"
problems good bcrops
grep -q 'awaits-pins' "$t/bcrops.crops" && no "(b) gate.crops check flags a mark whose pin is missing: $(grep awaits-pins "$t/bcrops.crops")" \
  || ok "(b) control: gate.crops check has no problem with a mark whose pin is missing"
(
  logs=$t/b; status=0
  GATE_HEAVY_CMD=env; . "$here/bin/lib/gate-run.bash"
  record_pass() { echo "$1" >> "$t/recorded"; }
  load_plan
  run_one w; echo "rc $? status $status" > "$t/run.rc"
)
[ "$(cat "$t/b/w.status" 2>&1)" = absent ] && [ ! -e "$t/recorded" ] && grep -q '^rc 0 status 0' "$t/run.rc" \
  && ok "(b) the runner: w's status absent, no pass recorded, the run not failed" \
  || no "(b) the runner: $(cat "$t/b/w.status" "$t/run.rc" 2>&1)"

# ---- (c) the pin made
echo "1111  pack.tar.xz" > "$r/pk/pack.sha256"
files
plan c good; st=$?
if [ $st = 0 ] && [ "$(col c w 2)" = run ] && grep -q 'awaited pin pk/pack.sha256 exists: drop :awaits-pins' "$t/c/plan.tsv" \
   && grep -q ' pk/pack.sha256$' "$t/c/plan/w.inputs"; then ok "(c) the pin made: w keyed and run, its why asks to drop the mark"
else no "(c) status $st, w $(col c w 2): $(head -5 "$t/c.out")"; fi
problems good ccrops
grep -q 'w: :awaits-pins pk/pack.sha256 exists: drop the mark' "$t/ccrops.crops" \
  && ok "(c) gate.crops check reports the stale mark" || no "(c) gate.crops check: $(head -5 "$t/ccrops.crops")"

echo "awaits-pins-test: $((n - bad)) of $n"
[ $bad = 0 ]
