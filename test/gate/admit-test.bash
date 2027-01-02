#!/bin/bash
# GD4 (doc/GATE-DIET-SURVEY.md, GDS13 (a), "As built: GD4"): the planner's admission by the recorded peak on a made-up table and
# store: a step's MEM column (plan.tsv's 9th, what bin/gate-lane admits it by and GATE_STEP_MEM_GIB) is the larger of its
# :mem-gib and 1.1 x its passes' largest peak (the larger of :maxrss-kib and :tree-peak-kib, up to half a GiB); DECLARED and
# DISK-GIB (the 18th and 19th) are the table's :mem-gib and :disk-gib; a step over its declaration by the margin (10% and
# 0.5 GiB) in two passes is printed UNDER with the figure to declare, one in a single pass is not; :disk-gib moves no key.
# The budget (the user's ruling of 2026-12-15; doc/GATE-SURVEY.md, "As built: the memory floor"): with GATE_MEM_BUDGET_GIB a
# step that may run and declares more is refused at plan time (exit 1, no plan.tsv, the step, its declaration and the budget
# named); one at the budget is admitted; a step over it that is skipped on its pass is not refused; without the variable (the
# planner alone) nothing is refused. gate.plan budget-check: test/gate/steps.edn, every step and part (GATE_ALL_PARTS=1, as a
# clean run plans them), within the default budget (52); its control: the table as it was before the declarations' change
# (java-compiled 58, java-interp's own 53, put back in a copy) is refused at 52, naming both and nothing else.
# Seconds, no build, no gate run. Usage: test/gate/admit-test.bash
# needs: exe (the planner on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/gate-admit-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"
r=$t/root; mkdir -p "$r/test/gate" "$r/bin"
printf '#!/bin/bash\nexit 0\n' > "$r/bin/tool"
echo 1 > "$r/test/gate/epoch"
table() { cat > "$r/test/gate/steps.edn" <<EOT
{:groups {}
 :steps
 [{:name low :mem-gib 2 :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}
  {:name high :mem-gib 8 :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}
  {:name once :mem-gib 2 :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}
  {:name bare :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}
  {:name disk :mem-gib 1 $1 :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}]}
EOT
}
table ":disk-gib 3"
(cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$t/files.sha256"
printf '{:gate "g"}\n' > "$t/hosts.edn"; : > "$t/ancestors.txt"
store=$t/store; mkdir -p "$store"
export GATE_STEPS=$r/test/gate/steps.edn GATE_CANARY=0; unset GATE_LOADS GATE_MEM_BUDGET_GIB
plan() { local d=$1; rm -rf "$d"; mkdir -p "$d"; cp "$t/files.sha256" "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  (cd "$here" && arbace_tool -p "$here/test" -m gate.plan plan "$r" "$d" "$store" full) > "$d.out" 2>&1; }
col() { awk -F'\t' -v n="$2" -v c="$3" '$1 == n {print $c}' "$1/plan.tsv"; }
# passes (at other keys: their peaks count, whatever the key): low 3.5 and 4 GiB (UNDER twice), once 5 GiB once, bare 3 GiB, high 1 GiB
p() { local d=$store/$1 k; mkdir -p "$d"; k=$(printf '%s%s' "$1" "$2" | sha256sum | cut -c1-64)
  printf '{:step "%s" :key "%s" :commit "c" :worktree "t" :date "2026-11-1%sT00:00:00Z" :secs 10 :maxrss-kib %s :tree-peak-kib %s :log-sha256 "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"}\n' "$1" "$k" "$2" "$3" "$4" > "$d/$k.edn"; : > "$d/$k.log"; }
p low 1 3670016 0; p low 2 1000 4194304; p once 1 5242880 0; p bare 1 3145728 3145728; p high 1 1048576 0
plan "$t/a" || no "the plan: $(cat "$t/a.out")"
[ "$(col "$t/a" low 9)" = 4.5 ] && [ "$(col "$t/a" low 18)" = 2 ] && ok "low: declared 2, peaks 3.5 and 4: admitted at 4.5 (1.1 x 4 up to half a GiB), DECLARED 2" || no "low: $(col "$t/a" low 9) $(col "$t/a" low 18)"
[ "$(col "$t/a" high 9)" = 8 ] && ok "high: declared 8, peak 1: admitted at its declaration" || no "high: $(col "$t/a" high 9)"
[ "$(col "$t/a" once 9)" = 5.5 ] && ok "once: a 5 GiB pass admits it at 5.5" || no "once: $(col "$t/a" once 9)"
[ "$(col "$t/a" bare 9)" = 3.5 ] && [ "$(col "$t/a" bare 18)" = - ] && ok "bare: undeclared, peak 3: admitted at 3.5 from the record alone" || no "bare: $(col "$t/a" bare 9) $(col "$t/a" bare 18)"
[ "$(col "$t/a" disk 19)" = 3 ] && [ "$(col "$t/a" low 19)" = - ] && ok "DISK-GIB: the table's :disk-gib, - without" || no "disk: $(col "$t/a" disk 19)"
grep -q 'UNDER  low: declared 2 GiB, 2 passes above it .* declare :mem-gib 5' "$t/a.out" && ok "UNDER printed for low (two passes), the figure to declare 5" || no "UNDER: $(grep UNDER "$t/a.out")"
! grep -q 'UNDER  once' "$t/a.out" && ok "not UNDER for once (one pass)" || no "once printed UNDER"
# (gate-speed-1231) mem-since: a peak from before the step's command changed admits nothing, one after it does
echo '{"once" {:since "2026-11-12T00:00:00Z"} "low" {:since "2026-11-12T00:00:00Z"}}' > "$t/since.edn"
GATE_MEM_SINCE=$t/since.edn plan "$t/s"
[ "$(col "$t/s" once 9)" = 2 ] && [ "$(col "$t/s" low 9)" = 4.5 ] && ok "mem-since: once at its declaration (its 5 GiB is older), low at 4.5 by its later peak" || no "mem-since: $(col "$t/s" once 9) $(col "$t/s" low 9) $(head -3 "$t/s.out")"
# the recorded output (the user, 2026-12-31): the largest :fs-out-kib of the passes that ran the step's command, in plan/NAME.fs-out; none for a pass
# without a number, of another command, or without its material; one recorded before passes kept it by its run's own NAME.mem, when that is that run's
out() { cat "$1/plan/$2.fs-out" 2>/dev/null || echo none; }
[ "$(cat "$t"/a/plan/*.fs-out 2>/dev/null | wc -l)" = 0 ] && grep -q '^   disk: of 5 steps that may run 0 have .* 0 larger, 5 without a record' "$t/a.out" && ok "no pass with an output: no step has a record" || no "outputs without a record: $(grep '^   disk:' "$t/a.out")"
q() { local d=$store/$1 k; k=$(printf '%s%s' "$1" "$2" | sha256sum | cut -c1-64)   # q NAME ID OUT CMD [WORKTREE]: a pass with its material
  printf '{:step "%s" :key "%s" :commit "c" :worktree "%s" :date "2026-11-1%sT00:00:00Z" :secs 10 :cpu-s 7.5 :maxrss-kib 1000 :tree-peak-kib 900%s :log-sha256 "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"}\n' \
    "$1" "$k" "${5:-t}" "$2" "${3:+ :fs-out-kib $3}" > "$d/$k.edn"; : > "$d/$k.log"; printf 'step %s\ndecl {:cmd "%s", :name %s}\n' "$1" "$4" "$1" > "$d/$k.inputs"; }
mv "$store" "$t/store.kept"; mkdir -p "$store"/{low,high,once,bare,disk} "$t/wt/.tmp/gate"
q low 1 3000 bin/tool; q low 2 5000 bin/tool; q low 3 nil bin/tool   # the largest of two, a pass not measured passed over
q high 1 2000000 bin/tool; q high 2 10 bin/tool                      # one large run is enough
q once 1 10 "bin/tool --other"                                       # another command
q bare 1 "" bin/tool "$t/wt"; q disk 1 "" bin/tool "$t/wt"           # recorded before: by their runs' .mem, disk's of another run
for n in bare disk; do printf '{:step "%s" :wall-s %s :cpu-s 7.5 :maxrss-kib 1000 :tree-peak-kib 900 :wait-s 0 :inner-wait-s 0 :fs-out-kib 77}\n' $n "$([ $n = bare ] && echo 10 || echo 11)" > "$t/wt/.tmp/gate/$n.mem"; done
plan "$t/o"
[ "$(for n in low high once bare disk; do out "$t/o" $n; done | tr '\n' ' ')" = "5000 2000000 none 77 none " ] \
  && ok "the recorded outputs: the largest pass's; none by another command's pass or another run's .mem; an older pass's by its own run's" \
  || no "the recorded outputs: $(for n in low high once bare disk; do out "$t/o" $n; done | tr '\n' ' ')"
grep -q '^   disk: of 5 steps that may run 2 have .* 1 larger (high), 2 without a record (once, disk)' "$t/o.out" && ok "the plan says which floor: 2 small, high larger, once and disk without a record" || no "the plan's line: $(grep '^   disk:' "$t/o.out")"
rm -rf "$store"; mv "$t/store.kept" "$store"
k1=$(col "$t/a" disk 3); table ":disk-gib 9"; plan "$t/b"; k2=$(col "$t/b" disk 3)
[ -n "$k1" ] && [ "$k1" = "$k2" ] && ok ":disk-gib in no key" || no ":disk-gib moved the key: $k1 $k2"
[ "$(awk -F'\t' '{print $NF}' "$t/a/plan.tsv" | sort -u)" = bin/tool ] && ok "the command still the last column" || no "the last column: $(awk -F'\t' '{print $NF}' "$t/a/plan.tsv" | sort -u)"

# the budget: high declares 8, low 2. At 8 (high exactly at the budget) the plan is made; at 7.5 high is refused, named
GATE_MEM_BUDGET_GIB=8 plan "$t/c" && [ -s "$t/c/plan.tsv" ] && ! grep -q REFUSED "$t/c.out" \
  && ok "budget 8: high (8, at the budget) admitted, the plan made" || no "budget 8: $(cat "$t/c.out")"
GATE_MEM_BUDGET_GIB=7.5 plan "$t/d"; st=$?
[ $st = 1 ] && [ ! -e "$t/d/plan.tsv" ] && grep -q 'REFUSED  high: declares :mem-gib 8 GiB (test/gate/steps.edn), over the budget of 7.5 GiB (decision run)' "$t/d.out" \
  && ! grep -q 'REFUSED  low' "$t/d.out" && grep -q '^gate plan: REFUSED: 1 step(s)' "$t/d.out" \
  && ok "budget 7.5: high (8) refused at plan time, named with its declaration and the budget, no plan.tsv; low (2) not" \
  || no "budget 7.5: status $st: $(cat "$t/d.out")"
# a step skipped on its pass at this key is not refused (it does not run): high's pass recorded at its current key
hk=$(col "$t/c" high 3)
printf '{:step "high" :key "%s" :commit "c" :worktree "t" :date "2026-11-19T00:00:00Z" :secs 10 :maxrss-kib 1048576 :tree-peak-kib 0 :log-sha256 "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"}\n' "$hk" > "$store/high/$hk.edn"; : > "$store/high/$hk.log"
GATE_MEM_BUDGET_GIB=7.5 plan "$t/e"; st=$?
[ $st = 0 ] && [ "$(col "$t/e" high 2)" = skip ] && ok "budget 7.5: high skipped on its pass is not refused" || no "skipped high: status $st, $(col "$t/e" high 2): $(grep -i 'refused\|high' "$t/e.out" | head -3)"
rm -f "$store/high/$hk".*
# the planner alone, no budget: nothing refused
plan "$t/f" && ! grep -q REFUSED "$t/f.out" && ok "no GATE_MEM_BUDGET_GIB: nothing refused" || no "no budget: $(cat "$t/f.out")"
# the real table within the default budget, every part (a clean run's plan); the table before the change refused
budget=$( (. "$here/bin/lib/mem-floor.bash"; unset GATE_MEM_BUDGET_GIB ARBACE_MEM_FLOOR_GIB; mem_budget_gib) )
(cd "$here" && unset GATE_STEPS && GATE_ALL_PARTS=1 GATE_MEM_BUDGET_GIB="$budget" arbace_tool -p "$here/test" -m gate.plan budget-check "$here") > "$t/bc.out" 2>&1; st=$?
[ $st = 0 ] && grep -q "^gate plan budget-check: [0-9]* steps and parts, 0 over the budget of $budget GiB" "$t/bc.out" \
  && ok "test/gate/steps.edn: every step and part within the budget of $budget GiB ($(grep -o '[0-9]* steps and parts' "$t/bc.out"))" || no "budget-check: status $st: $(cat "$t/bc.out")"
# (the control: the table with java-compiled's and java-interp's declarations as they were until 2026-12-17)
sed -e 's/^\(  {:name java-compiled :heavy :inner :mem-gib \)41 /\158 /' -e 's/^\(  {:name java-interp :heavy true :mem-gib \)16 /\153 /' \
  "$here/test/gate/steps.edn" > "$t/old-steps.edn"
(cd "$here" && GATE_STEPS=$t/old-steps.edn GATE_ALL_PARTS=1 GATE_MEM_BUDGET_GIB="$budget" arbace_tool -p "$here/test" -m gate.plan budget-check "$here") > "$t/bc-old.out" 2>&1; st=$?
[ $st = 1 ] && grep -q 'REFUSED  java-compiled: declares :mem-gib 58 GiB' "$t/bc-old.out" && grep -q 'REFUSED  java-interp (the step.s own, its parts beside): declares :mem-gib 53 GiB' "$t/bc-old.out" \
  && [ "$(grep -c REFUSED "$t/bc-old.out")" = 2 ] \
  && ok "control: the old declarations (java-compiled 58, java-interp's own 53) refused at $budget GiB, nothing else" || no "control: status $st: $(cat "$t/bc-old.out")"
exit $bad
