#!/bin/bash
# The step gate-tests reads only what it declares (audit 041, reports 055 and 059): bin/gate-tests --nested under
# strace, reduced by the audit's own reducer (test/gate/audit.awk), and every file of the checkout it opens for
# reading or executes must lie in the step's :inputs of test/gate/steps.edn (the group :lib-tools expanded here).
# The planner keys the step's arbace/ files by its load closure (test/gate/loads.edn, gate.plan/with-loads), so a file
# of arbace/ it reads must lie in that too: declared alone it would be in no key.
# Guards against passing without having looked: the trace must be there and not empty, it must hold an execve of
# bin/gate-tests and of every other test, and a canary read of an undeclared file (LICENSE.md, read by the
# traced shell) must be reported, or the trace is blind (no -f, a symlinked path, a syscall not traced).
# A process that is already traced (bin/gate --audit runs the step under strace) cannot be traced again:
# "not run", status 77, which bin/gate-tests lists as not run; the audit does this job there.
# The step gate-tests-light is not traced here (minutes more): its inputs are held by test-inputs-test, and by the audit.
# Needs strace. By hand: test/gate/gate-reads-test.bash
# needs: exe (bin/gate-tests runs bin/gate-tests under strace)
# gate-tests: alone (it runs the whole suite nested: beside the outer one and gate-tests-test's, three at once took 11.3 GiB of the 8 declared)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd -P)
tracer=$(sed -n 's/^TracerPid:[[:space:]]*//p' /proc/self/status)
if [ "${tracer:-0}" != 0 ] && [ -z "${GATE_READS_ASSUME_UNTRACED:-}" ]; then
  echo "already traced by pid $tracer: the audit holds the step to its inputs"; exit 77
fi
command -v strace > /dev/null || { echo "gate-reads-test: no strace" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
# failed_calls_out FILE COUNT: the trace without the calls that failed, as it comes; its lines counted into COUNT. An unfinished call waits
# for its result (its process's next line, or the end, lets it go), but a birth's, whose child's lines follow at once
failed_calls_out() {
  awk -v count="$2" '
    { if (!match($0, /^[0-9]+ +/)) { print; next }; r = substr($0, RLENGTH + 1); p = substr($0, 1, RLENGTH) + 0; bad = ($0 ~ / = -1 /) }
    r ~ /^<\.\.\. / { if (p in held) { if (!bad) print held[p]; delete held[p] }; if (!bad) print; next }
    p in held { print held[p]; delete held[p] }
    r ~ /<unfinished \.\.\.>$/ && r !~ /^(clone|clone3|fork|vfork)\(/ { held[p] = $0; next }
    !bad
    END { for (p in held) print held[p]; print NR > count }' "$1"
}
# its own check, on a made-up trace: a split failed open goes, a split successful one and a plain one stay
printf '%s\n' '7 openat(AT_FDCWD</r>, "/r/gate/x.ae", O_RDONLY|O_CLOEXEC <unfinished ...>' '8 openat(AT_FDCWD</r>, "/r/y", O_RDONLY) = 3</r/y>' \
  '7 <... openat resumed>) = -1 ENOENT (No such file or directory)' '9 openat(AT_FDCWD</r>, "/r/test/gate/x.ae", O_RDONLY <unfinished ...>' \
  '8 newfstatat(AT_FDCWD</r>, "/r/z", 0x1, 0) = -1 ENOENT (No such file or directory)' '9 <... openat resumed>) = 5</r/test/gate/x.ae>' > "$TMPDIR/gate-reads.$$.fx"
failed_calls_out "$TMPDIR/gate-reads.$$.fx" "$TMPDIR/gate-reads.$$.fx.n" > "$TMPDIR/gate-reads.$$.fx.out"
[ "$(grep -c . "$TMPDIR/gate-reads.$$.fx.out")" = 3 ] && [ "$(cat "$TMPDIR/gate-reads.$$.fx.n")" = 6 ] && ! grep -q -e '"/r/gate/x.ae"' -e '/r/z' "$TMPDIR/gate-reads.$$.fx.out" \
  || { echo "FAIL: the failed calls' filter on its made-up trace: $(cat "$TMPDIR/gate-reads.$$.fx.out")"; exit 1; }
rm -f "$TMPDIR/gate-reads.$$.fx" "$TMPDIR/gate-reads.$$.fx.n" "$TMPDIR/gate-reads.$$.fx.out"
trace=$TMPDIR/gate-reads.$$.strace
rm -f "$trace" "$trace.n" "$trace.paths"
# the trace goes through a FIFO to the reducer as it is written (gate-tests2-1227, as bin/gate --audit's): in a file it was 2 GB and its
# reduction after the run took as long as the run, unseen while the nested run was red. This shell holds the FIFO open (5) until strace
# has ended, so that a strace that never opens it leaves an empty trace, not a reducer that waits for ever
mkfifo "$trace" && exec 5<> "$trace" || { echo "FAIL: no FIFO $trace"; exit 1; }
{ failed_calls_out "$trace" "$trace.n" | awk -v root="$src" -f "$src/test/gate/audit.awk" > "$trace.paths"; echo "${PIPESTATUS[*]}" > "$trace.st"; } 5>&- &
reducer=$!
# --seccomp-bpf (n-gate-parts, 2026-11-19, as bin/gate --audit's): the tracees stop only on the traced calls, the same
# trace near full speed (without it the nested run took 110 of the step's 128 minutes on the night of 2026-11-17)
# (the calls that read, execute, and say whose directory it is: no stat, no write, more than half the lines of %file)
GATE_TESTS_NESTED= strace -f -qq -y -s 4096 --seccomp-bpf -e "trace=open,openat,openat2,readlink,readlinkat,execve,execveat,clone,clone3,fork,vfork,chdir,fchdir" -o "$trace" \
  bash -c 'read -r canary < "$1"; shift; exec "$@"' _ "$src/LICENSE.md" "$src/bin/gate-tests" --nested --but-light > "$TMPDIR/gate-reads.$$.out" 2>&1 5>&-; st=$?
exec 5>&-; wait "$reducer"; rm -f "$trace"
[ $st = 0 ] \
  || { echo "FAIL: bin/gate-tests under strace failed (its output kept: $TMPDIR/gate-reads.$$.out; each test's log TMPDIR/gate-tests.nested.NAME.log)"
       grep -a -A40 ' FAILED' "$TMPDIR/gate-reads.$$.out" | head -80; tail -5 "$TMPDIR/gate-reads.$$.out"; exit 1; }
[ "$(cat "$trace.st")" = "0 0" ] || { echo "FAIL: the reducer failed (the filter's and audit.awk's statuses: $(cat "$trace.st"))"; exit 1; }
[ "$(cat "$trace.n")" -gt 0 ] || { echo "FAIL: strace wrote no trace ($trace)"; exit 1; }
# (calls that failed - a lookup along the class path - read nothing). A call strace splits across two lines (another
# thread's call in between: "openat(...) <unfinished ...>", later "<... openat resumed>) = -1 ENOENT") failed too: its
# unfinished line is dropped with its result's (night 13: the loader's miss of $src/gate/crops.ae on ARBACE_PATH's
# first root, split so, was taken for a read)
[ -s "$trace.paths" ] || { echo "FAIL: the reduced trace is empty"; exit 1; }
# positive controls: bin/gate-tests and every other test of the step were executed (the light ones are gate-tests-light's)
grep -qxF "$(printf 'X\t%s' "$src/bin/gate-tests")" "$trace.paths" || { echo "FAIL: no execve of bin/gate-tests in the trace"; exit 1; }
for t in "$src"/test/gate/*-test.bash; do
  [ "$t" = "$src/test/gate/gate-reads-test.bash" ] && continue
  grep -q '^# gate-tests: light' "$t" && continue
  grep -qxF "$(printf 'X\t%s' "$t")" "$trace.paths" || { echo "FAIL: no execve of $(basename "$t") in the trace"; exit 1; }
done
# the step's inputs (the quoted strings of its :inputs vector, from steps.edn)
inputs=$(awk '/\{:name gate-tests /{f=1} f{print} f&&/:summary/{exit}' "$src/test/gate/steps.edn" | sed 's/.*:inputs//; s/:summary.*//' | grep -o '"[^"]*"' | tr -d '"')
inputs="$inputs
bin/lib/tmpdir.bash
bin/lib/renamed-env.bash
bin/lib/tools.bash
bin/lib/host.bash"
# the canary is declared for the audit (the fake-strace cases of gate-tests-test read it under bin/gate --audit's trace),
# never here: it must stay undeclared for this check
inputs=$(echo "$inputs" | grep -vx "LICENSE.md")
# planner-source-1224: what the scripts of those inputs source is in the step's key too (gate.plan/sourced, as the planner
# and the audit), so it is declared
git -C "$src" ls-files > "$trace.tracked" || { echo "FAIL: git ls-files"; exit 1; }
printf '%s\n' "$inputs" > "$trace.inputs"
cat > "$trace.sourced.ae" <<'F'
(require '[gate.plan :as p] '[arbace.string :as str])
(let [[root tracked inputs] *command-line-args*
      lines (fn [f] (remove str/blank? (str/split-lines (slurp f))))
      cache (atom {:gate.plan/sources (p/source-reading root (into {} (map (fn [f] [f ""]) (lines tracked))))})]
  (doseq [f (p/sourced {:name "gate-tests"} (mapv (fn [s] (if (str/starts-with? s "!") [false (subs s 1)] [true s])) (lines inputs)) cache)] (println f)))
F
sourced=$(root=$src; . "$src/bin/lib/tools.bash"; unset GATE_STEPS GATE_LOADS; arbace_tool -p "$src/test" "$trace.sourced.ae" "$src" "$trace.tracked" "$trace.inputs") \
  || { echo "FAIL: what the inputs' scripts source is not read"; exit 1; }
# (the control: the chain is there, or the list was not looked at)
grep -qx "bin/lib/root-guard.bash" <<< "$sourced" || { echo "FAIL: bin/lib/root-guard.bash is not among the files the inputs' scripts source"; exit 1; }
inputs="$inputs
$sourced"
undeclared=$(awk -F'\t' '$1 == "R" || $1 == "X" || $1 == "H" { print $2 }' "$trace.paths" | grep "^$src/" | sed "s|^$src/||" \
  | grep -v '^\.tmp/\|^\.git\|^target/' | LC_ALL=C sort -u | while read -r f; do
    ok=
    set -f; for i in $inputs; do   # (a rule may be a glob: test/**-test.bash)
      case $i in */) case $f in "$i"*) ok=1 ;; esac ;; *) case $f in $i) ok=1 ;; esac ;; esac
      [ "$f/" = "$i" ] && ok=1 # a declared directory's own listing
    done
    [ -n "$ok" ] || echo "$f"
  done)
# the canary must be among the undeclared, or the trace saw nothing
grep -qx "LICENSE.md" <<< "$undeclared" || { echo "FAIL: the canary read of LICENSE.md is not in the trace: the trace is blind"; exit 1; }
undeclared=$(echo "$undeclared" | grep -vx "LICENSE.md")
# arbace/'s files outside the step's load closure, which the planner leaves out of the key though :inputs names them; a made-up
# path among them is the control: it must be named, or the closure was not looked at
cat > "$trace.ae" <<'F'
(require '[gate.plan :as p] '[arbace.string :as str])
(let [[root tracked reads] *command-line-args*
      lines (fn [f] (remove str/blank? (str/split-lines (slurp f))))
      step (first (filter #(= "gate-tests" (str (:name %))) (:steps (read-string (slurp (str root "/test/gate/steps.edn"))))))
      step (p/with-loads root (into {} (map (fn [f] [f ""]) (lines tracked))) (atom {}) (p/read-loads root) step)]
  (doseq [f (lines reads) :when (not (p/in-closure? step f))] (println f)))
F
control=arbace/gate_reads_control.ae
{ awk -F'\t' '$1 == "R" || $1 == "X" || $1 == "H" { print $2 }' "$trace.paths" | grep "^$src/arbace/" | sed "s|^$src/||" \
    | LC_ALL=C sort -u | while read -r f; do [ -f "$src/$f" ] && echo "$f"; done
  echo "$control"; } > "$trace.arbace"
root=$src; . "$src/bin/lib/tools.bash"
unkeyed=$(unset GATE_STEPS GATE_LOADS; arbace_tool -p "$src/test" "$trace.ae" "$src" "$trace.tracked" "$trace.arbace" 2>&1) \
  || { echo "FAIL: the load closure not read: $(tail -1 <<< "$unkeyed")"; exit 1; }
grep -qx "$control" <<< "$unkeyed" || { echo "FAIL: the control $control is not named outside the load closure: $(head -3 <<< "$unkeyed")"; exit 1; }
unkeyed=$(grep -vx "$control" <<< "$unkeyed")
rm -f "$trace.n" "$trace.st" "$trace.paths" "$trace.ae" "$trace.arbace" "$trace.tracked" "$trace.inputs" "$trace.sourced.ae" "$TMPDIR/gate-reads.$$.out"
# (what was found, whole)
[ -z "$undeclared$unkeyed" ] || { sed 's/^/undeclared /' <<< "$undeclared"; sed 's/^/unkeyed /' <<< "$unkeyed"; } | grep ' .' > "$trace.found"
[ -z "$unkeyed" ] || echo "FAIL: files of arbace/ the step reads outside its load closure (test/gate/loads.edn's gate-tests), so in no key: $(wc -l <<< "$unkeyed"), e.g. $(head -5 <<< "$unkeyed" | tr '\n' ' ')(all: $trace.found)"
if [ -z "$undeclared$unkeyed" ]; then echo "gate-reads-test: passed (canary seen; every other file read or executed is declared)"; exit 0; fi
[ -z "$undeclared" ] || echo "FAIL: files the step reads outside its :inputs: $(echo "$undeclared" | wc -l), e.g. $(echo "$undeclared" | head -5 | tr '\n' ' ')(all: $trace.found)"
exit 1
