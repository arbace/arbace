#!/bin/bash
# A failed clean run resumable (the user's ruling 3 of 2026-12-15; doc/GATE-SURVEY.md, "As built: the memory floor", ruling
# 3): bin/gate's clean-record block (clean_record, clean_write, clean_stop, between its "clean-record" markers) and its EXIT
# trap, run on fabricated logs of a clean run's inner gate (GATE_CLEAN_INNER=1), then test/gate/clean.ae's select and merge:
#  1. run A stops before its end (a signal after c0 passed and c1 failed, c2 never started): the trap writes its record,
#     :status :failed, :stopped saying so, the steps so far each with its outcome (makefile, b1, b2, c0 :pass, c1 :fail), c2
#     absent, a measure a step did not leave nil (the record reads, every step a map of its keys)
#  2. control: the trap as it was (the sampler's end alone) leaves no record of the same run
#  3. A's record as the base of `--only failed` (bin/gate --clean --tag TAG --only failed: GT7's fix round): the builds the
#     selected checks need run; c1 (failed) and c2 (never ran) run; c0 skipped on its clean pass (its material unchanged)
#  4. run B (the rerun: c0 skipped, the rest passed) ends normally: clean_write merges it into the base: :status :passed, two
#     :runs (A's :stopped and :failed, B's --only failed and its logs), each step naming the run it passed at (c0 :run 0; b1,
#     b2, c1, c2 :run 1)
#  5. a stop in B (an --only run) merges too: the base's passes kept, B's failure in its own run
# 11. a stopped --only run that made a producer again (the review of 2026-12-17, G2): the merge turns its unrun consumer's base
#     pass :not-run :stale, the record :failed, --only failed reruns it; control: the merge without the run's plan keeps it
# A failed build in a clean run (the user's ruling GM-3 (b) of 2026-12-17): bin/gate's builds block (between its "builds"
# markers) with bin/lib/gate-run.bash's runner (run_one, report, step: the steps' commands really run, true or false), on a
# fabricated plan: b1 passes, b2 fails (exit 7), b3 a build that needs b2, c0 and c2 on b1, c1 on b2, c3 on b3:
#  6. the run goes on past b2: c0 and c2 run and pass, c1 and b3 are recorded :not-run :behind "b2", c3 :behind "b3"; the
#     record :failed, not :stopped (it reached its end)
#  7. control: the builds loop as it was (a failed build ends the gate) stops at b2: no check ran, the record :stopped
#  8. --only failed on the record of 6: b2 and b3 rebuilt, b1 not; c1 and c3 rerun, c0 and c2 skipped on their clean
#     passes; and --only c3 makes b2 too, the build b3 needs (gate.clean's builds closed over the builds' :needs since GM-3 (b))
# A signal to the clean run (the review of 2026-12-17, G1 and the chains):
#  9. TERM, HUP and INT to the run's whole process group: the launcher (clean_inner_run) goes on and copies the record and
#     the logs, the inner gate's trap writes to its end through tee, the passes not published (clean_may_publish: the store
#     unchanged); controls: a run with no signal publishes; the pipeline as it was copies nothing
# 10. a stopped inner gate stops its background chains and steps (clean_stop); control: without that kill they outlive it
# Seconds, no build, no gate run. Usage: test/gate/clean-resume-test.bash
# needs: exe (gate.clean on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/clean-resume-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
# the gate's own run (bin/gate --clean's variables) is not the fabricated one's
unset GATE_CLEAN_INNER GATE_CLEAN_ONLY GATE_CLEAN_BASE GATE_CLEAN_LOGS_NAME GATE_CLEAN_LOGS_ROOT GATE_LANES GATE_CLEAN_ROTATION_STATUS \
  GATE_CLEAN_ROTATION_EDN GATE_LOADS audit_step audit_all
sed -n '/^# --- clean-record begin/,/^# --- clean-record end/p' "$here/bin/gate" > "$t/block.bash"
grep -q '^clean_stop()' "$t/block.bash" || { echo "FAIL no clean-record block in bin/gate"; exit 1; }
trap_now=$(grep -m1 "^trap 'st=\$?; kill \"\$sampler_pid\"" "$here/bin/gate")
[ -n "$trap_now" ] || { echo "FAIL no EXIT trap with clean_stop in bin/gate"; exit 1; }

# the toy table: a pre step, two builds, three checks (c0 and c2 on b1, c1 on b2)
r=$t/root; mkdir -p "$r/test/gate"
cat > "$r/test/gate/steps.edn" <<'EOF'
{:groups {}
 :steps
 [{:name makefile :phase :pre :kind :always :cmd "true"}
  {:name b1 :kind :build :mem-gib 1 :phase :build :cmd "true"}
  {:name b2 :kind :build :mem-gib 1 :phase :build :cmd "true"}
  {:name c0 :mem-gib 1 :phase :essential :needs [b1] :cmd "true"}
  {:name c1 :mem-gib 1 :phase :essential :needs [b2] :cmd "true"}
  {:name c2 :mem-gib 1 :phase :essential :needs [b1] :cmd "true"}]}
EOF
export GATE_STEPS=$r/test/gate/steps.edn ARBACE_GATE_STORE=$t/store
# a plan's logs: plan.tsv (gate.clean's columns: NAME DECISION KEY PHASE CHAIN NEEDS ... USES KIND) and each check's material
plan_logs() {  # plan_logs DIR C0-MATERIAL
  local d=$1 m=$2; mkdir -p "$d/plan"
  {
    printf 'makefile\talways\t-\tpre\t-\t-\t-\t-\t1\t-\t-\t-\tevery run\t-\t-\t-\talways\t-\t-\ttrue\n'
    for b in b1 b2; do printf '%s\tbuild\t-\tbuild\t-\t-\t-\t-\t1\t-\t-\t-\tneeded\t-\t-\t-\tbuild\t1\t-\ttrue\n' "$b"; done
    printf 'c0\trun\tk0\tessential\tc0\tb1\t-\t-\t1\t-\t-\t-\tkey\t-\t-\t-\tcheck\t1\t-\ttrue\n'
    printf 'c1\trun\tk1\tessential\tc1\tb2\t-\t-\t1\t-\t-\t-\tkey\t-\t-\t-\tcheck\t1\t-\ttrue\n'
    printf 'c2\trun\tk2\tessential\tc2\tb1\t-\t-\t1\t-\t-\t-\tkey\t-\t-\t-\tcheck\t1\t-\ttrue\n'
  } > "$d/plan.tsv"
  printf 'file %s bin/c0\n' "$m" > "$d/plan/c0.inputs"; printf 'file 1 bin/c1\n' > "$d/plan/c1.inputs"; printf 'file 2 bin/c2\n' > "$d/plan/c2.inputs"
  printf '{:gate "g"}\n' > "$d/hosts.edn"; printf '{:ok true}\n' > "$d/pins.edn"
}
# the steps' outcomes: NAME=STATUS... (a status file and, for a step that ran, its measures)
outcomes() {
  local d=$1 x; shift
  for x in "$@"; do
    echo "${x#*=}" > "$d/${x%%=*}.status"
    case ${x#*=} in skip) ;; *) printf '{:wall-s 3 :cpu-s 1.5 :maxrss-kib 1024 :tree-peak-kib 2048 :wait-s 0 :inner-wait-s 0}\n' > "$d/${x%%=*}.mem" ;; esac
  done
}
# a fabricated inner gate, in a subshell: bin/gate's block, its runner library's mem_of, the run's variables; then BODY
inner() {  # inner LOGS COMMIT BODY...
  local lg=$1 c=$2; shift 2
  (
    root=$here; . "$here/bin/lib/tools.bash"; . "$here/bin/lib/mem-floor.bash"
    mem_of() { sed -n "s/.*:$2 \([0-9.]*\).*/\1/p" "$logs/$1.mem" 2>"$logs/mem-of.err"; }
    . "${inner_block:-$t/block.bash}"
    logs=$lg full= mode=essential status=0 commit=$c start=$(date +%s) GATE_HEAVY_CMD=env lane_rule= sampler_pid=999999999
    export GATE_CLEAN_INNER=1 GATE_CLEAN_TAG=toy GATE_MEM_BUDGET_GIB=52
    declare -A key=([c0]=k0 [c1]=k1 [c2]=k2) kind=([makefile]=always [b1]=build [b2]=build [c0]=check [c1]=check [c2]=check) memgib=()
    order=(makefile b1 b2 c0 c1 c2)
    eval "$*"
  )
}

# ---- 1. run A stops (a signal) after c0 passed and c1 failed
A=$t/lr/aaaa.logs/gate; plan_logs "$A" 0; outcomes "$A" makefile=0 b1=0 b2=0 c0=0 c1=1
rm -f "$A/b2.mem"   # (a step whose measures are missing: nil in the record)
inner "$A" aaaa 'eval "$trap_now"; kill -TERM $BASHPID; sleep 5' > "$t/a.out" 2>&1
rec=$A/clean-record.edn
if [ -f "$rec" ] && grep -q '^ :status :failed' "$rec" && grep -q '^ :stopped "the run stopped (by a signal) before its end' "$rec" \
   && grep -q '{:step "c0" :kind :check :status :pass :key "k0"' "$rec" && grep -q '{:step "c1" :kind :check :status :fail :exit 1' "$rec" \
   && grep -q '{:step "b2" :kind :build :status :pass :key "" :wall-s nil :cpu-s nil' "$rec" && ! grep -q '"c2"' "$rec" \
   && grep -q 'the clean run stopped (by a signal)' "$t/a.out"; then
  ok "run A stopped by a signal: its record written, :failed, :stopped, c0 passed, c1 failed, c2 absent, b2's missing measures nil"
else no "run A's record: $(cat "$t/a.out" "$rec" 2>&1 | head -30)"; fi

# ---- 2. control: the trap as it was before (the sampler's end alone) leaves no record
C=$t/lr/cccc.logs/gate; plan_logs "$C" 0; outcomes "$C" makefile=0 b1=0 b2=0 c0=0 c1=1
inner "$C" cccc 'trap '"'"'kill "$sampler_pid" 2>"$logs/sampler.err"'"'"' EXIT; kill -TERM $BASHPID; sleep 5' > "$t/c.out" 2>&1
[ ! -e "$C/clean-record.edn" ] && ok "control: the old trap leaves no record of the same stop" || no "control: a record without clean_stop"

# ---- 3. --only failed on A's record: the selection
base=$t/clean-toy.edn; cp "$rec" "$base"
B=$t/lr/aaaa.logs.1/gate; plan_logs "$B" 0
sel() { (root=$here; . "$here/bin/lib/tools.bash"; cd "$here" && arbace_tool -p "$here/test" -m gate.clean select "$here" "$1" "$base" "$t/lr" failed "$2"); }
sel "$B" builds > "$t/sel-b.tsv" 2>&1; sb=$?
sel "$B" checks > "$t/sel-c.tsv" 2>&1; sc=$?
if [ $sb = 0 ] && [ $sc = 0 ] && grep -qP '^run\tb1\t' "$t/sel-b.tsv" && grep -qP '^run\tb2\t' "$t/sel-b.tsv" \
   && grep -qP '^run\tc1\tfailed or not run clean at the base' "$t/sel-c.tsv" && grep -qP '^run\tc2\tfailed or not run clean at the base' "$t/sel-c.tsv" \
   && grep -qP '^skip\tc0\tpassed clean at aaaa' "$t/sel-c.tsv"; then
  ok "--only failed on the stopped run's record: c1 (failed) and c2 (never ran) rerun with the builds they need, c0 skipped on its clean pass"
else no "the selection: $sb $sc: $(cat "$t/sel-b.tsv" "$t/sel-c.tsv")"; fi
# (and c0's material changed since A: the selection refuses, as GT7's fix round does)
B2=$t/lr2/gate; plan_logs "$B2" 9
sel "$B2" checks > "$t/sel-x.tsv" 2>&1; sx=$?
[ $sx = 1 ] && grep -q 'steps not selected have changed since their clean pass.* c0' "$t/sel-x.tsv" \
  && ok "control: c0 changed since its clean pass, not selected: refused" || no "c0 changed: $sx $(cat "$t/sel-x.tsv")"

# ---- 4. run B ends normally: the merged record
outcomes "$B" makefile=0 b1=0 b2=0 c0=skip c1=0 c2=0
export GATE_CLEAN_ONLY=failed GATE_CLEAN_BASE=$base GATE_CLEAN_LOGS_NAME=aaaa.logs.1
inner "$B" bbbb 'eval "$trap_now"; clean_write; exit 0' > "$t/b.out" 2>&1
m=$B/clean-record.edn
runs=$(sed -n '/^ :runs/,/^ :steps/p' "$m" 2>/dev/null)
if [ -f "$m" ] && grep -q '^ :status :passed' "$m" && grep -q '^ :commit "bbbb"' "$m" \
   && [ "$(grep -c ':commit "' <<< "$runs")" = 2 ] \
   && grep -q '{:commit "aaaa", .*:status :failed, .*:only "all", :logs "aaaa.logs", .*:stopped "the run stopped (by a signal)' <<< "$runs" \
   && grep -q '{:commit "bbbb", .*:status :passed, .*:only "failed", :logs "aaaa.logs.1"' <<< "$runs" \
   && grep -q '{:step "c0", .*:status :pass, .*:run 0}' "$m" \
   && grep -q '{:step "c1", .*:status :pass, .*:run 1}' "$m" && grep -q '{:step "c2", .*:status :pass, .*:run 1}' "$m" \
   && grep -q '{:step "b1", .*:run 1}' "$m" && grep -q '{:step "b2", .*:run 1}' "$m" && ! grep -q 'the clean run stopped' "$t/b.out"; then
  ok "run B merged: :passed, two runs (A :failed and :stopped, B --only failed), c0 passed at run 0, b1 b2 c1 c2 at run 1"
else no "the merged record: $(cat "$t/b.out"; cat "$m" 2>&1 | head -40)"; fi

# ---- 5. a stop in an --only run merges too
D=$t/lr/aaaa.logs.2/gate; plan_logs "$D" 0; outcomes "$D" makefile=0 b1=0 b2=1
export GATE_CLEAN_LOGS_NAME=aaaa.logs.2
inner "$D" dddd 'eval "$trap_now"; exit 1' > "$t/d.out" 2>&1
m=$D/clean-record.edn
if [ -f "$m" ] && grep -q '^ :status :failed' "$m" && grep -q '{:step "c0", .*:status :pass, .*:run 0}' "$m" \
   && grep -q '{:step "b2", .*:status :fail, .*:run 1}' "$m" && grep -q '{:commit "dddd", .*:status :failed, .*:stopped "the run stopped (exit 1)' "$m"; then
  ok "a stopped --only run merged: the base's passes kept (c0 at run 0), b2's failure in run 1, the run :stopped"
else no "the stopped --only run: $(cat "$t/d.out"; cat "$m" 2>&1 | head -30)"; fi

# ---- 6-8. GM-3 (b): a failed build in a clean run
sed -n '/^# --- builds begin/,/^# --- builds end/p' "$here/bin/gate" > "$t/builds.bash"
grep -q 'build_failed=' "$t/builds.bash" || no "no builds block in bin/gate"
# the builds loop before GM-3 (b) (bin/gate at 91008e884), the control
cat > "$t/builds-old.bash" <<'EOF'
built=
for n in "${order[@]}"; do
  [ "${kind[$n]}" = build ] || continue
  [ "${dec[$n]}" = build ] && built=1
  run_one "$n"; report "$n"
  if ! ok_status "$n" && [ "${dec[$n]}" = build ]; then
    tail -20 "$logs/$n.log"; echo "== gate FAILED ($(secs "$start"))"; exit 1
  fi
done
EOF
plan_gm3() {  # plan_gm3 DIR: the plan (b2 fails), each check's material
  local d=$1 x; mkdir -p "$d/plan"
  {
    printf 'makefile\talways\t-\tpre\t-\t-\t-\t-\t1\t-\t-\t-\tevery run\t-\t-\t-\talways\t-\t-\ttrue\n'
    printf 'b1\tbuild\t-\tbuild\t-\t-\t-\t-\t1\t-\t-\t-\tneeded\t-\t-\t-\tbuild\t1\t-\ttrue\n'
    printf 'b2\tbuild\t-\tbuild\t-\t-\t-\t-\t1\t-\t-\t-\tneeded\t-\t-\t-\tbuild\t1\t-\techo b2 broke; exit 7\n'
    printf 'b3\tbuild\t-\tbuild\t-\tb2\t-\t-\t1\t-\t-\t-\tneeded\t-\t-\t-\tbuild\t1\t-\ttrue\n'
    for x in c0:b1 c1:b2 c2:b1 c3:b3; do
      printf '%s\trun\tk%s\tessential\tserial\t%s\t-\t-\t1\t-\t-\t-\tkey\t-\t-\t-\tcheck\t1\t-\ttrue\n' "${x%%:*}" "${x:1:1}" "${x#*:}"
      printf 'file %s bin/%s\n' "${x:1:1}" "${x%%:*}" > "$d/plan/${x%%:*}.inputs"
    done
  } > "$d/plan.tsv"
  printf '{:gate "g"}\n' > "$d/hosts.edn"; printf '{:ok true}\n' > "$d/pins.edn"; echo 0 > "$d/makefile.status"
}
# a fabricated inner gate that runs: the runner library (its store, the disk floor, the rotation's notes stubbed), the
# clean-record block, the EXIT trap, BUILDS (a builds loop), then the essential checks in order and the normal end
runs() {  # runs LOGS COMMIT BUILDS
  local lg=$1 c=$2 bl=$3
  (
    root=$here; . "$here/bin/lib/tools.bash"; . "$here/bin/lib/mem-floor.bash"; . "$here/bin/lib/gate-run.bash" || exit 9
    disk_admit() { return 0; }; gate_cache_cap() { :; }; record_pass() { :; }; rotation_note() { :; }; judge_note() { :; }
    . "$t/block.bash"
    logs=$lg store=$t/store-gm3 full= mode=essential status=0 commit=$c start=$(date +%s) GATE_HEAVY_CMD=env lane_rule= sampler_pid=999999999
    rerun=1 audit_all= serial=1
    export GATE_CLEAN_INNER=1 GATE_CLEAN_TAG=toy GATE_MEM_BUDGET_GIB=52
    unset GATE_CLEAN_ONLY GATE_LANES
    load_plan
    eval "$trap_now"
    . "$bl"
    run_queue essential.serial $(names_of essential)
    for x in $(names_of essential); do report "$x"; done
    clean_write
  )
}
unset GATE_CLEAN_ONLY GATE_CLEAN_BASE GATE_CLEAN_LOGS_NAME
E=$t/lr/eeee.logs/gate; plan_gm3 "$E"
runs "$E" eeee "$t/builds.bash" > "$t/e.out" 2>&1
m=$E/clean-record.edn
if [ -f "$m" ] && grep -q '^ :status :failed' "$m" && ! grep -q '^ :stopped' "$m" \
   && grep -q '{:step "b1" :kind :build :status :pass' "$m" && grep -q '{:step "b2" :kind :build :status :fail :exit 7' "$m" \
   && grep -q '{:step "b3" :kind :build :status :not-run :behind "b2"' "$m" \
   && grep -q '{:step "c0" :kind :check :status :pass' "$m" && grep -q '{:step "c2" :kind :check :status :pass' "$m" \
   && grep -q '{:step "c1" :kind :check :status :not-run :behind "b2"' "$m" && grep -q '{:step "c3" :kind :check :status :not-run :behind "b3"' "$m" \
   && grep -q 'the clean run goes on past b2' "$t/e.out" && grep -q 'FAILED  c1 (not run: b2 did not pass)' "$t/e.out" \
   && grep -q 'ok  c0 ' "$t/e.out" && grep -q 'ok  c2 ' "$t/e.out"; then
  ok "a failed build (b2) in a clean run: the run went on, c0 and c2 ran and passed, b3 and c1 :not-run :behind b2, c3 behind b3, the record :failed at its end"
else no "GM-3 (b)'s run: $(cat "$t/e.out"; cat "$m" 2>&1 | head -30)"; fi

# ---- 7. control: the loop as it was stops at b2, before any check
O=$t/lr/oooo.logs/gate; plan_gm3 "$O"
runs "$O" oooo "$t/builds-old.bash" > "$t/o.out" 2>&1
m=$O/clean-record.edn
if [ -f "$m" ] && grep -q '^ :stopped "the run stopped (exit 1)' "$m" && grep -q '{:step "b2" :kind :build :status :fail :exit 7' "$m" \
   && ! grep -q '"c0"\|"c1"\|"c2"\|"c3"\|"b3"' "$m" && [ ! -e "$O/c0.status" ]; then
  ok "control: the builds loop as it was ends the clean run at b2: no check ran (c0, c2 lost), b3 never tried, the record :stopped"
else no "control (the old loop): $(cat "$t/o.out"; cat "$m" 2>&1 | head -30)"; fi

# ---- 8. --only failed on 6's record; --only c3 closes the builds over b3's need
base=$t/clean-toy-gm3.edn; cp "$E/clean-record.edn" "$base"
F=$t/lr/eeee.logs.1/gate; plan_gm3 "$F"
sel3() { (root=$here; . "$here/bin/lib/tools.bash"; cd "$here" && arbace_tool -p "$here/test" -m gate.clean select "$here" "$F" "$base" "$t/lr" "$1" "$2"); }
sel3 failed builds > "$t/g-b.tsv" 2>&1; sb=$?
sel3 failed checks > "$t/g-c.tsv" 2>&1; sc=$?
if [ $sb = 0 ] && [ $sc = 0 ] && grep -qP '^none\tb1\t' "$t/g-b.tsv" && grep -qP '^run\tb2\t' "$t/g-b.tsv" && grep -qP '^run\tb3\t' "$t/g-b.tsv" \
   && grep -qP '^run\tc1\t' "$t/g-c.tsv" && grep -qP '^run\tc3\t' "$t/g-c.tsv" \
   && grep -qP '^skip\tc0\tpassed clean at eeee' "$t/g-c.tsv" && grep -qP '^skip\tc2\tpassed clean at eeee' "$t/g-c.tsv"; then
  ok "--only failed past the failed build: b2 and b3 rebuilt (b1 not), c1 and c3 rerun, c0 and c2 skipped on their clean passes"
else no "--only failed after GM-3 (b): $sb $sc: $(cat "$t/g-b.tsv" "$t/g-c.tsv")"; fi
sel3 c3 builds > "$t/g-3.tsv" 2>&1; s3=$?
[ $s3 = 0 ] && grep -qP '^run\tb3\t' "$t/g-3.tsv" && grep -qP '^run\tb2\t' "$t/g-3.tsv" && grep -qP '^none\tb1\t' "$t/g-3.tsv" \
  && ok "--only c3: b3 and b2, the build b3 needs, made (b1 not)" || no "--only c3's builds: $s3 $(cat "$t/g-3.tsv")"

# ---- 9. the launcher survives a signal to the run's process group (the review of 2026-12-17, G1): bin/gate's clean_inner_run
# (the clean-record block) runs a stand-in inner gate (an EXIT trap that writes its record, then 400 lines of output) | tee,
# under a reader that dies with the group (a dropped session's); the group (its own, setsid) signalled while the inner gate
# sleeps. The launcher goes on past the pipeline and copies the record and the output: the trap's every line in the tee'd
# file, the launcher's status not 0; and the run's passes not published (clean_may_publish, the user's ruling of 2026-12-17:
# the pass store as it was). Controls: a run that ends without a signal publishes its pass; the launcher's pipeline as it was
# (`"$@" 2>&1 | tee`, no trap) copies nothing
cat > "$t/inner-gate" <<'EOF'
#!/bin/bash
trap 'st=$?; echo "{:stopped $st}" > "$1/clean-record.edn"; for i in $(seq 400); do echo "the trap line $i"; done; echo end > "$1/trap-end"' EXIT
mkdir -p "$1/clone-pass"; echo '{:pass "new"}' > "$1/clone-pass/new.edn"
echo started; [ "${2:-}" = end ] && exit 0; sleep 30; echo never
EOF
cat > "$t/launcher" <<'EOF'
#!/bin/bash
# launcher BLOCK DIR [end]: the launcher's run of the inner gate (BLOCK: bin/gate's clean-record block, or the old pipeline),
# its copies, then its publishing as clean_launch decides it (the pass store DIR/store)
. "$1"; d=$2
mkdir -p "$d/store"; echo '{:pass "old"}' > "$d/store/old.edn"
clean_inner_run "$d/out" "$(dirname "$0")/inner-gate" "$d" ${3:+"$3"}; st=$?
cp "$d/clean-record.edn" "$d/clean-TAG.edn" 2>/dev/null; cp "$d/out" "$d/summary.txt"
if clean_may_publish > "$d/publish.out"; then cp "$d"/clone-pass/*.edn "$d/store/"; fi
echo "$st" > "$d/launcher-end"
EOF
cat > "$t/block-old.bash" <<'EOF'
clean_inner_run() { local out=$1; shift; "$@" 2>&1 | tee "$out"; return "${PIPESTATUS[0]}"; }
clean_may_publish() { [ "${GATE_CLEAN_PUBLISH:-1}" != 0 ]; }
EOF
chmod +x "$t/inner-gate" "$t/launcher"
pgid() { [ -n "$1" ] && awk '{sub(/^.*\) /, ""); print $3}' "/proc/$1/stat" 2>/dev/null; }
sig_run() {  # sig_run BLOCK DIR SIGNAL: the launcher under a reader in a group of its own, the group signalled, 12 s for its end
  local bl=$1 d=$2 sg=$3 pg i p
  mkdir -p "$d"
  # (started from a subshell, so that this shell keeps no job of it to report)
  # (HUP too: a run started by nohup, bin/night --detach's, ignores it, and a shell cannot trap what it was started ignoring)
  ( env ${dflt_int:+--default-signal=INT,HUP} setsid bash -c '"$1" "$2" "$3" 2>&1 | cat > /dev/null' - "$t/launcher" "$bl" "$d" < /dev/null & )
  for i in $(seq 100); do grep -q started "$d/out" 2>/dev/null && break; sleep 0.1; done
  p=$(pgrep -f "inner-gate $d\$" | head -1)
  case $p in ''|*[!0-9]*) echo "no inner gate running"; return 1 ;; esac
  pg=$(pgid "$p")
  # (only a group of its own is signalled: a number, more than 1, not this test's group)
  case $pg in ''|*[!0-9]*|0|1) echo "no group of its own"; return 1 ;; esac
  [ "$pg" != "$(pgid $$)" ] || { echo "no group of its own"; return 1; }
  kill -"$sg" -- "-$pg"
  for i in $(seq 120); do [ -f "$d/launcher-end" ] && break; sleep 0.1; done
  sleep 0.2
  # (a control's survivors: the group's, never the test's own)
  kill -KILL -- "-$pg" 2>/dev/null
}
dflt_int=; env --default-signal=INT true 2>/dev/null && dflt_int=1
sigs="TERM HUP"; [ -n "$dflt_int" ] && sigs="$sigs INT"
for sg in $sigs; do
  d=$t/sig-$sg; sig_run "$t/block.bash" "$d" "$sg"
  if [ -s "$d/launcher-end" ] && [ "$(cat "$d/launcher-end")" != 0 ] && [ -f "$d/clean-TAG.edn" ] \
     && grep -q "the trap line 400" "$d/summary.txt" && [ -f "$d/trap-end" ]; then
    ok "SIG$sg to the clean run's group: the launcher went on (status $(cat "$d/launcher-end")), the record copied, the inner trap's 400 lines all in its output"
  else no "SIG$sg: launcher-end '$(cat "$d/launcher-end" 2>&1)', files $(ls "$d" | tr '\n' ' '), $(tail -n 2 "$d/out" 2>&1)"; fi
  [ "$(ls "$d/store" 2>&1)" = old.edn ] && grep -q "not published: the run was stopped by SIG$sg" "$d/publish.out" \
    && ok "SIG$sg: the run's passes not published, the pass store as it was" || no "SIG$sg published: store $(ls "$d/store" | tr '\n' ' '), $(cat "$d/publish.out")"
done
grep -q '^  if clean_may_publish; then' "$here/bin/gate" && ok "clean_launch publishes only when clean_may_publish says so" || no "clean_launch's publishing not behind clean_may_publish"
d=$t/sig-none; mkdir -p "$d"; "$t/launcher" "$t/block.bash" "$d" end > /dev/null 2>&1
[ "$(cat "$d/launcher-end" 2>&1)" = 0 ] && [ "$(ls "$d/store" | tr '\n' ' ')" = "new.edn old.edn " ] \
  && ok "control: a run that ends without a signal publishes its pass (status 0, new.edn in the store)" || no "control: no signal: $(cat "$d/launcher-end" 2>&1), store $(ls "$d/store" 2>&1 | tr '\n' ' ')"
[ -n "$dflt_int" ] || echo "not judged: clean-resume-SIGINT: env has no --default-signal (a background job ignores SIGINT)"
d=$t/sig-old-TERM; sig_run "$t/block-old.bash" "$d" TERM
[ ! -f "$d/launcher-end" ] && [ ! -f "$d/clean-TAG.edn" ] && ok "control: the launcher's pipeline as it was dies with SIGTERM to the group: nothing copied" \
  || no "control: the old launcher copied ($(ls "$d" | tr '\n' ' '))"
d=$t/sig-old-HUP; sig_run "$t/block-old.bash" "$d" HUP
[ ! -f "$d/launcher-end" ] && ok "control: and with SIGHUP (the inner trap $( [ -f "$d/trap-end" ] && echo ended || echo 'died before its end'))" \
  || no "control HUP: the old launcher copied ($(ls "$d" | tr '\n' ' '))"

# ---- 10. a stopped inner gate stops its background chains (the review of 2026-12-17: a TERM to its PID alone left them
# running, the big lock's slot and tee's pipe held): run A's stop again, with a chain (a subshell and its step) and a step in
# the background; clean_stop leaves neither alive. Control: the block less that kill leaves both
alive() { local p; for p in "$@"; do kill -0 "$p" 2>/dev/null && echo "$p"; done; }
chains_stop() {  # chains_stop LOGS COMMIT: run A's stop with a chain and a step in the background; prints those still alive
  local lg=$1; plan_logs "$lg" 0; outcomes "$lg" makefile=0 b1=0
  inner "$lg" "$2" 'eval "$trap_now"; (sleep 31; :) & echo $! > "$logs/chain.pid"; sleep 32 & echo $! > "$logs/step.pid"; sleep 0.3
    kill -TERM $BASHPID; sleep 5' > "$lg.out" 2>&1
  sleep 0.3
  alive "$(cat "$lg/chain.pid")" "$(cat "$lg/step.pid")" $(pgrep -P "$(cat "$lg/chain.pid")" 2>/dev/null)
}
J=$t/lr/jjjj.logs/gate; lv=$(chains_stop "$J" jjjj)
[ -f "$J/clean-record.edn" ] && [ -s "$J/chain.pid" ] && [ -s "$J/step.pid" ] && [ -z "$lv" ] \
  && ok "a stopped inner gate: its record written, its background chain and step stopped" || no "the chains stopped: alive '$lv', $(cat "$J.out")"
[ -z "$lv" ] || kill $lv 2>/dev/null
grep -v 'kill -TERM $kids' "$t/block.bash" > "$t/block-nokill.bash"
K=$t/lr/kkkk.logs/gate; lv=$(inner_block=$t/block-nokill.bash chains_stop "$K" kkkk)
[ -n "$lv" ] && ok "control: without that kill the chain and the step outlive the stopped gate" || no "control: nothing outlived the old trap"
[ -z "$lv" ] || kill $lv 2>/dev/null

# ---- 11. a stopped --only run's merge (the review of 2026-12-17, G2): at the base c0 (a producer) and c1 (its consumer,
# uses c0/out) passed, c2 (uses c0/out too) failed; --only failed reruns c2 and with it c0 (its producer) and c1 (the
# consumer of a producer rerun); the run stops after c0 and c2 passed, before c1. The merge (bin/gate's clean_write,
# its plan's :uses) turns c1's base pass :not-run, :stale (passed at run 0, c0 made again), the record :failed; --only failed
# on it reruns c1. Control: the merge without this run's plan (as before) keeps c1's base pass, the record :passed
plan_uses() {  # plan_uses DIR: plan_logs's plan, c1 and c2 using c0/out
  plan_logs "$1" 0
  awk -F'\t' -v OFS='\t' '$1 == "c1" || $1 == "c2" { $16 = "c0/out" } { print }' "$1/plan.tsv" > "$1/plan.tsv.new" && mv "$1/plan.tsv.new" "$1/plan.tsv"
}
G0=$t/lr3/gggg.logs/gate; plan_uses "$G0"
cat > "$t/clean-toy-g2.edn" <<'EOF'
{:tag "toy" :commit "gggg" :date "2026-12-17T00:00:00Z" :mode :essential :status :failed :wall-s 9 :host {} :env {}
 :steps [{:step "makefile" :kind :always :status :pass :audit :none} {:step "b1" :kind :build :status :pass :audit :none}
         {:step "b2" :kind :build :status :pass :audit :none} {:step "c0" :kind :check :status :pass :key "k0" :audit :none}
         {:step "c1" :kind :check :status :pass :key "k1" :audit :none} {:step "c2" :kind :check :status :fail :exit 1 :key "k2" :audit :none}]}
EOF
G1=$t/lr3/gggg.logs.1/gate; plan_uses "$G1"; outcomes "$G1" makefile=0 b1=0 b2=0 c0=0 c2=0
export GATE_CLEAN_ONLY=failed GATE_CLEAN_BASE=$t/clean-toy-g2.edn GATE_CLEAN_LOGS_NAME=gggg.logs.1
inner "$G1" hhhh 'eval "$trap_now"; exit 1' > "$t/g1.out" 2>&1
m=$G1/clean-record.edn
if [ -f "$m" ] && grep -q '^ :status :failed' "$m" && grep -q '{:step "c0", .*:status :pass, .*:run 1}' "$m" \
   && grep -q '{:step "c2", .*:status :pass, .*:run 1}' "$m" \
   && grep -q '{:step "c1", .*:status :not-run, .*:run 1, :stale {:passed-at 0, :producers \["c0"\]}}' "$m" \
   && grep -q '1 passes of earlier runs stale.*: c1' "$t/g1.out"; then
  ok "a stopped --only run that made c0 again: c1's base pass stale (:not-run at run 1, passed at 0, producer c0), the record :failed"
else no "G2's merge: $(cat "$t/g1.out"; cat "$m" 2>&1 | head -30)"; fi
G2=$t/lr3/gggg.logs.2/gate; plan_uses "$G2"
cp "$m" "$t/clean-toy-g2m.edn"
(root=$here; . "$here/bin/lib/tools.bash"; cd "$here" && arbace_tool -p "$here/test" -m gate.clean select "$here" "$G2" "$t/clean-toy-g2m.edn" "$t/lr3" failed checks) > "$t/g2.tsv" 2>&1
grep -qP '^run\tc1\tfailed or not run clean at the base' "$t/g2.tsv" && ok "--only failed on that record reruns c1" || no "the stale c1 not selected: $(cat "$t/g2.tsv")"
# the control: the merge as it was (no run's logs: no plan read)
(root=$here; . "$here/bin/lib/tools.bash"; cd "$here" && arbace_tool -p "$here/test" -m gate.clean merge "$t/clean-toy-g2.edn" "$G1/clean-record.run.edn" failed gggg.logs.1 "$t/g2-old.edn" "$here") > "$t/g2-old.out" 2>&1
grep -q '^ :status :passed' "$t/g2-old.edn" && grep -q '{:step "c1", .*:status :pass, .*:run 0}' "$t/g2-old.edn" \
  && ok "control: the merge without this run's plan keeps c1's base pass, the record :passed though c1 never ran against c0's new output" \
  || no "control G2: $(cat "$t/g2-old.out" "$t/g2-old.edn" 2>&1 | head -20)"
unset GATE_CLEAN_ONLY GATE_CLEAN_BASE GATE_CLEAN_LOGS_NAME

echo "clean-resume-test: $n checks, $bad failed"
[ "$bad" = 0 ]
