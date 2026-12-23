#!/bin/bash
# bin/gate's environment scrub keeps the names the steps declare in :env (queue 085, report 084 finding 5;
# GTS112 (b)): the frozen JVM's FROZEN_CP, FROZEN_TAG, ARBACE_ORACLE_JAR, ARBACE_ORACLE_TAG, oracle-go's
# ARBACE_ORACLE_EXPECTED and j2g-edge's J2G_FIXTURES and J2G_EDGE_WORK reach the steps whose keys hold them, where the
# scrub (queue 023) used to drop them and the keys held "unset" whatever the caller set. bin/gate's gate_keep_env,
# gate_declared_env_of and gate_scrub_env, extracted and run alone: on test/gate/steps.edn (every declared name kept,
# the names cross-checked by a plain grep of the table's one-line :env vectors), and on a fabricated table (a vector
# over two lines kept; an :env in a comment or inside a string, and an undeclared FROZEN_JAR, dropped). No executable.
# Since gate-steps-1223 (1b) also what the gate's start leaves of the caller's environment, and which of it the tree's code reads.
# By hand: test/gate/declared-env-test.bash [GATE_SCRIPT]   (another bin/gate to test, e.g. an older one's copy)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
gate=${1:-$src/bin/gate}
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
d=$(mktemp -d "$TMPDIR/declared-env-test.XXXXXX"); trap 'rm -rf "$d"' EXIT
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }
for f in gate_keep_env gate_declared_env_of steps_env_ok gate_start_env gate_env_read gate_scrub_env; do
  sed -n "/^$f() {/,/^}/p" "$gate"
done > "$d/fns.bash"
sed -n '/^gate_pin_vars="/,/"$/p; /^gate_fetch_env="/p; /^gate_env_plain="/p' "$gate" >> "$d/fns.bash"
grep -q '^gate_scrub_env() {' "$d/fns.bash" || { echo "FAIL: no gate_scrub_env in $gate"; exit 1; }

echo '{:steps []}' > "$d/steps0.edn"
# scrubbed TABLE VAR...: the variables (each set to "v") still set after gate_scrub_env with GATE_STEPS=TABLE
scrubbed() {
  local table=$1; shift
  env -i PATH="$PATH" HOME="$HOME" ARBACE_GATE_STORE="$d/store" GATE_STEPS="$table" \
    $(for v in "$@"; do printf '%s=v ' "$v"; done) \
    bash -c 'root=$1; shift; . "$0"; gate_scrub_env 2>/dev/null; for v in "$@"; do [ -n "${!v+x}" ] && echo "$v"; done' \
    "$d/fns.bash" "${tree:-$d/root}" "$@"
}

# 1. the real table: every name its steps declare in :env
want=$(grep -o ':env \[[^]]*\]' "$src/test/gate/steps.edn" | grep -o '"[^"]*"' | tr -d '"' | sort -u)
[ -n "$want" ] || bad "no :env in test/gate/steps.edn"
for n in ARBACE_FROZEN_JAVA_HOME FROZEN_CP FROZEN_TAG ARBACE_ORACLE_JAR ARBACE_ORACLE_TAG ARBACE_ORACLE_EXPECTED J2G_FIXTURES J2G_EDGE_WORK; do
  grep -qx "$n" <<< "$want" || bad "test/gate/steps.edn no longer declares $n (this test's premise)"
done
got=$(scrubbed "$src/test/gate/steps.edn" $want | sort -u)
lost=$(comm -23 <(printf '%s\n' "$want") <(printf '%s\n' "$got") | tr '\n' ' ')
if [ -z "$lost" ]; then ok "steps.edn: the $(printf '%s\n' "$want" | wc -l) declared names kept"
else bad "steps.edn: declared in :env but dropped by the scrub (their keys hold \"unset\"): $lost"; fi
got=$(scrubbed "$src/test/gate/steps.edn" FROZEN_JAR ARBACE_PATH REPR_GO_READER)
[ -z "$got" ] && ok "steps.edn: undeclared FROZEN_JAR, ARBACE_PATH, REPR_GO_READER dropped" || bad "steps.edn: kept undeclared: $got"
# the C crop's AOT route (doc/core/SPEC.md §12.10) and the other switches of ci and core-kernel that change what is compiled or judged
got=$(scrubbed "$src/test/gate/steps.edn" CI_AOT_ROUTE CI_AOT_LIB_OFF CI_NO_MUSL CI_SUBSET J2G_CORE)
[ -z "$got" ] && ok "steps.edn: ci's and j2g's switches dropped (core-kernel's never reach the gate: 1b, switches-test)" || bad "steps.edn: kept a switch no key holds: $got"

# 1b. what the gate's start leaves (gate_start_env) and which of it the tree reads (gate_env_read), in a made-up tree (the real one's
# every switch: test/bin/switches-test.bash, a step of its own, since it reads all of arbace/, go/ and jdk/)
mkdir -p "$d/new"/{bin,arbace,go,jdk,overlay,tools,test}; printf 'x=${QQZ_NEW_ROUTE:-old}\n' > "$d/new/bin/tool"; echo '(System/getenv "QQZ_FORMS")' > "$d/new/arbace/a.ae"; echo '(System/getenv "QQZ_JDK")' > "$d/new/jdk/a.ae"
got=$(root=$d/new bash -c '. "$0"; gate_env_read "$@"' "$d/fns.bash" QQZ_NEW_ROUTE QQZ_FORMS QQZ_JDK QQZ_UNREAD GOEXPERIMENT GO_EXTLINK_ENABLED BASH_ENV LD_PRELOAD MAKEFLAGS 'BASH_FUNC_f%%' SHELL LC_ALL 2>/dev/null | tr '\n' ' ')
[ "$got" = "BASH_ENV BASH_FUNC_f%% GOEXPERIMENT GO_EXTLINK_ENABLED LD_PRELOAD MAKEFLAGS QQZ_FORMS QQZ_JDK QQZ_NEW_ROUTE " ] && ok "a planted switch of each kind found, with Go's and the shell's own that no file names; a name nothing reads, SHELL and LC_ALL not" || bad "planted: '$got'"
got=$(bash -c '. "$0"; gate_declared_env=" O2J_X "; for v in "$@"; do gate_start_env "$v" && echo "$v"; done' "$d/fns.bash" BASH_ENV LD_PRELOAD MAKEFLAGS GIT_DIR CORE_KERNEL_REGS QQZ LANG O2J_Y HOME PATH ARBACE_X GATE_STEPS O2J_X HTTPS_PROXY CHEZ 2>/dev/null | tr '\n' ' ')
[ "$got" = "HOME PATH ARBACE_X GATE_STEPS O2J_X HTTPS_PROXY CHEZ " ] && ok "the gate starts with its few, the families it judges, the declared, the fetch's and the toolchains' names" || bad "the gate's start takes: '$got'"

# 1c. no file of the gate's under an empty TMPDIR (2026-12-23: this test's own run of gate_env_read without one wrote /gate-env.err): every
# use in the gate and its runner is ${TMPDIR:?}, and the function, run without one, stops and says so
got=$(grep -nE '^[^#]*\$(TMPDIR|\{TMPDIR\})/' "$gate" "${gate%/*}/lib/gate-run.bash" 2>&1 | head -3)
[ -z "$got" ] && ok "bin/gate and gate-run.bash: no file under a TMPDIR that may be empty" || bad "a bare \$TMPDIR: $got"
if [ -z "$got" ]; then   # (else the run would write under / again)
  got=$(TMPDIR= root=$d/new bash -c '. "$0"; gate_env_read QQZ_NEW_ROUTE; echo went on' "$d/fns.bash" 2>&1)
  case $got in *TMPDIR*) case $got in *"went on"*|*QQZ_NEW_ROUTE*) bad "gate_env_read goes on without a TMPDIR: $got" ;; *) ok "gate_env_read without a TMPDIR stops by name" ;; esac ;; *) bad "gate_env_read without a TMPDIR: '$got'" ;; esac
fi

# 2. a fabricated table
cat > "$d/steps.edn" <<'T'
;; :env ["ARBACE_IN_COMMENT"]
{:groups {}
 :steps
 [{:name a :cmd "echo ':env [\"ARBACE_IN_STRING\"]'; true" :env ["FROZEN_TAG"
                                                              "J2G_TWO_LINES"]}
  {:name b :cmd "true" :env-like ["ARBACE_NOT_ENV"] :summary ["\\[" 1]}]}
T
got=$(scrubbed "$d/steps.edn" FROZEN_TAG J2G_TWO_LINES | sort | tr '\n' ' ')
[ "$got" = "FROZEN_TAG J2G_TWO_LINES " ] && ok "fabricated: a vector over two lines kept" || bad "fabricated: kept '$got', wanted FROZEN_TAG J2G_TWO_LINES"
got=$(scrubbed "$d/steps.edn" ARBACE_IN_COMMENT ARBACE_IN_STRING ARBACE_NOT_ENV FROZEN_JAR FROZEN_CP | tr '\n' ' ')
[ -z "$got" ] && ok "fabricated: names in a comment, a string or another key, and undeclared ones, dropped" || bad "fabricated: kept '$got'"
got=$(scrubbed "$d/steps.edn" ARBACE_GOROOT GATE_TEST_JOBS | sort | tr '\n' ' ')
[ "$got" = "ARBACE_GOROOT GATE_TEST_JOBS " ] && ok "fabricated: gate_keep_env's own list kept" || bad "fabricated: own list: '$got'"

[ $fails = 0 ] && echo "declared-env-test: passed" || echo "declared-env-test: $fails failed"
[ $fails = 0 ]
