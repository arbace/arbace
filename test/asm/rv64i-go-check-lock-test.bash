#!/usr/bin/env bash
# The lock of bin/rv64i go-check (bin/lib/rv64i/go-check.bash, .tmp/rv64i/go.lock; queue 723, its review's L1, queue 751), with
# nothing real built or run: the check runs in a scratch root (a copy of bin/lib/rv64i/{env,go-check}.bash, tmpdir.bash, not-judged.bash and
# root-guard.bash, one program test/asm/rv64i-go/stub) with a stand-in go (ARBACE_GOROOT: its `go build -o OUT` copies a stand-in
# program to OUT) and a stand-in rv64i (RV64I_EXE: `run [--stats] EXE ARG...` runs EXE), so each side's run is the stand-in
# program, which prints the stub's want.txt.
#   1. the orphan: the program leaves a child that sleeps past the check's end (STUB_HOLD s); once the check has exited, the lock
#      must be free (flock -n), and a second check must finish within 15 s. The old code (the fd held by `exec {fd}>`, inherited
#      by every child) fails both: the orphan keeps the lock.
#   2. one at a time: two checks started together, each program sleeping 2 s; their runs must not overlap.
#   rv64i-go-check-lock-test.bash [GO_CHECK]   GO_CHECK: the go-check.bash to test (default this checkout's); prints UTC times
# Scratch under the checkout's .tmp/rv64i-lock-test; every stand-in sleeper is killed at the end.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src=${1:-$root/bin/lib/rv64i/go-check.bash}
w=$root/.tmp/rv64i-lock-test
rm -rf "$w"; mkdir -p "$w"
fr=$w/root pids=$w/pids
: > "$pids"
cleanup() { local p; [ -f "$pids" ] || return 0; while read -r p; do kill "$p" 2>/dev/null; done < "$pids"; }
trap cleanup EXIT
ts() { date -u +%H:%M:%S.%N | cut -c1-12; }
bad=0

mkdir -p "$fr/bin/lib/rv64i" "$fr/test/asm/rv64i-go/stub" "$w/goroot/bin"
cp "$root/bin/lib/tmpdir.bash" "$root/bin/lib/root-guard.bash" "$root/bin/lib/not-judged.bash" "$fr/bin/lib/"; mkdir -p "$fr/test/gate"; cp "$root/test/gate/not-judged.txt" "$fr/test/gate/"
cp "$root/bin/lib/rv64i/env.bash" "$fr/bin/lib/rv64i/"; cp "$src" "$fr/bin/lib/rv64i/go-check.bash"; chmod +x "$fr/bin/lib/rv64i/go-check.bash"
echo stub > "$fr/VERSION"   # root-guard's mark of a checkout
printf 'package main\n\nfunc main() { println("stub") }\n' > "$fr/test/asm/rv64i-go/stub/main.go"
printf 'stub\n' > "$fr/test/asm/rv64i-go/stub/want.txt"
# the stand-in program: logs its start and end, sleeps STUB_SLEEP s, leaves an orphan sleeping STUB_HOLD s (its stdio closed,
# every other fd it was given kept), prints want.txt
cat > "$w/prog" <<'EOF'
#!/usr/bin/env bash
echo "start $(date -u +%s.%N) $$" >> "$STUB_LOG"
if [ -n "${STUB_HOLD:-}" ]; then sleep "$STUB_HOLD" < /dev/null > /dev/null 2>&1 & echo $! >> "$STUB_PIDS"; fi
sleep "${STUB_SLEEP:-0}"
echo "end $(date -u +%s.%N) $$" >> "$STUB_LOG"
cat "$STUB_WANT"
EOF
cat > "$w/goroot/bin/go" <<'EOF'
#!/usr/bin/env bash
o=; while [ $# -gt 0 ]; do [ "$1" = -o ] && { o=$2; shift; }; shift; done
[ -n "$o" ] && cp "$STUB_PROG" "$o" && chmod +x "$o"
EOF
cat > "$w/rv64i" <<'EOF'
#!/usr/bin/env bash
[ "$1" = run ] && shift; [ "${1:-}" = --stats ] && shift
exec "$@"
EOF
chmod +x "$w/prog" "$w/goroot/bin/go" "$w/rv64i"
export ARBACE_GOROOT=$w/goroot RV64I_EXE=$w/rv64i STUB_PROG=$w/prog STUB_WANT=$fr/test/asm/rv64i-go/stub/want.txt STUB_PIDS=$pids
export TMPDIR=$fr/.tmp/tmp
unset RV64I_GO_LOCKED
lock=$fr/.tmp/rv64i/go.lock
gc() { "$fr/bin/lib/rv64i/go-check.bash" stub; }
echo "rv64i go-check lock test: $src"

# 1. the orphan
echo "$(ts) check 1 starts (its program leaves a child sleeping 20 s)"
STUB_LOG=$w/log1 STUB_HOLD=20 gc > "$w/run1.out" 2>&1; rc=$?
echo "$(ts) check 1 exits, status $rc: $(tail -1 "$w/run1.out")"
[ $rc = 0 ] || { echo "FAIL: check 1: status $rc"; cat "$w/run1.out"; bad=1; }
o=$(tail -1 "$pids")
if [ -n "$o" ] && kill -0 "$o" 2>/dev/null; then echo "$(ts) the orphan $o is alive"
else echo "FAIL: no orphan alive (the stand-in did not run)"; bad=1; fi
if flock -n "$lock" true; then echo "$(ts) the lock is free"
else echo "$(ts) FAIL: the lock is held after the check's end (by the orphan $o)"; bad=1; fi
echo "$(ts) check 2 starts (15 s at most)"
STUB_LOG=$w/log2 timeout 15 "$fr/bin/lib/rv64i/go-check.bash" stub > "$w/run2.out" 2>&1; rc=$?
if [ $rc = 0 ]; then echo "$(ts) check 2 exits, status 0"
else echo "$(ts) FAIL: check 2: status $rc$([ $rc = 124 ] && echo ', timed out waiting for the lock')"; bad=1; fi
cleanup; : > "$pids"

# 2. one at a time
echo "$(ts) checks 3 and 4 start together (each program sleeps 2 s)"
STUB_LOG=$w/log34 STUB_SLEEP=2 gc > "$w/run3.out" 2>&1 & a=$!
STUB_LOG=$w/log34 STUB_SLEEP=2 gc > "$w/run4.out" 2>&1 & b=$!
wait $a; ra=$?; wait $b; rb=$?
echo "$(ts) checks 3 and 4 exit, status $ra and $rb"
[ $ra = 0 ] && [ $rb = 0 ] || { echo "FAIL: checks 3 and 4: status $ra and $rb"; bad=1; }
# the runs' intervals, in order of start: each must start after the one before it ended. Two checks, each running the program on rv64i
# and, on an amd64 host, natively too (go-check.bash's sides): 4 runs there, 2 elsewhere
case $(uname -m) in x86_64|amd64) runs=4 ;; *) runs=2 ;; esac
if awk -v runs=$runs '$1 == "start" { s[$3] = $2 } $1 == "end" { e[$3] = $2 }
        END { n = 0; for (p in s) n++; if (n != runs) { print "runs: " n; exit 1 }
              for (p in s) for (q in s) if (p != q && s[p] < s[q] && s[q] < e[p]) { print "overlap"; exit 1 } }' "$w/log34"; then
  echo "one at a time: of $runs runs none started before the one before it ended"
else echo "FAIL: one at a time: the runs overlap or did not both run ($w/log34)"; bad=1; fi

[ $bad = 0 ] || { echo "FAIL: rv64i go-check lock test"; exit 1; }
cleanup; rm -rf "$w"
echo "rv64i go-check lock test: ok"
