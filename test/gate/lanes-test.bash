#!/bin/bash
# GTS227 (a) (doc/GATE-SURVEY.md, "As built: GTS227 (a)"): the memory lanes on made-up steps, and the table's declarations.
#  1. the rule: bin/gate-lane --decide and gate.lanes' decide (the view's simulation) admit the same waiters on the same
#     states (the plan's order, the budget, one big step at a time, a step over the budget alone, conservative backfill)
#  2. the admission: synthetic steps (sleeps) through bin/gate-lane: the order of their admission the rule's, two big ones
#     never at once, the declared sum never over the budget, a dead entry pruned
#  3. the runner: bin/lib/gate-run.bash's step under GATE_LANES admits through bin/gate-lane, ARBACE_HEAVY_HELD=1 inside
#  4. the declarations: gate.lanes mem-check on a made-up table and records (a peak over the margin fails, a step without
#     :mem-gib fails, a parted step's whole run held to its parts' largest, a declaration far above only listed; the peaks
#     measured before a step's command changed, test/gate/mem-since.edn, passed over and only those), then on
#     test/gate/steps.edn and the committed clean records (test/gate/clean-*.edn): every step declares one and holds them
#  5. the planner: a step of 16 GiB or more without :heavy refused
#  6. the view: a made-up plan simulated (the lanes, the wall), and bin/gate's options (--only without --clean refused)
#  7. the essential memory lane (bin/gate without --concurrent, GATE_LANES=free; "As built: the essential memory lane"):
#     its rule in both implementations (free memory, the running steps' RSS, two big steps when they fit, the head big
#     one never starved, a small one beside a big one); four big steps whose sum exceeds the free memory admitted in turn,
#     at most two at once, a small one beside them; the runner's step through the lane then the heavy lock, the lane's
#     wait apart; report's flag of a peak over its declaration; the view against the big steps one at a time
#  8. GTS248 (a), GTS249 ("As built: GTS248, GTS249"): the host's one lane state: entries prefixed by their gate's id
#     (start and PID) decided earlier gate first in both modes; two gates on one GATE_LANE_HOST_DIR (a temporary one, never
#     the main checkout's .tmp/gate-lanes) hold each other's declarations back, each run's own events beside the host's,
#     against two gates on their own states that overlap; the waiter names another gate's steps; the runner's GTS227 (a)
#     branch on the free rule (GATE_LANE_MODE=free, --concurrent's); bin/gate's switches (GATE_LANE_SHARED off by default,
#     the state beside the store, GATE_LANE_RULE's default free for --concurrent and budget for the clean run, refused
#     when neither)
# Seconds, no build, no gate run. Usage: test/gate/lanes-test.bash
# needs: exe (gate.lanes and the planner on stage 0)
# gate-tests: alone (its synthetic steps hold on each other by time: beside the others, under gate-reads-test's trace, a case lost its state, n-gate-parts)
set -u
# the gate's own run (bin/gate --clean's audit_step, GATE_CLEAN_INNER, audit_all) is not the fabricated runner's
unset audit_step audit_all GATE_CLEAN_INNER
# nor its lanes': run as a step of a gate in the lane, this test inherits the lane's variables (bin/gate-lane execs the
# step: GATE_LANE_MODE=free, GATE_LANE_DIR, GATE_LANE_STEP, ...; bin/gate's GATE_LANES, GATE_LANE_HOST_DIR,
# GATE_LANE_GATE), which would turn its budget cases into the free rule and its states into the gate's own
for v in $(compgen -e); do case $v in GATE_LANES|GATE_LANES_*|GATE_LANE_*|GATE_MEM_BUDGET_GIB|GATE_MEM_RESERVE_GIB|GATE_MEM_LANE) unset "$v" ;; esac; done
# and the --concurrent gate's lock: it holds the big lock once and exports ARBACE_HEAVY_HELD=1 (and its command and waits file)
# into every step, which would turn the runner's light step into a held one (night 12: "the runner in the free lane: held=1")
unset ARBACE_HEAVY_HELD ARBACE_HEAVY_CMD GATE_HEAVY_CMD HEAVY_LOCK_WAITS
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/gate-lanes-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
# the synthetic steps' body: SECS seconds, or with a HOLD (a shell condition) until it holds (at most 60 s) and SECS more. A blocker
# holds until every waiter of its case has registered: a fixed sleep raced them under strace and a loaded host (the nested
# gate-tests of gate-reads-test, the gate's rerun of 2026-11-13: a waiter registered after the blocker ended and went first)
syn_body='echo "$(date +%s%N) start $0 $1" >> "$2"
if [ -n "$4" ]; then i=0; until eval "$4"; do i=$((i + 1)); [ $i -ge 600 ] && { echo "$(date +%s%N) hold-timeout $0" >> "$2"; break; }; sleep 0.1; done; fi
sleep "$3"; echo "$(date +%s%N) end $0 $1" >> "$2"'
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"
lanes() { (cd "$here" && arbace_tool -p "$here/test" -m gate.lanes "$@"); }
starttime() { local s; s=$(cat "/proc/$1/stat") || return 1; s=${s##*) }; set -- $s; echo "${20}"; }

# ---- 1. the rule, both implementations on the same states: CASE BUDGET BIG "R:GIB..." "W:NAME:GIB..." EXPECTED
me=$$ mst=$(starttime $$)
rule() {
  local name=$1 b=$2 g=$3 rs=$4 ws=$5 want=$6 d=$t/rule-$1 i=0 x got1 got2
  mkdir -p "$d/run" "$d/wait"
  for x in $rs; do i=$((i + 1)); echo "${x#R:} $mst" > "$d/run/00000-r$i.$me"; done
  i=0
  for x in $ws; do i=$((i + 1)); x=${x#W:}; echo "${x#*:} $mst" > "$d/wait/$(printf '%05d' "$i")-${x%%:*}.$me"; done
  got1=$(GATE_MEM_BUDGET_GIB=$b GATE_LANE_BIG_GIB=$g "$here/bin/gate-lane" --decide "$d" | sed 's/^[0-9]*-//; s/\.[0-9]*$//' | tr '\n' ' ')
  # shellcheck disable=SC2086
  got2=$(lanes decide "$b" "$g" $rs $ws 2>"$d.err" | tr '\n' ' ')
  if [ "$got1" = "$want" ] && [ "$got2" = "$want" ]; then ok "rule $name: admitted [$want]"
  else no "rule $name: bin/gate-lane [$got1], gate.lanes [$got2], want [$want]"; fi
}
rule empty        58 16 ""          "W:a:50 W:b:6 W:c:2"  "a b c "
rule backfill     58 16 "R:6"       "W:a:50 W:b:6 W:c:2"  "a "
rule one-big      58 16 "R:20"      "W:a:30 W:b:2"        "b "
rule alone-over   58 16 ""          "W:a:70 W:b:1"        "a "
rule over-waits   58 16 "R:2"       "W:a:70 W:b:1"        ""
rule small-beside 58 16 "R:50"      "W:a:6 W:b:3 W:c:1"   "a "
rule order        58 16 "R:53"      "W:x:4 W:y:6 W:z:1"   "x "

# ---- 2. the admission on synthetic steps: a blocker of the whole budget first, then four waiting (b1, b2 big, s1, s2
# small, in that order); the rule's order: blocker, b1 (b2 big beside it no, s1 and s2 not past b2's place), then b2 with
# s1 (6 + 3 <= 10), then s2
L=$t/lanes; mkdir -p "$L"
run_step() {  # run_step NAME GIB ORDER SECS [HOLD]: through bin/gate-lane, its start and end in $t/steps.log
  GATE_LANE_DIR=$L GATE_LANE_STEP=$1 GATE_LANE_GIB=$2 GATE_LANE_ORDER=$3 GATE_MEM_BUDGET_GIB=10 GATE_LANE_BIG_GIB=6 GATE_LANE_POLL=0.1 \
    "$here/bin/gate-lane" bash -c "$syn_body" "$1" "$2" "$t/steps.log" "$4" "${5:-}" 2>>"$t/waits.log"
}
run_step blocker 10 0 0.3 "[ \$(ls '$L/wait' | wc -l) -ge 4 ]" &
pids=($!)
for i in $(seq 1 50); do [ -s "$t/steps.log" ] && break; sleep 0.1; done
# (b2 and s1, the second round, each hold until the other has started: see 7b's round)
run_step s2 3 4 0.6 & pids+=($!)
run_step s1 3 3 0.3 "grep -q ' start b2 ' '$t/steps.log'" & pids+=($!)
run_step b2 6 2 0.3 "grep -q ' start s1 ' '$t/steps.log'" & pids+=($!)
run_step b1 6 1 0.6 & pids+=($!)
wait "${pids[@]}"
order=$(awk '$2 == "start" {print $3}' "$t/steps.log" | tr '\n' ' ')
admits=$(awk -F'\t' '$2 == "admit" {print $3}' "$L/events.tsv" | tr '\n' ' ')
case $admits in
  "blocker b1 b2 s1 s2 "|"blocker b1 s1 b2 s2 ") ok "admission in the rule's order: $admits" ;;
  *) no "admission order: $admits (starts: $order); want blocker b1 {b2 s1} s2" ;;
esac
sort -n "$t/steps.log" > "$t/steps.sorted"
# the overlaps: at every start, the declared GiB of the steps running (with it) and the big ones among them
awk '{ if ($2 == "start") { run[$3] = $4; s = 0; b = 0; for (k in run) { s += run[k]; if (run[k] >= 6) b++ }
                           if (s > maxs) maxs = s; if (b > maxb) maxb = b }
       else delete run[$3] } END { print maxs, maxb }' "$t/steps.sorted" > "$t/overlap.txt" 2>&1
read -r maxs maxb < "$t/overlap.txt"
if [ "${maxs:-99}" -le 10 ] && [ "${maxb:-9}" -le 1 ]; then ok "never over the budget ($maxs of 10 GiB at most), one big step at a time"
else no "the overlaps: at most $maxs GiB, $maxb big steps at once"; fi
if grep -q 'gate-lane: s2 (3 GiB) waits' "$t/waits.log"; then ok "a waiter says so on stderr"; else no "no wait message: $(head -3 "$t/waits.log")"; fi
# a dead entry (a step killed) is pruned at the next look
echo "50 1" > "$L/run/00009-ghost.999999999"
GATE_MEM_BUDGET_GIB=10 "$here/bin/gate-lane" --state "$L" > "$t/state.txt" 2>&1
if [ ! -e "$L/run/00009-ghost.999999999" ] && ! grep -q ghost "$t/state.txt"; then ok "a dead entry pruned"; else no "the dead entry stays: $(cat "$t/state.txt")"; fi

# ---- 3. the runner's step under GATE_LANES: admitted by bin/gate-lane (events.tsv), the tools inside take no lock
(
  logs=$t/runner; mkdir -p "$logs"; : > "$logs/mem.tsv"
  GATE_HEAVY_CMD=env; . "$here/bin/lib/gate-run.bash"
  declare -A ordix=([toy]=7)
  export GATE_LANES=1 GATE_MEM_BUDGET_GIB=10 GATE_LANE_POLL=0.1
  step_lane=4 step toy - bash -c 'echo "held=${ARBACE_HEAVY_HELD:-} lane=${GATE_LANE_STEP:-}"' ; echo "status $?" > "$logs/toy.rc"
)
if grep -qx 'held=1 lane=' "$t/runner/toy.log" && grep -q "admit	toy	4" "$t/runner/lanes/events.tsv" && grep -qx 'status 0' "$t/runner/toy.rc"; then
  ok "the runner's step admitted through bin/gate-lane (4 GiB, ARBACE_HEAVY_HELD=1 inside; the lane's own names do not reach the step)"
else no "the runner's step: $(cat "$t/runner/toy.log" "$t/runner/lanes/events.tsv" "$t/runner/toy.rc" 2>&1 | tr '\n' ' ')"; fi
(
  logs=$t/runner2; mkdir -p "$logs"; : > "$logs/mem.tsv"
  GATE_HEAVY_CMD=env; . "$here/bin/lib/gate-run.bash"
  unset GATE_LANES
  step_lane=4 step toy - bash -c 'echo "lane=${GATE_LANE_STEP:-none}"'
)
if grep -qx 'lane=none' "$t/runner2/toy.log" && [ ! -e "$t/runner2/lanes" ]; then ok "without GATE_LANES no admission"; else no "without GATE_LANES: $(cat "$t/runner2/toy.log")"; fi

# ---- 4. the declarations' check
m=$t/mem; mkdir -p "$m/test/gate" "$m/store/a" "$m/store/p.x"
cat > "$m/steps.edn" <<'EOF'
{:groups {}
 :steps
 [{:name pre1 :phase :pre :kind :always :cmd "true"}
  {:name a :mem-gib 4 :phase :essential :cmd "true"}
  {:name p :mem-gib 10 :phase :full :cmd "true" :parts [{:part x :mem-gib 2} {:part y}]}
  {:name big :heavy true :mem-gib 30 :phase :full :cmd "true"}]}
EOF
pass() { printf '{:step "%s" :key "%s" :commit "c" :dirty false :worktree "/w" :date "2026-11-04T10:00:00Z"\n :secs 10 :cpu-s 1.0 :maxrss-kib %s :tree-peak-kib %s\n :log-sha256 "%064d"}\n' "$1" "$2" "$3" "$4" 0 > "$m/store/$1/$2.edn"; }
pass a k1 4194304 nil          # a: 4.0 GiB, its declaration
pass p.x k1 1048576 2097152    # p.x: 2.0 GiB (the tree's), its own declaration
mkdir -p "$m/store/big"; pass big k1 2097152 nil   # big: 2 GiB of 30 declared (far above: listed, not failed)
echo '{:tag "t" :date "2026-11-01T00:00:00Z" :steps [{:step "p" :maxrss-kib 9437184 :tree-peak-kib 10485760} {:step "gone" :maxrss-kib 99999999}]}' > "$m/rec-ok.edn"
mc() { GATE_STEPS=$m/steps.edn GATE_ALL_PARTS=1 lanes mem-check "$m" "$@"; }
mc "$m/store" "$m/rec-ok.edn" > "$t/mc1.txt" 2>&1; st=$?
if [ $st = 0 ] && grep -q 'every declaration holds' "$t/mc1.txt" && grep -q 'far above its peaks: big' "$t/mc1.txt" \
   && ! grep -q '^   UNDER' "$t/mc1.txt"; then
  ok "mem-check: the peaks within their declarations pass (p's whole run at 10 GiB held to its parts' largest, 10; an unknown step passed over)"
else no "mem-check on peaks within: status $st: $(cat "$t/mc1.txt")"; fi
pass a k2 5767168 nil          # a: 5.5 GiB > 4 x 1.1 + 0.5 = 4.9
mc "$m/store" > "$t/mc2.txt" 2>&1; st=$?
if [ $st = 1 ] && grep -q 'UNDER  a: declared 4 GiB, recorded 5.5 GiB' "$t/mc2.txt"; then ok "mem-check: a peak over the margin fails"
else no "mem-check on a peak over: status $st: $(cat "$t/mc2.txt")"; fi
rm "$m/store/a/k2.edn"
echo '{:tag "t2" :date "2026-11-02T00:00:00Z" :steps [{:step "p.y" :maxrss-kib 12582912 :tree-peak-kib nil}]}' > "$m/rec-over.edn"
mc - "$m/rec-over.edn" > "$t/mc3.txt" 2>&1; st=$?
if [ $st = 1 ] && grep -q 'UNDER  p.y: declared 10 GiB, recorded 12.0 GiB (rec-over.edn)' "$t/mc3.txt"; then ok "mem-check: a clean record's peak over a part's inherited declaration fails"
else no "mem-check on a record's peak: status $st: $(cat "$t/mc3.txt")"; fi
sed 's/{:name a :mem-gib 4 /{:name a /' "$m/steps.edn" > "$m/steps2.edn"
GATE_STEPS=$m/steps2.edn GATE_ALL_PARTS=1 lanes mem-check "$m" - > "$t/mc4.txt" 2>&1; st=$?
if [ $st = 1 ] && grep -q 'NO :mem-gib  a' "$t/mc4.txt" && ! grep -q 'NO :mem-gib  pre1' "$t/mc4.txt"; then ok "mem-check: a step without :mem-gib fails (a :pre step need not)"
else no "mem-check without a declaration: status $st: $(cat "$t/mc4.txt")"; fi
# the peaks measured before a step's command changed (test/gate/mem-since.edn): passed over by date, the later ones judged
mkdir -p "$m/store2/a"
printf '{:step "a" :key "o1" :commit "c" :date "2026-11-04T10:00:00Z" :maxrss-kib 9437184}\n' > "$m/store2/a/o1.edn"   # 9 GiB of 4, before
printf '{:step "a" :key "n1" :commit "c" :date "2026-11-06T10:00:00Z" :maxrss-kib 2097152}\n' > "$m/store2/a/n1.edn"   # 2 GiB, after
ms() { GATE_MEM_SINCE=$m/since.edn mc "$@"; }
echo '{"a" {:since "2026-11-05T00:00:00Z" :commit "abcdef0" :peak 2 :why "changed"}}' > "$m/since.edn"
mc "$m/store2" > "$t/ms0.txt" 2>&1; s0=$?; ms "$m/store2" > "$t/ms1.txt" 2>&1; st=$?
if [ $s0 = 1 ] && grep -q 'UNDER  a: declared 4 GiB, recorded 9.0 GiB' "$t/ms0.txt" && [ $st = 0 ] && grep -q '1 peaks passed over.*: a$' "$t/ms1.txt" && grep -q ' 1 recorded peaks ' "$t/ms1.txt"; then
  ok "mem-since: a peak before its step's change passed over (without the entry it fails)"
else no "mem-since: status $s0 and $st: $(cat "$t/ms0.txt" "$t/ms1.txt")"; fi
printf '{:step "a" :key "n2" :commit "c" :date "2026-11-06T11:00:00Z" :maxrss-kib 6291456}\n' > "$m/store2/a/n2.edn"   # 6 GiB, after
ms "$m/store2" > "$t/ms2.txt" 2>&1; st=$?; rm "$m/store2/a/n2.edn"
if [ $st = 1 ] && grep -q 'UNDER  a: declared 4 GiB, recorded 6.0 GiB' "$t/ms2.txt" && ! grep -q '9.0 GiB' "$t/ms2.txt"; then ok "mem-since: a peak over the margin after the change fails"
else no "mem-since, a later peak: status $st: $(cat "$t/ms2.txt")"; fi
echo '{:tag "t" :steps [{:step "a" :maxrss-kib 9437184}]}' > "$m/rec-undated.edn"; ms - "$m/rec-undated.edn" > "$t/ms3.txt" 2>&1; st=$?
if [ $st = 1 ] && grep -q 'recorded 9.0 GiB (rec-undated.edn)' "$t/ms3.txt"; then ok "mem-since: a peak with no date is judged"; else no "mem-since, undated: status $st: $(cat "$t/ms3.txt")"; fi
refused() {  # refused ENTRY TEXT: the entry fails the check with TEXT
  echo "$1" > "$m/since.edn"; ms "$m/store" > "$t/ms4.txt" 2>&1
  [ $? = 1 ] && grep -q "SINCE  $2" "$t/ms4.txt" || echo "$1: $(cat "$t/ms4.txt")"
}
unrefused=$(refused '{"gone" {:since "2026-11-05T00:00:00Z" :commit "abcdef0" :peak 2 :why "changed"}}' 'gone: no such step or part'
      refused '{"a" {:since "2026-11-05" :commit "abcdef0" :peak 2 :why "changed"}}' 'a: its :since'
      refused '{"a" {:since "2026-11-05T00:00:00Z" :peak 2 :why "changed"}}' 'a: its :commit'
      refused '{"a" {:since "2026-11-05T00:00:00Z" :commit "abcdef0" :why "changed"}}' 'a: no :peak'
      refused '{"a" {:since "2026-11-05T00:00:00Z" :commit "abcdef0" :peak 2}}' 'a: no :why'
      refused '{"a" {:since "2026-11-05T00:00:00Z" :commit "abcdef0" :peak 5.5 :why "changed"}}' 'a: declared 4 GiB, measured 5.5 GiB')
if [ -z "$unrefused" ]; then ok "mem-since: an entry for no step, without its date, commit, measured peak or reason, or whose measured peak is over the margin fails"
else no "mem-since, refused entries: $unrefused"; fi
# the table itself against the committed clean records: every declaration true
(cd "$here" && GATE_ALL_PARTS=1 arbace_tool -p "$here/test" -m gate.lanes mem-check "$here" - "$here"/test/gate/clean-*.edn) > "$t/mc-real.txt" 2>&1; st=$?
if [ $st = 0 ]; then ok "test/gate/steps.edn: $(head -1 "$t/mc-real.txt" | cut -c12-)"
else no "test/gate/steps.edn against the committed clean records: $(cat "$t/mc-real.txt")"; fi

# ---- 5. the planner refuses a big step without :heavy
r=$t/root; mkdir -p "$r/test" "$r/bin"; printf '#!/bin/bash\nexit 0\n' > "$r/bin/tool"
cat > "$r/test/steps.edn" <<'EOF'
{:groups {}
 :steps
 [{:name small :mem-gib 15 :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}
  {:name huge :mem-gib 20 :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}
  {:name huge-ok :heavy :inner :mem-gib 50 :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}]}
EOF
pd=$t/plan; mkdir -p "$pd" "$t/pstore"
(cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$pd/files.sha256"
echo '{}' > "$pd/hosts.edn"; : > "$pd/ancestors.txt"
(cd "$here" && GATE_STEPS=$r/test/steps.edn GATE_CANARY=0 arbace_tool -p "$here/test" -m gate.plan plan "$r" "$pd" "$t/pstore" full) > "$t/plan.out" 2>&1; st=$?
if [ $st != 0 ] && grep -q 'huge: :mem-gib 20 (16 or more: lane 1) without :heavy' "$t/plan.out" && ! grep -q 'small:\|huge-ok:' "$t/plan.out"; then
  ok "the planner refuses a step of 16 GiB or more without :heavy"
else no "the planner on a big light step: status $st: $(cat "$t/plan.out")"; fi

# ---- 6. the view on a made-up plan: pre 60 s, a build 100 s; essential: e1 (20 GiB, 300 s) and e2 (2 GiB, 100 s) at once;
# full: chain j (j1 50 GiB 1000 s, j2 50 GiB 1000 s), chain c (c1 6 GiB 600 s, c2 9 GiB 600 s), chain g (g1 20 GiB 500 s,
# then a skipped step). Budget 58, big 16: e1 and e2 at once (300 s, from 160); the full phase from 460: j1 with c1 (56 GiB),
# g1 waits (big); at 1060 c2 waits (50 + 9 = 59); at 1460 j2 first (the plan's order), c2 and g1 still wait; at 2460 c2
# and g1 together (29); the end at 3060 (0:51)
v=$t/view; mkdir -p "$v"
row() { printf '%s\t%s\t-\t%s\t%s\t-\t%s\t%s\t%s\t-\t-\t-\t-\t-\t-\t-\tcheck\ttrue\n' "$@"; }
{ row pre1 always pre pre1 - - -
  row b1 build build b1 - yes 20
  row e1 run essential e1 - yes 20
  row e2 run essential e2 - - 2
  row j1 run full j - inner 50
  row j2 run full j - inner 50
  row c1 run full c - yes 6
  row c2 run full c - yes 9
  row g1 run full g - yes 20
  row s1 skip full g - - 1; } > "$v/plan.tsv"
echo '{:tag "v" :date "2026-11-04T00:00:00Z" :steps [{:step "pre1" :wall-s 60} {:step "b1" :wall-s 100} {:step "e1" :wall-s 300} {:step "e2" :wall-s 100} {:step "j1" :wall-s 1000} {:step "j2" :wall-s 1000} {:step "c1" :wall-s 600} {:step "c2" :wall-s 600} {:step "g1" :wall-s 500}]}' > "$v/rec.edn"
lanes view "$v" - 58 16 "$v/rec.edn" > "$t/view.txt" 2>&1; st=$?
if [ $st = 0 ] && grep -q 'simulated wall 0:51 (the pre steps and builds 0:02)' "$t/view.txt" \
   && grep -qE '^ +0:24 +0:41 +1 +50 +j2 ' "$t/view.txt" && grep -qE '^ +0:41 +0:51 +2 +9 +c2 ' "$t/view.txt" \
   && grep -qE '^ +0:41 +0:49 +1 +20 +g1 ' "$t/view.txt" && grep -q 'at most 56 GiB at once' "$t/view.txt"; then
  ok "the view simulates the lanes (j2 then g1 beside c2; wall 0:51)"
else no "the view: status $st: $(cat "$t/view.txt")"; fi
# bin/gate: --only without --clean refused (--concurrent with --clean --only allowed since 2026-12-20: not run here, it would take the
# host's big lock); GATE_LANES=0 with --clean refused
(cd "$here" && bin/gate --full --concurrent --only x) > "$t/opt1.txt" 2>&1; st1=$?
(cd "$here" && GATE_LOADS=$t/no-loads.edn GATE_LANES=0 bin/gate --full --clean --concurrent --plan) > "$t/opt2.txt" 2>&1; st2=$?
if [ $st1 = 2 ] && [ $st2 = 2 ]; then ok "bin/gate: --concurrent --only without --clean and --clean with GATE_LANES=0 refused"
else no "bin/gate's options: $st1 $st2: $(head -2 "$t/opt1.txt" "$t/opt2.txt")"; fi

# ---- 7. the essential memory lane
# 7a. the rule, both implementations: CASE AVAIL BIG "R:GIB[:USED]..." "W:NAME:GIB..." EXPECTED (AVAIL: MemAvailable
# less the margin, in GiB; USED: the running step's tree now, GiB)
rule_free() {
  local name=$1 a=$2 g=$3 rs=$4 ws=$5 want=$6 strict=${7:-0} d=$t/free-$1 i=0 x gb u got1 got2
  mkdir -p "$d/run" "$d/wait"
  for x in $rs; do i=$((i + 1)); x=${x#R:}; gb=${x%%:*}; u=0; case $x in *:*) u=${x#*:} ;; esac
    echo "$gb $mst $(awk -v u="$u" 'BEGIN {printf "%d", u * 1048576}')" > "$d/run/00000-r$i.$me"; done
  i=0
  for x in $ws; do i=$((i + 1)); x=${x#W:}; echo "${x#*:} $mst" > "$d/wait/$(printf '%05d' "$i")-${x%%:*}.$me"; done
  got1=$(GATE_LANE_STRICT=$strict GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=$(awk -v a="$a" 'BEGIN {printf "%d", a * 1048576}') \
         GATE_LANE_BIG_GIB=$g "$here/bin/gate-lane" --decide "$d" | sed 's/^[0-9]*-//; s/\.[0-9]*$//' | tr '\n' ' ')
  # shellcheck disable=SC2086
  got2=$(GATE_LANE_STRICT=$strict lanes decide-free "$a" "$g" $rs $ws 2>"$d.err" | tr '\n' ' ')
  if [ "$got1" = "$want" ] && [ "$got2" = "$want" ]; then ok "free rule $name: admitted [$want]"
  else no "free rule $name: bin/gate-lane [$got1], gate.lanes [$got2], want [$want]"; fi
}
rule_free four-bigs     56 16 ""          "W:dc:31 W:jc:22 W:sa:20 W:pg:21"  "dc jc "
rule_free two-fit       56 16 "R:31"      "W:jc:22 W:sa:20 W:s:2"            "jc s "
rule_free small-beside  56 16 "R:31"      "W:jc:30 W:s:2"                    "s "
rule_free rss-counts    30 16 "R:20:15"   "W:b:22"                           "b "
rule_free rss-unknown   30 16 "R:20"      "W:b:22"                           ""
rule_free head-big      30 16 "R:10 R:10" "W:b:25 W:s:1"                     "b "
rule_free head-reserved 30 16 "R:3"       "W:b:40 W:s:2"                     ""
rule_free alone-over    10 16 ""          "W:b:40 W:s:1"                     "b "
rule_free greedy-small  40 16 "R:31"      "W:b:22 W:s:3 W:t:9"               "s "
# GTS255 (b): --concurrent's strict rule. 50 GiB declared at 48.7 free: the free rule admits the big one beside the
# small steps (44 <= 48.7), the strict one refuses it (ROOM 42.7) and holds its place; a fit is admitted in both
rule_free big-beside-small    48.7 16 "R:3 R:3"   "W:b:44 W:s:1"  "b "
rule_free big-beside-small-st 48.7 16 "R:3 R:3"   "W:b:44 W:s:1"  ""  1
rule_free big-fits-st         48.7 16 "R:3 R:3"   "W:b:40 W:s:1"  "b s "  1
rule_free big-alone-st        10 16 ""            "W:b:40 W:s:1"  "b "  1
# (the ordinary gate's too since 2026-12-31, the user: strict when nothing says otherwise, GATE_LANES free, 1 or unset; GATE_LANE_STRICT=0
# alone turns it off, and bin/gate lets the caller's through)
for gl in free 1 ""; do for sv in "" 0; do
  want=; [ "$sv" = 0 ] && want=b
  got1=$(env -u GATE_LANE_STRICT -u GATE_LANES ${gl:+GATE_LANES=$gl} ${sv:+GATE_LANE_STRICT=$sv} GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=51066699 \
         GATE_LANE_BIG_GIB=16 "$here/bin/gate-lane" --decide "$t/free-big-beside-small" | sed 's/^[0-9]*-//; s/\.[0-9]*$//' | tr -d '\n')
  got2=$(unset GATE_LANE_STRICT GATE_LANES; export ${gl:+GATE_LANES=$gl} ${sv:+GATE_LANE_STRICT=$sv} X=; lanes decide-free 48.7 16 R:3 R:3 W:b:44 W:s:1 2>"$t/strict.err" | tr -d '\n')
  if [ "$got1" = "$want" ] && [ "$got2" = "$want" ]; then ok "GATE_LANES=${gl:-unset} GATE_LANE_STRICT=${sv:-unset}: a 44 GiB step beside 6 declared, 48.7 free, $([ -n "$want" ] && echo admitted || echo refused)"
  else no "GATE_LANES=${gl:-unset} GATE_LANE_STRICT=${sv:-unset}: bin/gate-lane [$got1], gate.lanes [$got2], want [$want]"; fi
done; done
if grep -q '|GATE_LANE_STRICT) return 0 ;;' "$here/bin/gate"; then ok "bin/gate keeps the caller's GATE_LANE_STRICT"; else no "bin/gate drops GATE_LANE_STRICT"; fi

# 7b. the admission: a blocker of the whole free memory (13 GiB) first, then four big steps (6 GiB each, big from 5: 24
# GiB, over the 13 free) and a small one (1 GiB) waiting; then b1 and b2 at once (12), s1 beside them (13), b3 and b4 in
# turn as room comes back; never two big steps beyond what fits, never over the free memory
F=$t/free; mkdir -p "$F"
free_step() {  # free_step NAME GIB ORDER SECS
  GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=$((13 * 1048576)) GATE_LANE_DIR=$F GATE_LANE_STEP=$1 \
    GATE_LANE_GIB=$2 GATE_LANE_ORDER=$3 GATE_LANE_BIG_GIB=5 GATE_LANE_POLL=0.1 GATE_LANE_WAITS=$t/free-$1.wait \
    "$here/bin/gate-lane" bash -c "$syn_body" "$1" "$2" "$t/free.log" "$4" "${5:-}" 2>>"$t/free-waits.log"
}
free_step blocker 13 0 0.3 "[ \$(ls '$F/wait' | wc -l) -ge 5 ]" &
pids=($!)
for i in $(seq 1 50); do [ -s "$t/free.log" ] && break; sleep 0.1; done
# (b1, b2 and s1, the rule's second round, each hold until the other two have started: a waiter takes its admission at its
# own poll, under strace and a loaded host seconds late, and a step of the round that ended first let the next round in
# beside the late one; the rerun of 2026-11-13, "small beside a big one: 0", and "blocker {b2 b3 s1} b1 b4")
started() { local x c=; for x in "$@"; do c="$c${c:+ && }grep -q ' start $x ' '$t/free.log'"; done; echo "$c"; }
free_step s1 1 5 0.5 "$(started b1 b2)" & pids+=($!)
free_step b4 6 4 0.6 & pids+=($!)
free_step b3 6 3 0.6 & pids+=($!)
free_step b2 6 2 0.5 "$(started b1 s1)" & pids+=($!)
free_step b1 6 1 0.5 "$(started b2 s1)" & pids+=($!)
wait "${pids[@]}"
admits=$(awk -F'\t' '$2 == "admit" {print $3}' "$F/events.tsv" | tr '\n' ' ')
sort -n "$t/free.log" > "$t/free.sorted"
awk '{ if ($2 == "start") { run[$3] = $4; s = 0; b = 0; for (k in run) { s += run[k]; if (run[k] >= 5) b++ }
                           if (s > maxs) maxs = s; if (b > maxb) maxb = b
                           if ("s1" in run) for (k in run) if (run[k] >= 5 && k != "blocker") beside = 1 }
       else delete run[$3] } END { print maxs, maxb, beside + 0 }' "$t/free.sorted" > "$t/free-overlap.txt" 2>&1
read -r maxs maxb beside < "$t/free-overlap.txt"
# the admissions of one decision land in the order their waiters look (the same second): the rounds compared as sets
read -r -a ad <<< "$admits"
mid=$(printf '%s\n' "${ad[@]:1:3}" | LC_ALL=C sort | tr '\n' ' ')
admits="${ad[0]:-} {${mid% }} ${ad[*]:4}"
case "$admits " in
  "blocker {b1 b2 s1} b3 b4 "|"blocker {b1 b2 s1} b4 b3 ") ok "free lane: four big steps over the free memory admitted in turn ($admits)" ;;
  *) no "free lane: admission order $admits; want blocker {b1 b2 s1} b3 b4" ;;
esac
if [ "${maxs:-99}" -le 13 ] && [ "${maxb:-9}" -eq 2 ] && [ "${beside:-0}" = 1 ]; then
  ok "free lane: never over the free memory ($maxs of 13 GiB), two big steps at once when they fit, the small one beside them"
else no "free lane: at most $maxs GiB, $maxb big steps at once, small beside a big one: ${beside:-?}"; fi
if [ "$(awk -F'\t' '$2 == "admit" && NF == 6 && $6 == 13631488' "$F/events.tsv" | wc -l)" = 6 ] && [ -s "$t/free-b3.wait" ] \
   && grep -q 'gate-lane: b3 (6 GiB) waits for room in the lanes (MemAvailable 13.0 GiB' "$t/free-waits.log"; then
  ok "free lane: the events with MemAvailable, the wait in GATE_LANE_WAITS, said on stderr"
else no "free lane's events and waits: $(cat "$F/events.tsv" "$t/free-waits.log" | head -12 | tr '\n' ' ')"; fi
# the real process trees: a running entry whose process holds memory holds back only the rest of its declaration
(
  d=$t/free-real; mkdir -p "$d/run" "$d/wait"
  # a process of up to about 200 MiB (awk's array), declared 1 GiB; once it holds U (at least 50 MiB; under strace it
  # grows slowly), MemAvailable set so that ROOM fits a waiter of U/2 only when the U it holds counts: A = 1 GiB - U/2 + U/8
  awk 'BEGIN { s = "x"; while (length(s) < 1048576) s = s s; for (i = 0; i < 200; i++) a[i] = s i; system("sleep 30") }' &
  p=$!
  for i in $(seq 1 300); do [ "$(awk '/^VmRSS:/ {print $2}' "/proc/$p/status" 2>"$d/rss.err" || echo 0)" -ge 51200 ] 2>"$d/rss.err" && break; sleep 0.1; done
  u=$(awk '/^VmRSS:/ {print $2}' "/proc/$p/status" 2>"$d/rss.err")
  w=$(awk -v u="$u" 'BEGIN {printf "%.6f", u / 2 / 1048576}')
  av=$(awk -v u="$u" 'BEGIN {printf "%d", 1048576 - u / 2 + u / 8}')
  echo "1 $(starttime $p)" > "$d/run/00000-hog.$p"; echo "$w $mst" > "$d/wait/00001-w.$me"
  r=$(GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=$av "$here/bin/gate-lane" --decide "$d" | sed 's/^[0-9]*-//; s/\.[0-9]*$//')
  echo "1 $(starttime $p) 0" > "$d/run/00000-hog.$p"
  r0=$(GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=$av "$here/bin/gate-lane" --decide "$d" | sed 's/^[0-9]*-//; s/\.[0-9]*$//')
  # stopped by PID: its sleep's shell and the sleep (its children), then awk
  kids=$(cat "/proc/$p/task/$p/children" 2>"$d/kids.err"); gk=
  for k in $kids; do gk="$gk $(cat "/proc/$k/task/$k/children" 2>"$d/kids.err")"; done
  # shellcheck disable=SC2086
  kill $gk $kids "$p" 2>"$d/kill.err"; wait "$p" 2>"$d/kill.err"; echo "$r|$r0" > "$t/free-real.txt"; echo "$u" > "$t/free-real.kib"
)
if [ "$(cat "$t/free-real.txt")" = "w|" ]; then ok "free lane: a running step's process tree RSS read from /proc ($(( $(cat "$t/free-real.kib") / 1024 )) MiB held: only its declaration's rest held back)"
else no "free lane on a real process: [$(cat "$t/free-real.txt")], want [w|]"; fi

# 7c. the runner's step under GATE_LANES=free: through bin/gate-lane's free mode first, then GATE_HEAVY_CMD for a heavy
# step (a fake lock that notes itself), not for a light one; the tools inside hold the lock only under it; the lane's
# wait in NAME.lane-wait
printf '#!/bin/bash\necho "$(date +%%s%%N) lock" >> "%s"\nexec "$@"\n' "$t/lock.log" > "$t/fakelock"; chmod +x "$t/fakelock"
(
  logs=$t/runner3; mkdir -p "$logs"; : > "$logs/mem.tsv"
  GATE_HEAVY_CMD=$t/fakelock; . "$here/bin/lib/gate-run.bash"
  declare -A ordix=([hv]=3 [lt]=4)
  export GATE_LANES=free GATE_LANE_POLL=0.1
  step_lane=4 step hv yes bash -c 'echo "held=${ARBACE_HEAVY_HELD:-} mode=${GATE_LANE_MODE:-}"'; echo "status $?" > "$logs/hv.rc"
  step_lane=2 step lt "" bash -c 'echo "held=${ARBACE_HEAVY_HELD:-}"'
)
if grep -qx 'held=1 mode=' "$t/runner3/hv.log" && grep -qx 'held=' "$t/runner3/lt.log" && grep -qx 'status 0' "$t/runner3/hv.rc" \
   && [ "$(wc -l < "$t/lock.log")" = 1 ] && grep -q "admit	hv	4" "$t/runner3/lanes/events.tsv" && grep -q "admit	lt	2" "$t/runner3/lanes/events.tsv" \
   && [ -f "$t/runner3/hv.lane-wait" ]; then
  ok "the runner's step in the free lane: admitted, then the heavy lock for the heavy step alone (ARBACE_HEAVY_HELD=1 inside it only)"
else no "the runner in the free lane: $(cat "$t/runner3/hv.log" "$t/runner3/lt.log" "$t/lock.log" "$t/runner3/lanes/events.tsv" 2>&1 | tr '\n' ' ')"; fi
# report's flag: a peak over the declaration by the margin (3 GiB of 1 declared), not one within (1.5 of 1: 1.6)
(
  logs=$t/runner4; mkdir -p "$logs"
  . "$here/bin/lib/gate-run.bash"
  for x in "over 3145728" "within 1572864"; do
    set -- $x
    memgib[$1]=1 budget[$1]=- sum_re[$1]=- sum_n[$1]=0 why[$1]=
    echo 0 > "$logs/$1.status"; echo 10 > "$logs/$1.secs"; echo 0 > "$logs/$1.wait"
    printf '{:step "%s" :wall-s 10 :cpu-s 1.0 :maxrss-kib %s :tree-peak-kib 0 :wait-s 0 :inner-wait-s 0}\n' "$1" "$2" > "$logs/$1.mem"
    report "$1"
  done > "$logs/report.txt" 2>&1
)
if grep -q '^   ok  over (.*OVER ITS DECLARED :mem-gib 1' "$t/runner4/report.txt" && grep -q '^   ok  within' "$t/runner4/report.txt" \
   && ! grep -q 'within.*OVER' "$t/runner4/report.txt"; then ok "report flags a peak over its :mem-gib (a warning, the step still ok)"
else no "report's flag: $(cat "$t/runner4/report.txt")"; fi

# 7d. the view in the free mode, the made-up plan of 6 with 76 GiB free: j1, c1 and g1 at once (two big ones: 76), c2 at
# 1060, j2 at 1460 (room 67), the end at 2460 (0:41); the big steps one at a time 0:49, every step at once 0:41
GATE_LANE_MODE=free lanes view "$v" - 76 16 "$v/rec.edn" > "$t/view-free.txt" 2>&1; st=$?
if [ $st = 0 ] && grep -q 'the essential memory lane: 76 GiB free' "$t/view-free.txt" && grep -q 'simulated wall 0:41' "$t/view-free.txt" \
   && grep -qE '^ +0:07 +0:16 +1 +20 +g1 ' "$t/view-free.txt" && grep -qE '^ +0:24 +0:41 +1 +50 +j2 ' "$t/view-free.txt" \
   && grep -q 'against the big steps one at a time 0:49 (not longer), every step at once 0:41' "$t/view-free.txt" \
   && grep -q 'at most 76 GiB at once' "$t/view-free.txt"; then
  ok "the view in the free lane (g1 beside j1, wall 0:41; the big steps one at a time 0:49)"
else no "the free view: status $st: $(cat "$t/view-free.txt")"; fi
# the ordinary gate's light build beside the essential checks (gate-speed-1231): b2 (8 GiB, 600 s, needs nothing) from the heavy
# build's end (160 s, 0:02) to 760 s, e2 beside it, e3 that needs it after it (to 860 s, 0:14); under a title (--concurrent) not
mkdir -p "$t/view-b"
{ head -2 "$v/plan.tsv"; row b2 build build b2 - - 8; row e2 run essential e2 - - 2
  row e3 run essential e3 - - 2 | awk 'BEGIN {FS = OFS = "\t"} {$6 = "b2"} 1'; } > "$t/view-b/plan.tsv"
echo '{:tag "v" :date "2026-11-04T00:00:00Z" :steps [{:step "pre1" :wall-s 60} {:step "b1" :wall-s 100} {:step "b2" :wall-s 600} {:step "e2" :wall-s 100} {:step "e3" :wall-s 100}]}' > "$t/view-b/rec.edn"
GATE_LANE_MODE=free lanes view "$t/view-b" - 60 16 "$t/view-b/rec.edn" > "$t/view-b.txt" 2>&1
GATE_LANE_MODE=free GATE_LANES_TITLE=x lanes view "$t/view-b" - 60 16 "$t/view-b/rec.edn" > "$t/view-b2.txt" 2>&1
if grep -q 'simulated wall 0:14 (the pre steps and builds 0:02)' "$t/view-b.txt" && grep -qE '^ +0:02 +0:04 +2 +2 +e2 ' "$t/view-b.txt" \
   && grep -qE '^ +0:12 +0:14 +2 +2 +e3 ' "$t/view-b.txt" && grep -q 'the pre steps and builds 0:12' "$t/view-b2.txt"; then
  ok "the view in the free lane: a light build beside the checks, the check that needs it after it"
else no "the view with a light build: $(cat "$t/view-b.txt" "$t/view-b2.txt")"; fi
# bin/gate: the essential lane is the ordinary gate's (GATE_LANES=free), GATE_MEM_LANE=0 none, --concurrent GTS227 (a)'s
if grep -q 'mem_lane=1; export GATE_LANES=free' "$here/bin/gate" && grep -q '"${GATE_MEM_LANE:-1}" != 0' "$here/bin/gate"; then
  ok "bin/gate: the essential memory lane on by default without --concurrent (GATE_MEM_LANE=0 off)"
else no "bin/gate does not set the essential lane"; fi
# review 1113 finding 3: nor with --concurrent and GATE_LANES=0 (GTS37 (a)'s private lock, no lane): the condition that turns
# the essential lane on tests --concurrent itself, not only the lanes' variable
if grep -q '\[ -z "\$lanes" \] && \[ -z "\$concurrent" \]' <<< "$(grep -B1 'mem_lane=1; export GATE_LANES=free' "$here/bin/gate")"; then
  ok "bin/gate: no essential memory lane under --concurrent with GATE_LANES=0"
else no "bin/gate: the essential lane's condition does not test --concurrent"; fi

# ---- 8. GTS248 (a), GTS249
# 8a. the plan's order across gates: gate A (started first) waits a (order 5, 15 GiB), gate B b (order 1, 15 GiB), 10 GiB
# running, 30 free: room for one, A's; without the gates' ids B's lower order would win
ga=00000000010000001 gb=00000000020000002
for m in shared plain; do
  d=$t/order-$m; mkdir -p "$d/run" "$d/wait"
  pa=; pb=; [ $m = shared ] && pa=$ga- pb=$gb-
  echo "10 $mst 0" > "$d/run/${pa}00000-r.$me"
  echo "15 $mst" > "$d/wait/${pa}00005-a.$me"; echo "15 $mst" > "$d/wait/${pb}00001-b.$me"
  GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=$((30 * 1048576)) "$here/bin/gate-lane" --decide "$d" \
    | sed -E 's/^[0-9]{17}-//; s/^[0-9]*-//; s/\.[0-9]*$//' | tr '\n' ' ' > "$t/order-$m.free"
  rm -f "$d/run/"*
  GATE_MEM_BUDGET_GIB=15 "$here/bin/gate-lane" --decide "$d" 2>"$t/order-$m.err" | sed -E 's/^[0-9]{17}-//; s/^[0-9]*-//; s/\.[0-9]*$//' | tr '\n' ' ' > "$t/order-$m.budget"
done
if [ "$(cat "$t/order-shared.free")" = "a " ] && [ "$(cat "$t/order-plain.free")" = "b " ] \
   && [ "$(cat "$t/order-shared.budget")" = "a " ] && [ "$(cat "$t/order-plain.budget")" = "b " ]; then
  ok "the host's state: the earlier gate's waiter first in both modes (without the gates' ids the plan's order alone)"
else no "the gates' order: free [$(cat "$t/order-shared.free")|$(cat "$t/order-plain.free")], budget [$(cat "$t/order-shared.budget")|$(cat "$t/order-plain.budget")]; want [a |b ] both"; fi

# 8b. two gates at once, 13 GiB free (given), small steps only (big from 16): A's blocker (10 GiB, 1.5 s) runs; then B's
# b1 (order 1, 8 GiB) and A's a2 (order 9, 8 GiB) wait; on the host's state b1 waits for the blocker (A's declaration held,
# not its RSS: a sleep's), then a2 goes first (A earlier), b1 after it; on their own states (the control) b1 starts at
# once beside the blocker, nothing of its own run running
two_gates() {  # two_gates TAG SHARED
  local H=$t/host-$1 sh=$2 tag=$1 p=()
  mkdir -p "$H" "$t/gA-$tag" "$t/gB-$tag"
  gstep() {  # gstep GATE OWN NAME GIB ORDER SECS [HOLD]
    env GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=$((13 * 1048576)) GATE_LANE_POLL=0.1 \
      ${sh:+GATE_LANE_HOST_DIR=$H} GATE_LANE_GATE=$1 GATE_LANE_DIR=$2 GATE_LANE_STEP=$3 GATE_LANE_GIB=$4 GATE_LANE_ORDER=$5 \
      "$here/bin/gate-lane" bash -c "$syn_body" "$3" "" "$t/two-$tag.log" "$6" "${7:-}" 2>>"$t/two-$tag.waits"
  }
  # the blocker holds until b1 and a2 wait on the host's state (both registered), or on their own states until b1 has
  # started beside it and a2 waits in A's
  if [ -n "$sh" ]; then hold="[ \$(ls '$H/wait' | wc -l) -ge 2 ]"
  else hold="grep -q ' start b1 ' '$t/two-$tag.log' && [ \$(ls '$t/gA-$tag/wait' | wc -l) -ge 1 ]"; fi
  gstep $ga "$t/gA-$tag" blocker 10 0 0.3 "$hold" & p+=($!)
  for i in $(seq 1 50); do [ -s "$t/two-$tag.log" ] && break; sleep 0.1; done
  gstep $gb "$t/gB-$tag" b1 8 1 0.6 & p+=($!)
  sleep 0.3
  gstep $ga "$t/gA-$tag" a2 8 9 0.6 & p+=($!)
  wait "${p[@]}"
  sort -n "$t/two-$tag.log" | awk '{print $3 "." $2}' | tr '\n' ' ' > "$t/two-$tag.seq"
}
two_gates host 1
two_gates own ""
seq_host=$(cat "$t/two-host.seq") seq_own=$(cat "$t/two-own.seq")
if [ "$seq_host" = "blocker.start blocker.end a2.start a2.end b1.start b1.end " ]; then
  ok "two gates on the host's state: B's step waits for A's declaration, then A's (earlier) goes first ($seq_host)"
else no "two gates on the host's state: $seq_host; want blocker, a2, b1 one after another"; fi
case "$seq_own" in
  "blocker.start b1.start "*) ok "the control: two gates on their own states overlap over the free memory ($seq_own)" ;;
  *) no "the control: two gates on their own states: $seq_own; want b1 beside the blocker" ;;
esac
# the host's events carry the gate's id (seven columns), each run's own events its own steps alone (six)
H=$t/host-host
if [ "$(awk -F'\t' 'NF == 7 && $2 == "admit"' "$H/events.tsv" | wc -l)" = 3 ] \
   && [ "$(awk -F'\t' '$2 == "admit" && $3 == "b1" {print $7}' "$H/events.tsv")" = $gb ] \
   && [ "$(awk -F'\t' '$2 == "admit" {print $3 ":" NF}' "$t/gA-host/events.tsv" | tr '\n' ' ')" = "blocker:6 a2:6 " ] \
   && [ "$(awk -F'\t' '$2 == "admit" {print $3 ":" NF}' "$t/gB-host/events.tsv" | tr '\n' ' ')" = "b1:6 " ] \
   && [ ! -e "$t/gA-host/run" ] && [ ! -e "$t/gB-host/wait" ]; then
  ok "the host's events with the gates' ids, each run's own events of its own steps, no state in the runs' directories"
else no "the events: $(cat "$H/events.tsv" "$t/gA-host/events.tsv" "$t/gB-host/events.tsv" 2>&1 | tr '\n' '|')"; fi
if grep -q 'gate-lane: b1 (8 GiB) waits for room in the lanes (MemAvailable 13.0 GiB; running: blocker(another gate) )' "$t/two-host.waits"; then
  ok "the waiter names another gate's running step as such"
else no "the waiter's line: $(cat "$t/two-host.waits")"; fi
GATE_LANE_MODE=free GATE_LANE_HOST_DIR=$H GATE_LANE_MEMAVAIL_KIB=$((13 * 1048576)) "$here/bin/gate-lane" --state "$H" > "$t/host-state.txt" 2>&1
# the host's state is not handed to the step (a test of the gate's own that runs the runner keeps out of it)
GATE_LANE_MODE=free GATE_LANE_MARGIN_GIB=0 GATE_LANE_MEMAVAIL_KIB=$((13 * 1048576)) GATE_LANE_HOST_DIR=$H GATE_LANE_GATE=$ga \
  GATE_LANE_DIR=$t/gA-env GATE_LANE_STEP=envs "$here/bin/gate-lane" bash -c 'echo "${GATE_LANE_HOST_DIR:-none} ${GATE_LANE_GATE:-none} ${GATE_LANE_MODE:-}"' > "$t/host-env.txt" 2>&1
if grep -q "^the host's state (GTS248 (a)): $H" "$t/host-state.txt" && ! grep -q '^running\|^waiting' "$t/host-state.txt" \
   && [ "$(cat "$t/host-env.txt")" = "none none free" ]; then
  ok "--state on the host's state: its directory, the ended entries pruned; the step not handed the host's state"
else no "--state: $(cat "$t/host-state.txt" "$t/host-env.txt")"; fi

# 8c. GTS249 (a): the runner's lanes branch (GATE_LANES=1, --concurrent's) on the free rule when bin/gate exports
# GATE_LANE_MODE=free: admitted by the free mode (MemAvailable in its events), ARBACE_HEAVY_HELD=1 inside as before
(
  logs=$t/runner5; mkdir -p "$logs"; : > "$logs/mem.tsv"
  GATE_HEAVY_CMD=env; . "$here/bin/lib/gate-run.bash"
  declare -A ordix=([cc]=2)
  export GATE_LANES=1 GATE_LANE_MODE=free GATE_LANE_POLL=0.1 GATE_LANE_MEMAVAIL_KIB=$((20 * 1048576))
  step_lane=4 step cc "" bash -c 'echo "held=${ARBACE_HEAVY_HELD:-} mode=${GATE_LANE_MODE:-}"'
)
if grep -qx 'held=1 mode=' "$t/runner5/cc.log" && [ "$(awk -F'\t' '$2 == "admit" && $3 == "cc" && NF == 6 {print $6}' "$t/runner5/lanes/events.tsv")" = $((20 * 1048576)) ]; then
  ok "--concurrent's lanes on the free rule (GATE_LANE_MODE=free): admitted by MemAvailable, ARBACE_HEAVY_HELD=1 inside"
else no "the runner's lanes on the free rule: $(cat "$t/runner5/cc.log" "$t/runner5/lanes/events.tsv" 2>&1 | tr '\n' ' ')"; fi

# 8d. bin/gate's switches: GATE_LANE_SHARED off by default and the state beside the store (a store of the tests' own: its
# own, never the main checkout's); GATE_LANE_RULE free for --concurrent, budget for the clean run, refused otherwise
(cd "$here" && GATE_LANE_RULE=other bin/gate --full --concurrent --plan) > "$t/rule-bad.txt" 2>&1; st=$?
if [ $st = 2 ] && grep -q 'GATE_LANE_RULE is free or budget, not other' "$t/rule-bad.txt" \
   && grep -q '"${GATE_LANE_SHARED:-0}" = 1' "$here/bin/gate" && grep -q 'GATE_LANE_HOST_DIR=$(dirname "$store")/gate-lanes' "$here/bin/gate" \
   && grep -q 'lane_rule=${GATE_LANE_RULE:-budget}; else lane_rule=${GATE_LANE_RULE:-free}' "$here/bin/gate"; then
  ok "bin/gate: GATE_LANE_SHARED off by default, the host's state beside the store; GATE_LANE_RULE free for --concurrent, budget for --clean, a third refused"
else no "bin/gate's switches: status $st: $(head -3 "$t/rule-bad.txt")"; fi

echo "lanes-test: $n checks, $bad failed"
[ "$bad" = 0 ]
