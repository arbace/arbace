#!/bin/bash
# bin/gate plans nothing with a host whose identity is empty (gate-asked-0102): the values of hosts.edn are written by printf from
# $(...), whose failure nobody asks, and "" stood in every key as that host's identity. bin/gate's own plan_inputs, the runner's part
# and the hosts' recipes stubbed.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-gate-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn=$(sed -n '/^plan_inputs() {/,/^}/p' "$here/bin/gate")
[ -n "$fn" ] || { echo "FAIL no plan_inputs in bin/gate"; exit 1; }
# inputs TEXT OUTCOME: plan_inputs with TEXT written as hosts.edn, its first part ending OUTCOME
inputs() ( root=$here
  gate_oracle_only_hosts() { :; }; gate_host_ids() { :; }; gate_plan_inputs_base() { printf '%s' "$text" > "$1/hosts.edn"; return "$out"; }
  text=$1 out=$2; eval "${3:-$fn}"; plan_inputs "$t" ) > "$t/out" 2>&1
if inputs $'{:gate "a"\n :gcc "none"}' 0; then ok "every host with an identity: planned"; else no "whole hosts refused: $(cat "$t/out")"; fi
if inputs $'{:gate "a"\n :prog-units "pending" :prog-rest ""\n :go "b"}' 0; then no "an empty identity: planned"
elif grep -q ':prog-rest ""' "$t/out"; then ok "an empty identity: refused by its host's name"; else no "refused otherwise: $(cat "$t/out")"; fi
if inputs '' 0 || inputs '{:gate "a"}' 1; then no "no hosts.edn, or the first part failed: planned"; else ok "the hosts' file without a line, or its making failed: refused"; fi
was=$(sed '/^  e=/,/^  \[ -s/d' <<< "$fn")
if [ "$was" != "$fn" ] && inputs '{:go ""}' 0 "$was"; then ok "control: without the question, planned"; else no "the control: $(cat "$t/out")"; fi
# a git status that fails is no clean tree (bin/gate's own statements, and bin/night's), and the crops' pins' list that could not be made no
# list of none
stmt() { sed -n "$1" "$2"; }
main=$(stmt '/^dirty=\$(git status/,/^\[ -z "\$dirty" \]/p' "$here/bin/gate")
clean=$(stmt '/^  st=\$(git status --porcelain/,/^  \[ -z "\$st" \]/p' "$here/bin/gate" | sed '$d')
night=$(stmt '/^changed=\$(git status/,/^\[ -z "\$changed" \]/p' "$here/bin/night")
jdk=$(stmt '/^      dirty=\$(git --no-optional-locks/p' "$here/bin/gate")
[ -n "$main" ] && [ -n "$clean" ] && [ -n "$night" ] && [ -n "$jdk" ] || { echo "FAIL a question of git status is not where this test looks"; exit 1; }
# asked GIT-SAYS GIT-STATUS TEXT: TEXT run with a git that says and ends so; what it leaves in dirty, its words in t/out
asked() { ( git() { printf '%s' "$says1"; [ "$st1" = 0 ] || echo "fatal: planted" >&2; return "$st1"; }; say() { echo "$*"; }
  says1=$1 st1=$2 night=1 dirty=; f() { eval "$1"; }; f "$3" > "$t/out" 2>&1 || exit 9; printf '%s' "$dirty" ); }
d=$(asked "" 0 "$main"); [ "$d" = false ] && ok "bin/gate: git says nothing and ends 0: a clean tree" || no "a clean tree: $d $(cat "$t/out")"
d=$(asked " M a" 0 "$main"); [ "$d" = true ] && ok "bin/gate: git names a change: not clean" || no "a changed tree: $d"
if d=$(asked "" 128 "$main"); then no "bin/gate: git status failed: taken for $d"; else grep -q 'refused: git status failed.*planted' "$t/out" && ok "bin/gate: git status failed: refused" || no "refused otherwise: $(cat "$t/out")"; fi
if asked "" 0 "$clean" > "$t/o2"; then ok "bin/gate --clean: git says nothing: on"; else no "--clean: $(cat "$t/out")"; fi
if asked "" 128 "$clean" > "$t/o2"; then no "bin/gate --clean: git status failed: on"; else ok "bin/gate --clean: git status failed: refused"; fi
if asked "" 0 "$night" > "$t/o2"; then ok "bin/night: a clean tree: on"; else no "night: $(cat "$t/out")"; fi
if asked "" 128 "$night" > "$t/o2"; then no "bin/night: git status failed: on"; else grep -q 'git status failed' "$t/out" && ok "bin/night: git status failed: not started" || no "night refused otherwise: $(cat "$t/out")"; fi
d=$(asked "" 128 "$jdk"); case $d in "git status failed"*) ok "jdk26u's tree: git status failed: said as a change" ;; *) no "jdk26u's tree: git status failed: ${d:-clean}" ;; esac
fn=$(stmt '/^  gate_crop_pins_list "\${GATE_STEPS/,/|| {/p' "$here/bin/gate"); [ -n "$fn" ] || { echo "FAIL the crops' pins' list is not where this test looks"; exit 1; }
pins() { ( gate_crop_pins_list() { return "$1"; }; root=$here pt=$t st=0; eval "${fn/gate_crop_pins_list /gate_crop_pins_list $1 }"; exit $st ) > "$t/out" 2>&1; }
pins 0 && ok "the crops' pins' list made: no failure of its own" || no "the list made: $(cat "$t/out")"
if pins 2; then no "the crops' pins' list not made: passed"; else grep -q 'pins: FAILED: the gated crops' "$t/out" && ok "the crops' pins' list not made: FAILED" || no "otherwise: $(cat "$t/out")"; fi
# a step that ends 0 has a line of its :summary that isn't itself a FAIL (bin/lib/gate-run.bash's summary_held)
fn=$(sed -n '/^summary_held() {/,/^}/p' "$here/bin/lib/gate-run.bash"); [ -n "$fn" ] || { echo "FAIL no summary_held in bin/lib/gate-run.bash"; exit 1; }
held() ( declare -A sum_re; sum_re[s]=$1 logs=$t; printf '%s\n' "$2" > "$t/s.log"; eval "${3:-$fn}"; summary_held s )
held '^core|^   FAIL' $'core.x: 5 of 5\n   FAIL a control, as it must' && ok "a verdict's line beside a FAIL line: held" || no "a verdict's line: not held"
held 'ok|equal|control|FAIL' 'FAILURES: 0 of 12, all ok' && ok "a line that only begins like FAIL: held" || no "FAILURES: 0: not held"
held - 'nothing' && ok "no :summary: held" || no "no :summary: not held"
if held '^core|^   FAIL' $'start\n   FAIL core.x: no program judged'; then no "a FAIL line alone: held"; else ok "a FAIL line alone, the status 0: not held"; fi
if held '^repr|^FAIL' 'FAILED: the list is empty'; then no "a FAILED line alone: held"; else ok "a FAILED line alone: not held"; fi
if held '^core|^   FAIL' 'nothing said'; then no "no line: held"; else ok "no line of it: not held"; fi
# the runner's status line names what a step left out (bin/lib/gate-run.bash's unjudged)
fn=$(sed -n '/^unjudged() {/,/^}/p' "$here/bin/lib/gate-run.bash"); eval "$fn"
says() { printf '%s\n' "$1" > "$t/s.log"; logs=$t unjudged s; }
if [ "$(says $'all 5 pass\nnot judged: a.c: no gcc here\nnot judged: b.c: no gcc here')" = "; NOT JUDGED, 2: a.c: no gcc here" ]; then
  ok "a step that left two items out: said in its status line"; else no "left out: $(says 'not judged: a.c: no gcc here')"; fi
if [ -z "$(says $'ok   another control not judged: b\nskip (3): no strace\n  not judged: c: d\n5 of 5 pass')" ]; then
  ok "other words, or the same not at a line's start: no word of it"; else no "other words, and said so"; fi
echo "fail-open-gate-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
