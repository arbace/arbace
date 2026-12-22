#!/bin/bash
# The core steps' review (core-steps-1222, doc/core/SPEC.md §37.4): steps that could exit 0 without judging, each cure with
# its planted control, run small on stub lists, never on the corpora:
#  P1 core-kernel-flat: a units' run that died (no units.tsv), an empty list, fewer rows than programs fail flat_units_whole;
#     arbace.kernel.flat results fails on no program judged, and under --hold on a missing record, a count moved, or a
#     not-built program the record does not list (and passes on its record, and on a not-built one it lists)
#  P2 core-wasm: the whole testsuite's record required and held, all of it, the refused counts included (wasm_record_hold):
#     no record, a refused count moved, no module fail
#  P3 core-managed-compile-python: the essential verb's judge (mp_judged): a throw, no rows.tsv, no program judged fail, an
#     earlier run's rows never read (cleared before the judge)
#  P4 core-java-klass: a skip under the gate (GATE_OUT set) fails unless the step's CORE_KERNEL_SKIPS lists it (klass_skip)
#  P5 core-bound and core-bound-worlds: the steps name the worlds; bound-sample's bound_worlds_whole fails a world without its .expect and an .expect
#     without its part
#  F5 the managed compilers: managed-compile makes si's module itself (bin/si aot-module) and builds under si's lock;
#     managed-ocaml makes oi's library and driver itself and holds their locks shared; managed-python holds pycore's
#     build lock shared; managed-haskell haskell-build's, its images the core's own; a failed make fails the build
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

echo "core-cures-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
