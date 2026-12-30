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
. "$src/bin/lib/core/ask.bash" # out_has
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
# W9: the headers pinned in both lists, C's and C++'s, that are nowhere here are the key's lines (a runtime made with such a hole is stale
# once they are found): runtime_key itself, c_lib_holes a stand-in that finds one in each list named in HOLES; a mutant that asks one list
# alone must be seen, C's as C++'s
holes() { # holes HOLES [LIST]: the key's lines of c_lib_holes; LIST: that list taken out of runtime_key's text
  ( root=$src rt_kind=own rt=$out; cpr_live() { return 1; }; cpr_gcc() { return 1; }; cpr_clang_line() { echo clang; }; rt_route() { echo auto; }; rt_ours_glob() { echo all; }
    GCC_FLAGS=; H=$1; c_lib_holes() { local l; for l in "$@"; do l=${l#"$root"/}; case " $H " in *" $l "*) echo "nowhere-0	$l" ;; esac; done; }
    f=$(sed -n '/^runtime_key() {/,/^}/p' "$src/bin/cppi")
    if [ -n "${2:-}" ]; then t=' "$root/'$2'"' g=$f; f=${f/"$t"/}; [ "$g" != "$f" ] || { echo "no $2 in runtime_key"; exit; }; fi
    eval "$f"; runtime_key "$out" 2> "$d/holes.err" | sed -n 's/^nowhere-0\t//p; /^unread  /p' | tr '\n' ' ' )
}
c1=c/target/libraries.txt c2=cpp/target/libraries.sha256
[ -z "$(holes none)" ] && [ "$(holes "$c1")" = "$c1 " ] && [ "$(holes "$c2")" = "$c2 " ] && [ "$(holes "$c1 $c2")" = "$c1 $c2 " ] \
  && ok "the key names the pinned headers that are nowhere, of C's list and of C++'s" || bad "the key's holes: $(holes "$c1 $c2") $(tail -1 "$d/holes.err")"
[ "$(holes "$c1 $c2" "$c1")" = "$c2 " ] && [ "$(holes "$c1 $c2" "$c2")" = "$c1 " ] && ok "a key that leaves one list out is seen, C's as C++'s" \
  || bad "a list left out of the key: $(holes "$c1 $c2" "$c1"), $(holes "$c1 $c2" "$c2")"
# the edited-during-the-build line: a closure file newer than the build's start key
printf '%s\n' "$rel/ns/demo.ae" > "$d/l2"; touch -d '2000-01-01' "$d/since"
out_has '^edited during the build  ' -- rt_closure_lines "$d/l2" "$d/since" && ok "a file edited during the build: a line no checkout matches" \
  || bad "a file edited during the build: $(rt_closure_lines "$d/l2" "$d/since")"
# the gate's step: runtime-ci alone
for f in test/gate/steps.edn test/gate/crops/cpp.edn; do
  c=$(awk '/:name cpp-runtime :mem-gib/ { on = 1 } on && /:cmd / { print; exit }' "$src/$f")
  case $c in *'"bin/cppi runtime-ci --made"'*) ok "$f: cpp-runtime runs runtime-ci alone" ;; *) bad "$f: cpp-runtime's command is $c" ;; esac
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
      while IFS=$'\t' read -r x a o2 f; do ( set -C; : > "$o2/claim.$CPP_GEN_CLAIM" ) 2> "$rt/claim.err" || continue; sleep 0.2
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
# runtime-compiled-1224: the guard's program is not the one that made the runtime; its sources whole or not there; a build's name of its own
( root=$src; ARBACE_HOST_EXE=/not/this; arbace_host_exe() { echo "${ARBACE_HOST_EXE:-stage0}"; }
  eval "$(sed -n '/^cppi_guard_exe() /p; /^cppi_tools_of() /p; /^cppi_evaluated_src() {/,/^}/p; /^cppi_evaluated() {/,/^}/p' "$src/bin/lib/cppi/own-host.bash")"
  [ "$(cppi_guard_exe) $(CPPI_GUARD_HOST=x cppi_guard_exe) $ARBACE_HOST_EXE" = "stage0 x /not/this" ] || exit 1
  # (a stand-in of both programs: it logs the namespaces it "loads")
  printf '#!/bin/bash\nprintf "%%s\\n" arbace/core arbace/c/a arbace/cpp/codegen arbace/repr/c ${MORE:-} > "$ARBACE_LOADED_LOG"\n' > "$d/exe"; chmod +x "$d/exe"
  root=$d/evroot; mkdir -p "$root"/arbace/{c,cpp,repr}; for f in c/a cpp/codegen repr/c repr/b; do echo "$f" > "$root/arbace/$f.ae"; done
  export ARBACE_HOST_EXE=$d/exe CPPI_GUARD_HOST=$d/exe; mkdir -p "$d/ev/src.new/arbace/c"; echo cut > "$d/ev/src.new/arbace/c/half.ae"
  ARBACE_LOADED_LOG=$d/ev/caller cppi_evaluated "$d/ev" && [ ! -e "$d/ev/src.new" ] && [ "$(wc -l < "$d/ev/caller")" = 4 ] || exit 1
  [ "$(cd "$d/ev/src" && find . -name '*.ae' -exec tail -qn 1 {} + | sort | uniq -c | tr -s ' ')" = " 3 ;; evaluated (cppi_evaluated)" ] || exit 1
  ! MORE=arbace/repr/b cppi_evaluated "$d/ev" 2> "$d/ev/err" && grep -q 'not from the evaluated copies: arbace/repr/b.ae' "$d/ev/err" ) \
  && ok "the guard's program is stage 0, its tools' sources a whole copy, each marked, none loaded from elsewhere" || bad "the guard's program or its sources"
n1=$(cat "$d/gen-m12/ours.order.claim"); n2=$(cat "$d/gen-all/ours.order.claim")
[ -n "$n1" ] && [ "$n1" != "$n2" ] && [ -f "$d/gen-m12/units/x.cc/ours/claim.$n1" ] && ok "each build claims by a name of its own" || bad "the claims' names: $n1, $n2"
# rt_host_note: said, and only where the runtime or the core that made OUT is another; each call a command of its own under bin/cppi's
# set -e, which holds in no list and no $( ): the difference's own status 1 ended bin/cppi there without a word
cat > "$d/hn.sh" <<'EOS'
set -euo pipefail; src=$1; h=$2; mkdir -p "$h"; cppi_own_made() { echo "runtime aaaaaaaaaaaaaaa"; echo "core bbbbbbbbbbbbbbb"; }
eval "$(sed -n '/^rt_kind_of() /p; /^rt_host_note() {/,/^}/p' "$src/bin/cppi")"
echo own > "$h/host"; cppi_own_made > "$h/host.made"; rt_host_note "$h" 2> "$h/same"
sed -i 's/ aaa/ zzz/' "$h/host.made"; rt_host_note "$h" 2> "$h/other"
echo host > "$h/host"; rt_host_note "$h" 2> "$h/stage0"; echo through > "$h/end"
EOS
bash "$d/hn.sh" "$src" "$d/hn"
[ -f "$d/hn/end" ] && [ ! -s "$d/hn/same" ] && [ ! -s "$d/hn/stage0" ] && grep -q 'another runtime or core than this checkout.s (runtime zzzaaaaaaaaa)' "$d/hn/other" \
  && ok "a runtime made on another jrt is said" || bad "rt_host_note"
# a key of the program's own names no file that a step taking the runtime does not declare: the core is embedded there too
( rt_kind=own; "$src/bin/cppi" runtime-key --print "$out" > /dev/null; eval "$(sed -n '/^rt_closure() {/,/^}/p' "$src/bin/cppi")"; root=$src
  rt_closure "$d/loaded.raw" "$d/loaded.own" 2> "$d/closure.err"; cmp "$d/loaded.own" "$d/loaded" ) && ok "the closure of the checkout's own program: the core embedded, as stage 0's" || bad "the own program's closure"
[ "$fails" = 0 ] && echo "cpp-runtime-key-test: ok" || { echo "cpp-runtime-key-test: $fails failures"; exit 1; }
