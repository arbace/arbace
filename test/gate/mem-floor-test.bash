#!/bin/bash
# The memory floor (the user's ruling of 2026-12-15; doc/GATE-SURVEY.md, "As built: the memory floor"): the gate's budget and
# bin/heavy-lock's HEAVY_MEM_GIB=all sized from ONE number in the tree, bin/lib/mem-floor.bash's floor (56 GiB), never from the
# live MemTotal or MemAvailable, which the host's balloon moves.
#  1. the library: floor 56, budget 52, all 54; ARBACE_MEM_FLOOR_GIB moves both; GATE_MEM_BUDGET_GIB overrides the budget
#     alone; a floor that is not a whole number refused (status 1, the default printed)
#  2. bin/gate-lane's budget the library's (its --state line), with or without an override
#  3. bin/heavy-lock's `all`: a scratch lock (never the host's), a ticket of HEAVY_MEM_GIB=all holding it, its state's need
#     54 GiB in KiB (whatever MemTotal is now)
#  4. no size from live memory: bin/gate, bin/gate-lane, bin/heavy-lock and bin/lib/gate-run.bash read MemTotal only into
#     the clean record's :host (a log) and into bin/heavy-lock's refusal of an `all` job on a host below its cap (GM-1 (b),
#     2026-12-17: whether to start, never a size), and MemAvailable only where an admission decides whether to wait now or a
#     sampler logs it (the lines named below); a new read fails this until it is classed here
#  5. negative control: the same scan on a copy of bin/gate-lane with its old budget (MemTotal less 4) must fail
# Seconds, no build, no gate run. Usage: test/gate/mem-floor-test.bash
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/mem-floor-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
unset GATE_MEM_BUDGET_GIB ARBACE_MEM_FLOOR_GIB HEAVY_MEM_GIB ARBACE_HEAVY_HELD GATE_LANE_MODE GATE_LANE_HOST_DIR

# ---- 1. the library
lib() { (. "$here/bin/lib/mem-floor.bash"; echo "$(mem_floor_gib) $(mem_budget_gib) $(mem_all_gib)"); }
[ "$(lib)" = "56 52 54" ] && ok "the floor 56, the budget 52, all 54" || no "the defaults: $(lib)"
[ "$(ARBACE_MEM_FLOOR_GIB=20 lib)" = "20 16 18" ] && ok "ARBACE_MEM_FLOOR_GIB=20: budget 16, all 18" || no "floor 20: $(ARBACE_MEM_FLOOR_GIB=20 lib)"
[ "$(GATE_MEM_BUDGET_GIB=30 lib)" = "56 30 54" ] && ok "GATE_MEM_BUDGET_GIB=30: the budget alone" || no "budget 30: $(GATE_MEM_BUDGET_GIB=30 lib)"
x=$( (. "$here/bin/lib/mem-floor.bash"; ARBACE_MEM_FLOOR_GIB=lots mem_floor_gib) 2>"$t/err"); st=$?
[ $st = 1 ] && [ "$x" = 56 ] && grep -q 'a whole number' "$t/err" && ok "a floor that is no number refused" || no "floor lots: $st $x $(cat "$t/err")"

# ---- 2. bin/gate-lane's budget
mkdir -p "$t/L"
[ "$("$here/bin/gate-lane" --state "$t/L" 2>&1 | head -1)" = "budget 52 GiB, big from 16 GiB" ] && ok "gate-lane: budget 52 by default" \
  || no "gate-lane: $("$here/bin/gate-lane" --state "$t/L" 2>&1 | head -1)"
[ "$(ARBACE_MEM_FLOOR_GIB=24 "$here/bin/gate-lane" --state "$t/L" 2>&1 | head -1)" = "budget 20 GiB, big from 16 GiB" ] \
  && [ "$(GATE_MEM_BUDGET_GIB=9 "$here/bin/gate-lane" --state "$t/L" 2>&1 | head -1)" = "budget 9 GiB, big from 16 GiB" ] \
  && ok "gate-lane: the floor's budget moves with ARBACE_MEM_FLOOR_GIB, GATE_MEM_BUDGET_GIB overrides it" || no "gate-lane overrides"

# ---- 3. bin/heavy-lock's all
L=$t/big.lock
ARBACE_HEAVY_LOCK=$L HEAVY_MEM_GIB=all HEAVY_LOCK_CGROUP=0 HEAVY_LOCK_POLL=0.1 "$here/bin/heavy-lock" sleep 30 > "$t/hl.out" 2>&1 &
hp=$!
need=
for _ in $(seq 100); do
  for f in "$L.queue"/.s-*; do [ -f "$f" ] && read -r _ s need < "$f" && [ "$s" = 1 ] && break 2; done
  sleep 0.1; need=
done
kill "$hp" 2>/dev/null; wait "$hp" 2>/dev/null
[ "$need" = $((54 * 1048576)) ] && ok "heavy-lock: HEAVY_MEM_GIB=all holds slot 1 needing 54 GiB ($need KiB), MemTotal now $(awk '/^MemTotal:/ {print int($2 / 1048576)}' /proc/meminfo) GiB" \
  || no "heavy-lock all: need ${need:-none} ($(cat "$t/hl.out"))"

# ---- 4. no size from live memory: each MemTotal/MemAvailable read outside a comment, classed
# FILE:PATTERN  why it may read live memory
allowed='
bin/gate:mem-kib %s:the clean record'"'"'s :host, a log of the balloon'"'"'s state
bin/gate:MemAvailable:the summary'"'"'s lowest MemAvailable (mem.tsv) and the free lane'"'"'s view (--plan): logs and a simulation of the free rule
bin/gate-lane:MemAvailable:the free mode'"'"'s admission (whether to wait now) and its messages
bin/heavy-lock:MemAvailable:the admission beside other holders, and the backfill (whether to wait now)
bin/heavy-lock:memtotal:the refusal of an `all` job on a host whose MemTotal is below its cap (whether to start, GM-1 (b))
bin/lib/gate-run.bash:MemAvailable:the sampler'"'"'s log (mem.tsv)
'
scan() {
  local f l c
  for f in "$@"; do
    grep -n 'MemTotal\|MemAvailable' "$f" | while IFS= read -r l; do
      c=${l#*:}; case $(printf '%s' "$c" | sed 's/^[[:space:]]*//') in '#'*) continue ;; esac
      local k=${f#"$here"/} hit=
      while IFS=: read -r af ap _; do
        [ -n "$af" ] || continue
        case $k in */"$af"|"$af") case $c in *"$ap"*) hit=1 ;; esac ;; esac
      done <<< "$allowed"
      [ -n "$hit" ] || echo "$k:${l%%:*}: $c"
    done
  done
}
scan "$here/bin/gate" "$here/bin/gate-lane" "$here/bin/heavy-lock" "$here/bin/lib/gate-run.bash" > "$t/scan.txt"
[ ! -s "$t/scan.txt" ] && ok "no unclassed live-memory read in bin/gate, bin/gate-lane, bin/heavy-lock, bin/lib/gate-run.bash" \
  || no "live-memory reads not classed: $(cat "$t/scan.txt")"
# and no MemTotal outside the record's line and heavy-lock's refusal of `all` (its $memtotal, compared with the cap alone)
grep -Hn MemTotal "$here/bin/gate" "$here/bin/gate-lane" "$here/bin/heavy-lock" "$here/bin/lib/gate-run.bash" | grep -v ':[0-9]*:[[:space:]]*#' \
  | grep -v 'mem-kib' | grep -v '^[^:]*/bin/heavy-lock:[0-9]*:.*memtotal' > "$t/total.txt"
[ ! -s "$t/total.txt" ] && ok "MemTotal read only for the record's :host :mem-kib and heavy-lock's refusal of all" || no "MemTotal read: $(cat "$t/total.txt")"

# ---- 5. negative control: the old budget in a copy of bin/gate-lane
mkdir -p "$t/c/bin"
sed 's|^budget_gib() { mem_budget_gib; }|budget_gib() { awk '"'"'/^MemTotal:/ {print int($2 / 1048576 - 4)}'"'"' /proc/meminfo; }|' "$here/bin/gate-lane" > "$t/c/bin/gate-lane"
grep -q 'MemTotal:/ {print int' "$t/c/bin/gate-lane" || no "control: the copy was not altered"
grep -Hn MemTotal "$t/c/bin/gate-lane" | grep -v ':[0-9]*:[[:space:]]*#' | grep -v 'mem-kib' > "$t/ctl.txt"
[ -s "$t/ctl.txt" ] && ok "control: a budget from MemTotal is found ($(cut -c1-60 "$t/ctl.txt" | head -1))" || no "control: the old budget passed the scan"

echo "mem-floor-test: $n checks, $bad failed"
[ "$bad" = 0 ]
