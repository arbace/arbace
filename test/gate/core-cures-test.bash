#!/bin/bash
# The core steps' review (core-steps-1222, doc/core/SPEC.md §37.4): steps that could exit 0 without judging, each cure with
# its planted control, run small on stub lists, never on the corpora:
#  P1 core-kernel-flat: a units' run that died (no units.tsv), an empty list, fewer rows than programs fail flat_units_whole;
#     arbace.kernel.flat results fails on no program judged, and under --hold on a missing record, a count moved, or a
#     not-built program the record does not list (and passes on its record, and on a not-built one it lists)
#  P2 core-wasm: the whole testsuite's record required and held, all of it, the refused counts included (wasm_record_hold):
#     no record, a refused count moved, no module fail; core-wasm's and core-kernel-flat's inputs name their records
#  P3 core-managed-compile-python: the essential verb's judge (mp_judged): a throw, no rows.tsv, no program judged fail, an
#     earlier run's rows never read (cleared before the judge)
#  P4 core-java-klass: a skip under the gate (GATE_OUT set) fails unless the step's CORE_KERNEL_SKIPS lists it (klass_skip)
#  P5 core-bound and core-bound-worlds: the steps name the worlds; bound-sample's bound_worlds_whole fails a world without its .expect and an .expect
#     without its part
#  F5 the managed compilers: managed-compile makes si's module itself (bin/si aot-module) and builds under si's lock;
#     managed-ocaml makes oi's library and driver itself and holds their locks shared; managed-python holds pycore's
#     build lock shared; managed-haskell haskell-build's, its images the core's own; a failed make fails the build
#  R33 (leftovers-1222 row 33 and its review) a timeout is timeout's own line in a file of its own (bin/lib/budget-run.bash):
#     budget_run on a stub whose last error line has no newline, one that prints timeout's words and exits 124, one that
#     exits 124, one whose grandchild holds the output; the core's runners (bin/core-kernel's flat_one, nat_one and llvm_run1,
#     llvm-direct's llvm_run1, cgo_run, c2r_run_keep, python-run's py_side; llvm-native's run1 and native-exe's exe_end, whose
#     budgets are fixed, on the 124s alone) on those stubs; the error output as the program wrote it; and every runner that
#     read 124 for a timeout (the core's and llvmi, pyi, rsi, cppi --aot, ci's record-ref, rv64i-torture) through budget_run
#     (and core-kernel's nat_live, native-exe's volsig runs, rv64i-torture's eval runs: a program's own 124 not a stop)
#  K1 (sealed-read-1223) core-kernel flat-build: a source written during the build is refused, never kept under the key asked before it
#  N  (judges-named-1223, SPEC.md §37.7) a run that names items fails for each name it did not judge, by that name: c_list --only
#     (the plan), llvm --only, wasm_scripts (.., absolute, a script the testsuite lacks), asm-flat-real --only, bound-diff of no seed,
#     no family or a family of none, flat-diff of a family of none or of no program
# Seconds, no build, no gate run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "core-cures-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/core-cures-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
root=$here; . "$here/bin/lib/tools.bash"
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }  # a shell function's text, to be run alone

# ---- P1: core-kernel-flat
eval "$(fn flat_units_whole "$here/bin/core-kernel")"
fw=$t/flat; mkdir -p "$fw"
printf 'a/1.c\tb\tc99\t\t\na/2.c\tb\tc99\t\t\n' > "$fw/list.tsv"
flat_units_whole "$fw" > "$t/o" && no "P1: no units.tsv (the units' run died) passed" || ok "P1: no units.tsv fails: $(cat "$t/o")"
printf 'a/1.c\tok\t5\n' > "$fw/units.tsv"
flat_units_whole "$fw" > "$t/o" && no "P1: one row for two programs passed" || ok "P1: fewer rows than programs fail"
printf 'a/1.c\tok\t5\na/2.c\trefused: x\t6\n' > "$fw/units.tsv"
flat_units_whole "$fw" > "$t/o" && ok "P1: a row a program passes (a not-built one left to the record)" || no "P1: the whole units' rows failed: $(cat "$t/o")"
: > "$fw/list.tsv"
flat_units_whole "$fw" > "$t/o" && no "P1: an empty list passed" || ok "P1: an empty list fails"

# results on a made-up root: the classes and the record
fr=$t/root; mkdir -p "$fr/test/core/kernel"
echo '[]' > "$fr/test/core/flat-divergences.edn"
row() { printf '%s\t%s\tok\tok\tgcc\t0.1\t0.2\t10\t20\t%s\n' "$1" "$2" "${3:-}"; }
results() { (cd "$here" && arbace_tool -p "$here/test" -m arbace.kernel.flat results "$fr" "$1" 1 "${@:2}") > "$t/r.out" 2>&1; }
: > "$t/none.tsv"
results "$t/none.tsv" && no "P1: no program judged passed" || { grep -q 'FAIL no program judged' "$t/r.out" && ok "P1: no program judged fails" || no "P1: $(cat "$t/r.out")"; }
{ row x/1.c equal; row x/2.c equal; } > "$t/two.tsv"
results "$t/two.tsv" --hold && no "P1: --hold without a record passed" || { grep -q 'FAIL no record' "$t/r.out" && ok "P1: --hold without a record fails, naming --record" || no "P1: $(cat "$t/r.out")"; }
results "$t/two.tsv" --record && [ -f "$fr/test/core/kernel/flat-results.edn" ] && ok "P1: --record writes the record" || no "P1: --record: $(cat "$t/r.out")"
results "$t/two.tsv" --hold && ok "P1: the run its record holds passes" || no "P1: held to its own record: $(cat "$t/r.out")"
row x/1.c equal > "$t/one.tsv"
results "$t/one.tsv" --hold && no "P1: a program fewer passed" || ok "P1: a program fewer fails the hold"
{ row x/1.c equal; row x/2.c not-built "refused: k"; } > "$t/nb.tsv"
results "$t/nb.tsv" --hold && no "P1: a not-built program the record does not list passed" || ok "P1: a not-built program the record does not list fails"
results "$t/nb.tsv" --record > /dev/null; grep -q ':not-built-ids \["x/2.c"\]' "$fr/test/core/kernel/flat-results.edn" \
  && ok "P1: the record lists its not-built programs" || no "P1: the record: $(cat "$fr/test/core/kernel/flat-results.edn")"
results "$t/nb.tsv" --hold && ok "P1: a not-built program the record lists passes" || no "P1: listed not-built: $(cat "$t/r.out")"
results "$t/one.tsv" && ok "P1: a part (no --hold) is not held" || no "P1: a part held: $(cat "$t/r.out")"

# ---- P2: core-wasm
eval "$(fn wasm_record_body "$here/bin/core-kernel")"; eval "$(fn wasm_record_hold "$here/bin/core-kernel")"
printf 't/a.wast#0\tpass\t\nt/a.wast#1\trefused\tsimd\nt/b.wast#0\trefused\tgc\n' > "$t/w.tsv"
rec=$t/wasm-results.edn
wasm_record_hold "$(wasm_record_body "$t/w.tsv")" "$rec" > "$t/o" && no "P2: the whole testsuite without a record passed" \
  || { grep -q 'FAIL no record' "$t/o" && ok "P2: no record fails, naming --record" || no "P2: $(cat "$t/o")"; }
{ echo ';; a comment'; wasm_record_body "$t/w.tsv"; } > "$rec"
grep -q ':refused {:gc 1 :simd 1}' "$rec" && ok "P2: the refused classes counted, sorted" || no "P2: the body: $(cat "$rec")"
wasm_record_hold "$(wasm_record_body "$t/w.tsv")" "$rec" > "$t/o" && ok "P2: the run its record holds passes" || no "P2: $(cat "$t/o")"
printf 't/a.wast#0\trefused\tsimd\nt/a.wast#1\trefused\tsimd\nt/b.wast#0\trefused\tgc\n' > "$t/w2.tsv"
wasm_record_hold "$(wasm_record_body "$t/w2.tsv")" "$rec" > "$t/o" && no "P2: a pass now refused passed" || ok "P2: a pass now refused (a refused count moved) fails"
: > "$t/w0.tsv"
wasm_record_hold "$(wasm_record_body "$t/w0.tsv")" "$rec" > "$t/o" && no "P2: no module passed" || ok "P2: no module judged fails the hold"
# the records the held verbs read are their steps' inputs (leftovers-1222 row 36: core-wasm's lacked wasm-results.edn, so a
# change to the record kept the step's key): the step's declaration, its {:name line and its continuation lines (three spaces in),
# names the record. One awk, no pipe (the review of gate-rows-1222, finding 3: busybox awk writes a line at a time, so `awk | grep
# -q` under pipefail failed when grep's early exit killed awk; the range also ran on to the next step's name, the file's rest)
step_reads() { # STEPS STEP PATH: STEP of STEPS names PATH among its strings, or a directory ("DIR/") that holds it (as core-wasm has)
  awk -v s="$2" -v r="$3" '/^  \{:name / { on = ($2 == s) } on && !/^  \{:name / && !/^   / { on = 0 }
    on { n = split($0, q, "\""); for (i = 2; i <= n; i += 2) if (q[i] == r || (q[i] ~ /\/$/ && index(r, q[i]) == 1)) f = 1 } END { exit !f }' "$1"
}
for sr in core-wasm:test/core/kernel/wasm-results.edn core-kernel-flat:test/core/kernel/flat-results.edn; do
  step_reads "$here/test/gate/steps.edn" "${sr%%:*}" "${sr#*:}" \
    && ok "P2: ${sr%%:*}'s inputs hold ${sr#*:}" || no "P2: ${sr%%:*}'s inputs lack its record ${sr#*:}"
done
# its controls: another directory, the directory without its slash, the record in the next step alone
printf '  {:name a :phase :full\n   :inputs ["bin/" "test/x/y"]}\n  {:name b :inputs ["test/x/y/"]}\n' > "$t/steps.edn"
step_reads "$t/steps.edn" a test/x/y/r.edn && no "P2: a step without its record passed" || ok "P2: a step whose inputs lack its record fails"
step_reads "$t/steps.edn" b test/x/y/r.edn && ok "P2: a step whose input is the record's directory passes" || no "P2: the record's directory not taken"

# ---- P3: core-managed-compile-python's essential (bin/lib/core/managed-python)
eval "$(fn mp_judged "$here/bin/lib/core/managed-python")"
jw=$t/mp; mkdir -p "$jw"
printf 'a.py\tequal\tpass\n' > "$jw/rows.tsv"   # an earlier run's rows, left behind
printf 'Execution error (NullPointerException) at arbace.kernel.python/run-judge (python.ae:800).\nboom\n' > "$jw/judge.err"
mp_judged "$jw" > "$t/o" && no "P3: a judge that threw passed on an earlier run's rows" || ok "P3: a judge that threw fails, whatever rows.tsv holds"
: > "$jw/judge.err"; rm -f "$jw/rows.tsv"
mp_judged "$jw" > "$t/o" && no "P3: no rows.tsv passed" || ok "P3: no rows.tsv fails"
: > "$jw/rows.tsv"
mp_judged "$jw" > "$t/o" && no "P3: no program judged passed" || ok "P3: no program judged (an empty list) fails"
printf 'a.py\tequal\tpass\n' > "$jw/rows.tsv"
mp_judged "$jw" > "$t/o" && ok "P3: this run's rows pass to the count" || no "P3: $(cat "$t/o")"
awk '/rm -f "\$w\/rows.tsv" "\$w\/judge.err"/ { r = NR } /run-judge/ && r && !j { j = NR } END { exit !(r && j > r) }' "$here/bin/lib/core/managed-python" \
  && ok "P3: the essential verb clears rows.tsv and judge.err before its judge" || no "P3: managed-python does not clear rows.tsv before run-judge"
# the sweep's one more: managed-haskell's judge, its count line run on no rows and on one
mhj=$(grep "managed-haskell judge: " "$here/bin/lib/core/managed-haskell" | grep '^ *awk' | sed 's/; exit ;;$//')
mkdir -p "$t/mh"; wk=$t/mh; : > "$wk/rows.tsv"
(eval "$mhj") > "$t/o" && no "P3: managed-haskell's judge passed with no program judged" || ok "P3: managed-haskell's judge fails on no program judged"
printf 'samples/Hello\tequal\t-\t-\t1\n' > "$wk/rows.tsv"
(eval "$mhj") > "$t/o" && ok "P3: managed-haskell's judge passes one equal program" || no "P3: managed-haskell's judge: $(cat "$t/o")"

# ---- P4: core-java-klass's skip (bin/lib/core/java-klass)
eval "$(fn klass_skip "$here/bin/lib/core/java-klass")"
(unset GATE_OUT CORE_KERNEL_SKIPS; klass_skip klass:permits "no permits here") > "$t/o" && grep -q '^skip klass:permits' "$t/o" \
  && ok "P4: outside the gate a skip is a skip line" || no "P4: outside the gate: $(cat "$t/o")"
(GATE_OUT=$t/out; unset CORE_KERNEL_SKIPS; klass_skip klass:permits "no permits here") > "$t/o" && no "P4: an unlisted skip under the gate passed" \
  || { grep -q '^FAIL klass:permits' "$t/o" && ok "P4: under the gate an unlisted skip fails" || no "P4: $(cat "$t/o")"; }
(GATE_OUT=$t/out CORE_KERNEL_SKIPS="klass:other"; klass_skip klass:permits "x") > /dev/null && no "P4: a skip listed under another name passed" || ok "P4: only the name listed is allowed"
(GATE_OUT=$t/out CORE_KERNEL_SKIPS="klass:permits"; klass_skip klass:permits "x") > /dev/null && ok "P4: a skip the step lists passes" || no "P4: a listed skip failed"
grep -E '^  \{:name core-java-klass ' -A2 "$here/test/gate/steps.edn" | grep -q 'CORE_KERNEL_SKIPS=klass:permits bin/core-kernel java-klass controls' \
  && ok "P4: core-java-klass's command lists klass:permits, its reason in the step's comment" || no "P4: core-java-klass lists no skip"

# ---- P5: core-bound's worlds (bin/lib/core/bound-sample)
eval "$(fn bound_worlds_whole "$here/bin/lib/core/bound-sample")"
bw=$(sed -n 's/^bound_worlds="\(.*\)"$/\1/p' "$here/bin/lib/core/bound-sample")
bd=$t/bound; mkdir -p "$bd"; for w in $bw; do : > "$bd/$w.expect"; done
bound_worlds_whole "$bd" "$bw" > "$t/o" && ok "P5: every world with its .expect passes ($bw)" || no "P5: $(cat "$t/o")"
w1=${bw%% *}; mv "$bd/$w1.expect" "$t/kept.expect"
bound_worlds_whole "$bd" "$bw" > "$t/o" && no "P5: a world without its .expect passed" || ok "P5: a world without its .expect fails ($w1)"
mv "$t/kept.expect" "$bd/$w1.expect"; : > "$bd/unnamed.expect"
bound_worlds_whole "$bd" "$bw" > "$t/o" && no "P5: an .expect without its part passed" || ok "P5: an .expect without its part fails"
bound_worlds_whole "$here/test/core/bound" "$bw" > "$t/o" && ok "P5: the checkout's test/core/bound is whole" || no "P5: the checkout: $(cat "$t/o")"
# core-bound's and core-bound-worlds' (cr8-hs-1222: the worlds on pyi and hsi)
c=$(sed -nE 's/^   :cmd "(bin\/core-kernel bound && )?bin\/core-kernel bound-sample ([^"&]*)( && [^"]*)?"$/\2/p' "$here/test/gate/steps.edn"); miss=
for w in $bw; do [[ " ${c//$'\n'/ } " == *" $w "* ]] || miss+=" $w"; done
[ -n "$c" ] && [ -z "$miss" ] && ok "P5: the steps' bound-sample commands name every world" || no "P5: the steps' bound-sample commands lack:${miss:- their parts}"

# ---- F5: the managed compilers make the other crops' builds they use, and hold their locks
fr5=$t/f5; mkdir -p "$fr5/bin" "$fr5/si/aot/mod" "$fr5/oi/bin" "$fr5/mow"
cat > "$fr5/bin/si" <<'S'
#!/bin/bash
echo "si $*" >> "$(dirname "$0")/../calls"
[ "$1" = aot-module ] && [ -z "${STUB_FAIL:-}" ] || exit 1
mkdir -p "$(dirname "$0")/../si/aot/mod/scmaot/psyntax"; : > "$(dirname "$0")/../si/aot/mod/go.mod"
S
cat > "$fr5/bin/oi" <<'S'
#!/bin/bash
echo "oi $*" >> "$(dirname "$0")/../calls"; [ -z "${STUB_FAIL:-}" ]
S
chmod +x "$fr5/bin/si" "$fr5/bin/oi"
eval "$(fn mc_aot_module "$here/bin/lib/core/managed-compile")"
held() { ! flock -n -x "$1" true; }   # another process cannot take LOCK exclusive
( root=$fr5 aot_mod=$fr5/si/aot/mod light_dir=$fr5/si; mc_aot_module; [ -f "$aot_mod/go.mod" ] && held "$light_dir/si.lock" ) \
  && grep -qx 'si aot-module' "$fr5/calls" && ok "F5: managed-compile makes si's module itself (bin/si aot-module) and builds under si's lock" \
  || no "F5: managed-compile's module: $(cat "$fr5/calls" 2>&1)"
rm -rf "$fr5/si/aot/mod" "$fr5/calls"; mkdir -p "$fr5/si/aot/mod"
( root=$fr5 aot_mod=$fr5/si/aot/mod light_dir=$fr5/si; export STUB_FAIL=1; mc_aot_module ) > /dev/null 2>&1 \
  && no "F5: a failed bin/si aot-module passed" || ok "F5: a failed bin/si aot-module fails the build"
eval "$(fn mo_oi "$here/bin/lib/core/managed-ocaml")"
mo_die() { echo "managed-ocaml: $1"; exit 1; }
rm -f "$fr5/calls"
( root=$fr5 oi=$fr5/oi mow=$fr5/mow; unset MO_OI_HELD; mo_oi driver; held "$oi/stdlib.lock" && held "$oi/bin/oi.lock" ) \
  && [ "$(cat "$fr5/calls")" = "$(printf 'oi stdlib\noi build')" ] && ok "F5: managed-ocaml's sample makes oi's library and driver itself and holds their locks" \
  || no "F5: managed-ocaml's oi: $(cat "$fr5/calls" 2>&1)"
( root=$fr5 oi=$fr5/oi mow=$fr5/mow; export STUB_FAIL=1; unset MO_OI_HELD; mo_oi driver ) > /dev/null 2>&1 \
  && no "F5: a failed bin/oi passed" || ok "F5: a failed bin/oi stdlib or build fails managed-ocaml"
awk '/py_env$/ { e = NR } /flock -s 5/ && e && NR > e { f = 1 } END { exit !f }' "$here/bin/lib/core/managed-python" \
  && ok "F5: managed-python holds pycore's build lock shared after python-build --ensure" || no "F5: managed-python takes no lock on pycore's module"
sed -n '/^mh_runtime() {/,/^}/p' "$here/bin/lib/core/managed-haskell" | awk '/^  hs_env$/ { e = NR } /flock -s 4/ && e && NR > e { f = 1 } END { exit !f }' \
  && ok "F5: managed-haskell holds haskell-build's lock shared after hs_env" || no "F5: managed-haskell takes no lock on haskell-build's module"
grep -q '^  HS_IMAGE=${CORE_HASKELL_IMAGE:-$hs_store/image}$' "$here/bin/lib/core/haskell-run" \
  && ok "F5: the core's Haskell images its own (.tmp/core-haskell/image), not hsi's" || no "F5: the core's Haskell images are another crop's"

# ---- R33: a timeout by timeout's own line in its own file, never a program's 124 or text (leftovers-1222 row 33, its review)
r33=$t/r33; mkdir -p "$r33/out" "$r33/py" "$r33/nat"
stub() { printf '#!/bin/bash\n%s\n' "$2" > "$r33/$1"; chmod +x "$r33/$1"; }
stub own 'echo own >&2; exit 124'                                      # a status 124 of the program's own
stub slow 'exec sleep 30'                                              # past its budget
stub partial 'printf partial >&2; exec sleep 30'                       # past its budget, its last line without a newline
stub forge 'echo "timeout: sending signal TERM to command x" >&2; exit 124'   # timeout's words, then 124, its own
stub grand '(sleep 30) & exec sleep 30'                                # past its budget, a grandchild holding the output
: > "$r33/args.tsv"; : > "$r33/f"
# budget_run itself (bin/lib/budget-run.bash): STUB WANT [ERR-WANT]
. "$here/bin/lib/budget-run.bash"
rb_case() {
  local s0 got e; s0=$(date +%s)
  got=$(budget_run st 1 "$r33/rb.err" "$r33/$1" < /dev/null; echo "$st"); e=$(cat "$r33/rb.err")
  if [ "$got" = "$2" ] && [ "$e" = "${3-}" ] && [ $(( $(date +%s) - s0 )) -lt 10 ]; then ok "R33: budget_run, $1: $2${3:+, its error output whole}"
  else no "R33: budget_run, $1: '$got' (want $2), error output '$e', $(( $(date +%s) - s0 )) s"; fi
}
rb_case partial timeout partial
rb_case forge 124 'timeout: sending signal TERM to command x'
rb_case own 124 own
rb_case grand timeout
o=$(budget_run st 1 - "$r33/partial" < /dev/null; echo " $st")
[ "$o" = "partial timeout" ] && ok "R33: budget_run, ERR -: the program's error output with its output, timeout's apart" || no "R33: budget_run, ERR -: '$o'"
ls "$TMPDIR" | grep -q '^budget-run\.' && no "R33: budget_run left its file of timeout's words in TMPDIR" || ok "R33: budget_run leaves no file of its own"
# r33_case WHAT STATUS-WANTED STATUS-GOT ERR-FILE ERR-WANT: the status, and the program's error output as it wrote it
r33_case() {
  if [ "$3" = "$2" ] && [ "$(cat "$4" 2>&1)" = "$5" ]; then ok "R33: $1: $2"
  else no "R33: $1: status '$3', not $2; error output '$(cat "$4" 2>&1)', not '$5'"; fi
}
want() { case $1 in own) echo 124 ;; forge) echo 124 ;; *) echo timeout ;; esac; }
werr() { case $1 in own) echo own ;; forge) echo 'timeout: sending signal TERM to command x' ;; partial) echo partial ;; esac; }
for p in own slow partial forge; do
  # flat_one MODE... FILE BUDGET and nat_one BUDGET ARG... (bin/core-kernel): STATUS first, the fault line fourth
  st=$( eval "$(fn flat_one "$here/bin/core-kernel")"; flat_exe=$r33/$p; flat_one --run "$r33/f" 1 | cut -f1 )
  r33_case "core-kernel's flat_one, $p" "$(want $p)" "$st" /dev/null ""
  st=$( eval "$(fn nat_one "$here/bin/core-kernel")"; flat_exe=$r33/$p; nat_one 1 "$r33/f" | cut -f1 )
  r33_case "core-kernel's nat_one, $p" "$(want $p)" "$st" /dev/null ""
  # llvm_run1 ID BUDGET EXE MODE... (bin/core-kernel and bin/lib/core/llvm-direct): STATUS in column 2, the first error line in 7
  for src in "$here/bin/core-kernel" "$here/bin/lib/core/llvm-direct"; do
    line=$( eval "$(fn llvm_run1 "$src")"; LLVM_ARGS=$r33/args.tsv LLVM_FILE=$r33/f LLVM_OUT=$r33/out; llvm_run1 x 1 "$r33/$p" )
    cut -f7 <<< "$line" > "$r33/err1"
    r33_case "${src#$here/}'s llvm_run1, $p" "$(want $p)" "$(cut -f2 <<< "$line")" "$r33/err1" "$(werr $p)"
  done
  # cgo_run ID EXE... (bin/lib/core/cgo) and c2r_run_keep ID OUT CMD... (bin/lib/core/c2r), the budget ci_budget's
  st=$( eval "$(fn cgo_run "$here/bin/lib/core/cgo")"; ci_budget() { echo 1; }; cgo_run x "$r33/$p" | cut -f1 )
  r33_case "cgo_run, $p" "$(want $p)" "$st" /dev/null ""
  st=$( eval "$(fn c2r_run_keep "$here/bin/lib/core/c2r")"; eval "$(fn c2r_unaddr "$here/bin/lib/core/c2r")"; ci_budget() { echo 1; }
        c2r_run_keep x "$r33/keep" "$r33/$p" | cut -f1 )
  r33_case "c2r_run_keep, $p" "$(want $p)" "$st" "$r33/keep.err" "$(werr $p)"
  # py_side D NAME UNITS IR (bin/lib/core/python-run): D/NAME.rc, D/NAME.err
  ( eval "$(fn py_side "$here/bin/lib/core/python-run")"; PYW=$r33/py py_store=$r33/py PY_LIB=$r33/py PY_EXE=$ARBACE_HOST_EXE \
    PY_DRIVER=$r33/$p CORE_PYTHON_TIMEOUT=1; py_side "$r33/py" "$p" "" ir )
  r33_case "python-run's py_side, $p" "$(want $p)" "$(cat "$r33/py/$p.rc" 2>&1)" "$r33/py/$p.err" "$(werr $p)"
done
# run1 SIDE ID OUT-DIR (bin/lib/core/llvm-native, a fixed 40 s) and exe_end CMD... (bin/lib/core/native-exe, a fixed 60 s): 124s only
for p in own forge; do
  line=$( eval "$(fn run1 "$here/bin/lib/core/llvm-native")"; lw=$r33; flat_exe=$r33/$p; run1 native x "$r33/nat" )
  r33_case "llvm-native's run1, $p" 124 "$(cut -f2 <<< "$line")" "$r33/nat/out/x.err" "$(werr $p)"
  st=$( eval "$(fn exe_end "$here/bin/lib/core/native-exe")"; w=$r33; exe_end "$r33/$p" )
  r33_case "native-exe's exe_end, $p" 124 "$st" "$r33/end.err" "$(werr $p)"
done
# the three bare-124 readers beyond the lists (the round's second part): core-kernel's nat_live (the live heap of a run, nothing when
# it was stopped), native-exe's volsig runs (exe_end_in) and rv64i-torture's eval runs. A program that ends with 124 on its own
# was read as stopped
stub owngc 'echo "gc 1 @0.01s 1%: 0.1 ms clock, 4->5->3 MB, 5 MB goal" >&2; exit 124'
stub forgegc 'echo "timeout: sending signal TERM to command x" >&2; echo "gc 1 @0.01s 1%: 0.1 ms clock, 4->6->7 MB, 8 MB goal" >&2; exit 124'
for p in owngc:3 forgegc:7; do
  got=$( eval "$(fn nat_live "$here/bin/core-kernel")"; nat_live "$r33/${p%%:*}" img core 120 )
  [ "$got" = "${p#*:}" ] && ok "R33: core-kernel's nat_live, ${p%%:*}: its live heap ${p#*:} MB, the run not taken for stopped" \
    || no "R33: core-kernel's nat_live, ${p%%:*}: '$got', not ${p#*:} (a status 124 of its own read as a stop)"
done
for p in own:124 forge:124 slow:timeout; do
  st=$( eval "$(fn exe_end_in "$here/bin/lib/core/native-exe")"; w=$r33; exe_end_in 1 "$r33/ei.out" "$r33/${p%%:*}" )
  [ "$st" = "${p#*:}" ] && ok "R33: native-exe's exe_end_in (volsig's runs), ${p%%:*}: ${p#*:}" || no "R33: native-exe's exe_end_in, ${p%%:*}: '$st', not ${p#*:}"
done
grep -q 'st=$(exe_end_in 10 "$b.out" "$b")' "$here/bin/lib/core/native-exe" && ! grep -q '\[ \$st = 124 \]' "$here/bin/lib/core/native-exe" \
  && ok "R33: native-exe's volsig runs through exe_end_in, no status 124 read for a wait that never ends" || no "R33: native-exe's volsig reads a status 124 for a timeout"
grep -qE '(sa|se)=\$\(timeout ' "$here/bin/rv64i-torture" && no "R33: rv64i-torture's eval runs read a bare status (124 for a timeout)" \
  || { grep -q 'budget_run sa "$tmo" - ' "$here/bin/rv64i-torture" && grep -q 'budget_run se "$tmo" - ' "$here/bin/rv64i-torture" \
       && ok "R33: rv64i-torture's eval runs through budget_run" || no "R33: rv64i-torture's eval runs: no budget_run"; }
# every runner that took 124 for a timeout reads budget_run's answer (the eight beyond the core's: llvmi's run1 without a CPU budget,
# pyi's run_one, rsi's and cppi --aot's run1, ci's record-ref, rv64i-torture's runs; java-check's and goi's run under limit.bash's
# limited, cppi check's under cppi_run_prog, which answer 124, 137 and 152 together: left), and none maps 124 itself
for f in bin/core-kernel bin/lib/core/cgo bin/lib/core/c2r bin/lib/core/llvm-direct bin/lib/core/llvm-native bin/lib/core/python-run \
         bin/lib/core/native-exe bin/llvmi bin/pyi bin/lib/rsi/check bin/lib/cppi/check-aot bin/lib/ci/record-ref bin/rv64i-torture; do
  if grep -q 'budget_run ' "$here/$f" && ! grep -Eq '\$(st|rc|rs) = 124 \] *&& *(st|rc|rs)=timeout|124\) c=timeout|grep -q .\^timeout: sending signal' "$here/$f"
  then ok "R33: $f: budget_run's answer, no 124 read for a timeout"; else no "R33: $f reads a status 124 (or timeout's line in the program's output) for a timeout"; fi
done

# ---- K1 (sealed-read-1223): core-kernel flat-build, a source written during the build. The key is asked before the sources are printed,
# so the evaluator made of the new text stood under the old text's key: the edit taken back, --ensure kept a program of no source here.
# A made-up root: repr-go and go are stubs, the first writing a source while it prints
fb=$t/fb; mkdir -p "$fb/bin/lib/core" "$fb/go/arbace" "$fb/arbace/repr/go" "$fb/tools/flatrun" "$fb/goroot/bin" "$fb/.tmp/tmp"
cp "$here/bin/lib/core/flat-build" "$fb/bin/lib/core/"; cp "$here/bin/lib/tmpdir.bash" "$here/bin/lib/root-guard.bash" "$fb/bin/lib/"
echo v > "$fb/VERSION"; : > "$fb/bin/lib/repr-go-host.bash"; : > "$fb/arbace/repr/go.ae"; echo m > "$fb/tools/flatrun/main.go"; echo v > "$fb/goroot/VERSION"
for p in $(sed -n 's/^pkgs="\(.*\)"$/\1/p' "$here/bin/lib/core/flat-build"); do mkdir "$fb/go/arbace/$p"; echo "old $p" > "$fb/go/arbace/$p.ae"; done
printf '#!/bin/bash\n%s\n' '[ ! -e "$FB/edit" ] || [ "${5##*/}" != ci.ae ] || echo "new ci" > "$FB/go/arbace/ci.ae"; cp "$5" "$6/p.go"' > "$fb/bin/repr-go"
printf '#!/bin/bash\n%s\n' 'while [ $# != 0 ]; do [ "$1" != -o ] || o=$2; shift; done; { echo "#!/bin/sh"; cat ci/p.go; } > "$o"; chmod +x "$o"' > "$fb/goroot/bin/go"
chmod +x "$fb/bin/repr-go" "$fb/goroot/bin/go"
fbuild() { FB=$fb ARBACE_GOROOT=$fb/goroot TMPDIR=$fb/.tmp/tmp bash "$fb/bin/lib/core/flat-build" "$@" > "$t/o" 2>&1; }
fbuild && fbuild --ensure && grep -q '^kept ' "$t/o" && ok "K1: flat-build builds, and keeps what it built" || no "K1: flat-build on the made-up root: $(tail -1 "$t/o")"
: > "$fb/edit"; fbuild; st=$?; rm "$fb/edit"; said=$(tail -1 "$t/o"); echo "old ci" > "$fb/go/arbace/ci.ae"
fbuild --ensure; [ $st != 0 ] && grep -q 'changed during the build' <<< "$said" && grep -q 'old ci' "$fb/.tmp/core-flat/flatrun" \
  && ok "K1: a source written during the build: refused, nothing kept ($said)" \
  || no "K1: a source written during the build: status $st, then --ensure: $(tail -1 "$t/o"), its program of '$(tail -1 "$fb/.tmp/core-flat/flatrun")'"


# ---- N (judges-named-1223, main's rule, doc/core/SPEC.md §37.7): a run that names items fails for every name it did not judge, by that
# name, whatever the reason (no row, no choice, no pair, a typo, a filter); a named run that judged nothing fails. The sweep's probes at
# 901c0d2442, each passing there: flat --only of a program and a name of none (c_list), llvm --only (run_llvm), wasm-flat's and the
# round trip's --only of ../forward.wast and of a script the testsuite lacks (wasm_scripts), asm-flat-real --only of a name of no case
# (mach-real), bound-diff --seeds 2-1 (no program). The judges' own: arm64's meaning (arm64-judge's controls named and named-judged),
# a mach-flat table's :sample (asm.run's unsampled-problem), wasm-flat's judge of a script that does not read (wasm-flat --controls)
# N1 c_list on a made-up root: ppcheck's lists a stub (a corpus tx of a.c, and nb.c, which gcc did not build)
cl=$t/cl; mkdir -p "$cl/bin/lib/repr-c" "$cl/bin/lib/crops" "$cl/test/oracle-records" "$cl/test/c" "$cl/goroot/bin"
echo 'gcc_pin_path() { :; }' > "$cl/bin/lib/repr-c/gcc-pin.bash"; : > "$cl/test/oracle-records/oracle.bash"
echo 'c_sysroot() { :; }' > "$cl/bin/lib/repr-c/sysroot.bash"; echo 'ci_musl_hold() { :; }' > "$cl/bin/lib/crops/musl-hold.bash"
echo 'gowhim_dir() { echo "$root/gowhim"; }' > "$cl/bin/lib/crops/gowhim.bash"
printf '#!/bin/bash\necho "$(dirname "$0")/modcache"\n' > "$cl/goroot/bin/go"; chmod +x "$cl/goroot/bin/go"
echo '[{:id "tx/nb.c" :status :no-build}]' > "$cl/test/c/ref-gcc15.edn"
c_listed() { # ONLY-LINES...: c_list of the corpus tx held to the lines; its status, its error lines in $t/cl.err
  printf '%s\n' "$@" > "$cl/only"
  ( eval "$(fn c_list "$here/bin/core-kernel")"; eval "$(fn c_only_whole "$here/bin/core-kernel")"
    arbace_tool() { local id; for id in "${@:6}"; do mkdir -p "$4/$id"; echo b > "$4/$id/base.txt"; printf 'a.c\tc11\t\ta.c\nnb.c\tc11\t\tnb.c\n' > "$4/$id/gcc.list"; done; }
    root=$cl ARBACE_GOROOT=$cl/goroot; c_list "$cl/w" tx "$cl/only" ) 2> "$t/cl.err"
}
c_listed tx/a.c '# a comment' && [ "$(cut -f1 "$cl/w/list.tsv")" = tx/a.c ] && ok "N1: c_list --only of a program of the plan passes, it alone listed" \
  || no "N1: c_list of tx/a.c: $(cat "$t/cl.err")"
c_listed 'tx/a.c  # a note' tx/gone.c tx/nb.c && no "N1: c_list --only of a program, a name of none and one gcc did not build passed" \
  || { grep -q 'lists tx/gone.c, which the run.s corpora do not hold' "$t/cl.err" && grep -q 'lists tx/nb.c, which gcc did not build' "$t/cl.err" \
         && ok "N1: c_list --only: a name of none and one gcc did not build fail by name" || no "N1: c_list, not by name: $(cat "$t/cl.err")"; }
c_listed other/x.c && no "N1: c_list --only of a name of another corpus alone passed" \
  || { grep -q 'lists other/x.c, which the run.s corpora do not hold' "$t/cl.err" && grep -q 'plan is empty' "$t/cl.err" \
         && ok "N1: c_list --only that judges nothing fails, the name named" || no "N1: c_list, an empty plan: $(cat "$t/cl.err")"; }
# N2 run_llvm --only on the same root: llvmi's modules a stub (ee.a, ee.b); the lowering a stub that marks it was reached, then fails
mkdir -p "$cl/bin/lib/core"; printf '#!/bin/bash\nexit 0\n' > "$cl/bin/lib/core/flat-build"; chmod +x "$cl/bin/lib/core/flat-build"
printf '#!/bin/bash\nmkdir -p "$4"; printf "ee.a\\tx\\nee.b\\tx\\n" > "$4/modules.tsv"\n' > "$cl/bin/llvmi"; chmod +x "$cl/bin/llvmi"
llvm_only() { # ONLY-LINES...: run_llvm --corpus ee --only; its output in $t/ll.out, $t/ll.lowered when the lowering was reached
  printf '%s\n' "$@" > "$cl/only"; rm -f "$t/ll.lowered"
  ( eval "$(fn run_llvm "$here/bin/core-kernel")"; arbace_tool() { : > "$t/ll.lowered"; return 1; }
    root=$cl work=$cl/work; run_llvm --corpus ee --only "$cl/only" ) > "$t/ll.out" 2>&1
}
llvm_only ee.a '# a comment'; [ -f "$t/ll.lowered" ] && [ "$(cut -f1 "$cl/work/llvm/modules.tsv")" = ee.a ] \
  && ok "N2: llvm --only of a module of the corpora reaches the lowering, it alone" || no "N2: llvm --only ee.a: $(tail -2 "$t/ll.out")"
llvm_only ee.a ee.nosuch && no "N2: llvm --only of a module and a name of none passed" \
  || { grep -q '^   FAIL ee.nosuch: --only lists it' "$t/ll.out" && [ ! -f "$t/ll.lowered" ] \
         && ok "N2: llvm --only: a name of no module fails by name, nothing lowered" || no "N2: llvm --only, not by name: $(tail -2 "$t/ll.out")"; }
# N3 wasm_scripts on a made-up testsuite (the pin's top a stub): a path through .., an absolute one and a script it lacks, each by name
mkdir -p "$t/wt/ts"; : > "$t/wt/ts/forward.wast"
ws() { # ONLY-LINES...: wasm_scripts of the lines; its status, the list in $t/ws.list, its error lines in $t/ws.err
  printf '%s\n' "$@" > "$t/ws.only"
  ( eval "$(fn wasm_scripts "$here/bin/lib/core/wasm-run")"; arbace_tool() { echo ts; }
    root=$here REPR_WASM_TREE=$t/wt; wasm_scripts "$t/ws.only" 1 "$t/ws.list" ) 2> "$t/ws.err"
}
ws forward.wast '# a comment' && [ "$(cat "$t/ws.list")" = "testsuite/forward.wast	$t/wt/ts/forward.wast" ] \
  && ok "N3: wasm_scripts of a script the testsuite holds passes" || no "N3: wasm_scripts forward.wast: $(cat "$t/ws.err")"
ws forward.wast ../forward.wast "$t/wt/ts/forward.wast" nosuchscript.wast && no "N3: wasm_scripts of .., an absolute path and a script of none passed" \
  || { grep -qx 'core-kernel wasm: \.\./forward\.wast: not under the testsuite' "$t/ws.err" && grep -q "^core-kernel wasm: $t/wt/ts/forward.wast: not under" "$t/ws.err" \
         && grep -q '^core-kernel wasm: nosuchscript\.wast: no script of the testsuite' "$t/ws.err" \
         && ok "N3: wasm_scripts: a path through .., an absolute one and a script the testsuite lacks fail by name" || no "N3: wasm_scripts, not by name: $(cat "$t/ws.err")"; }
grep -q '^  \. "\$root/bin/lib/core/wasm-run"; wasm_scripts "\$only" 1 "\$ww/list.tsv" || return 1$' "$here/bin/core-kernel" \
  && ok "N3: the round trip (bin/core-kernel wasm) lists its scripts through wasm_scripts" || no "N3: run_wasm lists its --only lines as they are"
# N4 mach-real --only on a made-up root: the program a script, flatrun a stub printing what it prints
mr=$t/mr; mkdir -p "$mr/bin/lib/core" "$mr/.tmp/core-flat" "$mr/data"; echo v > "$mr/VERSION"
cp "$here/bin/lib/core/mach-real" "$mr/bin/lib/core/"; cp "$here/bin/lib/tmpdir.bash" "$here/bin/lib/root-guard.bash" "$mr/bin/lib/"
printf '#!/bin/bash\necho hello "$@"\n' > "$mr/prog"; printf '#!/bin/bash\nshift; echo hello "$@"\n' > "$mr/.tmp/core-flat/flatrun"
chmod +x "$mr/prog" "$mr/.tmp/core-flat/flatrun"
printf '(core/unit {:next-id 1 :source {:crop :c :nodes "a.out" :sha256 "%s"}})\n' "$(sha256sum < "$mr/prog" | cut -d' ' -f1)" > "$mr/unit.core"
printf 'one\t-\tx\ntwo\t-\ty\n' > "$mr/cases"
mreal() { (unset CORE_KERNEL_WORK; bash "$mr/bin/lib/core/mach-real" "$mr/prog" "$mr/unit.core" "$mr/cases" "$mr/data" "$@") > "$t/mr.out" 2>&1; }
mreal --only one && grep -q '^equal	one	' "$t/mr.out" && ! grep -q '	two	' "$t/mr.out" \
  && ok "N4: asm-flat-real --only of a case passes, it alone run" || no "N4: asm-flat-real --only one: $(tail -3 "$t/mr.out")"
mreal --only one,nosuch && no "N4: asm-flat-real --only of a case and a name of none passed" \
  || { grep -q '^   FAIL nosuch: --only names it' "$t/mr.out" && ok "N4: asm-flat-real --only: a name of no case fails by name" || no "N4: asm-flat-real, not by name: $(tail -3 "$t/mr.out")"; }
# N5 bound-diff: a run that names no seed, or no family, or a family of none, is refused by name before anything is made (the core build
# and the flat world planted, never used); a run that judged no program fails
bd=$t/bd; mkdir -p "$bd/core" "$bd/work"; echo planted > "$bd/work/flat.nodes"
bdiff() { BOUND_DIFF_CORE=$bd/core "$here/bin/lib/core/bound-diff" --work "$bd/work" "$@" > "$t/bd.out" 2>&1; }
bdiff --seeds 2-1 && no "N5: bound-diff --seeds 2-1 passed: $(tail -1 "$t/bd.out")" \
  || { grep -q 'bound-diff: --seeds 2-1 names no seed' "$t/bd.out" && ok "N5: bound-diff --seeds 2-1 names no seed, refused" || no "N5: bound-diff --seeds 2-1: $(tail -1 "$t/bd.out")"; }
bdiff --families '' && no "N5: bound-diff --families '' passed: $(tail -1 "$t/bd.out")" \
  || { grep -q 'names no family' "$t/bd.out" && ok "N5: bound-diff of no family, refused" || no "N5: bound-diff --families '': $(tail -1 "$t/bd.out")"; }
bdiff --families scalar --seeds 1 && no "N5: bound-diff --families scalar passed" \
  || { grep -q 'bound-diff: --families names scalar, no family of' "$t/bd.out" && ok "N5: bound-diff --families scalar, a family of none, refused by name" \
         || no "N5: bound-diff --families scalar: $(tail -1 "$t/bd.out")"; }
grep -q '^\[ "\$nprog" -gt 0 \] || { echo "   FAIL bound-diff: no program judged' "$here/bin/lib/core/bound-diff" \
  && ok "N5: bound-diff fails a run that judged no program" || no "N5: bound-diff passes a run of no program"

# N6 flat-diff's family (fd_family, fd_verdict) on stubs: the generator, the roads and the judge stubs; a generator that wrote no list
# (a family of none) fails by the family's name, a list of no program (--count 0) fails, one raised program judged passes
fdw=$t/fd; mkdir -p "$fdw"
fdfam() { # MODE FAMILY: fd_family of FAMILY, the generator's MODE none (no list, status 1), empty (an empty list) or one; output in $t/fd.out
  ( eval "$(fn fd_family "$here/bin/lib/core/flat-diff")"; eval "$(fn fd_verdict "$here/bin/lib/core/flat-diff")"
    fd_tool() { case $1:$FD_MODE in gen:none) echo "flat-diff: no family $2"; return 1 ;; gen:empty) : > "$5/list.tsv" ;;
                  gen:one) printf '%s-0\ta.nodes\ta.core\t0\n' "$2" > "$5/list.tsv" ;; esac; }
    fd_make() { :; }; fd_steps() { :; }; fd_judge() { : > "$1/faults.tsv"; : > "$1/refused.tsv"; echo 8 > "$1/eval.ref"; }
    fd_roads() { awk -F'\t' 'NF == 4' "$1/g/list.tsv" > "$1/raised.tsv" 2> /dev/null; }
    base=$fdw from=0 count=1 roads=ci,eval keep=1 FD_MODE=$1; fd_family "$2" ) > "$t/fd.out" 2>&1
}
fdfam one int && grep -q '^flat-diff int 0..0: 1 programs' "$t/fd.out" && ok "N6: flat-diff of a family with a program judged passes" \
  || no "N6: flat-diff of one program: $(tail -2 "$t/fd.out")"
fdfam none nosuch && no "N6: flat-diff --family of none passed: $(tail -2 "$t/fd.out")" \
  || { grep -q '^   FAIL flat-diff nosuch: the generator wrote no list of seeds: flat-diff: no family nosuch' "$t/fd.out" \
         && ok "N6: flat-diff --family of none fails by the family's name" || no "N6: flat-diff --family of none, not by name: $(tail -2 "$t/fd.out")"; }
fdfam empty int && no "N6: flat-diff of no program passed: $(tail -2 "$t/fd.out")" \
  || { grep -q '^   FAIL flat-diff int 0..0: no program judged' "$t/fd.out" && ok "N6: flat-diff of no program judged fails" \
         || no "N6: flat-diff of no program, not by name: $(tail -2 "$t/fd.out")"; }

echo "core-cures-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
