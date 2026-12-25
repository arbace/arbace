#!/bin/bash
# needs: exe
# cpp-key (2026-11-25): the gate's cpp-runtime (bin/cppi runtime-ci) builds the lowered runtime only when OUT is not at the
# checkout's key, and runtime_key is closed by OUT's load closure (OUT/loaded, made by rt_closure from RT.load's log). On a
# fabricated OUT (no build): the scriptbases of a log as files, a namespace the host embeds and does not reload (arbace.string)
# as `embedded  FILE`, a reloaded one (arbace/cpp/...) and a namespace of the checkout alone hashed; OUT at the key it was written
# at is current; a change to a hashed file of its closure makes it stale and names the file; a change to an `embedded` file and
# to a file outside the closure does not; a missing closure (a runtime built before cpp-key) is stale. The gate step's command is
# runtime-ci alone (no unconditional runtime-build). Files changed: under the test's own directory in .tmp only.
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
d=$(mktemp -d "$src/.tmp/cpp-runtime-key-test.XXXXXX"); trap 'rm -rf "$d"' EXIT
rel=${d#"$src"/}
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }

# a namespace of the checkout alone (no host embeds it): RT.load's scriptbase, relative to the checkout
mkdir -p "$d/ns"; echo '(ns demo)' > "$d/ns/demo.ae"
printf '%s\n' arbace/string arbace/cpp/abi "$rel/ns/demo" arbace/string > "$d/loaded.raw"
eval "$(sed -n '/^rt_closure() {/,/^}/p; /^rt_closure_lines() {/,/^}/p' "$src/bin/cppi")"
root=$src
rt_closure "$d/loaded.raw" "$d/loaded" 2>"$d/closure.err"
want=$(printf '%s\n' "$rel/ns/demo.ae" arbace/cpp/abi.ae "embedded  arbace/string.ae" | LC_ALL=C sort)
if [ "$(cat "$d/loaded")" = "$want" ]; then ok "rt_closure: files, the core embedded, a tool's namespace and the checkout's hashed"
else bad "rt_closure: $(tr '\n' ' ' < "$d/loaded") ($(cat "$d/closure.err"))"; fi

out=$d/out; mkdir -p "$out"; cp "$d/loaded" "$out/loaded"
"$src/bin/cppi" runtime-key --print "$out" > "$out/key.records.txt" 2>"$d/print.err" || bad "runtime-key --print: $(tail -1 "$d/print.err")"
sha256sum < "$out/key.records.txt" | cut -d' ' -f1 > "$out/key.records"
grep -q "  $rel/ns/demo.ae\$" "$out/key.records.txt" && grep -q '^embedded  arbace/string.ae$' "$out/key.records.txt" \
  && ok "the key's lines name the closure" || bad "the key's lines lack the closure"
st() { "$src/bin/cppi" runtime-key "$out" 2>"$d/st.err"; }
[ "$(st)" = current ] && ok "OUT at its key: current" || bad "OUT at its key: $(st) $(cat "$d/st.err")"
# the closure's checkout file changed: stale, named
echo ';; changed' >> "$d/ns/demo.ae"
if [ "$(st)" = stale ] && grep -q "differs: $rel/ns/demo.ae" "$d/st.err"; then ok "a closure file changed: stale, named"
else bad "a closure file changed: $(st) $(cat "$d/st.err")"; fi
echo '(ns demo)' > "$d/ns/demo.ae"
[ "$(st)" = current ] && ok "the change undone: current again" || bad "the change undone: $(st)"
# an embedded entry is the host's (its digest keys it): a checkout file of that name is not read
printf '%s\n' arbace/cpp/abi.ae "embedded  $rel/ns/demo.ae" > "$out/loaded"
"$src/bin/cppi" runtime-key --print "$out" > "$out/key.records.txt"; sha256sum < "$out/key.records.txt" | cut -d' ' -f1 > "$out/key.records"
echo ';; changed' >> "$d/ns/demo.ae"
[ "$(st)" = current ] && ok "an embedded entry's checkout file changed: current" || bad "an embedded entry: $(st) $(cat "$d/st.err")"
# no closure recorded: stale
rm -f "$out/loaded"
[ "$(st)" = stale ] && ok "no closure recorded: stale" || bad "no closure recorded: $(st)"
# the edited-during-the-build line: a closure file newer than the build's start key
printf '%s\n' "$rel/ns/demo.ae" > "$d/l2"; touch -d '2000-01-01' "$d/since"
rt_closure_lines "$d/l2" "$d/since" | grep -q '^edited during the build  ' && ok "a file edited during the build: a line no checkout matches" \
  || bad "a file edited during the build: $(rt_closure_lines "$d/l2" "$d/since")"
# the gate's step: runtime-ci alone
for f in test/gate/steps.edn test/gate/crops/cpp.edn; do
  c=$(awk '/:name cpp-runtime :mem-gib/ { on = 1 } on && /:cmd / { print; exit }' "$src/$f")
  case $c in *'"bin/cppi runtime-ci"'*) ok "$f: cpp-runtime runs runtime-ci alone" ;; *) bad "$f: cpp-runtime's command is $c" ;; esac
done
# runtime-gen-1224: runtime_ours' generators, the processes by the memory held and each unit made once; one that dies, or a unit no one
# made, fails the build by name (under auto it would take the pack's IR in silence). The generator a stand-in that claims as gen-batch does
gens() { # gens NAME SETTING...: runtime_ours over five units in a fresh OUT, its processes a line each in OUT/procs, the units in OUT/made
  local o=$d/gen-$1; shift; mkdir -p "$o/units" "$d/gcc/libstdc++-v3/libsupc++" "$d/gcc/libstdc++-v3/src/c++20"
  : > "$d/gcc/libstdc++-v3/libsupc++/new_op.cc"; : > "$d/gcc/libstdc++-v3/src/c++20/tzdata.zi"; : > "$o/shims.txt"; : > "$o/procs"; : > "$o/made"
  for u in a c++17/b x y c++20/tzdb; do printf '%s.cc\t%s.cc\tc++17\t\n' $u $u; mkdir -p "$o/units/$u.cc"; echo pack > "$o/units/$u.cc/x.ll"; done > "$o/units.tsv"
  ( unset GATE_STEP_MEM_GIB HEAVY_MEM_GIB CPPI_GEN_JOBS CPPI_GEN_MEMLIMIT GOMEMLIMIT; [ $# = 0 ] || export "$@"
    export rt=$o gcc_root=$d/gcc; root=$d/fake; mkdir -p "$root/bin/lib/repr-cpp"; : > "$root/bin/lib/repr-cpp/sysroot.bash"
    cpp_sysroot() { :; }; runtime_guard() { echo "$*" > "$rt/guarded"; }; c_lib_refused() { return 1; }; rt_route() { echo auto; }; rt_ours_glob() { echo all; }; rt_ours_match() { return 0; }
    arbace_tool() { local x a o2 f; echo "$GOMEMLIMIT" >> "$rt/procs"; [ -z "${DIES:-}" ] || return 137
      while IFS=$'\t' read -r x a o2 f; do ( set -C; : > "$o2/claim" ) 2> "$rt/claim.err" || continue; sleep 0.2
        echo "$x" >> "$rt/made"; case $x in *"${LEAVES:-none}"*) ;; *) echo ours > "$o2/gen.ll" ;; esac; done < "${@: -1}"; }
    eval "$(sed -n '/^runtime_ours() {/,/^}/p; /^rt_gen() {/,/^}/p' "$src/bin/cppi")"; runtime_ours ) > "$o/log" 2>&1
}
for c in "none 1500MiB 1" "m2.5 1500MiB 1 GATE_STEP_MEM_GIB=2.5" "m11 2500MiB 3 GATE_STEP_MEM_GIB=11" "m12 2500MiB 4 HEAVY_MEM_GIB=12" "all 2500MiB 4 HEAVY_MEM_GIB=all" \
         "said 3GiB 2 HEAVY_MEM_GIB=24 CPPI_GEN_JOBS=2 CPPI_GEN_MEMLIMIT=3GiB"; do
  read -r n lim k more <<< "$c"; o=$d/gen-$n
  # shellcheck disable=SC2086
  if gens "$n" $more && [ "$(sort "$o/procs" | uniq -c | awk '{ print $2, $1 }')" = "$lim $k" ] && [ "$(sort -u "$o/made" | wc -l) $(wc -l < "$o/made")" = "5 5" ] \
     && [ "$(cat "$o"/units/*/x.ll "$o"/units/*/*/x.ll | sort -u)" = ours ] && [ "$(cat "$o/guarded")" = "gen $k $lim" ]; then ok "runtime_ours, ${more:-no memory told}: $k at $lim, each unit once"
  else bad "runtime_ours, ${more:-no memory told}: $(tr '\n' ' ' < "$o/procs"); made $(tr '\n' ' ' < "$o/made"); $(tail -1 "$o/log")"; fi
done
o=$(sed 's/\.cc\t.*//; s/.*gcc\///' "$d/gen-m12/ours.order" | tr '\n' ' '); [ "$o" = "c++20/tzdb c++17/b a x y " ] && ok "the long units first" || bad "the order: $o"
! gens dies HEAVY_MEM_GIB=12 DIES=1 && grep -q 'of 4 generators failed: 1 2 3 4' "$d/gen-dies/log" && ok "a generator that dies fails the build" || bad "a dying generator: $(tail -1 "$d/gen-dies/log")"
! gens leaves HEAVY_MEM_GIB=12 LEAVES=x.cc && grep -q 'no generator made or refused: x.cc' "$d/gen-leaves/log" && ok "a unit left unmade fails the build by its name" || bad "an unmade unit: $(tail -1 "$d/gen-leaves/log")"
[ "$fails" = 0 ] && echo "cpp-runtime-key-test: ok" || { echo "cpp-runtime-key-test: $fails failures"; exit 1; }
