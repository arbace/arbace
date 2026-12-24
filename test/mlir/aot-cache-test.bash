#!/bin/bash
# mliri's AOT program cache shared by the worktrees (queue 633, N10; doc/mlir/MLIRI.md §13; bin/lib/repr-mlir/aot.bash): its
# cases on a private cache (MLIRI_AOT_SHARED under TMPDIR, never the main checkout's), each a bin/repr-mlir eval --aot --only run
# of a small list, judged against test/mlir/eval-aot-results.edn's rows as every partial run is.
#
# Usage: test/mlir/aot-cache-test.bash               the cases 1-6 in this checkout
#        test/mlir/aot-cache-test.bash --race WT [--all]   7: this checkout and the worktree WT (the same commit's sources: the
#                                                    same key) run eval --aot at once on one empty private cache: both pass, no
#                                                    build fails, no program is built twice (each PK built once, its lock held);
#                                                    --all: eval's whole list (test/mlir/mliri-files.txt), not the small one
#        test/mlir/aot-cache-test.bash --same WT     8: this checkout and WT build the list's programs each into a private cache
#                                                    of its own: the same keys, and every program the same bytes (cmp)
#
# Cases: 1 a cold run builds and passes; 2 a warm run builds nothing and passes; 3 (the control) an entry without its program
# (cut) is a miss: built again, the run passes; 4 a builder's leftover directory (PK.new.PID) and a cut entry holding only its
# key are no failure; 5 (the negative control) a cached program replaced by a wrong one makes the run fail: the judge sees what
# the cache gives; 6 a run holds the cache's .lock shared: the prune's exclusive flock -n fails while it runs, succeeds after.
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$TMPDIR/aot-cache-test
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
list=$T/list.txt
mklist() {
  mkdir -p "$T"
  printf '%s\n' "@test/mlir/mliri-own/elements.mlir" "Integration/Dialect/MemRef/subview-runtime-verification.mlir" > "$list"
}
# run WT CACHE LOG: eval --aot --only of the list in worktree WT with the private cache CACHE; its status
run() {
  (cd "$1" && MLIRI_AOT_SHARED=$2 bin/repr-mlir eval --aot --only "$list") > "$3" 2>&1
}
# built LOG / cached LOG / failed LOG: the run's counts (aot.bash's summary line)
count() { sed -n "s/^mliri eval --aot: \([0-9]*\) programs built (\([0-9]*\) failed), \([0-9]*\) cached.*/\\$2/p" "$1"; }
key_dir() { find "$1" -mindepth 1 -maxdepth 1 -type d | head -1; }

case ${1:-} in
  --race|--same)
    wt=${2:?a worktree}
    [ -x "$wt/bin/repr-mlir" ] || { echo "aot-cache-test: $wt is not a checkout" >&2; exit 2; }
    rm -rf "$T"; mklist
    [ "${3:-}" != --all ] || grep -v '^#' "$here/test/mlir/mliri-files.txt" | sed '/^$/d' > "$list"
    if [ "$1" = --race ]; then
      c=$T/race
      run "$here" "$c" "$T/race-a.log" & pa=$!
      run "$wt" "$c" "$T/race-b.log" & pb=$!
      wait $pa; ra=$?; wait $pb; rb=$?
      [ $ra = 0 ] && [ $rb = 0 ] && ok "7 both runs at once pass ($(count "$T/race-a.log" 1) and $(count "$T/race-b.log" 1) built)" \
        || bad "7 a racing run failed: $ra $rb ($(tail -3 "$T/race-a.log" "$T/race-b.log" | tr '\n' ' '))"
      fa=$(count "$T/race-a.log" 2); fb=$(count "$T/race-b.log" 2)
      [ "${fa:-x}" = 0 ] && [ "${fb:-x}" = 0 ] && ok "7 no build failed" || bad "7 builds failed: $fa $fb"
      k=$(key_dir "$c"); np=$(find "$k" -mindepth 1 -maxdepth 1 -type d ! -name '*.new.*' | wc -l)
      nb=$(( $(count "$T/race-a.log" 1) + $(count "$T/race-b.log" 1) ))
      [ "$nb" = "$np" ] && ok "7 each of the $np programs built once ($nb builds in all)" || bad "7 $nb builds for $np programs"
      left=$(find "$k" -mindepth 1 -maxdepth 1 -name '*.new.*' | wc -l)
      [ "$left" = 0 ] && ok "7 no builder's directory left" || bad "7 $left builders' directories left"
    else
      run "$here" "$T/a" "$T/same-a.log"; ra=$?
      run "$wt" "$T/b" "$T/same-b.log"; rb=$?
      [ $ra = 0 ] && [ $rb = 0 ] && ok "8 both builds pass" || bad "8 a build failed: $ra $rb"
      ka=$(key_dir "$T/a"); kb=$(key_dir "$T/b")
      [ -n "$ka" ] && [ "${ka##*/}" = "${kb##*/}" ] && ok "8 the same key in both (${ka##*/})" || bad "8 the keys differ: ${ka##*/} ${kb##*/}"
      n=0 d=0
      for p in "$ka"/*/prog; do
        e=${p%/prog}; e=${e##*/}; n=$((n + 1))
        cmp -s "$p" "$kb/$e/prog" || { d=$((d + 1)); echo "     differs: $e"; }
      done
      [ "$n" -gt 0 ] && [ "$d" = 0 ] && ok "8 every program the same bytes ($n, cmp)" || bad "8 $d of $n programs differ"
    fi
    [ $fail = 0 ] && rm -rf "$T"
    exit $fail ;;
  "") ;;
  *) echo "usage: test/mlir/aot-cache-test.bash [--race WT | --same WT]" >&2; exit 2 ;;
esac

rm -rf "$T"; mklist
c=$T/cache
# 1. cold
run "$here" "$c" "$T/1.log" && [ "$(count "$T/1.log" 1)" -gt 0 ] && [ "$(count "$T/1.log" 2)" = 0 ] \
  && ok "1 a cold run builds $(count "$T/1.log" 1) programs and passes" || bad "1 the cold run: $(tail -3 "$T/1.log" | tr '\n' ' ')"
k=$(key_dir "$c")
# 2. warm
run "$here" "$c" "$T/2.log" && [ "$(count "$T/2.log" 1)" = 0 ] \
  && ok "2 a warm run builds nothing ($(count "$T/2.log" 3) cached) and passes" || bad "2 the warm run: $(tail -3 "$T/2.log" | tr '\n' ' ')"
# 3. the control: a cut entry is a miss
e=$(find "$k" -mindepth 2 -maxdepth 2 -name prog | head -1); e=${e%/prog}
rm -f "$e/prog"
run "$here" "$c" "$T/3.log" && [ "$(count "$T/3.log" 1)" = 1 ] && [ -x "$e/prog" ] \
  && ok "3 an entry without its program (${e##*/}) is built again, the run passes" || bad "3 the cut entry: $(tail -3 "$T/3.log" | tr '\n' ' ')"
# 4. a builder's leftover and a cut entry holding its key alone (never the leftover's own prog, which find may give first)
mkdir -p "$e.new.1"; echo junk > "$e.new.1/prog"
e2=$(find "$k" -mindepth 2 -maxdepth 2 -name prog | grep -vE "/${e##*/}(\.new\.1)?/" | head -1); e2=${e2%/prog}
rm -f "$e2/prog" "$e2/build.log" "$e2/m2g.txt" "$e2/m2g.err"
run "$here" "$c" "$T/4.log" && [ "$(count "$T/4.log" 1)" = 1 ] && [ -x "$e2/prog" ] \
  && ok "4 a leftover PK.new.PID and an entry holding only its key: no failure" || bad "4 the leftovers: $(tail -3 "$T/4.log" | tr '\n' ' ')"
rm -rf "$e.new.1"
# 5. the negative control: a wrong cached program fails the run
cp "$e/prog" "$T/prog.kept"
printf '#!/bin/sh\necho wrong\n' > "$e/prog"; chmod +x "$e/prog"
if run "$here" "$c" "$T/5.log"; then bad "5 a wrong cached program went unseen"
else ok "5 a wrong cached program fails the run ($(grep -c 'differ\|fail' "$T/5.log") lines name it)"; fi
cp "$T/prog.kept" "$e/prog"
# 6. the run holds .lock shared: the prune's exclusive flock -n fails meanwhile
run "$here" "$c" "$T/6.log" & pr=$!
held=
while kill -0 "$pr" 2>/dev/null; do   # (as long as it runs: on a loaded host it reaches the lock after more than the 20 s once waited)
  if ! flock -n -x "$c/.lock" true; then held=1; break; fi
  sleep 0.2
done
wait $pr; r6=$?
flock -n -x "$c/.lock" true; after=$?
[ -n "$held" ] && [ $r6 = 0 ] && [ $after = 0 ] && ok "6 a run holds .lock shared (the prune's flock -n -x fails while it runs, succeeds after)" \
  || bad "6 the lock: held=${held:-no} run=$r6 after=$after"
[ $fail = 0 ] && rm -rf "$T"
exit $fail
