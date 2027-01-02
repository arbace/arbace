#!/bin/bash
# GD4 (doc/GATE-DIET-SURVEY.md, GDS12 (a), GDS13 (a), "As built: GD4"): the runner's disk and memory policy (bin/lib/gate-run.bash's
# disk_admit, enospc, disk_retry, run_one's GATE_STEP_MEM_GIB) on a fabricated plan and store under $TMPDIR/disk-policy-test, the free
# disk given by GATE_DISK_FREE_FILE (honoured with a store of the test's own):
#   1. above the floor a step runs; below it the cheap prune runs once, the step waits GATE_DISK_WAIT and is deferred (not failed,
#      no pass), a step that needs it is deferred with it, and a later step is deferred at once (the wait is the run's, not each
#      step's); :disk-gib adds to the floor;
#   2. the disk back, disk_retry runs the deferred steps in order: they pass and their passes are recorded;
#   3. "No space left on device" in a step's log or outputs fails it whatever its status, its pass not recorded, its report says so;
#   4. a step sees GATE_STEP_MEM_GIB, the plan's admission (none for an undeclared step); ARBACE_DISK_POLICY=gate; bin/gate-policy
#      caps a tool's GOMEMLIMIT default at it and its disk guard yields under the gate;
#   5. the two floors (the user, 2026-12-31): a step of small recorded output starts at 9 GiB free, one of a large output or without
#      a record doesn't; two that together would go below 8 don't run together (nor when they come at once), and the second goes when the first
#      ends; beside a step without a record a small one asks for 25; what a running step has written is no longer counted; a pass keeps its output.
#      DISK_POLICY_MUTANT=small (every step taken for small), pending (nothing counted for the running ones): each must fail here.
# Seconds, no build, no gate run. Usage: test/gate/disk-policy-test.bash
set -uo pipefail
unset audit_step audit_all GATE_CLEAN_INNER GATE_LANES GATE_STEP_MEM_GIB ARBACE_DISK_POLICY
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$TMPDIR/disk-policy-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
root=$here logs=$T/logs store=$T/store
mkdir -p "$logs/plan" "$store"
unset GATE_DISK_FLOOR   # the default floor (25 GiB) is what this test checks; bin/gate-tests sets 0 for the others
export ARBACE_GATE_STORE=$store GATE_DISK_FREE_FILE=$T/free GATE_CACHES=none GATE_DISK_POLL=1
. "$here/bin/lib/gate-cache.bash"
if [ -n "${DISK_POLICY_MUTANT:-}" ]; then
  case $DISK_POLICY_MUTANT in small) e='s/if \[ "\$\{free:-0\}" -lt "\$need" \].*(# MUTANT:small)/own=${own:-0}; if :; then   \1/' ;; pending) e='s/p=\$\(disk_pending\)/p=0/' ;; *) exit 2 ;; esac
  cp "$here/bin/lib/root-guard.bash" "$T/"; sed -E "$e" "$here/bin/lib/gate-run.bash" > "$T/gate-run.bash"; cmp -s "$here/bin/lib/gate-run.bash" "$T/gate-run.bash" && { bad "the mutant is not planted"; exit 1; }
  . "$T/gate-run.bash"
else . "$here/bin/lib/gate-run.bash"; fi
export ARBACE_DISK_POLICY=gate
commit=c0ffee dirty=false start=$(date +%s) status=0
GATE_HEAVY_CMD=env
gib_kib() { awk -v g="$1" 'BEGIN {printf "%d", g * 1048576}'; }
# plan.tsv: NAME DECISION KEY PHASE CHAIN NEEDS START-AFTER HEAVY MEM BUDGET SUMMARY-N SUMMARY-RE WHY AUDIT-CMD OUTPUTS USES KIND DECLARED DISK CMD
row() { printf '%s\trun\t%s\tfull\tc\t%s\t-\t-\t%s\t-\t-\t-\twhy\t-\t%s\t-\tcheck\t%s\t%s\t%s\n' "$1" "$(printf '%s' "$1" | sha256sum | cut -c1-64)" "$2" "$3" "$4" "$3" "$5" "$6"; }
{ row a - 2 - - 'echo a; echo "$GATE_STEP_MEM_GIB" > '"$T"'/a.mem; echo "$ARBACE_DISK_POLICY" > '"$T"'/a.pol'
  row b - - - - 'echo b; echo "${GATE_STEP_MEM_GIB-unset}" > '"$T"'/b.mem'
  row c - 1 - - 'echo c'
  row d c 1 - - 'echo d'
  row e - 1 - 2 'echo e'
  row f - 1 - 0.5 'echo f'
  row g - 1 - - 'echo g; echo "No space left on device"'
  row h - 1 yes - 'mkdir -p "$GATE_OUT"; echo "write: No space left on device" > "$GATE_OUT/save.txt"'
} > "$logs/plan.tsv"
load_plan
for n in "${order[@]}"; do : > "$logs/plan/$n.inputs"; done
rerun_one() { rm -f "$logs/$1.done" "$logs/$1.status" "$logs/$1.deferred"; run_one "$1"; }
pass_of() { [ -f "$store/$1/${key[$1]}.edn" ]; }

# 1. above the floor
gib_kib 40 > "$T/free"
run_one a > "$T/a.out" 2>&1
[ "$(cat "$logs/a.status")" = 0 ] && pass_of a && ok "40 GiB free, the floor 25: a step runs and its pass is recorded" || bad "a: $(cat "$logs/a.status") $(cat "$T/a.out")"
[ "$(cat "$T/a.mem")" = 2 ] && ok "the step sees GATE_STEP_MEM_GIB=2, the plan's admission" || bad "a's GATE_STEP_MEM_GIB: $(cat "$T/a.mem")"
[ "$(cat "$T/a.pol")" = gate ] && ok "the step sees ARBACE_DISK_POLICY=gate" || bad "a's ARBACE_DISK_POLICY: $(cat "$T/a.pol")"
run_one b > "$T/b.out" 2>&1
[ -z "$(cat "$T/b.mem")" ] && ok "an undeclared, unrecorded step gets no GATE_STEP_MEM_GIB" || bad "b's GATE_STEP_MEM_GIB: $(cat "$T/b.mem")"
# :disk-gib on the floor: 26 GiB free, e needs 25 + 2, f 25 + 0.5
gib_kib 26 > "$T/free"
GATE_DISK_WAIT=0 run_one f > "$T/f.out" 2>&1
GATE_DISK_WAIT=0 run_one e > "$T/e.out" 2>&1
[ "$(cat "$logs/f.status")" = 0 ] && [ "$(cat "$logs/e.status")" = deferred ] && ok ":disk-gib on the floor: 26 GiB free runs a 0.5 GiB step, defers a 2 GiB one" \
  || bad ":disk-gib: f $(cat "$logs/f.status"), e $(cat "$logs/e.status")"
rm -f "$logs/disk.low-since"
# below the floor
gib_kib 10 > "$T/free"; : > "$logs/disk.log"
t0=$(date +%s); GATE_DISK_WAIT=2 run_one c > "$T/c.out" 2>&1; t1=$(date +%s)
[ "$(cat "$logs/c.status")" = deferred ] && ! pass_of c && [ $((t1 - t0)) -ge 2 ] && ok "10 GiB free: the step waited $((t1 - t0)) s, then deferred, no pass" \
  || bad "c: $(cat "$logs/c.status") after $((t1 - t0)) s"
grep -q 'the cheap prune' "$logs/disk.log" && ok "the cheap prune ran once at the low spell's start" || bad "no cheap prune: $(cat "$logs/disk.log")"
grep -q 'below the floor 25 GiB' "$logs/c.deferred" && ok "the deferral says why: $(cut -c1-60 "$logs/c.deferred")..." || bad "c.deferred: $(cat "$logs/c.deferred")"
run_one d > "$T/d.out" 2>&1
[ "$(cat "$logs/d.status")" = deferred ] && grep -q 'its need c was deferred' "$logs/d.deferred" && ok "a step whose need was deferred is deferred with it" || bad "d: $(cat "$logs/d.status")"
t0=$(date +%s); GATE_DISK_WAIT=2 rerun_one e > "$T/e.out" 2>&1; t1=$(date +%s)
[ "$(cat "$logs/e.status")" = deferred ] && [ $((t1 - t0)) -lt 2 ] && ok "a later step of the same low spell is deferred at once ($((t1 - t0)) s): the wait is the run's" || bad "e waited $((t1 - t0)) s: $(cat "$logs/e.status")"
[ "$(grep -c 'the cheap prune' "$logs/disk.log")" = 1 ] && ok "the cheap prune not run again within the spell" || bad "the cheap prune ran $(grep -c 'the cheap prune' "$logs/disk.log") times"
report c > "$T/rep.out"; report d >> "$T/rep.out"
grep -q '^   deferred  c (the disk' "$T/rep.out" && [ "$status" = 0 ] && ok "the report says deferred, and the run's status is not failed" || bad "report: $(cat "$T/rep.out") status $status"
[ "$(deferred_count)" = 3 ] && ok "deferred_count: 3 (c, d, e)" || bad "deferred_count $(deferred_count)"

# 2. the disk back: the retry
gib_kib 40 > "$T/free"
disk_retry > "$T/retry.out" 2>&1
for n in c d e; do [ "$(cat "$logs/$n.status")" = 0 ] && pass_of "$n" || bad "retry: $n $(cat "$logs/$n.status")"; done
[ "$(deferred_count)" = 0 ] && grep -q '^   ok  d' "$T/retry.out" && ok "the disk back: disk_retry ran c, d (after c) and e, passed and recorded" || bad "retry: $(cat "$T/retry.out")"

# 3. ENOSPC
run_one g > "$T/g.out" 2>&1; report g > "$T/g.rep"
[ "$(cat "$logs/g.status")" = 28 ] && ! pass_of g && grep -q 'NO SPACE LEFT ON DEVICE in g.log' "$T/g.rep" && ok "ENOSPC in a log: the step fails (28) though it exited 0, no pass" \
  || bad "g: $(cat "$logs/g.status") $(cat "$T/g.rep")"
status=0
run_one h > "$T/h.out" 2>&1; report h > "$T/h.rep"
[ "$(cat "$logs/h.status")" = 28 ] && ! pass_of h && grep -q 'in its outputs' "$T/h.rep" && ok "ENOSPC in a step's outputs (its saves): failed, no pass" || bad "h: $(cat "$logs/h.status") $(cat "$T/h.rep")"

# 4. bin/gate-policy
[ "$(GATE_STEP_MEM_GIB=2 "$here/bin/gate-policy" mem 6GiB)" = 2048MiB ] && [ "$(GATE_STEP_MEM_GIB=8 "$here/bin/gate-policy" mem 6GiB)" = 6GiB ] \
  && [ "$(env -u GATE_STEP_MEM_GIB "$here/bin/gate-policy" mem 6GiB)" = 6GiB ] && [ "$(GATE_STEP_MEM_GIB=4 "$here/bin/gate-policy" mem 1500MiB)" = 1500MiB ] \
  && ok "gate-policy mem: a default capped at the admission (6GiB at 2 -> 2048MiB), kept below it and outside the gate" || bad "gate-policy mem"
ARBACE_DISK_POLICY=gate "$here/bin/gate-policy" disk-ok 0 && ! env -u ARBACE_DISK_POLICY "$here/bin/gate-policy" disk-ok 0 2>"$T/dk.err" \
  && ok "gate-policy disk-ok: yields under the gate, stops outside it past its percent" || bad "gate-policy disk-ok"
# 5. the two floors. s1, s2 (0.6 GiB each) and s3 (0.1) hold until told; big has a record of 3 GiB, unk none
status=0; rm -f "$logs/disk.low-since"* "$logs/disk.log"
hold='touch '"$T"'/$0.on; for i in $(seq 150); do [ -e '"$T"'/$0.go ] && break; sleep 0.1; done'
{ row s1 - 1 - - "bash -c '$hold' s1"; row s2 - 1 - - "bash -c '$hold' s2"; row s3 - 1 - - "bash -c '$hold' s3"; row big - 1 - - 'echo big'
  row unk - 1 - - "bash -c '$hold' unk"; row t1 - 1 - - 'echo t1'; row t2 - 1 - - 'echo t2'
  row w - 1 - - "dd if=/dev/zero of=$T/w.data bs=1M count=48 2>/dev/null; bash -c '$hold' w"; } > "$logs/plan.tsv"
load_plan
for n in "${order[@]}"; do : > "$logs/plan/$n.inputs"; done
kib() { gib_kib "$2" > "$logs/plan/$1.fs-out"; }
kib s1 0.6; kib s2 0.6; kib s3 0.1; kib big 3; kib t1 0.05; kib t2 0.05; echo $((50 * 1024)) > "$logs/plan/w.fs-out"
on() { local i; for i in $(seq "${2:-100}"); do [ -e "$T/$1.on" ] && return 0; sleep 0.1; done; return 1; }
st_of() { cat "$logs/$1.status" 2>/dev/null || echo none; }
gib_kib 9 > "$T/free"
GATE_DISK_WAIT=0 run_one t1 > "$T/t1.out" 2>&1; GATE_DISK_WAIT=0 run_one big > "$T/big.out" 2>&1; GATE_DISK_WAIT=0 run_one unk > "$T/unk.out" 2>&1
[ "$(st_of t1)" = 0 ] && [ "$(st_of big)" = deferred ] && [ "$(st_of unk)" = deferred ] \
  && ok "9 GiB free: a step of small recorded output runs; one that wrote 3 GiB, and one without a record, don't" || bad "9 GiB free: t1 $(st_of t1), big $(st_of big), unk $(st_of unk)"
grep -q 'below the floor 25 GiB' "$logs/unk.deferred" && ok "the one without a record asks for 25" || bad "unk.deferred: $(cat "$logs/unk.deferred")"
gib_kib 8 > "$T/free"; GATE_DISK_WAIT=0 run_one t2 > "$T/t2.out" 2>&1
[ "$(st_of t2)" = deferred ] && grep -q "small steps' floor 8 GiB" "$logs/t2.deferred" && ok "8 GiB free: a small step that writes 0.05 doesn't start, its own floor named" || bad "8 GiB: t2 $(st_of t2) $(cat "$logs/t2.deferred")"
# s1 and s2 come at once at 9 GiB free, 0.6 each: one runs, the other waits for it though GATE_DISK_WAIT is over, then runs; s3 (0.1) goes beside
gib_kib 9 > "$T/free"
GATE_DISK_WAIT=1 run_one s1 > "$T/s1.out" 2>&1 & p1=$!
GATE_DISK_WAIT=1 run_one s2 > "$T/s2.out" 2>&1 & p2=$!
for i in $(seq 100); do [ -e "$T/s1.on" ] || [ -e "$T/s2.on" ] && break; sleep 0.1; done
sleep 3
if [ -e "$T/s1.on" ]; then a=s1 b=s2; else a=s2 b=s1; fi
[ -e "$T/$a.on" ] && [ ! -e "$T/$b.on" ] && [ "$(st_of $b)" = none ] && ok "9 GiB free, two of 0.6 GiB at once: one runs, the other waits (7.8 would be left)" || bad "two of 0.6: $a on, $b $([ -e "$T/$b.on" ] && echo "on too") $(st_of $b)"
GATE_DISK_WAIT=1 run_one s3 > "$T/s3.out" 2>&1 & p3=$!
on s3 && ok "a third of 0.1 GiB goes beside it (8.3)" || bad "s3 did not start: $(tail -2 "$logs/disk.log")"
touch "$T/s3.go"; wait $p3; touch "$T/$a.go"; on $b && ok "the first one's end lets the second in" || bad "$b did not start after $a"
touch "$T/$b.go"; wait $p1 $p2
[ "$(st_of s1)$(st_of s2)$(st_of s3)" = 000 ] && [ -z "$(ls "$logs/disk-run")" ] && ok "all three passed, none left as running" || bad "s1 $(st_of s1) s2 $(st_of s2) s3 $(st_of s3), running: $(ls "$logs/disk-run")"
# beside a step without a record (let in at 26): 20 GiB free is too little for a small one
gib_kib 26 > "$T/free"; GATE_DISK_WAIT=0 rerun_one unk > "$T/unk.out" 2>&1 & p1=$!
on unk || bad "unk did not start at 26"
gib_kib 20 > "$T/free"; GATE_DISK_WAIT=0 rerun_one t2 > "$T/t2.out" 2>&1; x=$(st_of t2)
touch "$T/unk.go"; wait $p1; GATE_DISK_WAIT=0 rerun_one t2 > "$T/t2.out" 2>&1
[ "$x" = deferred ] && [ "$(st_of t2)" = 0 ] && ok "20 GiB free: a small step waits beside one without a record, and runs once that ended" || bad "beside unk: $x, after it $(st_of t2)"
# what is written is counted no longer: w wrote 48 of its 50 MiB
GATE_DISK_WAIT=0 run_one w > "$T/w.out" 2>&1 & p1=$!
on w; x=$(disk_pending); touch "$T/w.go"; wait $p1
[ "$x" -ge 0 ] && [ "$x" -le 2048 ] && ok "a running step that wrote 48 of its 50 MiB may still write $x KiB" || bad "w's rest: $x KiB"
x=$(sed -n 's/.*:fs-out-kib \([0-9]*\).*/\1/p' "$store/w/${key[w]}.edn")
[ "${x:-0}" -ge 49152 ] && [ "${x:-0}" -lt 60000 ] && ok "its pass keeps what it wrote: $x KiB" || bad "w's pass: $(cat "$store/w/${key[w]}.edn")"
[ $fail = 0 ] && rm -rf "$T"
exit $fail
