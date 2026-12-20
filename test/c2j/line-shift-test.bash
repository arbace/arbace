#!/bin/bash
# needs: exe
# DH1's DHS5 (doc/DEFINITION-HASH-SURVEY.md §4.4, §8): a unit's c2j output carries lines relative to the unit's base line, and
# the assembly adds the base back. c2j's host compile (bin/arbace-go --host-compile-check, bin/lib/program.bash's host_compile)
# over arbace.walk and its closure (32 sources with arbace.core and c2j's own), three times on the host:
#   orig   the checkout's sources, each unit's output described (ARBACE_C2J_UNIT_DUMP: SHA-256 as stored, relative, and as
#          assembled, absolute);
#   shift  the same with lines inserted in the middle of arbace/walk.ae and of arbace/core.ae (a pure line shift: the units
#          after each insertion move, nothing else changes);
#   abs    the checkout's sources with ARBACE_C2J_ABSOLUTE_LINES (the units' outputs absolute, as before DHS5).
# Checks: (1) every unit's output as stored is the same in orig and shift; (2) the control: the moved units' outputs as
# assembled differ (the description sees the shift), and only theirs; (3) the assembled tree of orig is abs's byte for byte
# (the base line's round trip is exact: the tree DHS5 makes is the one absolute lines made); (4) shift's tree differs from
# orig's in walk's and core's files alone. On ARBACE_HOST_EXE (stage 0); about five minutes, three c2j runs (run them
# capped: GOMEMLIMIT and ulimit -v as the caller's). Not a gate step (by hand: test/c2j/line-shift-test.bash).
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}; mkdir -p "$TMPDIR"
. "$root/bin/lib/host.bash"
exe=${ARBACE_HOST_EXE:-$(arbace_host_exe)}
W=$TMPDIR/line-shift-test; rm -rf "$W"; mkdir -p "$W/shift/arbace"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

# the shifted sources: 3 lines before walk's prewalk, 2 before core's (defn long
awk '/^\(defn prewalk$/ && !d {print "\n\n"; d=1} {print}' "$root/arbace/walk.ae" > "$W/shift/arbace/walk.ae"
awk '/^\(defn long$/ && !d {print ";; line-shift-test\n"; d=1} {print}' "$root/arbace/core.ae" > "$W/shift/arbace/core.ae"
[ "$(wc -l < "$W/shift/arbace/walk.ae")" = $(( $(wc -l < "$root/arbace/walk.ae") + 3 )) ] \
  && [ "$(wc -l < "$W/shift/arbace/core.ae")" = $(( $(wc -l < "$root/arbace/core.ae") + 2 )) ] \
  || { bad "the shifted sources were not made (prewalk or long not found)"; exit 1; }

run() { # NAME [env...]: a host compile into $W/NAME
  local n=$1; shift
  (cd "$root" && env "$@" "$root/bin/arbace-go" --host-compile-check "$exe" "$W/$n" arbace.walk) > "$W/$n.log" 2>&1 \
    || { bad "$n: the host compile failed"; tail -5 "$W/$n.log"; exit 1; }
}
run orig ARBACE_C2J_UNIT_DUMP="$W/orig.units"
run shift ARBACE_C2J_UNIT_DUMP="$W/shift.units" HOST_COMPILE_PATH="$W/shift"
run abs ARBACE_C2J_ABSOLUTE_LINES=1

# per unit (source:index): base, relative, absolute
pairs() { join -t $'\t' <(awk -F'\t' '{print $1":"$2"\t"$3"\t"$4"\t"$5}' "$W/orig.units" | sort) \
                        <(awk -F'\t' '{print $1":"$2"\t"$3"\t"$4"\t"$5}' "$W/shift.units" | sort); }
n=$(pairs | wc -l); moved=$(pairs | awk -F'\t' '$2!=$5' | wc -l)
rel=$(pairs | awk -F'\t' '$3!=$6' | wc -l); abs=$(pairs | awk -F'\t' '$4!=$7' | wc -l)
absnm=$(pairs | awk -F'\t' '$4!=$7 && $2==$5' | wc -l)
[ "$n" -gt 1000 ] && [ "$n" = "$(wc -l < "$W/orig.units")" ] || bad "the units described: $n of $(wc -l < "$W/orig.units")"
[ "$rel" = 0 ] && ok "$n units, $moved moved: no unit's output as stored changed" || bad "$rel units' outputs as stored changed under the shift"
[ "$moved" -gt 100 ] && [ "$abs" = "$moved" ] && [ "$absnm" = 0 ] \
  && ok "the control: the $moved moved units' outputs as assembled changed, no other" \
  || bad "the control: $abs outputs as assembled changed, $moved units moved, $absnm changed unmoved"
diff -r "$W/orig/aot" "$W/abs/aot" > "$W/abs.diff" && ok "the tree is the absolute lines' byte for byte ($(find "$W/orig/aot" -type f | wc -l) files)" \
  || { bad "the tree differs from the absolute lines' ($W/abs.diff)"; head -5 "$W/abs.diff"; }
other=$(diff -rq "$W/orig/aot" "$W/shift/aot" | grep -v 'aot_arbace_walk\|aot_arbace_core\(\.\|__init\|_[A-Z]\)' || true)
[ -z "$other" ] && ok "the shifted tree differs in walk's and core's files alone" || { bad "the shifted tree differs elsewhere:"; echo "$other" | head -5; }

[ "$fail" = 0 ] && rm -rf "$W"
exit $fail
