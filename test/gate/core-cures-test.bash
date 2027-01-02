#!/bin/bash
# The core steps' review (core-steps-1222, doc/core/SPEC.md §37.4): steps that could exit 0 without judging, each cure with
# its planted control, run small on stub lists, never on the corpora:
#  P1 core-kernel-flat: a units' run that died (no units.tsv), an empty list, fewer rows than programs fail flat_units_whole;
#     arbace.kernel.flat results fails on no program judged, and under --hold on a missing record, a count moved, or a
#     not-built program the record does not list (and passes on its record, and on a not-built one it lists); a program not built
#     but for a refusal by name fails and is never recorded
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
#  K1 (sealed-read-1223, build-keep-1223) the builds of printed Go (bin/lib/core/*-build, cirun-build): a source written during the build is
#     refused, never kept under the key asked before it (bin/lib/repr-go-host.bash's build_key_held), each on a made-up root
#  N  (judges-named-1223, SPEC.md §37.7) a run that names items fails for each name it did not judge, by that name: c_list --only
#     (the plan), llvm --only, wasm_scripts (.., absolute, a script the testsuite lacks, one --step or --from leaves out), the round
#     trip's --only (a script of none, one the judge's step leaves out), asm-flat-real --only, bound-diff of no seed, no family, a
#     family of none, no road or a road of none, seeds of no form, and its verdict of no program; flat-diff of a family of none, of
#     no program, of no road, a road of none or no family; the helpers named_unjudged and named_rows (bin/lib/core/named.bash), the
#     one reader of a list, a note after # no part of a name, in every driver's filter (F11); llvm-direct's, llvm-native's census,
#     llvm-cpp's and llvm-rust's --only; haskell's, haskell --run's, scheme's, go --run's and the corpus driver's (a name of none, one
#     a step or sample leaves out, one not judged; go --run's and go's --only of none or blanks, F14; a name with a glob's character itself, F12); managed-wasm's
#     own scripts; managed-js essential's --only, whole IDs, its options in any order and one it does not take refused (F10), and
#     own's none; mlir-flat run of a missing file or of none
#  N12 the drivers left (judges-named-2-1223): python --run's and ocaml --run's, ci's and cppi's lists read by names, jsi's three,
#     llvmi record-ref's, hsi record-ref's, lib-stg's, jvmi's and java-check's --list, si's srfi and lists of none, goi's net/http
#     --list, cppi lower-corpus and codegen-gen, pyi check's selection, repr-clojure's corpora and paths, ecraven's list, bin/repr-*'s selections
# Seconds, no build, no gate run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "core-cures-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/core-cures-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
root=$here; . "$here/bin/lib/tools.bash"
. "$here/bin/lib/core/ask.bash" # out_has, out_lacks
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; planted_missing_all; }
# (fail-open-4-1224) a made-up checkout that misses a file says so under the FAIL it makes
. "$here/test/gate/planted.bash"
planted_missing_all() { local d; for d in "$t"/*/bin; do [ ! -d "$d" ] || planted_missing "${d%/bin}" "$t" || :; done; }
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
results "$t/nb.tsv" --record && grep -q '{:id "x/2.c" :why "refused: k"}' "$fr/test/core/kernel/flat-results.edn" && grep -q 'newly refused, not in the record before: x/2.c: refused: k' "$t/r.out" \
  && ok "P1: the record lists its not-built programs with their reasons, a new one told by name" || no "P1: the record: $(cat "$fr/test/core/kernel/flat-results.edn" "$t/r.out")"
# tokcast-1230: a program not built by an exception, or rejected by C's reading, is no record (r3.9 of 2026-12-30: 76 of them recorded, status 0)
cp "$fr/test/core/kernel/flat-results.edn" "$t/before.edn"
for why in "error: java.lang.ClassCastException: Tok cannot be cast to Tok" "check-error: 3: undeclared" ""; do
  { row x/1.c equal; row x/2.c not-built "refused: k"; row x/3.c not-built "$why"; } > "$t/er.tsv"
  results "$t/er.tsv" --record && no "P1: --record over a program not built (${why:-no reason}) ended 0" \
    || { cmp -s "$t/before.edn" "$fr/test/core/kernel/flat-results.edn" && grep -q 'FAIL not built, no refusal by name: x/3.c' "$t/r.out" && grep -q 'not recorded' "$t/r.out" \
         && ok "P1: a program not built (${why:-no reason}) fails, nothing recorded" || no "P1: $why: $(cat "$t/r.out")"; }
done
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
out_has 'CORE_KERNEL_SKIPS=klass:permits bin/core-kernel java-klass controls' -- grep -E '^  \{:name core-java-klass ' -A2 "$here/test/gate/steps.edn" \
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
budget_run_lib=$here/bin/lib/budget-run.bash; . "$budget_run_lib"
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
# a program killed by a signal is 128 + N, with --time too (busybox's time gives the bare N), and time's own line still says so, which
# cgo_run and c2r_run_keep read; one that ends with N is N
for c in "kill -9 \$\$|137|9" "kill -11 \$\$|139|11" "exit 9|9|" "exit 139|139|"; do
  IFS='|' read -r p w sg <<< "$c"; rm -f "$r33/rb.time"
  a=$( { budget_run st 5 "$r33/rb.err" sh -c "$p" < /dev/null; } 2> "$r33/rb.sh"; echo "$st"); b=$( { budget_run st --time '%e' "$r33/rb.time" 5 "$r33/rb.err" sh -c "$p" < /dev/null; } 2> "$r33/rb.sh"; echo "$st")
  got=$(sed -n 's/^Command terminated by signal //p' "$r33/rb.time")
  [ "$a $b $got" = "$w $w $sg" ] && ok "R33: budget_run, a program that does $p: $w, with --time and without" || no "R33: budget_run, $p: $a without --time, $b with it, time's line: '$got' (want $w, '$sg')"
done
out_lacks '^budget-run\.' -- ls "$TMPDIR" && ok "R33: budget_run leaves no file of its own" || no "R33: budget_run left its file of timeout's words in TMPDIR"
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

# under a caller's set -e a program's own status is budget_run's answer and doesn't end the caller (the final proofs, 12-27:
# pyi-aot-essential stopped at sys-exit.py with status 3, managed-python's sample after two programs, without a word; until budget_run held
# it itself every caller had to write || :). Each way of the call, a program's status 3 and a budget that runs out, by a bare call
stub three 'exit 3'
for m in "1 $r33/rb.err" "1 -" "--cd $r33 1 $r33/rb.err" "--time %e $r33/rb.time 1 $r33/rb.err"; do for p in three:3 slow:timeout; do
  o=$(bash -euo pipefail -c '. "$1"; budget_run st $2 "$3" < /dev/null; echo "goes on: $st"' _ "$budget_run_lib" "$m" "$r33/${p%%:*}" 2>&1)
  [ "$o" = "goes on: ${p#*:}" ] && ok "R33: budget_run ${m//$r33\//} under set -e, ${p%%:*}: ${p#*:}, the caller goes on" || no "R33: budget_run ${m//$r33\//} under set -e, ${p%%:*}: '$o'"
done; done

# ---- K1 (sealed-read-1223, build-keep-1223): the builds of printed Go, a source written during the build. Each asks its key before it prints the
# sources, so a program made of the new text stood under the old text's key: the edit taken back, --ensure kept a program of no source here. Every
# build runs over one made-up root: repr-go writes a source while it prints it, go puts the module's Go files into the program, and what the
# scripts read of the crops (their modules, keys and drivers) is a file or a function of a line
kb=$t/kb; mkdir -p "$kb/bin/lib/repr-js" "$kb/bin/lib/jsi" "$kb/bin/lib/core" "$kb/bin/lib/ci" "$kb/goroot/bin" "$kb/.tmp/tmp" "$kb/arbace/repr/go" "$kb/seed" "$kb/test/gate"
cp "$here"/bin/lib/core/*-build "$kb/bin/lib/core/"; cp "$here/bin/lib/ci/cirun-build" "$kb/bin/lib/ci/"
cp "$here"/bin/lib/{tmpdir,root-guard,repr-go-host,atomic-build}.bash "$kb/bin/lib/"
echo v > "$kb/VERSION"; echo v > "$kb/goroot/VERSION"; : > "$kb/arbace/repr/go.ae"; : > "$kb/seed/arbace-seed-go.tar.xz.sha256"
for p in crt ci emu x86i cix86 a64i coreread coreflat corecheck corebound coreunits clib clib/bzip2 libm gomath gomath/cmplx scm coremanaged oi oicapi coreocaml coreworlds \
         corejs corepy hs corehs corejrt corewasm py expat pyexpat pytls; do
  mkdir -p "$kb/go/arbace/$p"; echo "old $p" > "$kb/go/arbace/$p.ae"
done
for p in flatrun cirun managedrun boundrun; do mkdir -p "$kb/tools/$p"; echo "package main" > "$kb/tools/$p/main.go"; done
mkdir -p "$kb/test/haskell/hsi/cmd" "$kb/test/ocaml/oi/cmd"; echo "old hsi" > "$kb/test/haskell/hsi/cmd.ae"; echo "old oi" > "$kb/test/ocaml/oi/cmd.ae"
printf '#!/bin/bash\n%s\n' 'src=${*: -2:1}; [ "$src" != "${KB_EDIT:-}" ] || echo "new text" > "$src"; cp "$src" "${*: -1}/p.go"' > "$kb/bin/repr-go"
printf '#!/bin/bash\n%s\n' 'while [ $# != 0 ]; do [ "$1" != -o ] || o=$2; shift; done; mkdir -p "$(dirname "$o")"
{ echo "#!/bin/sh"; echo "[ -z \"\$ARBACE_PREPARE\" ] || echo i > \"\$ARBACE_PREPARE\"; exit 0"; find -L . -name "*.go" | LC_ALL=C sort | xargs cat; } > "$o"; chmod +x "$o"' > "$kb/goroot/bin/go"
printf '#!/bin/bash\n' > "$kb/bin/wai"; printf '#!/bin/bash\necho "%s"\n' "$kb/seed.tar.xz" > "$kb/bin/seed"; chmod +x "$kb/bin/repr-go" "$kb/bin/wai" "$kb/bin/seed" "$kb/goroot/bin/go"
echo "arbace_host_exe() { echo $kb/goroot/VERSION; }" > "$kb/bin/lib/host.bash"; echo 'ns_closure_key() { echo printer; }' > "$kb/bin/lib/core/ns-closure"
echo "jscorp_goroot() { echo $kb/goroot; }" > "$kb/bin/lib/repr-js/corpora.bash"
for p in jsi:repr-js/build:jsi bun:jsi/bun:jsi/bun shim:jsi/shim:jsi/shim; do # jsi's print and its two drivers'
  IFS=: read -r p f d <<< "$p"; echo "${p}_dir=$kb/js-$p; ${p}_key() { echo $p; }; ${p}_build() { :; }; ${p}_go_overlay() { echo -overlay=none; }" > "$kb/bin/lib/$f.bash"
  mkdir -p "$kb/js-$p/print/mod/js/bun" "$kb/js-$p/print/mod/js/page/wasm" "$kb/js-$p/print/mod/$d"; printf 'package main\nfunc main() {\n}\n' > "$kb/js-$p/print/mod/$d/m.go"
done
mkdir -p "$kb/.tmp/oi/mod/oi/cmd/oi" "$kb/.tmp/wai/print/mod/waidriver"; echo k > "$kb/.tmp/wai/key"
printf 'return nanMatch(rest, v.L, 32)\nreturn nanMatch(rest, v.L, 64)\n' > "$kb/.tmp/wai/print/mod/waidriver/main.go"
mkdir -p "$kb/top/mod/cmd/arbace" "$kb/top/overlay"; printf '\t"arbace/lang"\njrt.RunMain(func() { lang.Main_Main_String1__V(args) })\n' > "$kb/top/mod/cmd/arbace/main.go"
mkdir -p "$kb/test/core/bound"; : > "$kb/test/core/bound/ocaml-externals.txt" # (oi's externals as the made-up boundrun says them: none)
echo '{}' > "$kb/top/SEED.edn"; echo n > "$kb/top/namespaces.txt"; tar -C "$kb" -cJf "$kb/seed.tar.xz" top
printf '%s\n' "seed_go_top=top; seed_go_goroot() { echo $kb/goroot; }; seed_go_want() { echo w; }; seed_go_field() { echo 1; }; seed_go_host_arch() { echo amd64; }; seed_go_env() { echo A=1; }" > "$kb/bin/lib/seed-go.bash"
kbuild() { ARBACE_GOROOT=$kb/goroot TMPDIR=$kb/.tmp/tmp bash "$kb/bin/lib/$1" "${@:2}" > "$t/o" 2>&1; }
# SCRIPT PROGRAM SOURCE: built and kept; built while SOURCE is written: refused, and with the edit taken back --ensure builds of the old text
kb_row() {
  local st said nm=${1#*/} old; old=$(cat "$kb/$3")
  if ! { kbuild "$1" && kbuild "$1" --ensure && grep -q '^kept ' "$t/o"; }; then no "K1: $nm on the made-up root: $(tail -1 "$t/o")"; return; fi
  rm -f "$kb/.tmp/${2%/*}/rt.key" # the runtime printed again
  st=0; KB_EDIT=$kb/$3 kbuild "$1" || st=$?; said=$(tail -1 "$t/o"); echo "$old" > "$kb/$3"
  # flat-build's new program goes to a name of its own first (bin/lib/atomic-build.bash): refused, the old one is still there, whole
  if [ "$nm" = flat-build ]; then
    if [ -x "$kb/.tmp/$2" ] && grep -q "^$old\$" "$kb/.tmp/$2" && [ ! -e "$kb/.tmp/${2%/*}/key" ] && [ -z "$(find "$kb/.tmp/${2%/*}" -maxdepth 1 -name '*.new.*')" ]
    then ok "K1: $nm: refused, the old program stays whole, with no key and nothing beside it"; else no "K1: $nm: refused, and the old program is not there whole, or has a key, or a part beside it"; fi
  fi
  kbuild "$1" --ensure; if [ $st != 0 ] && grep -q 'a source changed during the build: nothing kept' <<< "$said" && grep -q "^$old\$" "$kb/.tmp/$2" && ! grep -q '^new text$' "$kb/.tmp/$2"
  then ok "K1: $nm: $3 written during the build: refused, nothing kept"
  else no "K1: $nm: $3 written during the build: status $st ($said), then --ensure: $(tail -1 "$t/o"), the program $(grep -q '^new text$' "$kb/.tmp/$2" && echo "of the text taken back" || echo "without the source's text")"; fi
}
while read -r a b c; do kb_row "$a" "$b" "$c"; done <<'EOF'
core/flat-build core-flat/flatrun go/arbace/ci.ae
ci/cirun-build ci/cirun go/arbace/ci.ae
core/managed-build core-managed/managedrun go/arbace/scm.ae
core/haskell-build core-haskell/hscore go/arbace/corehs.ae
core/haskell-build core-haskell/hscore go/arbace/hs.ae
core/python-build core-python/pycore go/arbace/corepy.ae
core/python-build core-python/pycore go/arbace/py.ae
core/js-build core-js/jscore go/arbace/corejs.ae
core/js-bun-build core-js/bun/bunjs go/arbace/corejs.ae
core/js-shim-build core-js/shim/shimjs go/arbace/corejs.ae
core/ocaml-build core-ocaml/oicore go/arbace/coreocaml.ae
core/wasm-build core-wasm/waicore go/arbace/corewasm.ae
core/corejrt-build core-corejrt/corejrtrun go/arbace/corejrt.ae
core/bound-build core-bound/boundrun go/arbace/corebound.ae
EOF
# and no build writes a key it has not asked again (bound-build --compiled is held by this alone: its sides need the compilers)
for f in "$here"/bin/lib/core/*-build "$here/bin/lib/ci/cirun-build"; do
  r=$(awk '/^[a-z_]+\(\) \{ build_key_held / { held[substr($1, 1, length($1) - 2)] = 1 }
           /printf .%s\\n. "\$r?k" > "\$[a-z]+\/(rt\.)?key"/ { n++; split(last, w, " "); if (last !~ /build_key_held / && !(w[1] == "ab_build" && w[4] in held)) bad = bad " " NR }
           { last = $0 } END { print n + 0 (bad ? " bare:" bad : "") }' "$f")
  case $r in 0|*bare*) no "K1: ${f##*/}: keys written: $r (its line before asks no build_key_held)" ;; *) ok "K1: ${f##*/}: each key it writes ($r) asked again first" ;; esac
done


# ---- N (judges-named-1223, main's rule, doc/core/SPEC.md §37.7): a run that names items fails for every name it did not judge, by that
# name, whatever the reason (no row, no choice, no pair, a typo, a filter); a named run that judged nothing fails. The sweep's probes at
# 901c0d2442, each passing there: flat --only of a program and a name of none (c_list), llvm --only (run_llvm), wasm-flat's and the
# round trip's --only of ../forward.wast and of a script the testsuite lacks (wasm_scripts), asm-flat-real --only of a name of no case
# (mach-real), bound-diff --seeds 2-1 (no program). The judges' own: arm64's meaning (arm64-judge's controls named and named-judged),
# a mach-flat table's :sample (asm.run's unsampled-problem), wasm-flat's judge of a script that does not read (wasm-flat --controls)
# the rule's helper (bin/lib/core/named.bash, judges-named-1223's review, F7), and a made-up checkout for the drivers that are scripts
[ ! -f "$here/bin/lib/core/named.bash" ] || . "$here/bin/lib/core/named.bash"
plant() { # DIR SCRIPT...: a made-up checkout DIR: its tool a stub that writes its arguments into DIR/tool.calls and fails, the libraries the
  # scripts read stubs (the C sysroot, musl's hold, the code stamp, the budget), the root guard and bin/lib/core's named.bash, native-floor, workdir-lock.bash and
  # ask.bash the checkout's, flat-build a stub that passes, llvmi's modules two (m.a, m.b); SCRIPT... (bin/lib/core's) copied in
  local d=$1 s; shift
  mkdir -p "$d/bin/lib/core" "$d/bin/lib/repr-c" "$d/bin/lib/crops" "$d/test/oracle-records"; echo v > "$d/VERSION"
  cp "$here/bin/lib/root-guard.bash" "$here/bin/lib/atomic-build.bash" "$d/bin/lib/"; local l
  for l in named.bash native-floor workdir-lock.bash ask.bash; do [ ! -f "$here/bin/lib/core/$l" ] || cp "$here/bin/lib/core/$l" "$d/bin/lib/core/"; done
  : > "$d/bin/lib/tmpdir.bash"; : > "$d/bin/lib/budget-run.bash"
  echo 'arbace_tool() { echo "$*" >> "$root/tool.calls"; return 1; }' > "$d/bin/lib/tools.bash"
  echo 'c_sysroot() { :; }; c_target_host() { :; }' > "$d/bin/lib/repr-c/sysroot.bash"; echo 'ci_musl_hold() { :; }' > "$d/bin/lib/crops/musl-hold.bash"
  echo 'arbace_code_stamp() { echo stamp; }' > "$d/bin/lib/code-stamp.bash"
  printf '#!/bin/bash\nexit 0\n' > "$d/bin/lib/core/flat-build"
  printf '#!/bin/bash\nmkdir -p "$4"; printf "m.a\\tx\\nm.b\\tx\\n" > "$4/modules.tsv"\n' > "$d/bin/llvmi"; chmod +x "$d/bin/lib/core/flat-build" "$d/bin/llvmi"
  for s; do cp "$here/bin/lib/core/$s" "$d/bin/lib/core/"; done
}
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
mkdir -p "$t/wt/ts"; : > "$t/wt/ts/forward.wast"; : > "$t/wt/ts/a.wast"; : > "$t/wt/ts/b.wast"
ws() { # ONLY-LINES...: wasm_scripts of the lines (WS_STEP, WS_FROM: its step and start); its status, the list in $t/ws.list, its other lines in $t/ws.err
  printf '%s\n' "$@" > "$t/ws.only"
  ( eval "$(fn wasm_scripts "$here/bin/lib/core/wasm-run")"; arbace_tool() { echo ts; }
    root=$here REPR_WASM_TREE=$t/wt; wasm_scripts "$t/ws.only" "${WS_STEP:-1}" "$t/ws.list" "${WS_FROM:-0}" ) > "$t/ws.err" 2>&1
}
ws forward.wast '# a comment' && [ "$(cat "$t/ws.list")" = "testsuite/forward.wast	$t/wt/ts/forward.wast" ] \
  && ok "N3: wasm_scripts of a script the testsuite holds passes" || no "N3: wasm_scripts forward.wast: $(cat "$t/ws.err")"
# a line's note after # is no part of its name, as named_unjudged reads it (judges-named-1223's review, F11)
ws 'forward.wast  # a note' && [ "$(cat "$t/ws.list")" = "testsuite/forward.wast	$t/wt/ts/forward.wast" ] \
  && ok "N3: wasm_scripts of a line with a note after # lists its script and passes" || no "N3: wasm_scripts 'forward.wast  # a note': $(cat "$t/ws.err")"
ws forward.wast ../forward.wast "$t/wt/ts/forward.wast" nosuchscript.wast && no "N3: wasm_scripts of .., an absolute path and a script of none passed" \
  || { grep -qx 'core-kernel wasm: \.\./forward\.wast: not under the testsuite' "$t/ws.err" && grep -q "^core-kernel wasm: $t/wt/ts/forward.wast: not under" "$t/ws.err" \
         && grep -q '^core-kernel wasm: nosuchscript\.wast: no script of the testsuite' "$t/ws.err" \
         && ok "N3: wasm_scripts: a path through .., an absolute one and a script the testsuite lacks fail by name" || no "N3: wasm_scripts, not by name: $(cat "$t/ws.err")"; }
# the step and the start of a named list (judges-named-1223's review, F3): a named script they leave out fails by its name
WS_STEP=2 ws a.wast b.wast && no "N3: wasm_scripts of a.wast b.wast every 2nd passed, b.wast left out: $(cat "$t/ws.list")" \
  || { grep -q '^   FAIL core-kernel wasm b\.wast: named, and the run judged nothing of that name' "$t/ws.err" \
         && ok "N3: wasm_scripts: a named script --step leaves out fails by name" || no "N3: wasm_scripts --step 2, not by name: $(cat "$t/ws.err")"; }
WS_FROM=1 ws a.wast b.wast && no "N3: wasm_scripts of a.wast b.wast from the 2nd passed, a.wast left out" \
  || { grep -q '^   FAIL core-kernel wasm a\.wast: named' "$t/ws.err" && ok "N3: wasm_scripts: a named script --from leaves out fails by name" \
         || no "N3: wasm_scripts --from 1, not by name: $(cat "$t/ws.err")"; }
# the round trip (run_wasm, bin/core-kernel wasm) on the same testsuite, its judge a stub that keeps every STEPth script as
# arbace.kernel.wasm judge does (a module each, equal): a run that names a script the testsuite lacks judges nothing and fails by its
# name; a named script the judge's step leaves out fails by its name
rw() { # [--step N] ONLY-LINES...: run_wasm --only of the lines; its output in $t/rw.out, $t/rw.judged when the judge was reached
  local st=1; [ "$1" != --step ] || { st=$2; shift 2; }
  printf '%s\n' "$@" > "$t/rw.only"; rm -f "$t/rw.judged"
  ( eval "$(fn run_wasm "$here/bin/core-kernel")"
    arbace_tool() { case $1 in -e) echo ts ;; -m) : > "$t/rw.judged"; awk -F'\t' -v s="$7" '(NR - 1) % s == 0 { print $1 "#1\tpass\t-\t1\t" }' "$6" > "$5" ;; esac; }
    root=$here work=$t/rww REPR_WASM_TREE=$t/wt; run_wasm --only "$t/rw.only" --step "$st" ) > "$t/rw.out" 2>&1
}
rw a.wast b.wast && [ -f "$t/rw.judged" ] && ! grep -q FAIL "$t/rw.out" && ok "N3: the round trip --only of two scripts judges both and passes" \
  || no "N3: the round trip --only a.wast b.wast: $(tail -2 "$t/rw.out")"
rw 'a.wast  # a note' b.wast && [ -f "$t/rw.judged" ] && ! grep -q FAIL "$t/rw.out" && ok "N3: the round trip --only of a line with a note after # judges its script and passes (F11)" \
  || no "N3: the round trip --only 'a.wast  # a note' b.wast: $(tail -2 "$t/rw.out")"
rw forward.wast nosuchscript.wast && no "N3: the round trip --only of a script the testsuite lacks passed" \
  || { grep -q '^core-kernel wasm: nosuchscript\.wast: no script of the testsuite' "$t/rw.out" && [ ! -f "$t/rw.judged" ] \
         && ok "N3: the round trip lists its --only through wasm_scripts: a script the testsuite lacks fails by name, nothing judged" \
         || no "N3: the round trip --only nosuchscript.wast, not by name: $(tail -2 "$t/rw.out")"; }
rw --step 2 a.wast b.wast && no "N3: the round trip --only a.wast b.wast --step 2 passed, b.wast not judged" \
  || { grep -q '^   FAIL core.kernel wasm testsuite/b\.wast: named, and the run judged nothing of that name' "$t/rw.out" \
         && ok "N3: the round trip --only --step 2: a named script the judge's step leaves out fails by name" \
         || no "N3: the round trip --step 2, not by name: $(tail -2 "$t/rw.out")"; }
# N4 mach-real --only on a made-up root: the program a script, flatrun a stub printing what it prints
mr=$t/mr; mkdir -p "$mr/bin/lib/core" "$mr/.tmp/core-flat" "$mr/data"; echo v > "$mr/VERSION"
cp "$here/bin/lib/core/mach-real" "$mr/bin/lib/core/"; cp "$here/bin/lib/tmpdir.bash" "$here/bin/lib/root-guard.bash" "$mr/bin/lib/"
[ ! -f "$here/bin/lib/core/native-floor" ] || cp "$here/bin/lib/core/native-floor" "$mr/bin/lib/core/" # (mach-real reads it as it starts, native-floor-1223)
[ ! -f "$here/bin/lib/core/workdir-lock.bash" ] || cp "$here/bin/lib/core/workdir-lock.bash" "$mr/bin/lib/core/" # (mach-real holds its work directory first, workdir-lock-1224)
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
# a run that judged no program fails (its review, F1: the row read the source, and a guard's `exit 0` passed it): bound-diff's verdict,
# bd_verdict, run on the counts of a run of no program, of programs and no fault, and of a fault
bdv() { # NPROG FAULTS: bd_verdict of a run of NPROG programs and FAULTS faults; its output in $t/bdv.out
  ( eval "$(fn bd_verdict "$here/bin/lib/core/bound-diff")"; nprog=$1 runs=$1 nref=0 faults=$2 plant= fams=scalars seeds=1; bd_verdict bound-diff ) > "$t/bdv.out" 2>&1
}
bdv 0 0 && no "N5: bound-diff's verdict passed a run that judged no program: $(cat "$t/bdv.out")" \
  || { grep -q '^   FAIL bound-diff: no program judged (families scalars, seeds 1)' "$t/bdv.out" && ok "N5: bound-diff's verdict fails a run that judged no program, by its words" \
         || no "N5: bound-diff's verdict of no program, not by its words: $(cat "$t/bdv.out")"; }
bdv 2 0 && ok "N5: bound-diff's verdict passes a run of programs and no fault" || no "N5: bound-diff's verdict of 2 programs: $(cat "$t/bdv.out")"
bdv 2 1 && no "N5: bound-diff's verdict passed a fault" || ok "N5: bound-diff's verdict fails a fault"
# a list of roads that names none, or a road of none, is a usage error (status 2) before any work (F5): on a
# made-up checkout whose tool fails, so that a run that is not refused stops at its first program
plant "$t/bdr" bound-diff; mkdir -p "$t/bdr/work"; echo planted > "$t/bdr/work/flat.nodes"
bdr() { (cd "$t/bdr" && BOUND_DIFF_CORE=$bd/core timeout 60 bash bin/lib/core/bound-diff --work "$t/bdr/work" "$@" 2>&1 | { head -c 4000 > "$t/bdr.out"; cat > /dev/null; }; exit "${PIPESTATUS[0]}"); }
bdr --roads ,; s=$?; [ $s = 2 ] && grep -q "^bound-diff: --roads ',' names no road" "$t/bdr.out" && [ ! -f "$t/bdr/tool.calls" ] \
  && ok "N5: bound-diff --roads , names no road: status 2, nothing made" || no "N5: bound-diff --roads ,: status $s: $(tail -1 "$t/bdr.out")"
bdr --roads core,nosuch; s=$?; [ $s = 2 ] && grep -q '^bound-diff: --roads names nosuch, no road' "$t/bdr.out" && [ ! -f "$t/bdr/tool.calls" ] \
  && ok "N5: bound-diff --roads core,nosuch: a road of none, status 2 by its name" || no "N5: bound-diff --roads core,nosuch: status $s: $(tail -1 "$t/bdr.out")"
# seeds of no form of A-B, A or A,B,...: a usage error by its words before any work (judges-named-1223's review, F13: --seeds 3-
# ended in seq's error under set -e, status 1)
for sd in 3- x 1,x; do
  bdr --seeds "$sd"; s=$?; [ $s = 2 ] && grep -qF "bound-diff: --seeds $sd is not A-B, A or A,B,..." "$t/bdr.out" && [ ! -f "$t/bdr/tool.calls" ] \
    && ok "N5: bound-diff --seeds $sd: status 2 by its words, nothing made" || no "N5: bound-diff --seeds $sd: status $s: $(tail -1 "$t/bdr.out")"
done

# N6 flat-diff's family (fd_family, fd_verdict) on stubs: the generator, the roads and the judge stubs; a generator that wrote no list
# (a family of none) fails by the family's name, a list of no program (--count 0) fails, one raised program judged passes
fdw=$t/fd; mkdir -p "$fdw"
fdfam() { # MODE FAMILY: fd_family of FAMILY, the generator's MODE none (no list, status 1), empty (an empty list) or one; output in $t/fd.out
  ( eval "$(fn fd_family "$here/bin/lib/core/flat-diff")"; eval "$(fn fd_verdict "$here/bin/lib/core/flat-diff")"
    fd_tool() { case $1:$FD_MODE in gen:none) echo "flat-diff: no family $2"; return 1 ;; gen:empty) : > "$5/list.tsv" ;;
                  gen:one) printf '%s-0\ta.nodes\ta.core\t0\n' "$2" > "$5/list.tsv" ;; esac; }
    fd_random_floor() { :; } # (its own control is in flat-diff)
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

# F5 (judges-named-1223's review): flat-diff of a list of roads that names none, of a road of none, of a list of families that names
# none: a usage error (status 2) before any work, on a made-up checkout whose tool fails
plant "$t/fdr" flat-diff
fdr() { (cd "$t/fdr" && CORE_KERNEL_WORK=$t/fdr/work timeout 60 bash bin/lib/core/flat-diff "$@") > "$t/fdr.out" 2>&1; }
fdr --roads ,; s=$?; [ $s = 2 ] && grep -q "^core-kernel flat-diff: --roads ',' names no road" "$t/fdr.out" && [ ! -f "$t/fdr/tool.calls" ] \
  && ok "N6: flat-diff --roads , names no road: status 2, nothing made" || no "N6: flat-diff --roads ,: status $s: $(tail -1 "$t/fdr.out")"
fdr --roads ci,nosuch+plant; s=$?; [ $s = 2 ] && grep -q '^core-kernel flat-diff: --roads names nosuch+plant, no road' "$t/fdr.out" && [ ! -f "$t/fdr/tool.calls" ] \
  && ok "N6: flat-diff --roads ci,nosuch+plant: a road of none, status 2 by its name" || no "N6: flat-diff --roads ci,nosuch+plant: status $s: $(tail -1 "$t/fdr.out")"
fdr --family ,; s=$?; [ $s = 2 ] && grep -q "^core-kernel flat-diff: --family ',' names no family" "$t/fdr.out" && [ ! -f "$t/fdr/tool.calls" ] \
  && ok "N6: flat-diff --family , names no family: status 2, nothing made" || no "N6: flat-diff --family ,: status $s: $(tail -1 "$t/fdr.out")"

# N7 the helper, named_unjudged NAMED JUDGED: each name of NAMED that JUDGED lacks fails by its name, whole names compared (never a
# pattern, never a prefix), each once; JUDGED empty fails every name; NAMED of no name fails; comments and blank lines are no names
nu() { # NAMED-LINES -- JUDGED-LINES: named_unjudged T of the two; its output in $t/nu.out
  local a=() b=(); while [ "$1" != -- ]; do a+=("$1"); shift; done; shift; b=("$@")
  printf '%s\n' "${a[@]}" > "$t/nu.named"; { [ ${#b[@]} = 0 ] || printf '%s\n' "${b[@]}"; } > "$t/nu.judged"
  named_unjudged T "$t/nu.named" "$t/nu.judged" > "$t/nu.out" 2>&1
}
nu a '# a comment' 'b  # a note' '' -- b a x && [ ! -s "$t/nu.out" ] && ok "N7: named_unjudged: every name judged passes, comments no names" \
  || no "N7: named_unjudged of a, b judged: $(cat "$t/nu.out")"
nu a b c a -- c && no "N7: named_unjudged passed a and b not judged" \
  || { [ "$(cat "$t/nu.out")" = "$(printf '   FAIL T a: named, and the run judged nothing of that name\n   FAIL T b: named, and the run judged nothing of that name')" ] \
         && ok "N7: named_unjudged: each name not judged fails by its name, once, in order" || no "N7: named_unjudged of a b c a, c judged: $(cat "$t/nu.out")"; }
nu ab -- abc xab a && no "N7: named_unjudged took ab for abc, xab or a" \
  || { grep -q '^   FAIL T ab: named' "$t/nu.out" && ok "N7: named_unjudged compares whole names: ab is not abc, xab or a" || no "N7: named_unjudged ab: $(cat "$t/nu.out")"; }
nu a b -- && no "N7: named_unjudged passed a judged list that is empty" \
  || { [ "$(grep -c '^   FAIL T [ab]: named' "$t/nu.out")" = 2 ] && ok "N7: named_unjudged: an empty judged list fails every name" || no "N7: named_unjudged, nothing judged: $(cat "$t/nu.out")"; }
nu '# only a comment' -- a && no "N7: named_unjudged passed a list of no name" \
  || { grep -q '^   FAIL T: a named run that names nothing judges nothing' "$t/nu.out" && ok "N7: named_unjudged: a named list of no name fails" || no "N7: named_unjudged, no name: $(cat "$t/nu.out")"; }
# named_rows NAMED FILE, the drivers' filter (judges-named-1223's review, F11): FILE's rows whose first field is a name of NAMED, NAMED
# read as named_unjudged reads it (a note after #, a comment line), whole names, never a prefix
printf 'a\tx\nab\ty\nb\tz\n' > "$t/nr.file"; printf 'a  # a note\n# ab\nb\n' > "$t/nr.named"
[ "$(named_rows "$t/nr.named" "$t/nr.file" 2>&1)" = "$(printf 'a\tx\nb\tz')" ] && ok "N7: named_rows keeps the rows of the names, a note no part of a name, ab not a" \
  || no "N7: named_rows: $(named_rows "$t/nr.named" "$t/nr.file" 2>&1 | tr '\t\n' ' |')"
printf '# none\n' > "$t/nr.named"; [ -z "$(named_rows "$t/nr.named" "$t/nr.file" 2>/dev/null)" ] && ok "N7: named_rows of a list of no name keeps no row" \
  || no "N7: named_rows of no name kept: $(named_rows "$t/nr.named" "$t/nr.file" | tr '\t\n' ' |')"

# N8 the LLVM drivers on made-up checkouts (F7): --only filtered the corpus's list, and a name of none, or one the run could not judge,
# was dropped unsaid; each fails by its name, before the judge (the tool) runs; a list of names it has reaches the judge
lo() { # SCRIPT ONLY-LINES -- ARGS...: bin/lib/core/SCRIPT --only of the lines on $t/l-SCRIPT; output in $t/lo.out
  local s=$1 d=$t/l-$1; shift; local a=(); while [ "$1" != -- ]; do a+=("$1"); shift; done; shift
  printf '%s\n' "${a[@]}" > "$d/only"; rm -f "$d/tool.calls"
  (cd "$d" && CORE_KERNEL_WORK=$d/work timeout 60 bash "bin/lib/core/$s" "$@" --only "$d/only") > "$t/lo.out" 2>&1
}
loj() { [ -f "$t/l-$1/tool.calls" ]; }  # whether the judge (the tool) ran
plant "$t/l-llvm-direct" llvm-direct; plant "$t/l-llvm-native" llvm-native
lo llvm-direct m.a -- ; loj llvm-direct && ! grep -q FAIL "$t/lo.out" && ok "N8: llvm-direct --only of a module reaches the judge" || no "N8: llvm-direct --only m.a: $(tail -2 "$t/lo.out")"
# a line's note after # is no part of its name: the filter reads the list as named_unjudged does (judges-named-1223's review, F11)
lo llvm-direct 'm.a  # a note' -- ; loj llvm-direct && ! grep -q FAIL "$t/lo.out" && ok "N8: llvm-direct --only of a line with a note after # reaches the judge" \
  || no "N8: llvm-direct --only 'm.a  # a note': $(tail -2 "$t/lo.out")"
lo llvm-direct m.a m.nosuch -- && no "N8: llvm-direct --only of a module and a name of none passed" \
  || { grep -q '^   FAIL core.kernel llvm-direct m.nosuch: named' "$t/lo.out" && ! loj llvm-direct && ok "N8: llvm-direct --only: a name of no module fails by name, nothing judged" \
         || no "N8: llvm-direct --only m.nosuch, not by name: $(tail -2 "$t/lo.out")"; }
lo llvm-native m.a -- --census --corpus c-O0; loj llvm-native && ! grep -q FAIL "$t/lo.out" && ok "N8: llvm-native --census --only of a module reaches the census" \
  || no "N8: llvm-native --census --only m.a: $(tail -2 "$t/lo.out")"
lo llvm-native 'm.a  # a note' -- --census --corpus c-O0; loj llvm-native && ! grep -q FAIL "$t/lo.out" \
  && ok "N8: llvm-native --census --only of a line with a note after # reaches the census (F11)" || no "N8: llvm-native --census 'm.a  # a note': $(tail -2 "$t/lo.out")"
# llvm-native's run (no --census): a line's note is no part of its name, nor an expectation of its verdict (F11)
lo llvm-native 'm.a  # a note' -- --corpus c-O0; loj llvm-native && ! grep -q FAIL "$t/lo.out" \
  && ok "N8: llvm-native --only of a line with a note after # reaches the units' judge, no expectation read from the note" \
  || no "N8: llvm-native --only 'm.a  # a note': $(grep -m3 FAIL "$t/lo.out" | tr '\n' ' ') $(tail -1 "$t/lo.out")"
lo llvm-native m.a m.nosuch -- --census --corpus c-O0 && no "N8: llvm-native --census --only of a name of none passed" \
  || { grep -q '^   FAIL core.kernel llvm-native census m.nosuch: named' "$t/lo.out" && ! loj llvm-native \
         && ok "N8: llvm-native --census --only: a name of no module fails by name, nothing counted" || no "N8: llvm-native --census m.nosuch, not by name: $(tail -2 "$t/lo.out")"; }
# llvm-cpp: the records' programs samples/a.cpp (its IR) and samples/b.cpp (clang gave none); llvm-rust: test/rust/eval/a.rs and b.rs,
# the pack a.rs's IR alone, b.rs rustc's no-build
d=$t/l-llvm-cpp; plant "$d" llvm-cpp; mkdir -p "$d/test/cpp" "$d/packs/cpp-ir-samples/samples/a.cpp" "$d/packs/cpp-ir-samples/samples/b.cpp"
printf '["samples/a.cpp" :pass]\n["samples/b.cpp" :pass]\n' > "$d/test/cpp/check-linux-amd64.edn"
echo 'oracle_pin_name() { basename "$1" .sha256; }; oracle_unpack() { echo "$root/packs"; }' > "$d/test/oracle-records/oracle.bash"
echo 0 > "$d/packs/cpp-ir-samples/samples/a.cpp/ir.status"; echo x > "$d/packs/cpp-ir-samples/samples/a.cpp/x.ll"
echo 1 > "$d/packs/cpp-ir-samples/samples/b.cpp/ir.status"; echo 'error: no' > "$d/packs/cpp-ir-samples/samples/b.cpp/ir.log"
lo llvm-cpp samples/a.cpp -- --corpus samples; loj llvm-cpp && ! grep -q FAIL "$t/lo.out" && ok "N8: llvm-cpp --only of a program with its IR reaches the judge" \
  || no "N8: llvm-cpp --only samples/a.cpp: $(tail -2 "$t/lo.out")"
lo llvm-cpp 'samples/a.cpp  # a note' -- --corpus samples; loj llvm-cpp && ! grep -q FAIL "$t/lo.out" \
  && ok "N8: llvm-cpp --only of a line with a note after # reaches the judge (F11)" || no "N8: llvm-cpp --only 'samples/a.cpp  # a note': $(tail -2 "$t/lo.out")"
lo llvm-cpp samples/a.cpp samples/b.cpp samples/nosuch.cpp -- --corpus samples && no "N8: llvm-cpp --only of a program of no IR and a name of none passed" \
  || { grep -q '^   FAIL core.kernel llvm-cpp samples/b.cpp: named' "$t/lo.out" && grep -q '^   FAIL core.kernel llvm-cpp samples/nosuch.cpp: named' "$t/lo.out" && ! loj llvm-cpp \
         && ok "N8: llvm-cpp --only: a program clang gave no IR and a name of none fail by name, nothing judged" || no "N8: llvm-cpp --only, not by name: $(tail -3 "$t/lo.out")"; }
d=$t/l-llvm-rust; plant "$d" llvm-rust; mkdir -p "$d/test/rust/eval" "$d/test/rust/ir" "$t/rp/test%rust%eval%a.rs"
: > "$d/test/rust/eval/a.rs"; : > "$d/test/rust/eval/b.rs"; echo '[{:id "test/rust/eval/b.rs" :status :no-build}]' > "$d/test/rust/ref-rustc-1.99.1.edn"
echo 0 > "$t/rp/test%rust%eval%a.rs/ir.status"; : > "$t/rp/test%rust%eval%a.rs/x.ll"; : > "$t/rp/test%rust%eval%a.rs/shim.ll"
tar -cJf "$d/test/rust/ir/samples.tar.xz" -C "$t/rp" . && (cd "$t/rp" && find . -type f | LC_ALL=C sort | xargs sha256sum) > "$d/test/rust/ir/samples.sha256"
RSI_SHIM=pack lo llvm-rust test/rust/eval/a.rs -- --corpus samples; loj llvm-rust && ! grep -q FAIL "$t/lo.out" && ok "N8: llvm-rust --only of a program reaches the judge" \
  || no "N8: llvm-rust --only test/rust/eval/a.rs: $(tail -2 "$t/lo.out")"
RSI_SHIM=pack lo llvm-rust 'test/rust/eval/a.rs  # a note' -- --corpus samples; loj llvm-rust && ! grep -q FAIL "$t/lo.out" \
  && ok "N8: llvm-rust --only of a line with a note after # reaches the judge (F11)" || no "N8: llvm-rust --only 'test/rust/eval/a.rs  # a note': $(tail -2 "$t/lo.out")"
RSI_SHIM=pack lo llvm-rust test/rust/eval/a.rs test/rust/eval/b.rs test/rust/eval/nosuch.rs -- --corpus samples && no "N8: llvm-rust --only of a no-build and a name of none passed" \
  || { grep -q '^   FAIL core.kernel llvm-rust test/rust/eval/b.rs: named' "$t/lo.out" && grep -q '^   FAIL core.kernel llvm-rust test/rust/eval/nosuch.rs: named' "$t/lo.out" \
         && ! loj llvm-rust && ok "N8: llvm-rust --only: a program rustc did not build and a name of none fail by name, nothing judged" \
         || no "N8: llvm-rust --only, not by name: $(tail -3 "$t/lo.out")"; }

# N9 the drivers sourced by bin/core-kernel, on stubs (F7, F6): haskell's round trip and its --run, scheme, go --run and the corpus
# driver (cgo's, c2r's): a name of none, one their step or sample left out, one they could not judge, each fails by its name before
# the judge; a list of names they have reaches it
mkdir -p "$t/hk/pk/haskell-stg-libs-O0-ghc-9.14.1" "$t/hk/pk/haskell-stg-progs/p/stg" "$t/hk/bin"
: > "$t/hk/pk/haskell-stg-libs-O0-ghc-9.14.1/A.stg.ae"; : > "$t/hk/pk/haskell-stg-libs-O0-ghc-9.14.1/B.stg.ae"; : > "$t/hk/pk/haskell-stg-progs/p/stg/Main.stg.ae"
printf '#!/bin/bash\necho "%s"; echo "%s"\n' "$t/hk/pk" "$t/hk/pk" > "$t/hk/bin/oracle-records"; chmod +x "$t/hk/bin/oracle-records"
hk() { # ONLY-LINES -- ARGS...: run_haskell ARGS --only of the lines; output in $t/hk.out, $t/hk.judged when the judge ran
  local a=(); while [ "$1" != -- ]; do a+=("$1"); shift; done; shift
  printf '%s\n' "${a[@]}" > "$t/hk.only"; rm -f "$t/hk.judged"
  ( eval "$(fn run_haskell "$here/bin/lib/core/haskell")"; arbace_tool() { : > "$t/hk.judged"; return 1; }
    root=$t/hk work=$t/hkw; run_haskell "$@" --only "$t/hk.only" ) > "$t/hk.out" 2>&1
}
hk lib/A prog/p/Main -- ; [ -f "$t/hk.judged" ] && ! grep -q FAIL "$t/hk.out" && ok "N9: haskell --only of a library's module and a program's reaches the judge" \
  || no "N9: haskell --only lib/A prog/p/Main: $(tail -2 "$t/hk.out")"
hk 'lib/A  # the one module' -- ; [ -f "$t/hk.judged" ] && ! grep -q FAIL "$t/hk.out" && ok "N9: haskell --only of a line with a note after # reaches the judge (F11)" \
  || no "N9: haskell --only 'lib/A  # the one module': $(tail -2 "$t/hk.out")"
hk lib/A lib/nosuch -- && no "N9: haskell --only of a name of none passed" \
  || { grep -q '^   FAIL core.kernel haskell lib/nosuch: named' "$t/hk.out" && [ ! -f "$t/hk.judged" ] && ok "N9: haskell --only: a name of none fails by name, nothing judged" \
         || no "N9: haskell --only lib/nosuch, not by name: $(tail -2 "$t/hk.out")"; }
hk lib/B -- --step 2 && no "N9: haskell --only lib/B --step 2 passed, lib/B left out" \
  || { grep -q '^   FAIL core.kernel haskell lib/B: named' "$t/hk.out" && [ ! -f "$t/hk.judged" ] && ok "N9: haskell --only --step: a named module the step leaves out fails by name" \
         || no "N9: haskell --step 2, not by name: $(tail -2 "$t/hk.out")"; }
hr() { # ONLY-LINES -- ARGS...: run_haskell_run ARGS --only of the lines over a plan of a and b; output in $t/hr.out, $t/hr.planned when planned
  local a=(); while [ "$1" != -- ]; do a+=("$1"); shift; done; shift
  printf '%s\n' "${a[@]}" > "$t/hr.only"; rm -f "$t/hr.planned"
  ( eval "$(fn run_haskell_run "$here/bin/lib/core/haskell-run")"; hs_env() { :; }; hs_corpora() { printf 'a\037x\nb\037y\n' > "$1/hsi-plan.txt"; }
    hs_plan() { : > "$t/hr.planned"; return 1; }; work=$t/hrw; run_haskell_run "$@" --only "$t/hr.only" ) > "$t/hr.out" 2>&1
}
hr a b -- ; [ -f "$t/hr.planned" ] && ! grep -q FAIL "$t/hr.out" && ok "N9: haskell --run --only of two programs plans both" || no "N9: haskell --run --only a b: $(tail -2 "$t/hr.out")"
hr a nosuch -- && no "N9: haskell --run --only of a name of none passed" \
  || { grep -q '^   FAIL core-kernel haskell --run nosuch: named' "$t/hr.out" && [ ! -f "$t/hr.planned" ] && ok "N9: haskell --run --only: a name of none fails by name, nothing planned" \
         || no "N9: haskell --run --only nosuch, not by name: $(tail -2 "$t/hr.out")"; }
hr b -- --step 2 && no "N9: haskell --run --only b --step 2 passed, b left out" \
  || { grep -q '^   FAIL core-kernel haskell --run b: named' "$t/hr.out" && ok "N9: haskell --run --only --step: a named program the step leaves out fails by name" \
         || no "N9: haskell --run --step 2, not by name: $(tail -2 "$t/hr.out")"; }
mkdir -p "$t/sc/.tmp/si"; : > "$t/sc/.tmp/si/psyntax.pp.ss"
printf '#!/bin/bash\nf=${@: -1}; [ "$f" != bad.ss ] || exit 3\nwhile [ $# -gt 0 ]; do [ "$1" != --aot-dump ] || { echo d > "$2"; shift; }; shift; done\n' > "$t/sc/.tmp/si/si-light"
chmod +x "$t/sc/.tmp/si/si-light"
sc() { # ONLY-LINES -- ARGS...: run_scheme ARGS --only over p1, p2 and bad (its expansion fails); output in $t/sc.out, $t/sc.judged when judged
  local a=(); while [ "$1" != -- ]; do a+=("$1"); shift; done; shift
  printf '%s\n' "${a[@]}" > "$t/sc.only"; rm -f "$t/sc.judged"
  ( eval "$(fn run_scheme "$here/bin/lib/core/scheme")"; eval "$(fn scheme_nodump_held "$here/bin/lib/core/scheme")"; arbace_tool() { : > "$t/sc.judged"; return 1; }
    scheme_list() { printf 'p1\t%s\tp1.ss\t\t\np2\t%s\tp2.ss\t\t\nbad\t%s\tbad.ss\t\t\n' "$t" "$t" "$t" > "$2/list.tsv"; : > "$2/record"; }
    root=$t/sc work=$t/scw; run_scheme "$@" --only "$t/sc.only" ) > "$t/sc.out" 2>&1
}
sc p1 p2 -- ; [ -f "$t/sc.judged" ] && ! grep -q FAIL "$t/sc.out" && ok "N9: scheme --only of two programs judges both" || no "N9: scheme --only p1 p2: $(tail -2 "$t/sc.out")"
sc 'p1  # a note' -- ; [ -f "$t/sc.judged" ] && grep -q ': 1 dumps' "$t/sc.out" && ! grep -q FAIL "$t/sc.out" \
  && ok "N9: scheme --only of a line with a note after # dumps and judges its program (F11)" || no "N9: scheme --only 'p1  # a note': $(tail -2 "$t/sc.out")"
sc p1 p2 nosuch bad -- --step 2 && no "N9: scheme --only of a name of none, one the step leaves out and one of no dump passed" \
  || { grep -q '^   FAIL core-kernel scheme check p2: named' "$t/sc.out" && grep -q '^   FAIL core-kernel scheme check nosuch: named' "$t/sc.out" \
         && grep -q '^   FAIL core-kernel scheme check bad: named' "$t/sc.out" && grep -q '^   no-dump bad: the expansion fails' "$t/sc.out" && [ ! -f "$t/sc.judged" ] \
         && ok "N9: scheme --only: a name of none, one --step leaves out and one of no dump fail by name, nothing judged" || no "N9: scheme --only, not by name: $(tail -4 "$t/sc.out")"; }
# a program whose expansion fails, judged by si's own judge over the checkout's programs.edn, golden outputs and record
# (scheme_nodump_held, proof-cures-1230): ID STATUS ERROR, what the expansion left (its stdout empty)
scn() {
  rm -rf "$t/scn"; mkdir -p "$t/scn/log"; local nm=${1//\//__}
  echo "$2" > "$t/scn/log/$nm.rc"; : > "$t/scn/log/$nm.out"; printf '%s\n' "$3" > "$t/scn/log/$nm.err"
  printf '%s\tno-dump\tthe expansion fails: status %s: %s\n' "$1" "$2" "$3" > "$t/scn/no-dump.tsv"
  ( eval "$(fn scheme_nodump_held "$here/bin/lib/core/scheme")"; root=$here; cd "$here" && scheme_nodump_held "$t/scn" check ) > "$t/scn.out" 2>&1
}
scn_ok() { if scn "$@" && grep -q "^   ok   $1: no dump" "$t/scn.out"; then ok "N9: scheme, no dump: $1 ends as si's record says"; else no "N9: scheme, no dump: $1: $(tail -2 "$t/scn.out")"; fi; }
scn_bad() { # NAME WORDS ID STATUS ERROR: a FAIL by the program's name, WORDS among what the judge found
  local name=$1 words=$2; shift 2
  if scn "$@"; then no "N9: scheme, no dump: $name passed"
  elif grep -q "^   FAIL $1: no dump" "$t/scn.out" && grep -q "$words" "$t/scn.out"; then ok "N9: scheme, no dump: $name fails by name"
  else no "N9: scheme, no dump: $name, not by name: $(tail -3 "$t/scn.out")"; fi
}
sc_lib='Exception in expander: cannot locate library in library-path with irritant'
scn_ok racket/run 255 "$sc_lib (tests r6rs run)"      # :non-pass in the record, its item of the class :suite-ill-formed
scn_ok larceny/cpoint 255 "$sc_lib (err5rs records inspection)"   # :pass, the golden's expected error
for st in 124 126 127 137; do                         # a time limit, not started (twice), a signal: each by both judges
  scn_bad "racket/run's status $st" "no-report racket/run status $st" racket/run $st "$sc_lib (tests r6rs run)"
  scn_bad "larceny/cpoint's status $st" "crash larceny/cpoint status $st" larceny/cpoint $st "$sc_lib (err5rs records inspection)"
done
scn_bad "racket/run's other error" 'no-report racket/run status 255: .*(other lib)' racket/run 255 "$sc_lib (other lib)"
scn_bad "larceny/cpoint's other error" 'error-differs larceny/cpoint' larceny/cpoint 255 'Exception in car: 1 is not a pair'
scn_bad "a suite's program si runs" 'no-report racket/base status 255' racket/base 255 "$sc_lib (tests r6rs run)"
scn_bad "a golden program si runs" 'crash si/amb status 255' si/amb 255 "$sc_lib (tests r6rs run)"
scn_bad "a program the record lacks" 'nosuch/program' nosuch/program 255 "$sc_lib (tests r6rs run)"
mkdir -p "$t/gr/bin/lib" "$t/gr/forms/go/test"; echo 'arbace_host_exe() { echo exe; }' > "$t/gr/bin/lib/host.bash"
printf 'ok\ta.go\nok\tb.go\n' > "$t/gr/forms.tsv"; echo '(ns a)' > "$t/gr/forms/go/test/a.ae"
gr() { # IDS...: run_go_run --only IDS (a has forms, b none); output in $t/gr.out, $t/gr.lowered when lowered
  rm -f "$t/gr.lowered"
  ( eval "$(fn go_names "$here/bin/lib/core/go-run")"; eval "$(fn go_run_list "$here/bin/lib/core/go-run")"; eval "$(fn run_go_run "$here/bin/lib/core/go-run")"
    go_action() { tmo=10; args=(); }; go_importcfg() { echo cfg; }; arbace_tool() { : > "$t/gr.lowered"; return 1; }
    root=$t/gr work=$t/grw GO_CORE_FORMS=$t/gr/forms; run_go_run --run --only "$@" ) > "$t/gr.out" 2>&1
}
gr a; [ -f "$t/gr.lowered" ] && ! grep -q FAIL "$t/gr.out" && ok "N9: go --run --only of a program with forms lowers it" || no "N9: go --run --only a: $(tail -2 "$t/gr.out")"
gr a b && no "N9: go --run --only of a program of no forms passed" \
  || { grep -q '^   FAIL core-kernel go --run b: named' "$t/gr.out" && grep -q '^   skipped b	no-forms' "$t/gr.out" && [ ! -f "$t/gr.lowered" ] \
         && ok "N9: go --run --only: a program of no forms fails by name, its skipped row beside, nothing lowered" || no "N9: go --run --only b, not by name: $(tail -3 "$t/gr.out")"; }
gr; s=$?; [ $s = 2 ] && grep -q '^core-kernel go --run: --only names no program' "$t/gr.out" && [ ! -f "$t/gr.lowered" ] \
  && ok "N9: go --run --only of no name: a usage error, status 2, nothing lowered" || no "N9: go --run --only of no name: status $s: $(tail -2 "$t/gr.out")"
# a name with a glob's character is that name, never the files it matches where the run stands (judges-named-1223's review, F12): run
# in $t/gr, whose forms and forms.tsv 'f*' matched; go --run and the round trip (run_go, the list it hands the judge)
(cd "$t/gr" && gr 'f*') && no "N9: go --run --only 'f*' of no forms passed" \
  || { grep -q '^   FAIL core-kernel go --run f\*: named' "$t/gr.out" && ! grep -q 'FAIL core-kernel go --run forms' "$t/gr.out" \
         && ok "N9: go --run --only 'f*': the name itself fails by name, not the files it matches" || no "N9: go --run --only 'f*': $(grep FAIL "$t/gr.out" | head -3)"; }
mkdir -p "$t/gr/test"
rg() { # IDS...: run_go --only IDS in $t/gr; the ids its judge was handed in $t/rg.ids
  rm -f "$t/rg.ids"
  ( eval "$(fn run_go "$here/bin/lib/core/go")"; arbace_tool() { cut -f1 "$6" > "$t/rg.ids"; return 1; }
    root=$t/gr work=$t/rgw GO_CORE_FORMS=$t/gr/forms ARBACE_GOROOT=$t/gr; cd "$t/gr" && run_go --only "$@" ) > "$t/rg.out" 2>&1
}
rg 'f*' a; [ "$(cat "$t/rg.ids" 2>&1 | tr '\n' ' ')" = "f* a " ] && ok "N9: go's round trip --only 'f*' a hands its judge the names themselves" \
  || no "N9: go's round trip --only 'f*' a handed: $(cat "$t/rg.ids" 2>&1 | tr '\n' ' ')"
# --only of no name, or of blanks alone, is a usage error, never the whole corpus (judges-named-1223's review, F14: the round trip
# ran its whole corpus, and held to the record a run that named nothing passed as a whole run)
rg; s=$?; [ $s = 2 ] && grep -q '^core-kernel go: --only names no program' "$t/rg.out" && [ ! -f "$t/rg.ids" ] \
  && ok "N9: go's round trip --only of no name: a usage error, status 2, nothing judged" || no "N9: go's round trip --only of no name: status $s: $(tail -2 "$t/rg.out")"
rg ' '; s=$?; [ $s = 2 ] && grep -q '^core-kernel go: --only names no program' "$t/rg.out" && [ ! -f "$t/rg.ids" ] \
  && ok "N9: go's round trip --only of a blank: a usage error, status 2, nothing judged" || no "N9: go's round trip --only ' ': status $s: $(tail -2 "$t/rg.out")"
(cd "$t/gr" && gr ''); s=$?; [ $s = 2 ] && grep -q '^core-kernel go --run: --only names no program' "$t/gr.out" && [ ! -f "$t/gr.lowered" ] \
  && ok "N9: go --run --only of an empty name: a usage error, status 2, nothing lowered" || no "N9: go --run --only '': status $s: $(tail -2 "$t/gr.out")"
cdp() { # SAMPLE: cd_prepare of a plan of tx/a.c and tx/b.c, --only both, every SAMPLEth; output in $t/cd.out
  printf 'tx/a.c\ntx/b.c\n' > "$t/cd.only"
  ( eval "$(fn cd_prepare "$here/bin/lib/core/corpus-driver")"; c_list() { mkdir -p "$1"; printf 'tx/a.c\tx\ntx/b.c\tx\n' > "$1/list.tsv"; }
    cw=$t/cdw corpora=tx only=$t/cd.only sample=$1 resume= jobs=1 subset=--subset; cd_prepare cgo 10 ) > "$t/cd.out" 2>&1
}
cdp 1 && [ "$(cut -f1 "$t/cdw/list.tsv" | tr '\n' ' ')" = "tx/a.c tx/b.c " ] && ok "N9: the corpus driver --only of two programs lists both" || no "N9: cd_prepare --only, sample 1: $(tail -2 "$t/cd.out")"
cdp 2 && no "N9: the corpus driver --only tx/a.c tx/b.c --sample 2 passed, tx/b.c left out" \
  || { grep -q '^   FAIL core.kernel cgo tx/b.c: named' "$t/cd.out" && ok "N9: the corpus driver --only --sample: a named program the sample leaves out fails by name" \
         || no "N9: cd_prepare --sample 2, not by name: $(tail -2 "$t/cd.out")"; }

# N10 the managed compilers' named lists (F4, F7): managed-wasm's own scripts (test/..., .tmp/...) each a script of the checkout, else
# by its name before anything is planned; managed-js essential --only takes whole IDs (a regex matched a substring), one its list
# lacks failing by its name
mw() { # LINES...: mw_scripts of the lines; output in $t/mw.out, $t/mw.planned when planning was reached
  printf '%s\n' "$@" > "$t/mw.only"; rm -rf "$t/mw.planned" "$t/mww"; mkdir -p "$t/mww"
  ( eval "$(fn mw_scripts "$here/bin/lib/core/managed-wasm")"; wasm_prepare() { : > "$t/mw.planned"; : > "$1/units.list"; }
    root=$here; mw_scripts "$t/mw.only" "$t/mww" ) > "$t/mw.out" 2>&1
}
mw test/core/kernel/managed-wasm-call.wast; [ -f "$t/mw.planned" ] && ! grep -q FAIL "$t/mw.out" && ok "N10: managed-wasm of a script of the checkout plans it" \
  || no "N10: managed-wasm of managed-wasm-call.wast: $(tail -2 "$t/mw.out")"
mw test/core/kernel/managed-wasm-call.wast test/core/kernel/nosuch.wast .tmp/../test/core/kernel/managed-wasm-call.wast && no "N10: managed-wasm of a script of none passed" \
  || { grep -q '^   FAIL managed-wasm test/core/kernel/nosuch.wast: no script of the checkout' "$t/mw.out" \
         && grep -q '^   FAIL managed-wasm \.tmp/\.\./test/core/kernel/managed-wasm-call.wast: no script of the checkout (or a path through ..)' "$t/mw.out" && [ ! -f "$t/mw.planned" ] \
         && ok "N10: managed-wasm: a script of none and a path through .. fail by name, nothing planned" || no "N10: managed-wasm, not by name: $(tail -2 "$t/mw.out")"; }
d=$t/mj; plant "$d" managed-js; mkdir -p "$d/bin/lib/repr-js" "$d/bin/lib/jsi" "$d/test/js"
: > "$d/bin/lib/host.bash"; : > "$d/bin/lib/repr-js/build.bash"; : > "$d/bin/lib/core/js-run"; echo 'jsi_exe() { echo jsi; }' > "$d/bin/lib/core/js"
echo 'jscorp_root() { echo "$root/t262"; }' > "$d/bin/lib/repr-js/corpora.bash"; echo 'jsi_check_plan() { : > "$root/plan.reached"; }' > "$d/bin/lib/jsi/check.bash"
printf '# the essential runs\nown:a\nown:ab\n' > "$d/test/js/essential-aot.txt"
mj() { (cd "$d" && rm -f plan.reached && MANAGED_JS_NOBUILD=1 timeout 60 bash bin/lib/core/managed-js essential --only "$1") > "$t/mj.out" 2>&1; }
mj own:a; [ -f "$d/plan.reached" ] && [ "$(cat "$d/.tmp/core-js/mc/essential.d/ids")" = own:a ] && ok "N10: managed-js essential --only own:a runs own:a alone, not own:ab" \
  || no "N10: managed-js essential --only own:a: $(cat "$d/.tmp/core-js/mc/essential.d/ids" | tr '\n' ' '): $(tail -2 "$t/mj.out")"
mj own:a,own:nosuch && no "N10: managed-js essential --only of a name of none passed" \
  || { grep -q '^   FAIL managed-js essential own:nosuch: no run of' "$t/mj.out" && [ ! -f "$d/plan.reached" ] \
         && ok "N10: managed-js essential --only: a name its list lacks fails by name, nothing planned" || no "N10: managed-js --only own:nosuch, not by name: $(tail -2 "$t/mj.out")"; }
(cd "$d" && rm -f plan.reached && MANAGED_JS_NOBUILD=1 timeout 60 bash bin/lib/core/managed-js own --only own:a) > "$t/mj.out" 2>&1; s=$?
[ $s = 2 ] && grep -q '^managed-js own: no --only or --list' "$t/mj.out" && [ ! -f "$d/plan.reached" ] \
  && ok "N10: managed-js own --only: a usage error, status 2 (own's list is its own)" || no "N10: managed-js own --only own:a: status $s: $(tail -2 "$t/mj.out")"
# the options in any order, each read (judges-named-1223's review, F10: only the first was, and --list L --only ID planned all of L);
# one it does not take a usage error before any work
printf 'own:a\nown:ab\n' > "$d/test/js/l.txt"
mja() { (cd "$d" && rm -f plan.reached && MANAGED_JS_NOBUILD=1 timeout 60 bash bin/lib/core/managed-js essential "$@") > "$t/mj.out" 2>&1; }
mja --list test/js/l.txt --only own:a; [ -f "$d/plan.reached" ] && [ "$(cat "$d/.tmp/core-js/mc/essential.d/ids")" = own:a ] \
  && ok "N10: managed-js essential --list L --only own:a runs own:a alone" \
  || no "N10: managed-js essential --list L --only own:a: $(cat "$d/.tmp/core-js/mc/essential.d/ids" 2>&1 | tr '\n' ' '): $(tail -2 "$t/mj.out")"
mja --list test/js/l.txt --only own:nosuch && no "N10: managed-js essential --list L --only own:nosuch passed" \
  || { grep -q '^   FAIL managed-js essential own:nosuch: no run of' "$t/mj.out" && [ ! -f "$d/plan.reached" ] \
         && ok "N10: managed-js essential --list L --only own:nosuch: the name fails by name, nothing planned" \
         || no "N10: managed-js --list L --only own:nosuch, not by name: $(tail -2 "$t/mj.out")"; }
mja --only own:a --nosuch; s=$?; [ $s = 2 ] && grep -q '^managed-js essential: no option --nosuch' "$t/mj.out" && [ ! -f "$d/plan.reached" ] \
  && ok "N10: managed-js essential of an option it does not take: a usage error, status 2, nothing planned" \
  || no "N10: managed-js essential --only own:a --nosuch: status $s: $(tail -2 "$t/mj.out")"
# N11 mlir-flat run LIST on a made-up checkout: a line whose file is missing fails by name before anything is built (it ended in a
# FileNotFoundException), a list of none fails; a list of a file there is reaches the build (the tool)
d=$t/mf; plant "$d" mlir-flat; mkdir -p "$d/test/mlir/synth"; : > "$d/test/mlir/synth/a.mlir"
mf() { # LINES...: mlir-flat run of the lines (CORPUS<tab>FILE); output in $t/mf.out
  printf '%s\n' "$@" > "$t/mf.list"; rm -f "$d/tool.calls"
  (cd "$d" && MLIR_FLAT_WORK=$d/work REPR_MLIR_SRC=$t/nosrc timeout 60 bash bin/lib/core/mlir-flat run "$t/mf.list") > "$t/mf.out" 2>&1
}
mf "synth	a.mlir"; [ -f "$d/tool.calls" ] && ! grep -q FAIL "$t/mf.out" && ok "N11: mlir-flat run of a file there is reaches the build" || no "N11: mlir-flat run of a.mlir: $(tail -2 "$t/mf.out")"
mf "synth	a.mlir" "synth	nosuch.mlir" && no "N11: mlir-flat run of a missing file passed" \
  || { grep -q '^   FAIL core.mlir flat: synth nosuch.mlir: no such file' "$t/mf.out" && [ ! -f "$d/tool.calls" ] \
         && ok "N11: mlir-flat run: a missing file fails by name, nothing built" || no "N11: mlir-flat run of nosuch.mlir, not by name: $(tail -2 "$t/mf.out")"; }
mf '# no module' && no "N11: mlir-flat run of a list of none passed" \
  || { grep -q 'lists no module' "$t/mf.out" && [ ! -f "$d/tool.calls" ] && ok "N11: mlir-flat run of a list of none fails, nothing built" \
         || no "N11: mlir-flat run of no module: $(tail -2 "$t/mf.out")"; }
# N12 the drivers judges-named-1223 left (judges-named-2-1223), each its own lines on stubs. named_copy, for a filter that compares
# whole lines: the names alone (ci's and cppi's dropped a line with a note after # while their whole-check stripped it), a list of
# none or no file refused
. "$here/bin/lib/core/named.bash"
printf '# c\na/x  # note\n\nb/y\n' > "$t/nc.list"; : > "$t/nc.none"
c=$(named_copy "$t/nc.list" "$t/nc.out" 2>"$t/nc.err") && [ "$(tr '\n' ' ' < "$c")" = "a/x b/y " ] && ok "N12: named_copy: the names alone, notes and blank lines gone" || no "N12: named_copy: $(cat "$t/nc.err")"
printf 'cxgo/main no args.c\ncxgo/main with args.c  # note\n' > "$t/nc.space"
c=$(named_copy "$t/nc.space" "$t/nc.out2" 2>"$t/nc.err") && [ "$(tr '\n' '|' < "$c")" = "cxgo/main no args.c|cxgo/main with args.c|" ] && ok "N12: named_copy: a name with a space stays whole" || no "N12: named_copy cut a name with a space: $(tr '\n' '|' < "$t/nc.out2" 2>/dev/null)"
named_copy "$t/nc.none" "$t/nc.out3" > /dev/null 2>"$t/nc.err" && no "N12: named_copy of a list of none passed" || { grep -q 'names nothing' "$t/nc.err" && ok "N12: named_copy: a list of none refused" || no "N12: named_copy of none: $(cat "$t/nc.err")"; }
for f in ci/check ci/check-aot cppi/check cppi/check-aot; do
  l=$(grep -F 'only=$(named_copy "$only" "$work/only.names")' "$here/bin/lib/$f")
  mkdir -p "$t/nw/$f"; got=$( root=$here only=$t/nc.space work=$t/nw/$f; eval "${l:-:}"; [ "$only" = "$work/only.names" ] && tr '\n' '|' < "$only")
  [ "$got" = "cxgo/main no args.c|cxgo/main with args.c|" ] && ok "N12: bin/lib/$f reads its --only by names, into its work directory" || no "N12: bin/lib/$f reads its --only as: $got"
done
# pyi check --only: a listed method no row judged fails by name; a note is no part of a method's id
printf 'm1\nm2/test.m2.T.a  # note\nm2/test.m2.T.no_such\n' > "$t/py.only"; printf 'm1/test.m1.T.z\tpass\t\tc\nm2/test.m2.T.a\tpass\t\tc\n' > "$t/py.res"
( eval "$(fn pyi_methods_judged "$here/bin/pyi")"; root=$here; pyi_methods_judged "$t/py.only" "$t/py.res" ) > "$t/py.out" 2>&1; rc=$?
[ $rc = 1 ] && grep -q '^   FAIL pyi check --only m2/test.m2.T.no_such:' "$t/py.out" && [ "$(grep -c FAIL "$t/py.out")" = 1 ] && grep -q 'pyi_methods_judged "$only" "$d/results.tsv" || rc=1' "$here/bin/pyi" && ok "N12: pyi check --only: a method of no name fails by name" || no "N12: pyi check --only methods: rc $rc $(cat "$t/py.out")"
l=$(grep -F '{ sed ' "$here/bin/pyi" | grep -F 'sort -u > "$ok"'); printf '{"x"}\n' > "$t/py.ctl"
got=$( only=$t/py.only CONTROLS=/dev/null ok=$t/py.ok; eval "${l:-:}"; tr '\n' ' ' < "$ok" 2>/dev/null)
[ "$got" = "m1 m2/test.m2.T.a m2/test.m2.T.no_such " ] && ok "N12: pyi check --only: the selection's lines without their notes" || no "N12: pyi check --only selection: $got"
# si ecraven --only: a list of none or no file runs nothing and wipes nothing
mkdir -p "$t/ec/light/ecraven"; : > "$t/ec/light/ecraven/kept"; printf '# c\n  # d\n\n' > "$t/ec/none"
for l in none missing; do
  ( eval "$(fn si_list "$here/bin/si")"; eval "ec_case() { case ecraven in $(sed -n '/^  ecraven)$/,/^    if \[ -n "\$judge" \]; then names=()/p' "$here/bin/si") ;; esac; }"
    light_dir=$t/ec/light root=$here si_light=true; need_gnu_timeout() { :; }; ec_case --only "$t/ec/$l" ) > "$t/ec.out" 2>&1; rc=$?
  [ $rc = 2 ] && grep -q 'FAIL si ecraven:' "$t/ec.out" && [ -f "$t/ec/light/ecraven/kept" ] && ok "N12: si ecraven --only of a $l list is refused" || no "N12: si ecraven --only $l: rc $rc $(tail -2 "$t/ec.out")"
done
grep -qF 'if [ -n "$fresh" ] && [ -z "$judge" ]; then rm -rf "$d"' "$here/bin/si" && ok "N12: si ecraven --judge --only does not wipe what it judges" || no "N12: si ecraven --judge --only wipes its outputs"
# repr-clojure check --roundtrip --only: a listed path its corpus lacks fails; a note is no part of a path
printf '  --only: 0 of the 1 listed files are in this corpus (the others left; counts not enforced)\n' > "$t/rc.miss"; sed 's/0 of the 1/2 of the 2/' "$t/rc.miss" > "$t/rc.all"
( eval "$(sed -n '/^  rt_only_whole() {/,/^  }$/p' "$here/bin/lib/repr-clojure/check")"; rt_only_whole arbace "$t/rc.miss" ) > "$t/rc.out" 2>&1; rc=$?
( eval "$(sed -n '/^  rt_only_whole() {/,/^  }$/p' "$here/bin/lib/repr-clojure/check")"; rt_only_whole arbace "$t/rc.all" ) >> "$t/rc.out" 2>&1; rc2=$?
[ $rc = 1 ] && [ $rc2 = 0 ] && grep -q '^   FAIL repr-clojure check --only arbace: 1 of its 1' "$t/rc.out" && grep -qF 'rt_only_whole "$corpus" "$work/rt-$corpus.out" || status=1' "$here/bin/lib/repr-clojure/check" && ok "N12: repr-clojure check: a listed path of no file fails" || no "N12: repr-clojure listed path: rc $rc $rc2 $(cat "$t/rc.out")"
printf 'arbace:a/b.ae  # note\n' > "$t/rc.list"
got=$( eval "$(fn ids_of "$here/bin/lib/repr-clojure/check")"; only=$t/rc.list work=$t; ids_of arbace && cat "$t/only-arbace.txt" )
[ "$got" = a/b.ae ] && ok "N12: repr-clojure check: a note is no part of a listed path" || no "N12: repr-clojure ids_of: $got"
# python --run: a name of no program, one --step leaves out, --only of none; a noted line is its program
pr=$t/pr; mkdir -p "$pr/test/python/synth" "$pr/test/python/samples"; printf 'a.py\nb.py\n' > "$pr/test/python/synth/MANIFEST"; : > "$pr/test/python/samples/c.py"
prun() { # ONLY-LINES -- ARGS...; $t/pr.lowered when the lowering was reached
  local a=(); while [ "$1" != -- ]; do a+=("$1"); shift; done; shift
  printf '%s\n' "${a[@]}" > "$t/pr.only"; rm -f "$t/pr.lowered"
  ( eval "$(fn run_python_run "$here/bin/lib/core/python-run")"; py_env() { :; }; py_ir() { : > "$t/pr.lowered"; return 1; }
    root=$pr work=$pr/w PY_LIB=; run_python_run "$@" --only "$t/pr.only" ) > "$t/pr.out" 2>&1
}
prun 'synth/a.py # note' -- ; grep -q "^synth/a.py" "$pr/w/python-run/programs.tsv" && ! grep -q FAIL "$t/pr.out" && ok "N12: python --run --only of a noted line lowers its program" || no "N12: python --run noted: $(tail -2 "$t/pr.out")"
prun synth/a.py synth/no.py -- ; grep -q '^   FAIL core-kernel python --run synth/no.py: named' "$t/pr.out" && [ ! -f "$t/pr.lowered" ] && ok "N12: python --run: a name of none fails by name, nothing lowered" || no "N12: python --run name of none: $(tail -2 "$t/pr.out")"
prun synth/a.py synth/b.py -- --step 2; grep -q '^   FAIL core-kernel python --run synth/b.py: named' "$t/pr.out" && ok "N12: python --run: a named program --step leaves out fails by name" || no "N12: python --run --step: $(tail -2 "$t/pr.out")"
# ocaml --run's selection: the same three, and a program of no dump
oc=$t/oc; mkdir -p "$oc/oi/stdlib-native-build" "$oc/top/testsuite/tests/d" "$oc/bin/lib"; : > "$oc/top/testsuite/tests/d/a.ml"; : > "$oc/top/testsuite/tests/d/z.ml"
printf 'd/a\trun\t\t\t\t\nd/z\trun\t\t\t\t\n' > "$oc/oi/corpus.tsv"
printf '#!/bin/bash\nf=${@: -1}; [ "$f" = Z.ml ] || [ "$f" = z.ml ] || echo "(x)"\n' > "$oc/typer"; chmod +x "$oc/typer"
echo "arbace_host_exe() { echo $oc/typer; }" > "$oc/bin/lib/host.bash"
orun() { # ONLY-LINES...; ocaml_programs over d/a (dumps) and d/z (no dump)
  printf '%s\n' "$@" > "$t/oc.only"; rm -rf "$oc/w" "$oc/.tmp"; mkdir -p "$oc/w"
  ( eval "$(fn ocaml_programs "$here/bin/lib/core/ocaml-run")"; root=$oc OI_DIR=$oc/oi OI_TOP=$oc/top; ocaml_programs "$oc/w" "" 1 0 "$t/oc.only" ) > "$t/oc.out" 2>&1
}
orun 'd/a # note' && grep -q "^d/a" "$oc/w/list.tsv" && ok "N12: ocaml --run --only of a noted line takes its program" || no "N12: ocaml --run noted: $(tail -3 "$t/oc.out")"
orun d/a d/no; grep -q '^   FAIL core-kernel ocaml --run d/no: named' "$t/oc.out" && ok "N12: ocaml --run: a name of none fails by name" || no "N12: ocaml --run name of none: $(tail -3 "$t/oc.out")"
orun d/a d/z; grep -q '^   FAIL core-kernel ocaml --run d/z: named, and no dump' "$t/oc.out" && ok "N12: ocaml --run: a named program of no dump fails by name" || no "N12: ocaml --run no dump: $(tail -3 "$t/oc.out")"
# jsi check, jsi bun check, jsi page --samples: a name of none ran nothing and the run passed on the rest
printf 'a.js\nno.js\n' > "$t/js.only"
( eval "$(fn jsi_check "$here/bin/lib/jsi/check.bash")"; jsi_build() { :; }; jsi_exe() { :; }; jscorp_root() { :; }; jsi_work_clear() { rm -rf "$1"; }
  jsi_check_plan() { printf 'x\ty\ta.js\n'; }; jsi_check_usage() { :; }; arbace_tool() { :; }
  root=$here; jsi_check --only "$t/js.only" --work "$t/jsw" ) > "$t/js.out" 2>&1
grep -q '^   FAIL jsi check no.js: named' "$t/js.out" && ok "N12: jsi check --only: a name of none fails by name" || no "N12: jsi check --only: $(tail -2 "$t/js.out")"
printf 'test/a.js\ntest/no.js\n' > "$t/bun.only"
( eval "$(fn bunc_plan "$here/bin/lib/jsi/bun-check.bash")"; bunc_expectations() { :; }; bunc_modifiers() { :; }; bunc_list() { echo test/a.js; }
  root=$here; mkdir -p "$t/bunw"; bunc_plan "$t/bunw" tree "$t/bun.only" ) > "$t/bun.out" 2>&1 && no "N12: jsi bun check --only of a name of none passed" \
  || { grep -q '^   FAIL jsi bun check test/no.js: named' "$t/bun.out" && ok "N12: jsi bun check --only: a name of none fails by name" || no "N12: bunc_plan: $(tail -2 "$t/bun.out")"; }
( eval "$(fn jsi_samples_check "$here/bin/lib/jsi/samples.bash")"; jscorp_root() { echo tree; }; jsi_build() { :; }; jsi_work_clear() { rm -rf "$1"; }
  arbace_tool() { case " $* " in *" in "*) printf 'one\t1\n' ;; esac; }; jsi_samples_one() { : > "$t/pg.ran"; }
  root=$here; jsi_samples_check --only one,two --work "$t/pgw" ) > "$t/pg.out" 2>&1
grep -q '^   FAIL jsi page --samples two: named' "$t/pg.out" && [ ! -f "$t/pg.ran" ] && ok "N12: jsi page --samples --only: a name of none fails by name, nothing built" || no "N12: jsi page --samples: $(tail -2 "$t/pg.out")"
# llvmi record-ref: its selection was filtered and not held to
mkdir -p "$t/lr"; printf 'm.a\tx\n' > "$t/lr/all"; printf 'm.a\nm.no\n' > "$t/lr.only"
( eval "$(fn only_filter "$here/bin/llvmi")"; eval "$(fn only_whole "$here/bin/llvmi")"; modules() { mkdir -p "$1"; cp "$t/lr/all" "$1/modules.tsv"; }
  root=$here work=$t/lr/w corpora=c only=$t/lr.only; eval "$(grep -F 'only_ids=$only modules "$work" "$corpora"; only_filter' "$here/bin/llvmi" | head -1)"; echo reached ) > "$t/lr.out" 2>&1
grep -q 'in no corpus of the run: m.no' "$t/lr.out" && ! grep -q reached "$t/lr.out" && ok "N12: llvmi record-ref --only: a name of none fails by name" || no "N12: llvmi record-ref --only: $(tail -2 "$t/lr.out")"
# hsi record-ref --only, lib-stg --only: the plan took the names it knew
printf 'p1\037x\n' > "$t/hrr.plan"
( root=$here plan=$t/hrr.plan only=,p1,no,; eval "$(sed -n '/^if \[ -n "$only" \]; then$/,/^fi$/p' "$here/bin/lib/hsi/record-ref" | grep -B9 -A9 'index(o' )"; echo reached ) > "$t/hrr.out" 2>&1
grep -q '^   FAIL hsi record-ref no: named' "$t/hrr.out" && ! grep -q reached "$t/hrr.out" && ok "N12: hsi record-ref --only: a name of none fails by name" || no "N12: hsi record-ref --only: $(tail -2 "$t/hrr.out")"
mkdir -p "$t/ls"; printf 'M.A\nM.No\n' > "$t/ls.only"; printf 'M.A\tx\n' > "$t/ls/src"
( root=$here w=$t/ls only=$t/ls.only src_plan=$t/ls/src plan=$t/ls/plan every=; eval "$(sed -n '/^if \[ -n "$every" \]; then awk/,/^fi$/p' "$here/bin/lib/repr-haskell/lib-stg")"; echo reached ) > "$t/ls.out" 2>&1
grep -q '^   FAIL lib-stg M.No: named' "$t/ls.out" && ! grep -q reached "$t/ls.out" && ok "N12: lib-stg --only: a module of none fails by name" || no "N12: lib-stg --only: $(tail -2 "$t/ls.out")"
# jvmi's plan and java-check's: java.check plan takes the ids it knows
printf 't1\nt9 # note\n' > "$t/jv.list"; printf 't1\n' > "$t/jv.run"
( eval "$(fn listed_planned "$here/bin/jvmi")"; root=$here; listed_planned jvmi "$t/jv.list" "$t/jv.run" ) > "$t/jv.out" 2>&1; s=$?
[ $s = 1 ] && grep -q '^   FAIL jvmi t9: named' "$t/jv.out" && ok "N12: jvmi --list: an id the plan lacks fails by name" || no "N12: jvmi listed_planned: status $s: $(tail -2 "$t/jv.out")"
mkdir -p "$t/jc"; printf 't1\n' > "$t/jc/run.list"
( root=$here list=$t/jv.list work=$t/jc; f() { eval "$(sed -n '/# every id of --list is planned (judges-named-1223)/,/^  fi$/p' "$here/bin/java-check")"; echo reached; }; f ) > "$t/jc.out" 2>&1
grep -q '^   FAIL java-check t9: named' "$t/jc.out" && ! grep -q reached "$t/jc.out" && ok "N12: java-check --list: an id the plan lacks fails by name" || no "N12: java-check --list: $(tail -2 "$t/jc.out")"
# si: srfi's N, and a list of none, which ran the whole corpus
( eval "$(fn si_srfi_whole "$here/bin/si")"; root=$here; si_srfi_whole 1 9999 ) > "$t/srfi.out" 2>&1 && no "N12: si srfi of an N of none passed" \
  || { grep -q '^   FAIL si srfi 9999: named' "$t/srfi.out" && ! grep -q 'si srfi 1:' "$t/srfi.out" && ok "N12: si srfi: an N of no program fails by name" || no "N12: si srfi: $(tail -2 "$t/srfi.out")"; }
( eval "$(fn si_list "$here/bin/si")"; si_list "$t/nc.none" "si check" ) > "$t/sl.out" 2>&1 && no "N12: si's --only of a list of none passed" \
  || { grep -q 'no list that names anything' "$t/sl.out" && ok "N12: si --only of a list of none is refused" || no "N12: si_list: $(cat "$t/sl.out")"; }
[ "$(grep -c 'si_list "' "$here/bin/si")" -ge 2 ] && [ "$(grep -c 'si_srfi_whole ${sel' "$here/bin/si")" = 2 ] && ok "N12: si check, mats and both srfi runs call them" || no "N12: bin/si does not call si_list and si_srfi_whole"
# goi's net/http --list: a name of none was dropped by the regular expression made of the list
gn=$t/gn; mkdir -p "$gn/test/nethttp/aa"; : > "$gn/VERSION"; : > "$gn/test/nethttp/aa/main.go"; echo ' {:name "aa"' > "$gn/test/nethttp/manifest.edn"; printf 'aa\nno\n' > "$t/gn.list"
( eval "$(fn check_nethttp "$here/bin/goi")"; . "$here/bin/lib/core/named.bash"; root=$gn; mkdir -p "$gn/bin/lib/core"; cp "$here/bin/lib/core/named.bash" "$here/bin/lib/root-guard.bash" "$gn/bin/lib/core/"
  cp "$here/bin/lib/root-guard.bash" "$gn/bin/lib/"; named_guarded=1; arbace_root_guard() { :; }; nethttp_gc_env() { echo :; return 1; }; check_nethttp --list "$t/gn.list" ) > "$t/gn.out" 2>&1
grep -q '^   FAIL goi check --corpus nethttp no: named' "$t/gn.out" && ! grep -q 'gc builds' "$t/gn.out" && ok "N12: goi nethttp --list: a name of none fails by name" || no "N12: goi nethttp --list: $(tail -2 "$t/gn.out")"
# cppi lower-corpus --only-list and codegen-gen --only-list: a name beside another that was found
printf 'a\nno\n' > "$t/cg.only"; printf 'a\tf\n' > "$t/cg.list"
( root=$here only=$t/cg.only work=$t; cp "$t/cg.list" "$t/list.tsv"; eval "$(grep -F 'named_unjudged "cppi codegen-gen"' "$here/bin/cppi")"; echo reached ) > "$t/cg.out" 2>&1
grep -q '^   FAIL cppi codegen-gen no: named' "$t/cg.out" && ! grep -q reached "$t/cg.out" && ok "N12: cppi codegen-gen --only-list: a name of none fails by name" || no "N12: cppi codegen-gen: $(tail -2 "$t/cg.out")"
( root=$here only_list=$t/cg.only cppi_tmp=$t k=x; cp "$t/cg.list" "$t/cppi-x.only"; eval "$(sed -n '/named.bash" || exit 2$/,+1p' "$here/bin/cppi" | grep -A1 -m1 'named.bash')"; echo reached ) > "$t/lc.out" 2>&1
grep -q '^   FAIL cppi lower-corpus no: named' "$t/lc.out" && ! grep -q reached "$t/lc.out" && ok "N12: cppi lower-corpus --only-list: a name of none fails by name" || no "N12: cppi lower-corpus: $(tail -2 "$t/lc.out")"
# pyi check: a corpus of --corpus or a module of --only that selects nothing beside one that does
( eval "$(grep '^pyi_named_whole()' "$here/bin/pyi")"; root=$here; pyi_named_whole "check --only" <(printf 'm\nno\n') <(echo m) ) > "$t/py.out" 2>&1 && no "N12: pyi's selection check passed a module of none" \
  || { grep -q '^   FAIL pyi check --only no: named' "$t/py.out" && ok "N12: pyi check --only: a module of none fails by name" || no "N12: pyi_named_whole: $(tail -2 "$t/py.out")"; }
[ "$(grep -c '; pyi_named_whole "check --corpus"\|^      pyi_named_whole "check --only"' "$here/bin/pyi")" = 2 ] && ok "N12: pyi check calls it for --corpus and --only" || no "N12: bin/pyi check does not call pyi_named_whole"
# repr-clojure check --roundtrip --only: a line of no corpus was left by every corpus
printf 'arbace:a.ae\nnosuch:x.clj\n' > "$t/cl.only"
( root=$here only=$t/cl.only; f() { eval "$(sed -n '/# every listed line names a corpus of this run (judges-named-1223)/,/^  fi$/p' "$here/bin/lib/repr-clojure/check")"; echo reached; }; f ) > "$t/cl.out" 2>&1
grep -q '^   FAIL repr-clojure check --only nosuch: no corpus' "$t/cl.out" && ! grep -q reached "$t/cl.out" && ok "N12: repr-clojure check --only: a line of no corpus fails by name" || no "N12: repr-clojure check --only: $(tail -2 "$t/cl.out")"
# wai check --only and wai go --list of none: an empty plan and no row passed
mkdir -p "$t/wt/ts"; echo '# none' > "$t/wt.none"
( eval "$(fn check "$here/bin/wai")"; edn() { echo ts; }; tree=$t/wt wai_dir=$t/wt/w results=r classes=c controls=k; light() { echo reached; return 1; }; check "" "$t/wt.none" ) > "$t/wt.out" 2>&1
grep -q '^   FAIL wai check: --only names no script' "$t/wt.out" && ! grep -q reached "$t/wt.out" && ok "N12: wai check --only of a list of none fails" || no "N12: wai check --only of none: $(tail -2 "$t/wt.out")"
( eval "$(fn gorun_check "$here/bin/lib/wai/go-run.bash")"; wai_dir=$t/wt/g gorun_dir=$t/wt/gd gorun_results=r; light() { echo reached; return 1; }; gorun_check "" "$t/wt.none" ) > "$t/wg.out" 2>&1
grep -q '^   FAIL wai go: .* names no program' "$t/wg.out" && ! grep -q reached "$t/wg.out" && ok "N12: wai go --list of none fails" || no "N12: wai go --list of none: $(tail -2 "$t/wg.out")"
mkdir -p "$t/wt/goroot/test"; : > "$t/wt/goroot/test/a.go"; printf 'a.go\nno.go\n' > "$t/wt.go"
( eval "$(fn gorun_check "$here/bin/lib/wai/go-run.bash")"; wai_dir=$t/wt/g2 gorun_dir=$t/wt/gd2 gorun_results=r goroot=$t/wt/goroot; light() { echo reached; return 1; }; gorun_check "" "$t/wt.go" ) > "$t/wg.out" 2>&1
grep -q '^   FAIL wai go no.go: named' "$t/wg.out" && ! grep -q 'wai go a.go' "$t/wg.out" && ! grep -q reached "$t/wg.out" && ok "N12: wai go --list: a name of no program fails by name" || no "N12: wai go --list: $(tail -2 "$t/wg.out")"
# the bin/repr-* selections (the review of judges-named-2-1223): each dropped a name its run had none of. Each driver's own
# lines, extracted, on stubs: no driver is run (one not refusing would run its corpus)
. "$here/bin/lib/core/named.bash"
printf 'a/x#s\na b/c  # note\n' > "$t/nh.have.list"; printf 'a/x#s\na b/c\nz\n' > "$t/nh.have"
named_held who "$t/nh.have.list" "$t/nh.have" > "$t/nh.out" 2>&1; rc=$?; printf 'a/x\n' > "$t/nh.cut"; named_held who "$t/nh.cut" "$t/nh.have" >> "$t/nh.out" 2>&1; rc2=$?
[ $rc = 0 ] && [ $rc2 = 1 ] && grep -q '^   FAIL who a/x:' "$t/nh.out" && ok "N12: named_held: a # and a space inside a name are the name's, a note is not" || no "N12: named_held: $rc $rc2 $(cat "$t/nh.out")"
named_held who "$t/nc.none" "$t/nh.have" > "$t/nh.out" 2>&1; rc=$?; [ $rc = 1 ] && grep -q 'names nothing' "$t/nh.out" && ok "N12: named_held: a list of none refused" || no "N12: named_held of none: $rc $(cat "$t/nh.out")"
# picks FILE FROM TO: the lines of FILE from the one holding FROM to the one holding TO (both fixed strings)
picks() { awk -v a="$2" -v b="$3" 'index($0, a) { on = 1 } on { print } on && index($0, b) { exit }' "$1"; }
held() { # LABEL NAME-SAID SCRIPT-TEXT: SCRIPT fails and names NAME
  local out rc
  out=$( root=$here; set +u; [ -n "$3" ] || exit 0; eval "$3" 2>&1 ); rc=$?
  [ $rc != 0 ] && grep -q "FAIL.*$2" <<< "$out" && ok "N12: $1 fails a name of none" || no "N12: $1: rc $rc $(printf '%s\n' "$out" | tail -2)"
}
sel=$t/sel; mkdir -p "$sel"; printf 'a\nnosuch\n' > "$sel/only"; printf 'a\t/a\tc\nb\t/b\tc\n' > "$sel/lst"
f=$here/bin/repr-asm
held "repr-asm lld-check --only" nosuch "lld() { only=a,c/b,nosuch lst=$sel/lst; $(picks "$f" 'named_held "repr-asm lld-check --only"' '|| exit 1')
 }; . \"$here/bin/lib/core/named.bash\"; lld"
grep -qF 'objv_only_whole "$only" "$vl" || exit 1   # (judges-named-1223)' "$f" && grep -qF 'objv_rows_whole "$vl" "$work/objverdict.edn" mc-x86-objverdict' "$f" \
  && [ "$(grep -cF '<(named_lines "$only") "$vl" > "$asm_tmp/only.list"' "$f")" = 2 ] && ok "N12: repr-asm object-verdict --only on amd64 holds its names and rows" || no "N12: repr-asm amd64 object-verdict --only"
# amd64's judge of a partial run: judged (a recorded row not run is no failure, a lost line is), nothing written
printf '[\n["c/a" {:stated 1 :met 1 :by {}}]\n["c/b" {:stated 1 :met 1 :by {}}]\n]\n' > "$sel/res.edn"; cp "$sel/res.edn" "$sel/res.was"; printf '[]\n' > "$sel/classes.edn"
judge() { ( root=$here; . "$here/bin/lib/tools.bash" && arbace_tool -m arbace.asm.amd64.objcheck judge "$sel/res.edn" "$sel" "$sel/classes.edn" "$1" ) > "$sel/judge.out" 2>&1; }
printf '{"c/a" {:stated 1 :met 1 :by {}}}\n' > "$sel/objverdict.edn"; judge --partial; rc=$?
printf '{"c/a" {:stated 1 :met 0 :by {}}}\n' > "$sel/objverdict.edn"; judge --partial; rc2=$?
[ $rc = 0 ] && [ $rc2 != 0 ] && cmp -s "$sel/res.edn" "$sel/res.was" && ok "N12: amd64's object judge judges a partial run and records nothing of it" || no "N12: amd64 partial judge: $rc $rc2 $(tail -3 "$sel/judge.out")"
# roundtrip-corpus: a list naming one file of the key and one of none
printf '#list k\nc/a\t/a\nb\t/b\n' > "$sel/cpp.list"; printf 'c/a  # note\nc/nosuch\n' > "$sel/cpp.only"
held "repr-cpp roundtrip-corpus --only-list" c/nosuch "corpus=c list=$sel/cpp.list only_list=$sel/cpp.only work=$sel; $(picks "$here/bin/lib/repr-cpp/roundtrip-corpus" '. "$root/bin/lib/core/named.bash"' '"$list") || exit 1')"
printf 'a\nnosuch\n' > "$sel/only"
held "repr-mlir attrs --only" nosuch "attrs_only=$sel/only attrs_list=$sel/lst attrs_work=$sel; $(picks "$here/bin/lib/repr-mlir/attrs.bash" '. "$root/bin/lib/core/named.bash"' '> "$attrs_work/only.tsv"')"
mkdir -p "$sel/d"; cp "$sel/lst" "$sel/d/run.tsv"
held "repr-mlir diag check --only" nosuch "diag_only=$sel/only work=$sel/d; $(picks "$here/bin/lib/repr-mlir/diag.bash" '. "$root/bin/lib/core/named.bash"' '> "$work/list.tsv"')"
printf 'pkg/src/A.hs\nB.hs\npkg/No.hs\n' > "$sel/hs"
held "repr-haskell roundtrip --only-list" pkg/No.hs "corpus_plan_raw() { [ \$2 != modules ] || printf 'pkg\td\tf\tsrc/A.hs src/B.hs\n'; }; $(fn haskell_listed_held "$here/bin/repr-haskell")
 haskell_listed_held c $sel/hs"
printf 'x/a.py\ny/a.py\n' > "$sel/py"
held "repr-python --only-list, a corpus of no run," y "$(fn only_held "$here/bin/repr-python")
 ONLY=$sel/py; only_held x"
held "repr-ocaml roundtrip --only-list, a corpus of no run," y "f() { local ids=(x); ONLY_LIST=$sel/py; $(awk 'index($0, "# (judges-named-1223) every listed id") { on = 1; next } on { print } on && /^  fi$/ { exit }' "$here/bin/repr-ocaml")
 }; f"
# an empty value ran everything: each option refuses it
miss=
for g in 'repr-asm|repr-asm object-verdict: --only names nothing|2' 'repr-asm|repr-asm lld-check: --only names nothing|1' 'repr-llvm|repr-llvm check: --only names nothing|1' \
  'repr-haskell|repr-haskell: --only names nothing|1' 'repr-haskell|repr-haskell: --only-list names nothing|1' 'repr-ocaml|repr-ocaml: --only-list names nothing|1' \
  'lib/repr-mlir/attrs.bash|repr-mlir attrs: --only names nothing|1' 'lib/repr-mlir/diag.bash|repr-mlir diag check: --only names nothing|1'; do
  IFS='|' read -r file msg want <<< "$g"
  [ "$(grep -cF "$msg" "$here/bin/$file")" = "$want" ] || miss="$miss [$msg]"
done
[ -z "$miss" ] && ok "N12: the bin/repr-* selections refuse an empty value" || no "N12: no refusal of an empty value:$miss"
echo "core-cures-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
