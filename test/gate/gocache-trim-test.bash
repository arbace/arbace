#!/bin/bash
# n-gocache-trim (2026-11-19): bin/lib/gocache.bash's gocache_trim, the trim of Go's build cache before every bin/arbace-go --build,
# follows the gate's rule (test/gate/caches.edn's "{gocache}" row, bin/lib/gate-run.bash's caches_prune), on a scratch cache under
# $TMPDIR/gocache-trim-test (GATE_CACHES_GOCACHE, GATE_CACHES_FREE_KIB, GATE_CACHES_GO_BUSY), never Go's real cache:
#   1. gocache_trim's defaults (ARBACE_GOCACHE_MAX_GIB, _FREE_GIB, _MIN_GIB) are the table row's :rule [:size N], :free-gib, :min-gib,
#      and caches_prune computes its cap by the same gocache_cap_kib;
#   2. gocache_cap_kib: min(MAX, size + free - FREE), at least MIN;
#   3. under its cap nothing is removed, however old (no age-based wipe while there is disk to spare);
#   4. over its cap the least recently used are removed down to it, an entry used within ARBACE_GOCACHE_KEEP_MIN minutes never;
#   (the scratch is Arbace's own by GATE_CACHES_MAIN; another cache: gocache-held-test.bash)
#   5. a Go build running: nothing removed; ARBACE_GOCACHE_TRIM_DRY=1: nothing removed;
#   6. gocache_apart: a build with a cache of its own finds the shared one's entries and changes none of them.
# Usage: test/gate/gocache-trim-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
# the gate exports ARBACE_GOCACHE_KEEP_MIN=7200 (bin/lib/gate-run.bash): run under it, check 3 kept every entry (GG5's third
# clean run, 2026-12-16); the cases set what they test, nothing inherited
unset ARBACE_GOCACHE_KEEP_MIN ARBACE_GOCACHE_TRIM_DRY ARBACE_GOCACHE_MAX_GIB ARBACE_GOCACHE_FREE_GIB ARBACE_GOCACHE_MIN_GIB
T=$TMPDIR/gocache-trim-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
now=$(date +%s)

# 1. the defaults are the table's
row=$(grep -F ':path "{gocache}"' "$here/test/gate/caches.edn")
t_max=$(sed -E 's/.*:rule \[:size ([0-9.]+) :lru\].*/\1/' <<< "$row")
t_free=$(sed -E 's/.*:free-gib ([0-9.]+).*/\1/' <<< "$row")
t_min=$(sed -E 's/.*:min-gib ([0-9.]+).*/\1/' <<< "$row")
grep -Eq ':idle-only true' <<< "$row" || bad "the table's {gocache} row is no longer :idle-only"
d=$(sed -nE 's/.*local max=\$\{ARBACE_GOCACHE_MAX_GIB:-([0-9.]+)\} fr=\$\{ARBACE_GOCACHE_FREE_GIB:-([0-9.]+)\} mn=\$\{ARBACE_GOCACHE_MIN_GIB:-([0-9.]+)\}.*/\1 \2 \3/p' "$here/bin/lib/gocache.bash")
[ "$d" = "$t_max $t_free $t_min" ] && ok "gocache_trim's defaults are the table's ($d)" || bad "gocache_trim's defaults '$d', the table's '$t_max $t_free $t_min'"
grep -q 'capk=$(gocache_cap_kib ' "$here/bin/lib/gate-run.bash" && ! grep -q '^caches_go_busy()' "$here/bin/lib/gate-run.bash" \
  && ok "caches_prune takes gocache.bash's cap and caches_go_busy" || bad "caches_prune has a cap or busy test of its own"

lib() { ( root=$here; . "$here/bin/lib/gocache.bash"; "$@" ); }
# 2. the cap (KiB): 40 GiB at most, size + free - 35 GiB, at least 8
g=1048576
[ "$(lib gocache_cap_kib $((10 * g)) $((100 * g)) 40 35 8)" = $((40 * g)) ] && ok "cap: a free disk, the maximum" || bad "cap with a free disk"
[ "$(lib gocache_cap_kib $((10 * g)) $((40 * g)) 40 35 8)" = $((15 * g)) ] && ok "cap: near the floor, size + free - 35" || bad "cap near the floor"
[ "$(lib gocache_cap_kib $((10 * g)) $((20 * g)) 40 35 8)" = $((8 * g)) ] && ok "cap: never under the minimum" || bad "cap's minimum"
[ "$(lib gocache_cap_kib $((10 * g)) 0 40 - 0)" = $((40 * g)) ] && ok "cap: no :free-gib, the maximum alone" || bad "cap without free"

# a scratch cache: 12 files of 1 MiB, used 1..12 hours ago (in Go's layout, a directory each)
mk() { rm -rf "$T/c"; local i; for i in $(seq 1 12); do mkdir -p "$T/c/$(printf %02x "$i")"; yes | head -c 1048576 > "$T/c/$(printf %02x "$i")/f$i"; touch -d "@$(( now - i * 3600 ))" "$T/c/$(printf %02x "$i")/f$i"; done; }
left() { find "$T/c" -type f ! -name arbace-build.lock | wc -l; }
# toy numbers in GiB: max 1 GiB, 4 MiB free, :free-gib 8 MiB: cap 12 + 4 - 8 = 8 MiB
trim() { GATE_CACHES_MAIN=$T GATE_CACHES_GOCACHE=$T/c GATE_CACHES_FREE_KIB=4096 ARBACE_GOCACHE_MAX_GIB=1 ARBACE_GOCACHE_FREE_GIB=0.0078125 ARBACE_GOCACHE_MIN_GIB=0 "$@" \
  bash -c 'root=$1; . "$1/bin/lib/gocache.bash"; gocache_trim /nonexistent/go' x "$here" > "$T/out" 2>&1; }

# 3. under the cap: nothing, though every entry is hours old (the 90-minute wipe removed 11 of 12)
mk; trim env GATE_CACHES_GO_BUSY=0 GATE_CACHES_FREE_KIB=$((100 * 1024))
[ "$(left)" = 12 ] && grep -q 'Go build cache kept' "$T/out" && ok "under its cap: nothing removed, though 11 entries are older than 90 minutes" || bad "under the cap: $(left) left, $(cat "$T/out")"
# 4. over the cap: the 4 oldest out, the newest 8 kept
mk; trim env GATE_CACHES_GO_BUSY=0
[ "$(left)" = 8 ] && [ ! -e "$T/c/0c/f12" ] && [ ! -e "$T/c/09/f9" ] && [ -e "$T/c/08/f8" ] && [ ! -e "$T/c/0c" ] \
  && ok "over its cap: the 4 least recently used removed, their empty directories too" || bad "over the cap: $(left) left, $(cat "$T/out")"
# ... but an entry used within ARBACE_GOCACHE_KEEP_MIN minutes never: with 630 minutes only f11 and f12 may go
mk; trim env GATE_CACHES_GO_BUSY=0 ARBACE_GOCACHE_KEEP_MIN=630
[ "$(left)" = 10 ] && [ -e "$T/c/0a/f10" ] && ok "ARBACE_GOCACHE_KEEP_MIN: entries used since stay, even over the cap" || bad "KEEP_MIN: $(left) left, $(cat "$T/out")"
# 5. a Go build running: nothing; the dry run: nothing
mk; trim env GATE_CACHES_GO_BUSY=1
[ "$(left)" = 12 ] && grep -q 'a Go build runs' "$T/out" && ok "a Go build running: nothing removed" || bad "busy: $(left) left, $(cat "$T/out")"
mk; trim env GATE_CACHES_GO_BUSY=0 ARBACE_GOCACHE_TRIM_DRY=1
[ "$(left)" = 12 ] && grep -q 'would remove 4 entries' "$T/out" && ok "ARBACE_GOCACHE_TRIM_DRY=1: 4 listed, nothing removed" || bad "dry: $(left) left, $(cat "$T/out")"

# 6. gocache_apart (gate-speed-1231): the command has the cache's entries, and nothing it does there is in the shared one: a new
# entry, an index file rewritten in place, an output unlinked; its status is the command's, and its cache goes
apart() { GATE_CACHES_GOCACHE=$T/c PATH=$1:$PATH bash -c 'root=$1; . "$1/bin/lib/gocache.bash"; shift; gocache_apart "$@"' x "$here" "$T/own" "${@:2}" > "$T/out" 2>&1; }
layout() { rm -rf "$T/c"; mkdir -p "$T/c/01" "$T/c/02/x-d"; echo one > "$T/c/01/o-d"; echo index > "$T/c/01/i-a"; echo tool > "$T/c/02/x-d/asm"; echo 7 > "$T/c/trim.txt"; }
sums() { (cd "$T/c" && find . -type f ! -name arbace-build.lock | LC_ALL=C sort | xargs sha256sum); }
cat > "$T/build" <<'EOF'
#!/bin/bash
cd "$GOCACHE" || exit 9
cat 01/o-d 01/i-a 02/x-d/asm trim.txt; [ 01/o-d -ef "$1/01/o-d" ] && echo linked
echo new > 01/n-d; echo changed > 01/i-a; echo 8 > trim.txt; rm 02/x-d/asm
exit 3
EOF
chmod +x "$T/build"; mkdir -p "$T/none" "$T/busy" "$T/nolink"
command -v busybox > "$T/bb" && ln -sf "$(cat "$T/bb")" "$T/busy/cp"
for d in none busy; do
  layout; s0=$(sums); apart "$T/$d" "$T/build" "$T/c"; st=$?
  [ $st = 3 ] && [ "$(tr '\n' ' ' < "$T/out")" = "one index tool 7 linked " ] && [ "$(sums)" = "$s0" ] && [ ! -e "$T/own" ] \
    && ok "a cache apart ($d): what the shared one has, the shared one untouched, the status kept, removed" || bad "apart ($d): status $st, $(cat "$T/out"), $(sums | diff <(echo "$s0") -)"
done
# where no link can be made: the shared cache, said so
printf '#!/bin/bash\necho "cp: no link here" >&2; exit 1\n' > "$T/nolink/cp"; chmod +x "$T/nolink/cp"
layout; apart "$T/nolink" bash -c 'echo "at ${GOCACHE:-the shared one}"'; st=$?
[ $st = 0 ] && grep -q 'at the shared one' "$T/out" && grep -q 'no cache apart .*cp: no link here' "$T/out" && [ ! -e "$T/own" ] \
  && ok "no links: the build runs on the shared cache, and says so" || bad "no links: status $st, $(cat "$T/out")"
[ $fail = 0 ] && rm -rf "$T"
exit $fail
