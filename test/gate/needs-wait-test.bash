#!/bin/bash
# GTS-A (doc/GATE-SURVEY.md, "As built: GTS-A"): the runner's waits for a needed step of another chain, on made-up steps
# (sleeps and false) through bin/lib/gate-run.bash's run_one, run_chain and run_queue as bin/gate runs them concurrently.
#  1. night 12's failure (three haskell-lib-* steps "not run: haskell-lib-check did not pass" while it still ran): a step
#     needing a slower step of another chain, without the wait (GATE_NEED_WAIT=0, as before GTS-A) not run, with it run
#     after its need passed; a need that fails still fails its dependant
#  2. the serial runner beside the chains (GTS216 (a)'s --full): a serial step waits for a chain's step, and back
#  3. no deadlock: a cycle of needs across two chains, and a cycle through the chains' order (a1 needs b2, b1 needs a2),
#     both fail clearly ("a cycle of waits") and at once; a need later in the step's own chain fails at once; a need in no
#     runner's queue (a later phase) at once, as before; a need whose runner ended without it, or is gone (killed), fails
#     ("never run")
#  4. the ordinary gate's builds beside the checks (gate-speed-1231): bin/gate's own two blocks, the builds' and the essential
#     checks', on made-up steps: two builds that need nothing run beside each other and beside a check that needs neither, which
#     ends before them; a check that needs one waits for it; a build that fails fails its dependant and the run, not the others;
#     a :heavy build before all. Control: without the lane (GATE_LANES unset, as before) the same steps one build after the other,
#     the free check after both
# Seconds, no build, no gate run. Usage: test/gate/needs-wait-test.bash
# gate-tests: alone (its synthetic steps hold on each other by time: beside the others, under gate-reads-test's trace, a case lost its state, n-gate-parts)
set -u
unset audit_step audit_all GATE_CLEAN_INNER GATE_NEED_WAIT
for v in $(compgen -e); do case $v in GATE_LANES|GATE_LANES_*|GATE_LANE_*|GATE_MEM_BUDGET_GIB|GATE_MEM_LANE) unset "$v" ;; esac; done
unset ARBACE_HEAVY_HELD ARBACE_HEAVY_CMD HEAVY_LOCK_WAITS
here=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/needs-wait-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }

# run CASE "NAME PHASE CHAIN NEEDS CMD" ...: the steps as a plan (plan.tsv's columns), each phase's chains at once as
# bin/gate runs them (queue_chains, then run_chain in the background), the essential phase before the full one;
# SERIAL=1: the full phase's chain "serial" as GTS216 (a)'s serial runner (run_queue full.serial) beside the other chains
run() {
  local c=$1; shift
  (
    logs=$t/$c root=$here store=$t/$c/store; mkdir -p "$logs/plan" "$store"; : > "$logs/mem.tsv"
    GATE_HEAVY_CMD=env; . "$here/bin/lib/gate-run.bash"
    GATE_NEED_POLL=0.2
    record_pass() { :; }
    local l nm ph ch ne cm
    for l in "$@"; do
      read -r nm ph ch ne cm <<< "$l"
      # plan.tsv's columns as gate.plan writes them (GD4 added DECLARED and DISK before CMD, the last)
      printf '%s\trun\t%s\t%s\t%s\t%s\t-\tno\t1\t-\t0\t-\t-\t-\tno\t-\tcheck\t1\t-\t%s\n' "$nm" "k$nm" "$ph" "$ch" "$ne" "$cm"
    done > "$logs/plan.tsv"
    load_plan
    local p cc pids s
    for p in essential full; do
      pids=()
      if [ "$p" = full ] && [ -n "${SERIAL:-}" ]; then
        s=$(chain_steps full serial)
        queue_write full.serial $s
        for cc in $(chains_of full); do [ "$cc" = serial ] || queue_write "full.$cc" $(chain_steps full "$cc"); done
        for cc in $(chains_of full); do [ "$cc" = serial ] || { run_chain full "$cc" & pids+=($!); }; done
        run_queue full.serial $s
      else
        queue_chains "$p"
        for cc in $(chains_of "$p"); do run_chain "$p" "$cc" & pids+=($!); done
      fi
      [ ${#pids[@]} -eq 0 ] || wait "${pids[@]}"
    done
    for nm in "${order[@]}"; do report "$nm"; done > "$logs/report.txt"
  )
}
st() { cat "$t/$1/$2.status" 2>"$t/st.err" || echo missing; }
later() { [ "$(stat -c %Y "$t/$1/$2.done")" -ge "$(stat -c %Y "$t/$1/$3.done")" ]; }

# ---- 1. night 12's case: haskell-lib-x (chain b) needs haskell-lib-check (chain a), still running when b starts
steps1=("lib-check full a - sleep 2" "lib-x full b lib-check true" "lib-y full b lib-check true")
GATE_NEED_WAIT=0 run old "${steps1[@]}"
if [ "$(st old lib-x)" = "notrun lib-check" ] && [ "$(st old lib-y)" = "notrun lib-check" ] && [ "$(st old lib-check)" = 0 ] \
   && grep -q 'FAILED  lib-x (not run: lib-check did not pass)' "$t/old/report.txt"; then
  ok "without the wait (as before GTS-A): night 12's failure, lib-x not run while lib-check still ran"
else no "the old failure not reproduced: lib-x $(st old lib-x), lib-check $(st old lib-check)"; fi
SECONDS=0; run new "${steps1[@]}"
if [ "$(st new lib-x)" = 0 ] && [ "$(st new lib-y)" = 0 ] && later new lib-x lib-check && grep -q 'lib-x waits for lib-check (runner full.a)' "$t/new/runners/waits.log"; then
  ok "with the wait: lib-x and lib-y run after lib-check passed (${SECONDS} s)"
else no "the wait: lib-x $(st new lib-x), lib-y $(st new lib-y); $(cat "$t/new/runners/waits.log" 2>&1)"; fi
run fails "lib-check full a - sleep 1; false" "lib-x full b lib-check true"
if [ "$(st fails lib-x)" = "notrun lib-check" ] && [ "$(st fails lib-check)" = 1 ]; then ok "a need that fails after the wait fails its dependant"
else no "a failing need: lib-x $(st fails lib-x)"; fi

# ---- 2. the serial runner beside the chains, both ways
SERIAL=1 run serial "s1 full serial c1 true" "s2 full serial - sleep 1" "c1 full crop - sleep 1" "c2 full crop s2 true"
if [ "$(st serial s1)" = 0 ] && [ "$(st serial c2)" = 0 ] && later serial s1 c1 && later serial c2 s2; then
  ok "the serial runner and a chain beside it wait for each other's needed steps"
else no "serial beside chains: s1 $(st serial s1), c2 $(st serial c2)"; fi

# ---- 3. no deadlock
SECONDS=0; timeout 60 bash -c "$(declare -f run st); t=$t here=$here; run cycle 'a1 full a b1 true' 'b1 full b a1 true'"; rc=$?
if [ $rc = 0 ] && case $(st cycle a1)$(st cycle b1) in *"a cycle of waits"*) true ;; *) false ;; esac \
   && case $(st cycle a1) in notrun*) true ;; *) false ;; esac && case $(st cycle b1) in notrun*) true ;; *) false ;; esac; then
  ok "a cycle of needs across two chains: both fail, one as a cycle of waits (${SECONDS} s): $(st cycle a1 | head -c 80)"
else no "a cycle (rc $rc): a1 $(st cycle a1), b1 $(st cycle b1)"; fi
SECONDS=0; timeout 60 bash -c "$(declare -f run st); t=$t here=$here; run order 'a1 full a b2 true' 'a2 full a - true' 'b1 full b a2 true' 'b2 full b - true'"; rc=$?
if [ $rc = 0 ] && case $(st order a1)$(st order b1) in *"a cycle of waits"*) true ;; *) false ;; esac; then
  ok "a cycle through the chains' order (a1 needs b2, b1 needs a2) fails as a cycle (${SECONDS} s): a1 $(st order a1 | head -c 100); b1 $(st order b1 | head -c 60)"
else no "a cycle through the order (rc $rc): a1 $(st order a1), b1 $(st order b1)"; fi
run own "a1 full a a2 true" "a2 full a - true"
case $(st own a1) in "notrun a2: later in its own chain"*) ok "a need later in its own chain fails at once" ;; *) no "own chain: $(st own a1)" ;; esac
run phase "e1 essential a f1 true" "f1 full a - true"
if [ "$(st phase e1)" = "notrun f1" ] && [ "$(st phase f1)" = 0 ]; then ok "a need of a later phase (in no runner's queue) fails at once, as before"
else no "a later phase: e1 $(st phase e1)"; fi
# a runner that ended without its step, and one gone (its PID dead, no end): a ghost queue beside the plan's
mkdir -p "$t/ghost/runners" "$t/gone/runners"
echo g1 > "$t/ghost/runners/full.ghost.queue"; touch "$t/ghost/runners/full.ghost.end"
run ghost "a1 full a g1 true"
case $(st ghost a1) in "notrun g1: never run: its chain (full.ghost) ended without it") ok "a need whose runner ended without it: never run" ;; *) no "ghost: $(st ghost a1)" ;; esac
bash -c 'exit 0' & dead=$!; wait $dead
echo g1 > "$t/gone/runners/full.gone.queue"; echo "$dead" > "$t/gone/runners/full.gone.pid"
SECONDS=0; timeout 60 bash -c "$(declare -f run st); t=$t here=$here; run gone 'a1 full a g1 true'"; rc=$?
case $rc:$(st gone a1) in "0:notrun g1: never run: its chain's runner (full.gone, PID $dead) is gone") ok "a need whose runner is gone (killed): never run (${SECONDS} s)" ;; *) no "gone (rc $rc): $(st gone a1)" ;; esac
grep -q 'FAILED  a1 (not run: needs g1: never run' "$t/gone/report.txt" && ok "report: FAILED a1 (not run: needs g1: never run ...)" || no "report: $(cat "$t/gone/report.txt")"

# ---- 4. the builds beside the checks: bin/gate's blocks (each step notes its start and end, in order, in LOGS/said)
for b in builds essential; do sed -n "/^# --- $b begin/,/^# --- $b end/p" "$here/bin/gate"; done > "$t/blocks.bash"
grep -q 'build_failed=' "$t/blocks.bash" && grep -q 'queue_chains essential' "$t/blocks.bash" || no "bin/gate's two blocks not found"
gate_blocks() {  # gate_blocks CASE LANES "NAME DECISION PHASE CHAIN NEEDS HEAVY KIND CMD" ...
  local c=$1 l=$2; shift 2
  (
    logs=$t/$c root=$here store=$t/$c/store; mkdir -p "$logs/plan" "$store"; : > "$logs/mem.tsv"
    GATE_HEAVY_CMD=env; . "$here/bin/lib/gate-run.bash"
    GATE_NEED_POLL=0.2 status=0 serial= start=$(date +%s)
    record_pass() { echo "$1" >> "$logs/passes"; }; disk_admit() { return 0; }; gate_cache_cap() { :; }
    [ -z "$l" ] || export GATE_LANES=$l GATE_LANE_POLL=0.1 GATE_LANE_MEMAVAIL_KIB=$((60 * 1048576))
    local x nm de ph ch ne hv ki cm
    for x in "$@"; do
      read -r nm de ph ch ne hv ki cm <<< "$x"
      printf '%s\t%s\tk%s\t%s\t%s\t%s\t-\t%s\t1\t-\t0\t-\t-\t-\tno\t-\t%s\t1\t-\techo "+%s" >> "%s/said"; %s; st=$?; echo "-%s" >> "%s/said"; exit $st\n' \
        "$nm" "$de" "$nm" "$ph" "$ch" "$ne" "$hv" "$ki" "$nm" "$logs" "$cm" "$nm" "$logs"
    done > "$logs/plan.tsv"
    load_plan
    . "$t/blocks.bash"
    echo "status $status"
  ) > "$t/$c.out" 2>&1
}
# before CASE LINE LINE...: the lines in this order in CASE's said
before() { local c=$1 last=0 x i; shift; for x; do i=$(grep -nxF -- "$x" "$t/$c/said" | cut -d: -f1); [ -n "$i" ] && [ "$i" -gt "$last" ] || return 1; last=$i; done; }
steps4=("h1 build build build - yes build true" "b1 build build build - - build sleep 2" "b2 build build build - - build sleep 2; false"
        "free run essential x - - check true" "on1 run essential y b1 - check true" "on2 run essential z b2 - check true" "rest run essential z - - check true")
gate_blocks beside free "${steps4[@]}"
if before beside +h1 -h1 +b1 -b1 +on1 && before beside -h1 +b2 -b2 && before beside +b1 -b2 && before beside +b2 -b1 && before beside +free -free -b1 && before beside -free -b2; then
  ok "the builds beside each other and beside a check that needs neither; a check that needs one after it; the heavy build first"
else no "the builds beside the checks: $(tr '\n' ' ' < "$t/beside/said") $(tail -5 "$t/beside.out")"; fi
if [ "$(st beside on2)" = "notrun b2" ] && ! grep -q on2 "$t/beside/said" && [ "$(st beside rest)" = 0 ] && grep -qx 'status 1' "$t/beside.out" \
   && [ "$(grep -c '^   FAILED  \(b2\|on2\) ' "$t/beside.out")" = 2 ] && [ "$(sort "$t/beside/passes" | tr '\n' ' ')" = "free on1 rest " ]; then
  ok "a failed build beside the checks: what needs it not run, the run failed, the other checks run and recorded"
else no "a failed build: on2 $(st beside on2), passes $(tr '\n' ' ' < "$t/beside/passes"), $(cat "$t/beside.out")"; fi
gate_blocks serial4 "" "${steps4[@]:0:2}" "b2 build build build - - build true" "${steps4[@]:3}"
if before serial4 -h1 +b1 -b1 +b2 -b2 +free; then ok "control: without the lane the builds one after the other, before every check"
else no "the control: $(tr '\n' ' ' < "$t/serial4/said")"; fi

echo "needs-wait-test: $((n - bad)) of $n ok"
[ "$bad" = 0 ]
