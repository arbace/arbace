#!/bin/bash
# The switches the tree's code reads from its environment, each accounted for (gate-steps-1223): a step of a gate must not run under a
# switch that no key holds, and an executable built under one must not be kept under the key of a build without it.
# 1. the gate: every name read in bin/, arbace/, go/, jdk/, overlay/ and tools/ (the read sites: ${NAME-...} in bin/, getenv's in the
#    forms) is one that bin/gate judges (its families, the toolchains', the declared), or is found by its search when the caller sets it
#    (gate_env_read: said, and refused by --steps). What a step sees does not rest on this: it starts from an empty environment.
# 2. what every step sees (bin/lib/gate-run.bash's step_env_names) is the list written here with a reason, so that no name is added
#    to it alone; it holds what the steps' :cmd texts and the scripts' ${NAME:?} name, but what a step declares; and every
#    name bin/gate and its libraries export is in it, or is the gate's own, written here.
# 3. the build's written list (bin/lib/written-env.bash) and the gate's, compared in what they share.
# Seconds, no executable. Out of test/gate/ since it reads all of arbace/, go/ and jdk/, which bin/gate-tests does not declare.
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
  (cd "$1" && { grep -rhoE --include='*.ae' --include='*.go' '([gG]etenv|LookupEnv|\(env[a-z?-]*) *\(?"[A-Z][A-Z0-9_]*"' arbace go jdk overlay tools bin | sed -E 's/.*"(.*)"/\1/'
     grep -rhoIE '\$\{[A-Z][A-Z0-9_]*(:?[-+=?])' bin | sed -E 's/^\$\{//; s/[^A-Z0-9_].*//'; } 2>"$d/reads.err") | LC_ALL=C sort -u; }
mkdir -p "$d/new"/{bin,arbace,go,jdk,overlay,tools}; printf 'x=${QQZ_NEW_ROUTE:-old}\n' > "$d/new/bin/tool"; echo '(System/getenv "QQZ_FORMS")' > "$d/new/arbace/a.ae"
[ "$(reads "$d/new" | tr '\n' ' ')" = "QQZ_FORMS QQZ_NEW_ROUTE " ] && ok "a planted switch of each kind is found" || bad "planted switches: $(reads "$d/new" | tr '\n' ' ')"

# 1. the gate's judgement of the caller's names
run=${gate%/*}/lib/gate-run.bash; [ -f "$run" ] || run=$src/bin/lib/gate-run.bash
for f in gate_declared_env_of gate_start_env gate_env_read; do sed -n "/^$f() {/,/^}/p" "$gate"; done > "$d/fns.bash"
sed -n '/^gate_pin_vars="/,/"$/p; /^gate_fetch_env="/p; /^gate_env_plain="/p' "$gate" >> "$d/fns.bash"
grep -q '^gate_start_env() {' "$d/fns.bash" || { echo "FAIL no gate_start_env in $gate"; exit 1; }
# the tree the search looks in: the checkout's directories but test/, which this step does not declare (bin/ and tools/ copied: its find follows no link)
mkdir -p "$d/tree/test"; cp -r "$src/bin" "$src/tools" "$d/tree/"; ln -s "$src/arbace" "$src/go" "$src/jdk" "$src/overlay" "$d/tree/"
names=$(reads "$src")
[ "$(wc -w <<< "$names")" -gt 1500 ] && ok "$(wc -w <<< "$names") switches read in bin/, arbace/, go/, jdk/, overlay/ and tools/" || bad "only $(wc -w <<< "$names") switches found (this test's own search)"
new=$(TMPDIR=$d root=$d/tree bash -c '. "$0"; gate_declared_env=$(gate_declared_env_of "$1" | tr "\n" " "); shift; left=()
    for v in "$@"; do gate_start_env "$v" || left+=("$v"); done
    comm -23 <(printf "%s\n" "${left[@]}" | grep -vxF "$(tr " " "\n" <<< "$gate_env_plain")" | LC_ALL=C sort -u) <(gate_env_read "${left[@]}")' "$d/fns.bash" "$src/test/gate/steps.edn" $names 2>&1 | tr '\n' ' ')
[ -z "${new// /}" ] && ok "the gate: every one judged, or found in the tree when a caller sets it" || bad "the gate: read by the tree, and not found by gate_env_read when a caller sets them: $new"

# 2. what a step sees
seen=$(sed -n '/^step_env_names="/,/"$/p' "$run" | tr -d '"' | sed 's/step_env_names=//' | tr -s ' \n' '\n' | grep . | LC_ALL=C sort -u)
pins=$(sed -n '/^gate_pin_vars="/,/"$/p' "$gate" | tr -d '"' | sed 's/gate_pin_vars=//')
# who and where, the locale and the zone (fixed); Go, the trees outside, the clean run's frozen jar (by their pins); the lock, the disk, the
# memory; how the first build and stage 0 are had; the gate's builds at their keys; java-check's jobs and cache; a step's own; the pins'
want="HOME PATH TMPDIR USER TERM LANG TZ GOCACHE CGO_ENABLED ARBACE_GOROOT ARBACE_GOCACHE_KEEP_MIN JDK FROZEN_JAR
 ARBACE_HEAVY_LOCK ARBACE_HEAVY_CMD ARBACE_HEAVY_HELD ARBACE_DISK_POLICY ARBACE_MEM_FLOOR_GIB GATE_MEM_BUDGET_GIB ARBACE_FIRST_BUILD ARBACE_SEED_LINK_WAIT
 ARBACE_GATE_EXES ARBACE_GATE_CACHE GATE_CACHE GATE_EXE GATE_TESTS GATE_JAVAC GATE_JAVAC_DIR GATE_JAVAC_KEY GATE_JAVAC_KEY_ROOT GATE_JOBS GATE_JAVA_FORMS
 JAVA_CHECK_FORMS_ONLY GATE_STEP_MEM_GIB GATE_OUT GATE_OUTS GATE_LIST GATE_USES GATE_FAIL_LINES $pins"
x=$(comm -3 <(printf '%s\n' "$seen") <(printf '%s\n' $want | LC_ALL=C sort -u) | tr -d '\t' | tr '\n' ' ')
[ -n "$seen" ] && [ -z "${x// /}" ] && ok "a step sees the $(wc -l <<< "$seen") names written here, none held by a key" || bad "step_env_names and this list differ: $x"
declared=$(bash -c '. "$0"; for f in "$@"; do gate_declared_env_of "$f"; done' "$d/fns.bash" "$src/test/gate/steps.edn" "$src"/test/gate/crops/*.edn | LC_ALL=C sort -u)
# (GATE_AUDITED, ARBACE_LOADED_LOG, ARBACE_CPU_LOG, HEAVY_LOCK_WAITS: given by step beside the list; PWD: the shell's)
cmds=$(cat "$src/test/gate/steps.edn" "$src"/test/gate/crops/*.edn | grep -oE ':cmd "([^"\]|\\.)*"' | grep -oE '\$\{?[A-Z_][A-Z0-9_]*' | tr -d '${' | LC_ALL=C sort -u)
x=$(comm -23 <(printf '%s\n' "$cmds") <(printf '%s\n' "$seen" "$declared" GATE_AUDITED PWD | LC_ALL=C sort -u) | tr '\n' ' ')
[ -n "$cmds" ] && [ -z "${x// /}" ] && ok "the $(wc -l <<< "$cmds") names the steps' commands use are in it, or declared" || bad "names in the steps' :cmd that no step gets: $x"
needs() { grep -rhoIE '\$\{(GATE|ARBACE)_[A-Z0-9_]*:?\?' "$1" | tr -d '${:?' | LC_ALL=C sort -u; }
# (ARBACE_HOST_EXE is set by who runs those tests: bin/gate-tests, a step's :cmd; GATE_LANE_DIR by step for bin/gate-lane, outside the step)
x=$(comm -23 <(needs "$src/bin") <(printf '%s\n' "$seen" "$declared" ARBACE_HOST_EXE GATE_LANE_DIR | LC_ALL=C sort -u) | tr '\n' ' ')
[ -z "${x// /}" ] && ok "the names bin/ stops without: the same" || bad "names a script of bin/ requires and no step gets: $x"
exports=$( { grep -hoE '(^|[ ;&])export [A-Z][^#;]*' "$gate" "$run" "$src/bin/lib/gate-cache.bash" $(grep -oE '\$root/bin/lib/repr-[a-z]+/[a-z]+-pin\.bash' "$gate" | sed "s|\$root|$src|" | sort -u); } \
  | tr ' ' '\n' | grep -oE '^[A-Z][A-Z0-9_]*(=|$)' | tr -d '=' | LC_ALL=C sort -u)
# the gate's own: its store, its scheduling and lanes, which steps it plans; ARBACE_HOST_EXE of its --costs and --mem-check
own="ARBACE_GATE_STORE ARBACE_HOST_EXE GATE_ALL_PARTS GATE_CPU_LOG GATE_FULL_PARALLEL GATE_LANES GATE_LANE_GATE GATE_LANE_HOST_DIR GATE_LANE_MODE"
x=$(comm -23 <(printf '%s\n' "$exports") <(printf '%s\n' "$seen" $own | LC_ALL=C sort -u) | tr '\n' ' ')
[ "$(wc -l <<< "$exports")" -gt 30 ] && [ -z "${x// /}" ] && ok "the $(wc -l <<< "$exports") names bin/gate and its libraries export: a step's, or the gate's own written here" || bad "exported by the gate, and neither in a step's list nor the gate's own: $x"

# 3. the other written list, bin/lib/written-env.bash's (seed-audit-1223: what a build that others trust starts from). They are two, since a
#    step needs more than a build; what they share is compared here, so that neither moves alone:
#    a name a step sees that the build's scripts read passes in the build too, or the gate would set it and its own build drop it; and a
#    name of the build's base is one a step sees, or is written here with why not; the proxies' names and the fixed values are the same.
wenv=${gate%/*}/lib/written-env.bash; [ -f "$wenv" ] || wenv=$src/bin/lib/written-env.bash
if [ -f "$wenv" ]; then
  set -f
  base=$(sed -n '/^written_env_base="/,/"$/p' "$wenv" | tr -d '"' | sed 's/written_env_base=//')
  pass=$(sed -n '/^  written_env "arbace-go/,/"\$@"/p' "$src/bin/arbace-go" | tr '\n' ' ' | awk -F'"' '{print $4}')
  build=(); for f in bin/arbace-go bin/heavy-lock bin/seed bin/j2g bin/jrt bin/build-go bin/lib/{version,seed-go,program,host,heavy,mem-floor,gocache,c2j-units,prog-units,code-stamp,tools}.bash; do [ ! -f "$src/$f" ] || build+=("$src/$f"); done
  x=
  for n in $seen; do
    for q in $base $pass; do [[ $n == $q ]] && continue 2; done
    # (GATE_CACHE: bin/lib/gocache.bash's trim, GATE_MEM_BUDGET_GIB: bin/lib/mem-floor.bash's budget, which bin/gate calls and no build does)
    case $n in GATE_CACHE|GATE_MEM_BUDGET_GIB) continue ;; esac
    ! grep -v '^ *#' "${build[@]}" /dev/null | grep -E "\\$\{?$n([^A-Z0-9_]|$)" > "$d/reads" || x="$x $n"   # (no grep -q: under pipefail the first one's SIGPIPE would say no)
  done
  [ -n "$base" ] && [ -n "$pass" ] && [ -z "$x" ] && ok "the gate's list and the build's: what a step sees and the build reads passes in the build" || bad "a step sees, the build's scripts read, and bin/lib/written-env.bash drops:$x"
  fetch=$(sed -n 's/^gate_fetch_env="\([^"]*\)".*/\1/p' "$gate")
  # the shell's own; ssh's agent for a fetch by hand; the lock's, given by it; the logs, given beside the list; a build's limits, a step's own
  apart="PWD OLDPWD SHLVL _ LOGNAME SHELL SSH_AUTH_SOCK HEAVY_* ARBACE_CPU_LOG ARBACE_TIMEOUT_LOG GOMAXPROCS GOMEMLIMIT GOGC $fetch"
  x=
  for q in $base; do
    case " $(echo $apart) " in *" $q "*) continue ;; esac
    for n in $seen; do [[ $n == $q ]] && continue 2; done
    x="$x $q"
  done
  for q in $fetch; do case " $(echo $base) " in *" $q "*) ;; *) x="$x $q(the gate's fetch)" ;; esac; done
  for q in LANG=C.UTF-8 TZ=UTC; do grep -q "env -i .* $q " "$wenv" && grep -qE "(^|[ ;])(export )?$q( |;|\$)" "$gate" || x="$x $q(fixed)"; done
  [ -n "$fetch" ] && [ -z "$x" ] && ok "the build's base: each a step's too, or written here apart; the fetch's names and the fixed values the same" || bad "the build's base and the gate's list differ:$x"
  set +f
else echo "not compared: no bin/lib/written-env.bash in this tree"; fi

# the mutants: a copy of the gate and its runner, a rule taken out; this test must fail on it
if [ $# = 0 ]; then
  mutant() {  # mutant FILE SED-EXPR WANTED WHAT
    rm -rf "$d/m"; mkdir -p "$d/m/lib"; cp "$gate" "$d/m/gate"; cp "$run" "$d/m/lib/gate-run.bash"; [ ! -f "$wenv" ] || cp "$wenv" "$d/m/lib/"; sed -i -E "$2" "$d/m/$1"
    if cmp -s "$d/m/gate" "$gate" && cmp -s "$d/m/lib/gate-run.bash" "$run" && { [ ! -f "$wenv" ] || cmp -s "$d/m/lib/written-env.bash" "$wenv"; }; then bad "mutant ($4): the expression changes nothing"; return; fi
    TMPDIR=$d "$0" "$d/m/gate" > "$d/m.out" 2>&1; grep -q "^FAIL $3" "$d/m.out" && ok "mutant caught: $4" || bad "mutant survives ($4): $(tail -1 "$d/m.out")"; }
  mutant gate 's/ arbace go jdk overlay tools test --include/ arbace go overlay tools test --include/' "the gate: read by the tree" "jdk/ not searched"
  mutant lib/gate-run.bash 's/^  ARBACE_FIRST_BUILD /  CORE_KERNEL_REGS ARBACE_FIRST_BUILD /' "step_env_names" "a switch added to what every step sees"
  mutant lib/gate-run.bash 's/ GATE_EXE GATE_TESTS / GATE_TESTS /' "names in the steps' :cmd" "a name the steps' commands use left out"
  if [ -f "$wenv" ]; then
    mutant lib/written-env.bash 's/ ARBACE_MEM_FLOOR_GIB / /' "a step sees, the build's scripts read" "the build's base without a name the gate sets"
    mutant lib/written-env.bash 's/^written_env_base="HOME /&QQZ_NEW /' "the build's base and the gate's list differ" "a name added to the build's base alone"
  fi
fi

# --- the builds' keys: below

[ $fails = 0 ] && echo "switches-test: passed" || echo "switches-test: $fails failed"
[ $fails = 0 ]
