#!/bin/bash
# The host's big lock's slots (bin/heavy-lock, 2026-11-23, doc/GATE-SURVEY.md "As built: the big lock's two slots", "As built:
# N slots"), on a
# scratch lock under $TMPDIR/heavy-lock-test (ARBACE_HEAVY_LOCK), never the host's, with sleep jobs and MemAvailable's
# stand-in HEAVY_LOCK_MEMAVAIL_KIB:
#   1. two jobs run at once, a third waits for one of them; --queue names the slots and the waiter;
#   2. the memory rule: a head whose need does not fit beside the running job waits for it, and a later ticket that would
#      fit does not pass it; a job alone needs no memory;
#   3. FIFO: with no room for a second job, five waiters run in their order of arrival;
#   4. a dead ticket and a dead state file are removed by the next waiter, which is not held up;
#   5. plain `flock LOCK CMD`: it holds slot 1, a ticket runs beside it in slot 2 when it fits, and it waits for a ticket in slot 1;
#   6. the one-slot version's waiters (the file at 903b053e4, test/gate/fixtures/heavy-lock-903b053e4, GGS11 (a)): a ticket runs beside an old holder in slot 2;
#      with an old ticket at the head waiting for slot 1, a later ticket takes slot 2, never slot 1, and the old one gets slot 1;
#      an old ticket after a new holder runs when it ends;
#   7. one slot (LOCK.slots 1, the user, 2026-11-25): a big ticket does not run beside a holder, a small one (at most
#      HEAVY_LOCK_SMALL_GIB) does, in slot 2, and a small one behind a big waiter backfills beside the holder;
#   8. the per-job memory cap (cgroup v2);
#   N slots (2026-11-29, the user: "more lock slots"):
#   9. three slots (LOCK.slots 3): three jobs at once in slots 1, 2, 3, a fourth waits; --queue names the three slots;
#  10. four slots (HEAVY_LOCK_SLOTS 4 over the file's 2): --queue names the free slots, four jobs at once, each holding its
#      own slot's descriptor alone, a fifth waits;
#  11. the memory rule at four slots counts every holder: a head that would fit but for slot 3's holder waits with slot 4
#      free, and a later small ticket backfills into slot 4;
#  12. backfill at three slots past a head that fits only raw, not at its cap (cgroup v2; skipped without);
#  13. FIFO at four slots with room for one job beside two holders: five waiters run in order, one at a time, beside them;
#  14. the two-slot version's waiters (the file at f9374cfdf, test/gate/fixtures/heavy-lock-f9374cfdf): with slots 1 and 2 held, a later ticket passes an old waiter
#      that fits into slot 3; --queue marks the old ticket; the old one runs when slot 1 frees.
# The jobs hold on conditions, not for fixed times (2026-12-14, as lanes-test's since d3140242c): a holder until the test has seen
# what it waits for (hold, go), each step when the one before is seen: a job's start (up), a waiter's first look without a slot
# (looked) or its ticket (ticketed), its message (saidmem), a plain flock blocked (blocked), each 30 s at most. With sleeps of 0.3 s
# between them and holders of 1 to 4 s, a run under strace failed case 5 (the plain flock before the ticket) and case 13 (the
# holders gone before the waiters), the lock right in both.
# HEAVY_LOCK_TEST_HL: another bin/heavy-lock to test (the negative proof: f9374cfdf's fails 9-14).
# Usage: test/gate/heavy-lock-test.bash
# gate-tests: alone (its jobs hold on each other)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$TMPDIR/heavy-lock-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
HL=${HEAVY_LOCK_TEST_HL:-$here/bin/heavy-lock}
export HEAVY_LOCK_POLL=0.1
unset ARBACE_HEAVY_HELD ARBACE_HEAVY_CMD HEAVY_LOCK_WAITS HEAVY_MEM_GIB HEAVY_LOCK_SLOTS HEAVY_LOCK_SMALL_GIB HEAVY_LOCK_BACKFILL
G=1048576

# a job: NAME's start and end (nanoseconds), its slot and the slot files it holds open in $T/N/log; it runs SECONDS, or with
# hold until the test lets it go (go NAME; at most 10 minutes)
cat > "$T/job" <<'EOF'
#!/bin/bash
# the case's lock only ($D/big.lock and its slots): a job run under the gate inherits the host's own big lock's descriptor too
# (GG5's third clean run, 2026-12-16: "slot descriptors 2 2 2 2")
fds=$(ls -l /proc/$$/fd 2>/dev/null | awk -v l="$(dirname "$LOG")/big.lock" '{t = $NF} t == l || (index(t, l ".") == 1 && substr(t, length(l) + 2) ~ /^[0-9]+$/) {n++} END {print n + 0}')
echo "$1 start $(date +%s%N) ${ARBACE_HEAVY_SLOT:-0} ${ARBACE_HEAVY_HELD:-} $fds" >> "$LOG"
case $2 in
  hold) for _ in $(seq 12000); do [ -e "$LOG.go.$1" ] && break; sleep 0.05; done ;;
  *) sleep "$2" ;;
esac
echo "$1 end $(date +%s%N)" >> "$LOG"
EOF
chmod +x "$T/job"
at() { awk -v n="$1" -v w="$2" '$1 == n && $2 == w {print $3}' "$LOG"; }
slot() { awk -v n="$1" '$1 == n && $2 == "start" {print $4}' "$LOG"; }
lockfds() { awk -v n="$1" '$1 == n && $2 == "start" {print $6}' "$LOG"; }
before() { local a b; a=$(at "$1" "$2"); b=$(at "$3" "$4"); [ -n "$a" ] && [ -n "$b" ] && [ "$a" -le "$b" ]; }
case_dir() { D=$T/$1; mkdir -p "$D"; export LOG=$D/log ARBACE_HEAVY_LOCK=$D/big.lock; : > "$LOG"; }
run() {  # run NAME SECONDS|hold NEED [heavy-lock]: in the background, its messages in $D/stderr.NAME
  local hl=${4:-$HL}
  HEAVY_MEM_GIB=$3 "$hl" "$T/job" "$1" "$2" 2>> "$D/stderr.$1" &
  echo $! > "$D/pid.$1"
}
plain() { flock "$D/big.lock" "$T/job" "$1" "$2" & echo $! > "$D/pid.$1"; }  # plain NAME SECONDS|hold: a plain flock
again() { : > "$LOG"; rm -f "$LOG".go.* "$D"/stderr.* "$D"/pid.*; }            # the case's directory for another run of jobs
go() { local n; for n in "$@"; do : > "$LOG.go.$n"; done; }
await() { local _; for _ in $(seq 300); do "$@" && return 0; sleep 0.1; done; echo "note: not seen in 30 s: $*"; return 1; }
has_start() { grep -q "^$1 start " "$LOG"; }
has_end() { grep -q "^$1 end " "$LOG"; }
has_look() { grep -qs 'waiting in turn' "$D/stderr.$1"; }        # said after its first look, which gave it no slot
has_mem() { grep -qs 'waiting for memory' "$D/stderr.$1"; }
has_ticket() { ls "$D/big.lock.queue" 2>/dev/null | grep -q -- "-$(cat "$D/pid.$1")\$"; }
has_block() { awk -v p="$(cat "$D/pid.$1")" '$2 == "->" && $3 == "FLOCK" && $6 == p {f = 1} END {exit !f}' /proc/locks; }
up() { local n; for n in "$@"; do await has_start "$n"; done; }
ended() { await has_end "$1"; }
looked() { await has_look "$1"; sleep 0.3; }                      # (and a few looks more)
saidmem() { await has_mem "$1"; }
ticketed() { await has_ticket "$1"; }
blocked() { await has_block "$1"; }

# 1. two at once, the third waits
case_dir two; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G))
run A hold 1; up A; run B hold 1; up B; run C 0.2 1; looked C
qs=$("$HL" --queue)
go A; up C; go B; wait
before B start A end && ok "1: B started while A ran" || bad "1: B did not run beside A"
{ before A end C start || before B end C start; } && ! before C start A end && ok "1: C waited for a slot (A's)" || bad "1: C did not wait: $(cat "$LOG")"
[ "$(slot A) $(slot B) $(slot C)" = "1 2 1" ] && ok "1: slots A 1, B 2, C 1" || bad "1: slots $(slot A) $(slot B) $(slot C)"
[ "$(awk '$2 == "start" {print $5}' "$LOG" | sort -u)" = 1 ] && ok "1: ARBACE_HEAVY_HELD=1 inside" || bad "1: ARBACE_HEAVY_HELD"
grep -q 'slot 1' <<< "$qs" && grep -q 'slot 2' <<< "$qs" && grep -q 'waiting' <<< "$qs" && ok "1: --queue names slot 1, slot 2 and the waiter" || bad "1: --queue: $qs"
ls -A "$D/big.lock.queue" | grep -v '^\.err$' | grep -q . && bad "1: tickets left: $(ls -A "$D/big.lock.queue")" || ok "1: no ticket or state file left"

# 2. the memory rule; a later ticket that fits backfills beside the holder ahead of a head that does not fit
case_dir mem; export HEAVY_LOCK_MEMAVAIL_KIB=$((10 * G))
run A hold 1; up A; run B 0.2 20; saidmem B && ok "2: the head says it waits for memory" || bad "2: no memory message"
run C 0.2 1; up C; ended C; go A; wait
before A end B start && ok "2: B (20 GiB, 10 available) waited for A" || bad "2: B ran beside A: $(cat "$LOG")"
before C start B start && before C start A end && ok "2: C (1 GiB, fits beside A) backfilled ahead of B, beside A" || bad "2: C did not backfill: $(cat "$LOG")"
[ "$(slot B)" = 1 ] && ok "2: B ran alone in slot 1" || bad "2: B's slot $(slot B)"

# 2b. the head's need at its cap (cgroup v2's memory controller; skipped without): a head whose raw need fits but whose
#     125% does not (6 GiB, 7.5 against 10 - 2 - A's 1.25) does not cancel the backfill (2026-11-29: it did, the queue idle)
if grep -qw memory /sys/fs/cgroup/cgroup.subtree_control 2>/dev/null; then
  case_dir mem-cap; export HEAVY_LOCK_MEMAVAIL_KIB=$((10 * G))
  run A hold 1; up A; run B 0.2 6; looked B; run C 0.2 1; up C; go A; wait
  before A end B start && ok "2b: B (6 GiB, 7.5 at its cap) waited for A" || bad "2b: B ran beside A: $(cat "$LOG")"
  before C start A end && ok "2b: C backfilled beside A past a head that fits only raw" || bad "2b: C did not backfill: $(cat "$LOG")"
else
  echo "skip 2b: no cgroup v2 memory controller at /sys/fs/cgroup"
fi

# 3. FIFO with room for one job only
case_dir fifo; export HEAVY_LOCK_MEMAVAIL_KIB=0
run W1 hold 1; up W1; for n in W2 W3 W4 W5; do run $n 0.2 1; ticketed $n; done
go W1; wait
order=$(awk '$2 == "start" {print $1}' "$LOG" | tr '\n' ' ')
[ "$order" = "W1 W2 W3 W4 W5 " ] && ok "3: FIFO: $order" || bad "3: order $order"

# 4. a dead ticket and a dead state file
case_dir dead; export HEAVY_LOCK_MEMAVAIL_KIB=0
mkdir -p "$D/big.lock.queue"; echo 12345 > "$D/big.lock.queue/1-999999"; echo "12345 1 0" > "$D/big.lock.queue/.s-1-999998"
run A 0.2 1; ended A; has_look A; l=$?; wait
[ -n "$(at A end)" ] && [ "$l" = 1 ] && ok "4: the waiter was not held up by a dead ticket (a slot at its first look)" || bad "4: A: $(cat "$LOG" "$D/stderr.A")"
[ ! -e "$D/big.lock.queue/1-999999" ] && [ ! -e "$D/big.lock.queue/.s-1-999998" ] && ok "4: the dead ticket and state file removed" || bad "4: left: $(ls -A "$D/big.lock.queue")"

# 5. plain flock
case_dir plain; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G))
plain P hold; up P; run A 0.2 1; ended A; go P; wait
before A end P end && [ "$(slot A)" = 2 ] && ok "5: a ticket ran beside plain flock, in slot 2" || bad "5: $(cat "$LOG")"
again; export HEAVY_LOCK_MEMAVAIL_KIB=$((3 * G))
plain P hold; up P; run A 0.2 2; looked A; go P; wait
before P end A start && ok "5: a ticket that does not fit waited for plain flock" || bad "5: $(cat "$LOG")"
again; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G))
run A hold 1; up A; plain P 0.2; blocked P; go A; wait
before A end P start && ok "5: plain flock waited for slot 1's ticket" || bad "5: $(cat "$LOG")"

# 6. the one-slot version's waiters
OLD=$T/old/bin/heavy-lock; mkdir -p "$T/old/bin"
# GGS11 (a) (doc/GREAT-GREAT-SURVEY.md §3.1 H6): the old versions vendored as fixtures, so a clone with no history runs 6 and 14
if cp "$here/test/gate/fixtures/heavy-lock-903b053e4" "$OLD" 2>"$T/git.err"; then
  chmod +x "$OLD"
  case_dir old-holder; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G))
  run O hold 1 "$OLD"; up O; run N 0.2 1; up N
  qs=$("$HL" --queue); ended N; go O; wait
  before N end O end && [ "$(slot N)" = 2 ] && ok "6a: a ticket ran beside an old holder, in slot 2" || bad "6a: $(cat "$LOG")"
  grep -q 'slot 1 (one-slot version)' <<< "$qs" && ok "6a: --queue sees the old holder in slot 1" || bad "6a: --queue: $qs"
  case_dir old-head; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G))
  plain P hold; up P; run O 0.2 1 "$OLD"; ticketed O; run N 0.2 1; ended N; go P; wait
  before N end P end && [ "$(slot N)" = 2 ] && ok "6b: behind an old head waiting for slot 1, a ticket took slot 2" || bad "6b: $(cat "$LOG")"
  before P end O start && ok "6b: the old head got slot 1 after plain flock" || bad "6b: $(cat "$LOG")"
  case_dir old-head-mem; export HEAVY_LOCK_MEMAVAIL_KIB=0
  plain P hold; up P; run O 0.2 1 "$OLD"; ticketed O; run N 0.2 1; looked N; go P; wait
  before O start N start && ok "6c: with no room, a ticket after an old one did not take slot 1 before it" || bad "6c: $(cat "$LOG")"
  case_dir old-after; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G))
  run N1 hold 1; up N1; run O 0.2 1 "$OLD"; ticketed O; run N2 0.2 1; up N2; go N1; wait
  before N1 end O start && ok "6d: an old ticket after a new holder ran when it ended" || bad "6d: $(cat "$LOG")"
  [ "$(slot N2)" = 2 ] && before N2 start N1 end && ok "6d: a later ticket ran in slot 2 meanwhile" || bad "6d: $(cat "$LOG")"
else
  bad "6: no fixture test/gate/fixtures/heavy-lock-903b053e4 (the one-slot version, bin/heavy-lock at 903b053e4)"
fi

# 7. one slot, and the small slot beside it
case_dir one-slot; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G)); echo 1 > "$D/big.lock.slots"
run A hold 20; up A; run B 0.2 20; looked B; run S 0.2 4; up S; go A; wait
before A end B start && ok "7: a big ticket (20 GiB) waited for the holder with room for it" || bad "7: B ran beside A: $(cat "$LOG")"
before S start A end && [ "$(slot S)" = 2 ] && ok "7: a small ticket (4 GiB) ran beside the holder in slot 2, past the big waiter" || bad "7: S: $(cat "$LOG")"
case_dir one-slot-env; echo 2 > "$D/big.lock.slots"
HEAVY_LOCK_SLOTS=1 run A hold 20; up A; HEAVY_LOCK_SLOTS=1 HEAVY_LOCK_SMALL_GIB=2 run S 0.2 4; looked S; go A; wait
before A end S start && ok "7: HEAVY_LOCK_SLOTS=1 over the file, and HEAVY_LOCK_SMALL_GIB=2 keeps a 4 GiB ticket out of slot 2" || bad "7: env: $(cat "$LOG")"
case_dir small-file; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G)); echo 1 > "$D/big.lock.slots"; echo 16 > "$D/big.lock.small_gib"
run A hold 20; up A; run S 0.2 12; up S; go A; wait
before S start A end && [ "$(slot S)" = 2 ] && ok "7: LOCK.small_gib 16 lets a 12 GiB ticket run in slot 2" || bad "7: small_gib file: $(cat "$LOG")"
unset HEAVY_LOCK_MEMAVAIL_KIB

# 8. the per-job memory cap (cgroup v2's memory controller delegated at /sys/fs/cgroup; skipped without): a job past 125% of its
#    declaration is killed alone, with the lock's message, while a job beside it in the other slot finishes
if grep -qw memory /sys/fs/cgroup/cgroup.subtree_control 2>/dev/null; then
  # the host's own jobs' groups (a heavy job running under the host's lock, or one that starts during the case) are not the
  # test's: only a group of these two jobs' tickets (TIME-PID) counts as left (2026-11-29: a live cppi build's failed the case)
  case_dir cgroup; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G)); echo 2 > "$D/big.lock.slots"
  run A hold 1; up A
  # the job that passes its cap: dd's 2 GiB buffer, which its read from /dev/zero fills (resident, not only mapped; no host interpreter
  # since queue 762, python3 before)
  HEAVY_MEM_GIB=1 "$HL" dd if=/dev/zero of=/dev/null bs=2G count=1 2>> "$D/stderr" & X=$!
  wait $X; xs=$?; go A; wait
  [ "$xs" != 0 ] && grep -q 'passed its memory cap' "$D/stderr" && ok "8: a job past its cap (2 GiB against 1.25) was killed, with the message" || bad "8: cap: status $xs, $(cat "$D/stderr")"
  [ -n "$(at A end)" ] && ok "8: the job beside it finished" || bad "8: A: $(cat "$LOG")"
  left=$(ls /sys/fs/cgroup/arbace-lock 2>/dev/null | grep -E -- "-($X|$(cat "$D/pid.A"))\$")
  [ -n "$left" ] && bad "8: a job group left: $left" || ok "8: no job group left"
  unset HEAVY_LOCK_MEMAVAIL_KIB
else
  echo "skip 8: no cgroup v2 memory controller at /sys/fs/cgroup"
fi

# N slots (2026-11-29). The cap the memory rule reads each job at: 125% with cgroup v2's memory controller, else 100%; the
# figures below hold at both
cg=; grep -qw memory /sys/fs/cgroup/cgroup.subtree_control 2>/dev/null && cg=1

# 9. three slots by the file
case_dir three; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G)); echo 3 > "$D/big.lock.slots"
run A hold 1; up A; run B hold 1; up B; run C hold 1; up C; run E 0.2 1; looked E
qs=$("$HL" --queue); go A; up E; go B C; wait
before C start A end && before C start B end && ok "9: three jobs at once (C started while A and B ran)" || bad "9: C did not run beside A and B: $(cat "$LOG")"
[ "$(slot A) $(slot B) $(slot C)" = "1 2 3" ] && ok "9: slots A 1, B 2, C 3" || bad "9: slots $(slot A) $(slot B) $(slot C)"
before A end E start && ! before E start A end && ok "9: a fourth (E) waited for a slot" || bad "9: E did not wait: $(cat "$LOG")"
grep -q 'slot 1 (needs' <<< "$qs" && grep -q 'slot 2 (needs' <<< "$qs" && grep -q 'slot 3 (needs' <<< "$qs" && grep -q 'waiting' <<< "$qs" \
  && ok "9: --queue names slots 1, 2, 3 and the waiter" || bad "9: --queue: $qs"

# 10. four slots by HEAVY_LOCK_SLOTS over the file's 2; --queue names the free slots; each job holds its slot's descriptor alone
case_dir four; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G)) HEAVY_LOCK_SLOTS=4; echo 2 > "$D/big.lock.slots"
run A hold 1; up A; q0=$("$HL" --queue); run B hold 1; up B; run C hold 1; up C; run F hold 1; up F; run E 0.2 1; looked E
qs=$("$HL" --queue); go A; up E; go B C F; wait
grep -q 'slot 1 (needs' <<< "$q0" && grep -q 'slot 2: free' <<< "$q0" && grep -q 'slot 3: free' <<< "$q0" && grep -q 'slot 4: free' <<< "$q0" \
  && ok "10: --queue names slot 1's holder and the free slots 2, 3, 4" || bad "10: --queue with one holder: $q0"
before F start A end && ok "10: four jobs at once (F started while A ran)" || bad "10: F did not run beside A: $(cat "$LOG")"
[ "$(slot A) $(slot B) $(slot C) $(slot F)" = "1 2 3 4" ] && ok "10: slots A 1, B 2, C 3, F 4" || bad "10: slots $(slot A) $(slot B) $(slot C) $(slot F)"
[ "$(lockfds A) $(lockfds B) $(lockfds C) $(lockfds F)" = "1 1 1 1" ] && ok "10: each job holds its own slot's descriptor alone" || bad "10: slot descriptors $(lockfds A) $(lockfds B) $(lockfds C) $(lockfds F)"
before A end E start && ok "10: a fifth (E) waited for a slot" || bad "10: E did not wait: $(cat "$LOG")"
for k in 1 2 3 4; do grep -q "slot $k (needs" <<< "$qs" || k=; [ -n "$k" ] || break; done
[ -n "$k" ] && grep -q waiting <<< "$qs" && ok "10: --queue names slots 1 to 4 and the waiter" || bad "10: --queue: $qs"
unset HEAVY_LOCK_SLOTS

# 11. the memory rule at four slots counts every holder: A, B, C (4 GiB each) hold slots 1-3 with 20 available; D (6.2 GiB)
#     fits beside A and B (18 - 8 at 100%, 18 - 10 at 125%) but not beside all three (18 - 12, 18 - 15), so it waits with
#     slot 4 free; E (1 GiB) backfills into slot 4
case_dir mem4; export HEAVY_LOCK_MEMAVAIL_KIB=$((20 * G)); echo 4 > "$D/big.lock.slots"
run A hold 4; up A; run B hold 4; up B; run C hold 4; up C; run D 0.2 6.2; saidmem D; run E 0.2 1; up E; go A; up D; go B C; wait
[ "$(slot A) $(slot B) $(slot C)" = "1 2 3" ] && ok "11: A, B, C in slots 1, 2, 3" || bad "11: slots $(slot A) $(slot B) $(slot C)"
before A end D start && before D start B end && has_mem D && ok "11: D waited for memory with slot 4 free (slot 3's holder counted), and ran beside B and C when A ended" || bad "11: D: $(cat "$LOG" "$D/stderr.D")"
before E start A end && [ "$(slot E)" = 4 ] && ok "11: E backfilled into slot 4 past D, beside A, B, C" || bad "11: E: $(cat "$LOG")"

# 12. backfill at three slots past a head that fits only raw (cgroup v2): A, B (1 GiB) hold slots 1, 2 with 10 available;
#     C (5 GiB, 6.25 at its cap, against 10 - 2 - 2.5) waits; D (1 GiB) backfills into slot 3
if [ -n "$cg" ]; then
  case_dir mem3-cap; export HEAVY_LOCK_MEMAVAIL_KIB=$((10 * G)); echo 3 > "$D/big.lock.slots"
  run A hold 1; up A; run B hold 1; up B; run C 0.2 5; looked C; run D 0.2 1; up D; go A; up C; go B; wait
  before A end C start && ok "12: C (5 GiB, 6.25 at its cap) waited" || bad "12: C ran beside A and B: $(cat "$LOG")"
  before D start A end && [ "$(slot D)" = 3 ] && ok "12: D backfilled into slot 3 past a head that fits only raw" || bad "12: D: $(cat "$LOG")"
else
  echo "skip 12: no cgroup v2 memory controller at /sys/fs/cgroup"
fi

# 13. FIFO at four slots with room for one job beside two holders: A, B (1 GiB) hold slots 1, 2 with 7.5 available; one
#     2 GiB job fits beside them (3.5 at 100%, 3 at 125%), two do not; W1-W5 run in order, one at a time, beside them
case_dir fifo4; export HEAVY_LOCK_MEMAVAIL_KIB=$((15 * G / 2)); echo 4 > "$D/big.lock.slots"
run A hold 1; up A; run B hold 1; up B; run W1 hold 2; up W1
for n in W2 W3 W4 W5; do run $n 0.2 2; ticketed $n; done
go W1; ended W5; go A B; wait
order=$(awk '$2 == "start" && $1 ~ /^W/ {print $1}' "$LOG" | tr '\n' ' ')
[ "$order" = "W1 W2 W3 W4 W5 " ] && ok "13: FIFO: $order" || bad "13: order $order"
# one at a time (the room), each beside A and B in slot 3 or 4 (slot 3 while its last holder's waiter exits)
seq_ok=1; for i in 1 2 3 4; do before W$i end W$((i + 1)) start || seq_ok=; done
[ -n "$seq_ok" ] && ok "13: one at a time (room for one)" || bad "13: two ran at once: $(cat "$LOG")"
[ -z "$(for n in W1 W2 W3 W4 W5; do case $(slot $n) in 3|4) ;; *) echo x ;; esac; done)" ] && before W5 end A end && before W5 end B end \
  && ok "13: each beside A and B (slot 3 or 4)" || bad "13: slots $(slot W1) $(slot W2) $(slot W3) $(slot W4) $(slot W5): $(cat "$LOG")"

# 14. the two-slot version's waiters
OLD2=$T/old2/bin/heavy-lock; mkdir -p "$T/old2/bin"
if cp "$here/test/gate/fixtures/heavy-lock-f9374cfdf" "$OLD2" 2>"$T/git.err"; then
  chmod +x "$OLD2"
  case_dir old2; export HEAVY_LOCK_MEMAVAIL_KIB=$((100 * G)); echo 3 > "$D/big.lock.slots"
  run A hold 1; up A; run B hold 1; up B; run O 0.2 1 "$OLD2"; looked O; run N 0.2 1; up N
  qs=$("$HL" --queue); go A; up O; go B; wait
  before N start A end && [ "$(slot N)" = 3 ] && ok "14: with slots 1 and 2 held, a ticket passed a two-slot waiter into slot 3" || bad "14: N: $(cat "$LOG")"
  before A end O start && [ "$(slot O)" = 1 ] && ok "14: the two-slot waiter ran in slot 1 when it freed" || bad "14: O: $(cat "$LOG")"
  grep -q 'two-slot version' <<< "$qs" && ok "14: --queue marks the two-slot ticket" || bad "14: --queue: $qs"
else
  bad "14: no fixture test/gate/fixtures/heavy-lock-f9374cfdf (the two-slot version, bin/heavy-lock at f9374cfdf)"
fi
unset HEAVY_LOCK_MEMAVAIL_KIB

[ "$fail" = 0 ] && echo "heavy-lock-test: passed" || echo "heavy-lock-test: FAILED"
exit "$fail"
