#!/bin/bash
# gate_cache_cap (bin/lib/gate-run.bash, after-tag item 4): the cheap cache rules' pace file cache-cap.at, read before the lock,
# was left empty once by a concurrent writer (GG5's fourth run: "now -  : arithmetic syntax error"; the cap skipped once, harmless).
#  1. an empty cache-cap.at: no error on stderr, the status 0, the cap runs (caches_prune called)
#  2. a non-numeric one: likewise
#  3. a fresh stamp: the cap does not run; an old stamp: it runs and writes the time; a missing file: it runs
#  4. the lock held by another process (the writer): an empty stamp skips the cap, silently
# GATE_RUN_LIB: another runner, to see a case fail before its fix (a copy placed in bin/lib, which it sources its guard from).
# caches_prune is a stub that records its call. Seconds, no build. Usage: test/gate/cache-cap-test.bash
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/cache-cap-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
lib=${GATE_RUN_LIB:-$here/bin/lib/gate-run.bash}
# cap NAME STAMP: gate_cache_cap with cache-cap.at holding STAMP (the word "missing": no file); NAME.err, NAME.calls, NAME.rc
cap() {
  local d=$t/$1; mkdir -p "$d"; rm -f "$d/cache-cap.at" "$d/calls"
  [ "$2" = missing ] || printf '%s' "$2" > "$d/cache-cap.at"
  ( root=$here logs=$d status=0 GATE_HEAVY_CMD=env; . "$lib" || exit 9
    caches_prune() { echo "$*" >> "$d/calls"; }
    gate_cache_cap; echo $? > "$d/rc" ) 2> "$d.err" > "$d.out"
}
ran() { [ -s "$t/$1/calls" ]; }
quiet() { [ ! -s "$t/$1.err" ] || ! grep -qi 'syntax error\|operand' "$t/$1.err"; }

cap empty ''
if [ "$(cat "$t/empty/rc" 2>&1)" = 0 ] && quiet empty && ran empty; then ok "1. an empty cache-cap.at: no arithmetic error, the cap runs"
else no "1. an empty cache-cap.at: rc $(cat "$t/empty/rc" 2>&1), stderr: $(head -3 "$t/empty.err")"; fi
cap junk 'abc'
if [ "$(cat "$t/junk/rc" 2>&1)" = 0 ] && quiet junk && ran junk; then ok "2. a non-numeric cache-cap.at: no error, the cap runs"
else no "2. a non-numeric cache-cap.at: rc $(cat "$t/junk/rc" 2>&1), stderr: $(head -3 "$t/junk.err")"; fi
cap fresh "$(date +%s)"
if [ "$(cat "$t/fresh/rc" 2>&1)" = 0 ] && ! ran fresh; then ok "3a. a fresh stamp: the cap does not run"; else no "3a. a fresh stamp: rc $(cat "$t/fresh/rc" 2>&1) calls $(cat "$t/fresh/calls" 2>&1)"; fi
cap old 1000
if ran old && [ "$(cat "$t/old/cache-cap.at")" -gt 1000 ]; then ok "3b. an old stamp: the cap runs and writes the time"; else no "3b. an old stamp: $(cat "$t/old/cache-cap.at" 2>&1)"; fi
cap none missing
if ran none && quiet none; then ok "3c. a missing file: the cap runs"; else no "3c. a missing file: $(head -3 "$t/none.err")"; fi
# 4. a writer holding the lock
mkdir -p "$t/held"; : > "$t/held/cache-cap.at"
( exec 9>> "$t/held/cache-cap.lock"; flock 9; sleep 5 ) & hp=$!
sleep 1
d=$t/held; rm -f "$d/calls"
( root=$here logs=$d status=0 GATE_HEAVY_CMD=env; . "$lib" || exit 9
  caches_prune() { echo "$*" >> "$d/calls"; }
  gate_cache_cap; echo $? > "$d/rc" ) 2> "$d.err" > "$d.out"
kill "$hp" 2>/dev/null; wait "$hp" 2>/dev/null
if [ "$(cat "$d/rc" 2>&1)" = 0 ] && quiet held && ! ran held; then ok "4. a writer holding the lock, an empty stamp: skipped, silently"
else no "4. held: rc $(cat "$d/rc" 2>&1), calls $(cat "$d/calls" 2>&1), stderr: $(head -3 "$d.err")"; fi
echo "cache-cap-test: $((n - bad)) of $n"
[ $bad = 0 ]
