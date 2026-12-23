#!/bin/bash
# The switches the tree's code reads from its environment, each accounted for (gate-steps-1223): a step of a gate must not run under a
# switch that no key holds, and an executable built under one must not be kept under the key of a build without it.
# 1. the gate: every name read in bin/, arbace/, go/, overlay/ and tools/ (the read sites: ${NAME-...} in bin/, getenv's in the forms),
#    all set at once, is dropped by bin/gate's scrub, or declared by a step in :env (so in its key), or in this file's list of harmless
#    ones: a name let through is written down here, with gate_keep_env's or gate_pass_env's reason.
# 2. the builds: every name that c2j, j2g, the runtime, the build's scripts and repr/go read is in one of bin/lib/version.bash's two lists (arbace_switched: the
#    executable built under it is kept under another key), in a key of its own, or below with the reason why it changes nothing that is
#    kept; and arbace_switched's rules, with a mutant of each.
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

# 2. the builds' keys
buildreads() {  # buildreads TREE: the names the build's code reads
  (cd "$1" && { grep -rhoE --include='*.ae' --include='*.go' '([gG]etenv( [a-z]+)?|LookupEnv|\(env[a-z?-]*) *\(?"[A-Z][A-Z0-9_]*"' arbace/c2j* arbace/j2g* arbace/classes* arbace/build* arbace/repr/go* arbace/lang* arbace/main.ae go/arbace/jrt/tooloptions.ae \
                    arbace/kernel/javaemit.ae arbace/kernel/javaemit_j2g.ae arbace/kernel/cljemit.ae | sed -E 's/.*"(.*)"/\1/'
     grep -hoIE '\$\{[A-Z][A-Z0-9_]*(:?[-+=?])' bin/arbace-go bin/j2g bin/build-go bin/jrt bin/repr-go bin/javac-vendor bin/java-project \
       bin/lib/{program,go-build,c2j-units,j2g-classes,javac-key,version,prog-units,code-stamp,repr-go-host,cover,gocache,heavy,host,seed-go}.bash | sed -E 's/^\$\{//; s/[^A-Z0-9_].*//'; } 2>"$d/reads.err") | LC_ALL=C sort -u; }
lists() { sed -n '/^arbace_aot_switches="/,/"$/p; /^arbace_program_switches="/,/"$/p' "$1" | sed 's/^[a-z_]*=//' | tr -d '"'; }
unkeyed="
 in a key of their own: ARBACE_C2J_CORE ARBACE_C2J_CORE_TEXT ARBACE_C2J_CORE_KNOWN (arbace_core_key) ARBACE_HOST_EXE ARBACE_GOROOT (gate_key) JDK (a place, its pins)
 the program that translates or prints, whose output is the same whichever (the fixpoint, G2 = G3); the first build's key holds their bytes: J2G_GO_EXE REPR_GO_EXE REPR_JAVA_EXE JAVAC_EXE
 a store of parts, each checked by its own key, or a tree taken at its key: ARBACE_C2J_UNITS ARBACE_C2J_UNITS_CHECK ARBACE_C2J_UNITS_MAX_GIB ARBACE_C2J_UNITS_MAX_KIB ARBACE_C2J_UNITS_REPORT
  ARBACE_J2G_CLASSES ARBACE_J2G_CLASSES_CHECK ARBACE_J2G_CLASSES_MAX_GIB ARBACE_J2G_CLASSES_MAX_KIB ARBACE_J2G_CLASSES_REPORT ARBACE_AOT_BASE ARBACE_PROGRAM_BASE ARBACE_FIRST_BUILD ARBACE_COVER_CACHE
 set by the scripts for their own child, never read from a caller for what is kept: ARBACE_COMPILE ARBACE_CODE_STAMP ARBACE_LOADED_LOG ARBACE_AOT_ROOT ARBACE_ROOT REPR_GO_HOST_ID GATE_JAVAC_KEY GATE_JAVAC_KEY_ROOT
 which processor's executable, a directory a processor: ARBACE_GO_ARCH ARBACE_GO_ARCHES
 the version it prints, said beside it in version.edn; the keys name no commit: ARBACE_VERSION
 jobs, memory, windows, locks, the output the same (J2G-SPEC §4.1): GOGC GOMEMLIMIT HEAVY_MEM_GIB GATE_STEP_MEM_GIB ARBACE_HEAVY_CMD ARBACE_HEAVY_HELD ARBACE_HEAVY_SLOT ARBACE_COMPILE_GOMEMLIMIT ARBACE_GO_BUILD_PROCS
  ARBACE_PRINT_BUDGET_MB ARBACE_PRINT_GOMEMLIMIT ARBACE_PRINT_JOBS J2G_GOMEMLIMIT J2G_JOBS J2G_LOCK J2G_MEM J2G_MEM_EXIT J2G_JVM_OPTS J2G_STREAM J2G_WINDOW REPR_GO_JOBS REPR_GO_PREFETCH
  JAVAC_VENDOR_ALONE JAVAC_VENDOR_PLATFORM_JOBS JAVA_PROJECT_CHUNK JAVA_PROJECT_JDK_THREADS
 a report, a dump or a stricter refusal, a build that ends well the same: ARBACE_GO_BUILD_TIMES ARBACE_C2J_KEYED_FIELDS ARBACE_C2J_UNIT_DUMP ARBACE_C2J_UNIT_DUMP_TEXT ARBACE_PROGRAM_KEEP J2G_ANALYSIS_TIMES J2G_ASKED J2G_CLASS_TIMES
  J2G_CORE_STRICT J2G_DEFAULT_SUID_OUT J2G_SPLIT_CHECK J2G_TRACE JAVAC_EDGE_ASKED
 repr/go's own checks: REPR_GO_DUMPS REPR_GO_NATIVE_CONTROLS REPR_GO_NATIVE_REPORT REPR_GO_ROUNDTRIP_CONTROLS
 a build that says it is another, in a cache of its own: ARBACE_COVER_DIR
 javac's tool's recordings and its platform (by their own pins), its work directories: JAVAC_VENDOR_BOOTSTRAP JAVAC_VENDOR_KNOWN JAVAC_VENDOR_LIB JAVAC_VENDOR_MODULES JAVAC_VENDOR_ORACLE JRT_WORK JRT_WORK_RT PB_GENSRC REPR_JAVA_STALE_OK
 the Maven jars, by their pins: ARBACE_MAVEN_REPO JAVA_PROJECT_MAVEN_PINS
 the seed and Go's cache, by their pins and rules: ARBACE_SEED_BUILD ARBACE_SEED_CACHE ARBACE_SEED_GO ARBACE_SEED_GO_BUILD ARBACE_SEED_LINK_WAIT ARBACE_SEED_MIRROR ARBACE_SEED_OFFLINE ARBACE_SEED_PIN ARBACE_SEED_URLS
  ARBACE_GOCACHE_FREE_GIB ARBACE_GOCACHE_KEEP_MIN ARBACE_GOCACHE_MAX_GIB ARBACE_GOCACHE_MIN_GIB ARBACE_GOCACHE_TRIM_DRY GATE_CACHES_FREE_KIB GATE_CACHES_GOCACHE GATE_CACHES_GO_BUSY
 the runtime of the program that compiles, its image, times, profiles, heap and prompt: ARBACE_NO_IMAGE ARBACE_PREPARE ARBACE_IMAGE_STATS ARBACE_IMAGE_TIMES ARBACE_LOAD_TIMES ARBACE_TRACE_INIT ARBACE_CPUPROFILE ARBACE_MEMPROFILE
  ARBACE_MIN_HEAP_MB ARBACE_RLWRAP ARBACE_BOX_LAUNCHER ARBACE_BOX_STORE ARBACE_BOX_STORE_MAX ARBACE_JAVA_HOME ARBACE_LOCK_CHILD XDG_CACHE_HOME
 the shell's and the tests' machines: HOME PATH TERM TZ TMPDIR QEMU_AARCH64 TLS_SERVER_PID JRT_NO_SUCH_VARIABLE"
accounted() {  # accounted VERSION.BASH NAMES: the names in no list
  comm -23 <(printf '%s\n' $2 | LC_ALL=C sort -u) <({ lists "$1"; grep -oE '\b[A-Z][A-Z0-9_]{2,}\b' <<< "$unkeyed"; } | tr -s ' ' '\n' | LC_ALL=C sort -u) | tr '\n' ' '; }
vb=$src/bin/lib/version.bash
names=$(buildreads "$src")
[ "$(wc -w <<< "$names")" -gt 130 ] && ok "$(wc -w <<< "$names") switches read by the build's code" || bad "only $(wc -w <<< "$names") of the build's switches found (this test's own search)"
new=$(accounted "$vb" "$names"); [ -z "${new// /}" ] && ok "the builds: each in a key or harmless for a reason written here" || bad "the builds: read by the build's code, in no key and in no list of harmless ones: $new"
stale=$(comm -13 <(printf '%s\n' "$names") <(lists "$vb" | tr -s ' ' '\n' | grep . | LC_ALL=C sort -u) | tr '\n' ' ')
[ -z "${stale// /}" ] && ok "none keyed that nothing reads" || bad "arbace_switched's lists name what the build's code does not read: $stale"
both=$(comm -12 <(lists "$vb" | tr -s ' ' '\n' | grep . | LC_ALL=C sort -u) <(grep -oE '\b[A-Z][A-Z0-9_]{2,}\b' <<< "$unkeyed" | LC_ALL=C sort -u) | tr '\n' ' ')
[ -z "${both// /}" ] && ok "none both keyed and called harmless" || bad "keyed and called harmless: $both"
new=$(accounted "$vb" "$names QQZ_NEW_ROUTE"); [ "$new" = "QQZ_NEW_ROUTE " ] && ok "a new switch of the build is said" || bad "a new switch of the build: '$new'"

# arbace_switched, on a made-up checkout: rules VERSION.BASH prints a line for each rule broken
rules() {
  local r=$d/r v k0=0123 a b
  rm -rf "$r"; mkdir -p "$r/arbace/kernel" "$d/other"; echo 1 > "$r/arbace/kernel.ae"; echo 1 > "$r/arbace/kernel/x.ae"; echo 1 > "$d/other/y.ae"
  { lists "$1" | sed '1s/^/arbace_aot_switches="/;1s/$/"/;2s/^/arbace_program_switches="/;$s/$/"/'; sed -n '/^arbace_switched() {/,/^}/p; /^arbace_core_key() {/,/^}/p' "$1"; } > "$d/sw.bash"
  sw() { env -i PATH="$PATH" "${@:2}" bash -c 'root=$1; . "$2"; arbace_switched 0123 "$3"' _ "$r" "$d/sw.bash" "$1"; }  # sw WHAT [NAME=VALUE...]
  [ "$(sw program)" = $k0 ] && [ "$(sw aot)" = $k0 ] || echo "a key moved with no switch set"
  [ "$(sw program HOME=/x GOGC=100 J2G_JOBS=2)" = $k0 ] || echo "a key moved by a harmless name"
  for v in $(lists "$1"); do a=$(sw program "$v=q"); [ "$a" != $k0 ] && [ ${#a} = 64 ] && [ "$a" != "$(sw program "$v=r")" ] || echo "$v does not move the program's key"; done
  [ "$(sw aot J2G_CORE=all J2G_SOURCES=x)" = $k0 ] || echo "j2g's switch moves the compiled namespaces' key"
  [ "$(sw aot ARBACE_AOT_FILE_CHARS=9)" != $k0 ] || echo "c2j's switch does not move the compiled namespaces' key"
  a=$(sw program J2G_CORE=all); echo 2 > "$r/arbace/kernel/x.ae"; [ "$a" != "$(sw program J2G_CORE=all)" ] || echo "the kernel's sources are not in the key under J2G_CORE"
  [ "$(sw javac)" = $k0 ] && [ "$(sw javac ARBACE_C2J_CORE=0)" = $k0 ] || echo "javac's key moved with no switch set"
  [ "$(sw javac ARBACE_C2J_CORE=all)" != $k0 ] || echo "ARBACE_C2J_CORE does not move the key of javac's tool"
  [ "$(sw program)" = $k0 ] || echo "the kernel's sources move the key without J2G_CORE"
  a=$(sw program "ARBACE_PATH=$r:$d/other"); echo 2 > "$d/other/y.ae"; [ "$a" != "$(sw program "ARBACE_PATH=$r:$d/other")" ] || echo "a namespace under ARBACE_PATH is not in the key"
  # who writes a key takes the switched one: javac's tool (twice), the gate's build, its cover, the fixpoint's G1, a program, the compiled namespaces
  b=$(grep -hE 'arbace_switched "\$\((arbace_javac_key "\$root"|gate_key|program_key "\$src" "\$gotable"|arbace_aot_key "\$root")\)" (program|aot|javac)' "$src/bin/arbace-go" "$src/bin/javac-vendor" "$src/bin/lib/program.bash" | wc -l)
  [ "$b" = 7 ] || echo "$b of the 7 places that keep a build use arbace_switched"
}
out=$(rules "$vb"); [ -z "$out" ] && ok "arbace_switched: no key moves unset; each switch, the kernel under J2G_CORE and a namespace under ARBACE_PATH move it" || bad "arbace_switched: $(tr '\n' ';' <<< "$out")"
mutant() {  # mutant SED-EXPR WHAT: version.bash changed must break a rule or leave a name unaccounted
  sed -E "$1" "$vb" > "$d/mutant.bash"; if cmp -s "$vb" "$d/mutant.bash"; then bad "mutant ($2): the expression changes nothing"; return; fi
  out=$(rules "$d/mutant.bash"; accounted "$d/mutant.bash" "$names"); [ -n "${out//[[:space:]]/}" ] && ok "mutant caught: $2 ($(head -1 <<< "$out" | cut -c1-90))" || bad "mutant survives: $2"; }
mutant 's/^ J2G_CORE J2G_CORE_MARK/ J2G_CORE_MARK/' "J2G_CORE left out of the list"
mutant 's/^( *)\[ -z "\$\{J2G_CORE:-\}.*$/\1:/' "the kernel's sources left out"
mutant 's/^( *)\(IFS=:; for d in .*$/\1:/' "ARBACE_PATH's namespaces left out"
mutant 's/\[ "\$2" = aot \] \|\| names=/names=/' "j2g's switches in the compiled namespaces' key"
mutant '/"\$2" != javac/d' "the core's namespaces in javac's tool not in its key"
mutant 's/^  \[ -n "\$s" \] \|\| .*$//' "a key that moves with no switch set"

[ $fails = 0 ] && echo "switches-test: passed" || echo "switches-test: $fails failed"
[ $fails = 0 ]
