#!/bin/bash
# gate-budget-2-1224 (the user, 2026-12-24): the essential gate's rotation, :spread N, on a made-up tree, table and store. The planner
# (test/gate/plan.ae's spread-choice) picks the slice, names it in the key and in the plan; the runner (bin/lib/gate-run.bash) gives
# it to the step ("$GATE_SLICE") and notes the run; N keys are the N slices; then the scripts' own slices (bin/lib/slice.bash,
# bin/lib/ci/slice.bash, test/diffcheck/gen.ae): N of them are the whole list, each id once but the controls'. A minute, no build.
# Usage: test/gate/spread-test.bash
# needs: exe (the planner and gen.ae on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/gate-spread-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"

r=$t/root; mkdir -p "$r/test" "$r/bin"
printf '#!/bin/bash\nexit 0\n' > "$r/bin/tool"
echo 0 > "$r/test/input"
table() { # table CMD REST: the table with step toy's command and its other entries
  cat > "$r/test/steps.edn" <<END
{:groups {}
 :steps
 [{:name toy :phase :essential :cmd "$1" :inputs ["bin/tool" "test/input"] :hosts [] $2}
  {:name plain :phase :essential :cmd "bin/tool" :inputs ["bin/tool"] :hosts []}]}
END
}
good='bin/tool --slice \"$GATE_SLICE\"'
table "$good" ":spread 4"
echo '{}' > "$t/hosts.edn"
printf 'c0ffee\nbeef00\n' > "$t/ancestors.txt"
store=$t/store; mkdir -p "$store"
export GATE_STEPS=$r/test/steps.edn GATE_CANARY=0
plan() { # plan DIR ARGS...: the planner into DIR, the tree as it is
  local d=$1; shift; mkdir -p "$d"; cp "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  (cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$d/files.sha256"
  (cd "$here" && arbace_tool -p "$here/test" -m gate.plan plan "$r" "$d" "$store" "${@:-essential}") > "$d.out" 2>&1
}
col() { awk -F'\t' -v n="$2" -v c="$3" '$1 == n {print $c}' "$1/plan.tsv"; }
slice() { cat "$1/plan/toy.slice"; }

# 1. the choice in an empty store, by the key; the key names the slice; the plan prints it
plan "$t/a" || no "the plan: $(cat "$t/a.out")"
s=$(slice "$t/a")
h=$(( 16#$(grep -v '^spread ' "$t/a/plan/toy.inputs" | head -c -1 | sha256sum | cut -c1-8) % 4 ))
if [ "$s" = "$h/4" ]; then ok "an empty store: the slice is the material's hash's ($s)"; else no "the slice $s, the hash's $h/4"; fi
if [ "$(tail -1 "$t/a/plan/toy.inputs")" = "spread $s" ] && [ "$(col "$t/a" toy 3)" = "$(sha256sum < "$t/a/plan/toy.inputs" | cut -c1-64)" ]; then ok "the key holds the slice (spread $s)"; else no "the material: $(cat "$t/a/plan/toy.inputs")"; fi
if grep -q "toy .*slice $s (none has run, chosen by the key)" "$t/a.out"; then ok "the plan prints the slice and why"; else no "the plan's text: $(grep toy "$t/a.out")"; fi
if [ ! -e "$t/a/plan/plain.slice" ] && ! grep -q '^spread' "$t/a/plan/plain.inputs"; then ok "a step without :spread has no slice"; else no "plain has a slice"; fi

# 2. the runner: the slice in the step's environment, the run noted with its slice as its list, the pass at the key
logs=$t/a commit=c0ffee dirty=false
declare -A key
. "$here/bin/lib/gate-run.bash"
if [ "$(step_slice "$t/a" toy)" = "$s" ] && [ -z "$(step_slice "$t/a" plain)" ]; then ok "the runner reads the slice"; else no "step_slice: $(step_slice "$t/a" toy)"; fi
GATE_SLICE=$s step_env toy
case " ${senv[*]} " in *" GATE_SLICE=$s "*) ok "a step sees GATE_SLICE" ;; *) no "the step's environment: ${senv[*]}" ;; esac
passed() { # passed DIR [STATUS]: toy's run of DIR's plan noted, and when it passed its pass in the store
  logs=$1; key[toy]=$(col "$1" toy 3)
  if [ "${2:-pass}" = pass ]; then
    mkdir -p "$store/toy"; : > "$store/toy/${key[toy]}.log"; cp "$1/plan/toy.inputs" "$store/toy/${key[toy]}.inputs"
    printf '{:step "toy" :key "%s" :commit "c0ffee00" :worktree "t" :date "2026-12-24T00:00:%02dZ" :secs 10 :log-sha256 "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"}\n' \
      "${key[toy]}" "$((++sec))" > "$store/toy/${key[toy]}.edn"
  fi
  rotation_note toy "${2:-pass}"
}
sec=0
passed "$t/a"
if [ "$(cut -f3,5 "$store/_rotation/toy.runs")" = "pass	$s" ]; then ok "the run noted: pass, slice $s"; else no "the runs: $(cat "$store/_rotation/toy.runs")"; fi

# 3. the same tree: its pass holds (any slice's), nothing runs, nothing is noted
plan "$t/b"
if [ "$(col "$t/b" toy 2)" = skip ] && [ "$(slice "$t/b")" = "$s" ] && [ ! -e "$t/b/rotation/toy.rot" ]; then ok "the same inputs: skipped at the slice that passed"; else no "the same tree: $(grep toy "$t/b.out")"; fi
# ... and with --rerun the same slice again
plan "$t/b2" essential --rerun
if [ "$(col "$t/b2" toy 2)" = run ] && [ "$(slice "$t/b2")" = "$s" ]; then ok "--rerun: the slice of these inputs again"; else no "--rerun: $(grep toy "$t/b2.out")"; fi

# 4. N keys are the N slices: three more trees, the three other slices; the next tree the one that ran longest ago
seen=$s
for i in 1 2 3; do
  echo "$i" > "$r/test/input"; plan "$t/c$i"; seen="$seen $(slice "$t/c$i")"; passed "$t/c$i"
done
if [ "$(tr ' ' '\n' <<< "$seen" | sort | tr '\n' ' ')" = "0/4 1/4 2/4 3/4 " ]; then ok "four keys ran the four slices ($seen)"; else no "four keys' slices: $seen"; fi
echo 5 > "$r/test/input"; plan "$t/d"
if [ "$(slice "$t/d")" = "$s" ] && grep -q 'toy .*the least recently run' "$t/d.out"; then ok "the fifth key: the slice that ran longest ago"; else no "the fifth key: $(grep toy "$t/d.out")"; fi
# an earlier tree again: its own pass, not the fifth's slice
echo 2 > "$r/test/input"; plan "$t/e"
if [ "$(col "$t/e" toy 2)" = skip ] && [ "$(slice "$t/e")" = "$(slice "$t/c2")" ]; then ok "an earlier tree: skipped at its own slice"; else no "an earlier tree: $(grep toy "$t/e.out")"; fi

# 5. a slice that failed is the next key's, until it passes; then the rotation goes on
echo 5 > "$r/test/input"; passed "$t/d"
echo 6 > "$r/test/input"; plan "$t/f"; f=$(slice "$t/f"); passed "$t/f" fail
echo 7 > "$r/test/input"; plan "$t/g"
if [ "$(slice "$t/g")" = "$f" ] && grep -q 'toy .*its latest run failed' "$t/g.out"; then ok "a failed slice ($f) runs at the next key"; else no "after a failure: $(grep toy "$t/g.out")"; fi
passed "$t/g"; echo 8 > "$r/test/input"; plan "$t/h"
if [ "$(slice "$t/h")" != "$f" ]; then ok "it passed: another slice's turn ($(slice "$t/h"))"; else no "after its pass: $(grep toy "$t/h.out")"; fi

# 6. a run of another branch's commit, or of a dirty tree, does not count
w=$(slice "$t/h")
commit=feedface passed "$t/h" fail; dirty=true passed "$t/h" fail
echo 9 > "$r/test/input"; plan "$t/i"
if [ "$(slice "$t/i")" = "$w" ] && ! grep -q 'latest run failed' "$t/i.out"; then ok "another branch's run and a dirty tree's do not count"; else no "the runs that do not count: $(grep toy "$t/i.out")"; fi

# 7. the table's rules
refused() { # refused NAME TEXT CMD REST
  table "$3" "$4"
  if ! plan "$t/v" && grep -qF -- "$2" "$t/v.out"; then ok "refused: $1"; else no "not refused: $1: $(head -3 "$t/v.out")"; fi
}
refused ":spread 1" ":spread is an integer of 2 or more, not 1" "$good" ":spread 1"
refused ":spread without the slice in the command" 'toy: :spread without "$GATE_SLICE" in its :cmd' "bin/tool" ":spread 4"
refused "the slice in a command without :spread" 'toy: "$GATE_SLICE" in the :cmd of a step without :spread' "$good" ""
refused ":spread beside :outputs" "toy: :spread beside :outputs" "$good" ":spread 4 :outputs true"

# 8. the scripts' slices: the whole, each once but the controls' (in every slice), and the parts as the table's :spread
spread_of() { awk -v n="{:name $1 " 'index($0, n) { p = 1 } p && match($0, /:spread [0-9]+/) { print substr($0, RSTART + 8, RLENGTH - 8); exit }' "$here/test/gate/steps.edn"; }
. "$here/bin/lib/ci/slice.bash"; . "$here/bin/lib/core/named.bash"
for l in check:c-check-essential aot:c-aot-essential; do
  st=${l#*:} l=${l%:*} N=$(spread_of "$st")
  named_lines "$here/test/c/essential-$l.txt" > "$t/$l"; : > "$t/$l.all"
  for ((k = 0; k < N; k++)); do ci_slice "$k/$N" "$t/$l" "$t/$l.$k" >> "$t/$l.out" || no "$st: slice $k/$N"; grep '^ci-run/' "$t/$l.$k" >> "$t/$l.all"; done
  grep ':level :run ' "$here/test/c/controls.edn" | grep -oE '"ci-run/[^"]*"' | tr -d '"' | sort -u > "$t/$l.ctl"
  many=$(sort "$t/$l.all" | uniq -d | grep -vxFf "$t/$l.ctl")
  if [ "${N:-0}" -gt 1 ] && [ -z "$many" ] && sort -u "$t/$l".[0-9]* | cmp -s - <(sort -u "$t/$l") && [ "$(grep -xFf "$t/$l.ctl" "$t/$l.0" | wc -l)" = "$(grep -xFf "$t/$l.ctl" "$t/$l" | wc -l)" ]; then
    ok "$st: its $N slices are $(basename "essential-$l.txt"), a ci-run program once but the controls'"
  else no "$st: N=$N, twice: $many; $(cat "$t/$l.out")"; fi
done
if slice_check who 4/4 2>"$t/err" || slice_check who 1 2>"$t/err" || slice_check who "" 2>"$t/err"; then no "a slice that is none taken"; else ok "a slice that is none refused ($(cat "$t/err"))"; fi
N=$(spread_of diffcheck); : > "$t/dc"
for ((k = 0; k < N; k++)); do
  (cd "$here" && ARBACE_PATH=$here/test arbace_tool -p "$here/test" -m diffcheck.gen "$t/gen" "$k/$N") > "$t/gen.out" 2>&1 || no "diffcheck's slice $k/$N: $(tail -3 "$t/gen.out")"
  cat "$t/gen/compiled.txt" >> "$t/dc"
  [ "$(find "$t/gen/jforms" -type f | wc -l)" -gt 50 ] || no "diffcheck's slice $k/$N without the Java forms' pair"
done
(cd "$here" && arbace_tool -p "$here/test" -m diffcheck.gen "$t/gen") > "$t/gen.out" 2>&1
if [ "${N:-0}" -gt 1 ] && [ -s "$t/dc" ] && cmp -s <(sort "$t/dc") <(sort "$t/gen/compiled.txt"); then ok "diffcheck: its $N slices are Clojure's pair's $(wc -l < "$t/dc") corpora, each once, the Java forms' pair in each"; else no "diffcheck's slices: $(diff <(sort "$t/dc") <(sort "$t/gen/compiled.txt") | head -5)"; fi

echo "gate spread-test: $((n - bad)) of $n passed"
[ $bad = 0 ]
