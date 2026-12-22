#!/bin/bash
# bin/gate-tests' look for another holder of the host's big lock (the user's ruling of 2026-12-17, the review's decision 4):
# HEAVY_LOCK_TEST_CGROUP=0 for the tests (heavy-lock-test's real cgroup cases skipped) only when another holder is active,
# read-only from the lock's tickets. On a scratch lock (ARBACE_HEAVY_LOCK, never the host's) with fabricated tickets and a
# directory of one probe test (bin/gate-tests DIR) that writes what it was given:
#  1. no other holder: a waiter, a dead holder, a holder whose PID lives at another start time (a reused PID) and this test's
#     own ticket (an ancestor of gate-tests, as the gate's step under heavy-lock is): the variable not set, no word
#  2. a living holder of slot 1 added: HEAVY_LOCK_TEST_CGROUP=0, gate-tests names it
#  3. a caller's HEAVY_LOCK_TEST_CGROUP stands
#  4. read-only: the queue's files and times as they were; a lock with no queue is not made one
# Seconds, no build. Usage: test/gate/heavy-holders-test.bash
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/heavy-holders-test.XXXXXX") || exit 2
pids=()
cleanup() { [ ${#pids[@]} -eq 0 ] || kill "${pids[@]}" 2>/dev/null; [ -n "${KEEP:-}" ] || rm -r "$t"; }
trap cleanup EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
unset HEAVY_LOCK_TEST_CGROUP ARBACE_HEAVY_HELD

starttime() { local s; s=$(cat "/proc/$1/stat") || return 1; s=${s##*) }; set -- $s; echo "${20}"; }
L=$t/big.lock q=$t/big.lock.queue
mkdir -p "$q"
ticket() {  # ticket PID STATE [STARTTIME]: a ticket as bin/heavy-lock writes it (TIME-PID, its state .s-TIME-PID, its mark)
  local st=${3:-$(starttime "$1")} me
  me=$(date +%s%N)-$1
  echo "$st" > "$q/$me"; echo "$st $2 1048576" > "$q/.s-$me"; echo "$st 2" > "$q/.v-$me"
}
sleep 60 & w=$!; pids+=($w)
sleep 60 & r=$!; pids+=($r)
true & d=$!; wait "$d"
ticket "$w" wait
ticket "$d" 2 12345
ticket "$r" 2 1
ticket $$ 1

mkdir -p "$t/dir"
printf '#!/bin/bash\necho "cgroup=${HEAVY_LOCK_TEST_CGROUP-unset}" > "$PROBE_OUT"\n' > "$t/dir/probe-test.bash"
chmod +x "$t/dir/probe-test.bash"
probe() {  # probe NAME [VAR=VALUE...]: bin/gate-tests on the probe's directory, the scratch lock; prints what the probe saw
  local nm=$1; shift
  env "$@" ARBACE_HEAVY_LOCK="$L" PROBE_OUT="$t/$nm.seen" "$here/bin/gate-tests" --no-exe "$t/dir" > "$t/$nm.out" 2>&1
  cat "$t/$nm.seen" 2>/dev/null || echo none
}
ls -la --time-style=full-iso "$q" > "$t/before.ls"

# 1.
[ "$(probe one)" = cgroup=unset ] && ! grep -q 'another holder' "$t/one.out" \
  && ok "no other holder (a waiter, a dead one, a reused PID, this run's own ancestor): the variable not set" \
  || no "1: $(cat "$t/one.seen" "$t/one.out" 2>&1)"
# 2.
sleep 60 & h=$!; pids+=($h)
ticket "$h" 1
[ "$(probe two)" = cgroup=0 ] && grep -q "another holder of $L is active (.*-$h slot 1" "$t/two.out" \
  && ok "a living holder of slot 1: HEAVY_LOCK_TEST_CGROUP=0, named" || no "2: $(cat "$t/two.seen" "$t/two.out" 2>&1)"
# 3.
[ "$(probe three HEAVY_LOCK_TEST_CGROUP=1)" = cgroup=1 ] && ! grep -q 'another holder' "$t/three.out" \
  && ok "a caller's HEAVY_LOCK_TEST_CGROUP=1 stands" || no "3: $(cat "$t/three.seen" "$t/three.out" 2>&1)"
# 4.
ls -la --time-style=full-iso "$q" > "$t/after.ls"
grep -v -- "-$h\$" "$t/after.ls" | grep -v '^total' > "$t/after2.ls"; grep -v '^total' "$t/before.ls" > "$t/before2.ls"
# (the queue directory's own line changed with the added ticket: compared without the directory's lines)
diff <(grep -v ' \.\.\?$' "$t/before2.ls") <(grep -v ' \.\.\?$' "$t/after2.ls") > "$t/ls.diff" \
  && ok "read-only: the queue's files and times as they were" || no "4: the queue changed: $(cat "$t/ls.diff")"
L=$t/none.lock
[ "$(probe four)" = cgroup=unset ] && [ ! -e "$t/none.lock.queue" ] && [ ! -e "$t/none.lock" ] \
  && ok "a lock with no queue: nothing made, the variable not set" || no "4: no queue: $(ls "$t")"

echo "heavy-holders-test: $n checks, $bad failed"
[ "$bad" = 0 ]
