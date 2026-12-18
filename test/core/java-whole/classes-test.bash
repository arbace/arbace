#!/bin/bash
# test/core/java-whole/classes-test.bash [ROOT]: review 776's M3 (queue 738's whole set at the core level, doc/core/SPEC.md §24.13
# and §24.15): classes.ae on the tools' host (stage 0, bin/lib/host.bash) over the committed rows. Its totals must be §24.13's
# table (its first two columns), its evidence table §24.15's, byte for byte; t04614 in "core recursion depth", no GAP and no
# REJECTED. The control (H1's hiding): 97af08d26's frames list (old-frames.tsv) as the evidence must REJECT t04614 from frames,
# which that tally had classed there. ROOT holds bin/ and test/ (default the checkout this script is in). PASS/FAIL, exit 0/1.
set -u
R=${1:-$(cd "$(dirname "$0")/../../.." && pwd)}
TMPDIR=${TMPDIR:-$R/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$TMPDIR/java-whole.$$
mkdir -p "$T"; trap 'rm -rf "$T"' EXIT
fails=0 n=0
ok() { n=$((n + 1)); echo "ok   $1"; }
bad() { n=$((n + 1)); echo "FAIL $1"; fails=$((fails + 1)); }
root=$R; . "$R/bin/lib/host.bash"
exe=$(arbace_host_exe) || { echo "classes-test: no tools' host"; exit 1; }
D=$R/test/core/java-whole
cls() { ARBACE_PATH=$R "$exe" "$D/classes.ae" "$R" "$@" 2> "$T/err"; }

cls --totals > "$T/totals" || bad "classes.ae --totals: $(head -1 "$T/err")"
awk '/^\*\*The whole set\.\*\* The 2932/ {on=1; next} on && /^\| / && !/^\| \| tests/ && !/^\|---/ {split($0, f, "|"); print "|" f[2] "|" f[3] "|"}
     on && /^$/ && seen {exit} on && /^\|/ {seen=1}' "$R/doc/core/SPEC.md" > "$T/spec-totals"
if [ -s "$T/totals" ] && cmp -s "$T/totals" "$T/spec-totals"; then ok "the totals are §24.13's table ($(grep -c . "$T/totals") rows: $(grep total "$T/totals"))"
else bad "the totals differ from §24.13's: $(diff "$T/totals" "$T/spec-totals" | head -4 | tr '\n' ' ')"; fi

cls --table > "$T/table" || bad "classes.ae --table: $(head -1 "$T/err")"
awk '/^\| test \| class \| the core/ {on=1; getline; next} on && /^\| t/ {print} on && /^$/ {exit}' "$R/doc/core/SPEC.md" > "$T/spec-table"
if [ -s "$T/table" ] && cmp -s "$T/table" "$T/spec-table"; then ok "the evidence table is §24.15's ($(grep -c . "$T/table") rows)"
else bad "the evidence table differs from §24.15's: $(diff "$T/table" "$T/spec-table" | head -4 | tr '\n' ' ')"; fi

cls --ids > "$T/ids" || bad "classes.ae --ids: $(head -1 "$T/err")"
grep -q $'^core recursion depth\tt04614$' "$T/ids" && ok "t04614: core recursion depth" || bad "t04614: $(grep t04614 "$T/ids" | cut -f1)"
grep -qE '^(GAP|REJECTED)' "$T/ids" && bad "a GAP or a REJECTED: $(grep -E '^(GAP|REJECTED)' "$T/ids" | head -2 | tr '\n' ' ')" \
  || ok "no GAP, no REJECTED"

# the control: the old frames list, no evidence beyond the ids
cls --evidence "$D/old-frames.tsv" --ids > "$T/old" || bad "classes.ae --evidence old-frames.tsv: $(head -1 "$T/err")"
if grep -q $'^REJECTED frames: the core row does not bear its sign.*\tt04614$' "$T/old"; then
  ok "control: 97af08d26's frames list as the evidence: t04614 REJECTED (a StackOverflowError is no frame read)"
else bad "control: t04614 under the old list: $(grep t04614 "$T/old" | cut -f1)"; fi
grep -q $'^frames\t' "$T/old" && [ "$(grep $'^frames\t' "$T/old" | cut -f2 | wc -w)" = 13 ] \
  && ok "control: the other 13 stay frames" || bad "control: the old list's frames: $(grep $'^frames\t' "$T/old" | cut -f2 | wc -w)"

echo "classes-test: $n checks, $fails failed"
[ "$fails" = 0 ]
