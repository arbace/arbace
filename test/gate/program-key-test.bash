#!/bin/bash
# Queue 649 (648's Low): bin/arbace-go --build-program writes programs/NAME/key through a temporary name (program_write_key, the
# block between "# --- program-key-write begin" and "end"), so an interrupted build leaves no key. Its key-writing alone, on stub
# builds as --build-program orders them (the key removed at the build's start, written last), no real build:
#  1. a stub build killed while it builds: no key (the old one removed at its start), no temporary
#  2. a stub build that finishes: the key, its exact text (the key and a newline), no temporary
#  3. the write's rename failing (mv shadowed): status 1, no key, no temporary; control: the old way (echo KEY > DIR/key)
#     under a write cut short leaves a key file that is not the key
# Seconds, no build, no gate run. Usage: test/gate/program-key-test.bash
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/program-key-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
bad=0 n=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
blk=$(sed -n '/^# --- program-key-write begin/,/^# --- program-key-write end/p' "$here/bin/arbace-go")
[ -n "$blk" ] || { no "bin/arbace-go has no program-key-write block"; exit 1; }
eval "$blk"
type program_write_key > /dev/null 2>&1 || { no "the block defines no program_write_key"; exit 1; }
# the build's own lines: the start's removal and the end's write are the block's function (not the old echo)
grep -q 'rm -rf "$w/key" "$w"/key.tmp.\* ' "$here/bin/arbace-go" && grep -q '^  program_write_key "$key" "$w" ||' "$here/bin/arbace-go" \
  && ! grep -q 'echo "$key" > "$w/key"' "$here/bin/arbace-go" \
  && ok "--build-program removes the key and its temporaries at its start and writes it by program_write_key" \
  || no "--build-program's key lines are not program_write_key's"
key=$(printf 'k%.0s' {1..64} | tr k a)
# stub DIR SECS: a build as --build-program orders it: the key removed, the build (SECS), the key written
stub() { rm -rf "$1/key" "$1"/key.tmp.*; sleep "$2"; program_write_key "$key" "$1"; }
tmps() { ls "$1" | grep -c '^key\.tmp\.'; }

# ---- 1. interrupted
d=$t/one; mkdir -p "$d"; echo old > "$d/key"
( stub "$d" 30 ) & pid=$!
for _ in $(seq 50); do [ -e "$d/key" ] || break; sleep 0.1; done
kill "$pid" 2>/dev/null; wait "$pid" 2>/dev/null
[ ! -e "$d/key" ] && [ "$(tmps "$d")" = 0 ] && ok "1. a build killed while it builds: no key, no temporary" \
  || no "1. after the kill: $(ls "$d")"

# ---- 2. finished
d=$t/two; mkdir -p "$d"
( stub "$d" 0 ); st=$?
[ $st = 0 ] && [ "$(cat "$d/key")" = "$key" ] && [ "$(wc -c < "$d/key")" = 65 ] && [ "$(tmps "$d")" = 0 ] \
  && ok "2. a build that finishes: the key, exactly, no temporary" || no "2. status $st: $(ls "$d"; cat "$d/key" 2>&1)"

# ---- 3. the rename failing, and the old way's control
d=$t/three; mkdir -p "$d"
( mv() { return 1; }; program_write_key "$key" "$d" ); st=$?
[ $st = 1 ] && [ ! -e "$d/key" ] && [ "$(tmps "$d")" = 0 ] && ok "3. the rename failing: status 1, no key, no temporary" \
  || no "3. status $st: $(ls "$d")"
d=$t/old; mkdir -p "$d"
{ ( ulimit -f 0; echo "$key" > "$d/key" ); } 2>/dev/null
[ -e "$d/key" ] && [ "$(cat "$d/key")" != "$key" ] && ok "3. control: the old echo under a write cut short leaves a key file that is not the key" \
  || no "3. control: the old way left $(ls "$d")"

echo "program-key-test: $((n - bad)) of $n"
[ $bad = 0 ]
