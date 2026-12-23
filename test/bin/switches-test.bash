#!/bin/bash
# The switches the tree's code reads from its environment, each accounted for (gate-steps-1223): a step of a gate must not run under a
# switch that no key holds, and an executable built under one must not be kept under the key of a build without it.
# 1. the gate: every name read in bin/, arbace/, go/, overlay/ and tools/ (the read sites: ${NAME-...} in bin/, getenv's in the forms),
#    all set at once, is dropped by bin/gate's scrub, or declared by a step in :env (so in its key), or in this file's list of harmless
#    ones: a name let through is written down here, with gate_keep_env's or gate_pass_env's reason.
# Seconds, no executable. Out of test/gate/ since it reads all of arbace/ and go/, which bin/gate-tests does not declare.
# Usage: test/bin/switches-test.bash [GATE_SCRIPT]   (another bin/gate to test)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
gate=${1:-$src/bin/gate}
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
d=$(mktemp -d "$TMPDIR/switches-test.XXXXXX") || exit 2; trap 'rm -rf "${d:?}"' EXIT
fails=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fails=$((fails + 1)); }
reads() {  # reads TREE: the names, sorted
  (cd "$1" && { grep -rhoE --include='*.ae' --include='*.go' '([gG]etenv|LookupEnv|\(env[a-z?-]*) *\(?"[A-Z][A-Z0-9_]*"' arbace go overlay tools bin | sed -E 's/.*"(.*)"/\1/'
     grep -rhoIE '\$\{[A-Z][A-Z0-9_]*(:?[-+=?])' bin | sed -E 's/^\$\{//; s/[^A-Z0-9_].*//'; } 2>"$d/reads.err") | LC_ALL=C sort -u; }
mkdir -p "$d/new"/{bin,arbace,go,overlay,tools}; printf 'x=${QQZ_NEW_ROUTE:-old}\n' > "$d/new/bin/tool"; echo '(System/getenv "QQZ_FORMS")' > "$d/new/arbace/a.ae"
[ "$(reads "$d/new" | tr '\n' ' ')" = "QQZ_FORMS QQZ_NEW_ROUTE " ] && ok "a planted switch of each kind is found" || bad "planted switches: $(reads "$d/new" | tr '\n' ' ')"

# 1. the gate's scrub
for f in gate_keep_env gate_declared_env_of steps_env_ok gate_pass_env gate_env_read gate_scrub_env; do sed -n "/^$f() {/,/^}/p" "$gate"; done > "$d/fns.bash"
sed -n '/^gate_pin_vars="/,/"$/p' "$gate" >> "$d/fns.bash"
grep -q '^gate_scrub_env() {' "$d/fns.bash" || { echo "FAIL no gate_scrub_env in $gate"; exit 1; }
# the tree the scrub looks in: the checkout's directories but test/, which this step does not declare (bin/ and tools/ copied: its find follows no link)
mkdir -p "$d/tree/test"; cp -r "$src/bin" "$src/tools" "$d/tree/"; ln -s "$src/arbace" "$src/go" "$src/overlay" "$d/tree/"
through_of() {  # through_of NAME...: those still set after the scrub, all of them set
  env -i PATH="$PATH" HOME="$HOME" TMPDIR="$d" ARBACE_GATE_STORE="$d/store" GATE_STEPS="$src/test/gate/steps.edn" $(printf '%s=v ' "$@") \
    bash -c 'root=$1; shift; . "$0"; gate_scrub_env 2>/dev/null; for v in "$@"; do [ -n "${!v+x}" ] && echo "$v"; done' "$d/fns.bash" "$d/tree" "$@"
}
want=$(grep -ho ':env \[[^]]*\]' "$src/test/gate/steps.edn" "$src"/test/gate/crops/*.edn | grep -o '"[^"]*"' | tr -d '"' | sort -u)
names=$(reads "$src" | grep -vxE 'PATH|HOME|TMPDIR|GATE_STEPS|GATE_LOADS|GATE_PROG_UNITS|GATE_JAVAC_PROG_UNITS|ARBACE_GATE_STORE')
[ "$(wc -w <<< "$names")" -gt 1500 ] && ok "$(wc -w <<< "$names") switches read in bin/, arbace/, go/, overlay/ and tools/" || bad "only $(wc -w <<< "$names") switches found (this test's own search)"
through=$(through_of $names | grep -vxF "$want" | LC_ALL=C sort -u)
# scheduling, places and the gate's own hooks (gate_keep_env's reasons, a line each there); the environment's own (gate_pass_env's)
harmless="ARBACE_FIRST_BUILD ARBACE_GATE_EXES ARBACE_GATE_KEEP ARBACE_GATE_KEEP_DAYS ARBACE_GOCACHE_KEEP_MIN ARBACE_GOROOT ARBACE_HEAVY_HELD ARBACE_HEAVY_LOCK
 ARBACE_MEM_FLOOR_GIB ARBACE_SEED_LINK_WAIT GATE_ALL_PARTS GATE_AUDIT_AWK GATE_AUDIT_DIR GATE_AUDIT_FINDINGS GATE_AUDIT_SIGNALS GATE_AUDIT_TRACE GATE_AUDIT_TEST_STALL_AFTER GATE_AUDIT_WATCH GATE_CANARY GATE_CLEAN_ROTATION
 GATE_CLEAN_WHOLE GATE_CONCURRENT_HELD GATE_CONCURRENT_LOCK GATE_CPU_LOG GATE_CROP_DEFER GATE_DISK_FREE_FILE GATE_DISK_WAIT GATE_FRESH_G1 GATE_FULL_PARALLEL
 GATE_HEAVY_CMD GATE_LANES GATE_LANES_PREFER GATE_LANES_RECORDS GATE_LANES_STORE GATE_LANE_BIG_GIB GATE_LANE_MARGIN_GIB GATE_LANE_MEMAVAIL_KIB GATE_LANE_POLL
 GATE_LANE_RULE GATE_LANE_SHARED GATE_MEM_BUDGET_GIB GATE_MEM_LANE GATE_NIGHT GATE_NOW GATE_PLAN_MAIN_STAGE0 HEAVY_MEM_GIB
 CGO_ENABLED GOCACHE JDK JDK_SRC COLUMNS LINES LOGNAME TERM TZ USER"
pins=$(sed -n '/^gate_pin_vars="/,/"$/p' "$gate" | tr -d '"' | sed 's/gate_pin_vars=//')
new=$(comm -23 <(printf '%s\n' "$through") <(printf '%s\n' $harmless $pins | LC_ALL=C sort -u) | tr '\n' ' ')
[ -z "${new// /}" ] && ok "the gate: every one dropped, declared, or one of the harmless written here" || bad "the gate: read by the tree, in no key and in no list of harmless ones, and not dropped: $new"

# --- the builds' keys: below

[ $fails = 0 ] && echo "switches-test: passed" || echo "switches-test: $fails failed"
[ $fails = 0 ]
