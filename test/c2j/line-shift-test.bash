#!/bin/bash
# needs: exe
# DH1's DHS5 (doc/DEFINITION-HASH-SURVEY.md §4.4, §8, on the branch definition-hash-survey-1218): a unit's c2j output carries lines relative to the unit's base line, and
# the assembly adds the base back. c2j's host compile (bin/arbace-go --host-compile-check, bin/lib/program.bash's host_compile)
# over arbace.walk and its closure (32 sources with arbace.core and c2j's own) and the fixture test/c2j/line-shift/ (the shapes
# of the review of dh1-1220: a :line that is no line, H1; data shaped as a position, L1; positions in a set's elements and a
# map's keys, L2; top-level forms not lists, L3; forms a macro quoted in another file, M1; more than 100 units with forms of a line 0 or less, L4; a Long :line at the minimum and a Double :line on a form, M1 and M2 of the review of the fix round), three times on the host:
#   orig   the checkout's sources, each unit's output described (ARBACE_C2J_UNIT_DUMP: SHA-256 as stored, relative, and as
#          assembled, absolute; the foreign lines, outside the unit's span);
#   shift  the same with lines inserted in the middle of arbace/walk.ae, of arbace/core.ae and of the fixture's two files (a
#          pure line shift: the units after each insertion move, nothing else changes);
#   abs    the checkout's sources with ARBACE_C2J_ABSOLUTE_LINES (the units' outputs absolute, as before DHS5), described too.
# Checks: (0) the control ran absolute: every unit of abs without a base line, its output as stored its output as assembled;
# (1) the units whose output as stored changed in shift are exactly the fixture's two holding foreign lines (M1: they moved apart
# from their base), qf and fnf, named by their base lines (L1: not "at least 2"); (2) the moved units' outputs as assembled differ (the description sees the
# shift), and no other's but a unit holding foreign lines; (3) the assembled tree of orig is abs's byte for byte (the base
# line's round trip is exact, H1's constants included); (3b) in the tree, a Long :line at the minimum came out once and a Double :line on a form in 9 places (M1, M2: the base commit's
# count; the control truncates it too); (4) shift's tree differs from orig's in the shifted sources' files
# alone. On ARBACE_HOST_EXE (stage 0); about five minutes, three c2j runs (run them capped: GOMEMLIMIT and ulimit -v as the
# caller's). Mutants it fails on (M4, 2026-12-20): H1, L1, L2, L3, L4, M1, M2, the def's metadata not marked, an array map
# rebuilt in reverse; not L5 (:line-const for the whole metadata: no shape tried tells it from the tip). Each run in a directory of its own under a fresh one (mktemp), nothing in target/. Not a gate step (by hand:
# test/c2j/line-shift-test.bash); KEEP=1 keeps the directory.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}; mkdir -p "$TMPDIR"
. "$root/bin/lib/host.bash"
exe=${ARBACE_HOST_EXE:-$(arbace_host_exe)}
fx=$root/test/c2j/line-shift
W=$(mktemp -d "$TMPDIR/line-shift-test.XXXXXX") || exit 1
echo "line-shift-test: $W"
mkdir -p "$W/shift/arbace"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

# the shifted sources: 3 lines before walk's prewalk, 2 before core's (defn long, 3 at the fixture's marker, 2 at its macros'
awk '/^\(defn prewalk$/ && !d {print "\n\n"; d=1} {print}' "$root/arbace/walk.ae" > "$W/shift/arbace/walk.ae"
awk '/^\(defn long$/ && !d {print ";; line-shift-test\n"; d=1} {print}' "$root/arbace/core.ae" > "$W/shift/arbace/core.ae"
awk '{print} /^;; line-shift-test: lines inserted here$/ && !d {print "\n\n"; d=1}' "$fx/arbace/line_shift_fixture.ae" > "$W/shift/arbace/line_shift_fixture.ae"
awk '{print} /^;; line-shift-test: lines inserted here$/ && !d {print "\n"; d=1}' "$fx/arbace/line_shift_fixture_m.ae" > "$W/shift/arbace/line_shift_fixture_m.ae"
cp "$fx/arbace/line_shift_fixture_big.ae" "$W/shift/arbace/"   # not shifted: its units stay put
lines() { wc -l < "$1"; }
[ "$(lines "$W/shift/arbace/walk.ae")" = $(( $(lines "$root/arbace/walk.ae") + 3 )) ] \
  && [ "$(lines "$W/shift/arbace/core.ae")" = $(( $(lines "$root/arbace/core.ae") + 2 )) ] \
  && [ "$(lines "$W/shift/arbace/line_shift_fixture.ae")" = $(( $(lines "$fx/arbace/line_shift_fixture.ae") + 3 )) ] \
  && [ "$(lines "$W/shift/arbace/line_shift_fixture_m.ae")" = $(( $(lines "$fx/arbace/line_shift_fixture_m.ae") + 2 )) ] \
  || { bad "the shifted sources were not made (prewalk, long or a fixture's marker not found)"; exit 1; }

run() { # NAME SOURCE-ROOT [env...]: a host compile into $W/NAME
  local n=$1 p=$2; shift 2
  (cd "$root" && env "$@" HOST_COMPILE_PATH="$p" "$root/bin/arbace-go" --host-compile-check "$exe" "$W/$n" \
     arbace.walk arbace.line-shift-fixture) > "$W/$n.out" 2>&1 \
    || { bad "$n: the host compile failed"; tail -5 "$W/$n.out"; exit 1; }
}
run orig "$fx" ARBACE_C2J_UNIT_DUMP="$W/orig.units"
run shift "$W/shift" ARBACE_C2J_UNIT_DUMP="$W/shift.units"
run abs "$fx" ARBACE_C2J_UNIT_DUMP="$W/abs.units" ARBACE_C2J_ABSOLUTE_LINES=1

# (0) the control
nabs=$(wc -l < "$W/abs.units")
absbad=$(awk -F'\t' '$3!="" || $4!=$5' "$W/abs.units" | wc -l)
[ "$nabs" = "$(wc -l < "$W/orig.units")" ] && [ "$absbad" = 0 ] \
  && ok "the control ran absolute: $nabs units, none with a base line, each output as stored the one as assembled" \
  || bad "the control: $absbad of $nabs units with a base line or an output as stored not the one as assembled"

# per unit (source:index): base, relative, absolute, foreign; orig's columns 2-5, shift's 6-9
pairs() { join -t $'\t' <(awk -F'\t' '{print $1":"$2"\t"$3"\t"$4"\t"$5"\t"$6}' "$W/orig.units" | sort) \
                        <(awk -F'\t' '{print $1":"$2"\t"$3"\t"$4"\t"$5"\t"$6}' "$W/shift.units" | sort); }
pairs > "$W/pairs"
n=$(wc -l < "$W/pairs"); moved=$(awk -F'\t' '$2!=$6' "$W/pairs" | wc -l)
absm=$(awk -F'\t' '$2!=$6 && $4!=$8' "$W/pairs" | wc -l)
absnm=$(awk -F'\t' '$2==$6 && $4!=$8 && $5=="" && $9==""' "$W/pairs" | wc -l)
[ "$n" -gt 1000 ] && [ "$n" = "$(wc -l < "$W/orig.units")" ] || bad "the units described: $n of $(wc -l < "$W/orig.units")"
# M4 (L1): exactly the fixture's two units holding a macro's lines from the other file, qf and fnf (named by their base lines)
fxs=arbace/line_shift_fixture.ae
want="$fxs $(grep -n '^(defn qf ' "$fx/arbace/line_shift_fixture.ae" | cut -d: -f1)
$fxs $(grep -n '^(defn fnf ' "$fx/arbace/line_shift_fixture.ae" | cut -d: -f1)"
got=$(awk -F'\t' '$3!=$7 {split($1,a,":"); print a[1]" "$2}' "$W/pairs" | sort)
[ "$got" = "$(echo "$want" | sort)" ] && [ "$(echo "$got" | wc -l)" = 2 ] \
  && ok "$n units, $moved moved: the outputs as stored changed are qf's and fnf's alone, the units holding a macro's lines from the other file" \
  || { bad "the units whose output as stored changed under the shift (source, base) are not exactly qf's and fnf's:"
       echo "$got" | head -10; echo "wanted:"; echo "$want"; }
[ "$moved" -gt 100 ] && [ "$absm" = "$moved" ] && [ "$absnm" = 0 ] \
  && ok "the control: the $moved moved units' outputs as assembled changed, no other but one holding foreign lines" \
  || bad "the control: $absm of the $moved moved units' outputs as assembled changed, $absnm unmoved holding no foreign line"
# (3) the round trip
diff -r "$W/orig/aot" "$W/abs/aot" > "$W/abs.diff" && ok "the tree is the absolute lines' byte for byte ($(find "$W/orig/aot" -type f | wc -l) files)" \
  || { bad "the tree differs from the absolute lines' ($W/abs.diff)"; head -5 "$W/abs.diff" | cut -c1-300; }
# M1, M2 (the review of the fix round), seen in the tree: a Long :line at the minimum compiled (else run orig failed) and came out
# once as a constant; a Double :line on a form stays as it is (the base commit's c2j emits 9 places of :line 2.5, measured on this
# fixture; the control truncates it too, so only the count tells)
ft=$W/orig/aot/arbace/aot_arbace_line_shift_fixture__init.ae
m1=$(/bin/grep -o 'l-9223372036854775808,' "$ft" | wc -l); m2=$(/bin/grep -o ':line 2\.5' "$ft" | wc -l)
[ "$m1" = 1 ] && [ "$m2" = 9 ] && ok "a Long :line at the minimum: $m1 constant; a Double :line on a form: $m2 places of :line 2.5, as the base commit's" \
  || bad "a Long :line at the minimum came out $m1 times (1 expected), a Double :line on a form $m2 places of :line 2.5 (9 expected)"
# (4)
other=$(diff -rq "$W/orig/aot" "$W/shift/aot" | /bin/grep -v 'aot_arbace_walk\|aot_arbace_core\(\.\|__init\|_[A-Z]\)\|aot_arbace_line_shift_fixture' || true)
[ -z "$other" ] && ok "the shifted tree differs in the shifted sources' files alone" || { bad "the shifted tree differs elsewhere:"; echo "$other" | head -5; }

[ "$fail" = 0 ] && [ -z "${KEEP:-}" ] && rm -rf "$W"
exit $fail
