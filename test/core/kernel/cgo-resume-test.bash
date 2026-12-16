#!/bin/bash
# CR4b's resume test (bin/lib/core/cgo's header, "The resume state"): on two corpora's every 4th program (31), an uninterrupted
# run (A); a run whose process group is SIGKILLed mid-shard (shard 1 raised, 5 rows done), then --resume (B); a run whose shard-2
# raiser alone is SIGKILLed (it must stop, exit 3, its programs unjudged), then --resume (C). The final rows.tsv and results.edn
# of B and C must equal A's (the seconds column and the timing-bound programs aside, the shard's package index normalized), no
# duplicate or missing row. The raiser's own crash (arbace.kernel.cgo's CGO_CRASH=ID: a Go stack overflow, "fatal error: stack
# overflow", status 2, raising ID): D, a run with shard 1's third program crashing (its shard split, its programs raised one at a
# time: ID an error row, class cgo-raise, the fatal line its evidence; every other row A's), then --resume with the crash still
# planted (nothing to run, ID never raised again, the rows D's); E, the same crash with the raiser of one program of the split
# SIGKILLed from outside (exit 3, the shard left without rows), then --resume (the rows D's).
# Usage: test/core/kernel/cgo-resume-test.bash [A|B|C|D|E|cmp|all]; light (about 40 minutes, --jobs 2).
set -u
root=$(cd "$(dirname "$0")/../../.." && pwd); cd "$root" || exit 1
kt=$root/.tmp/cgo-resume-test; mkdir -p "$kt"
args=(--corpus torture-execute-mirror,compcert --sample 4 --jobs 2)
run() { CGO_CORPUS_WORK=$kt/$1 bin/core-kernel cgo "${args[@]}" "${@:2}"; }
norm() { cut -f1-18,20- "$1" | sed -E 's/cgo_p[0-9]+/cgo_pN/g; s/progs\/p[0-9]+/progs\/pN/g'; }
normr() { sed -E 's/cgo_p[0-9]+/cgo_pN/g' "$1"; }
# A program whose run met its time budget in either of two runs (a timeout: its time is the host's load; the night's 4 cores
# showed it, 2026-12-16): its row and verdict are not compared, only that it has one row in each; more than a quarter of the
# rows timing-bound fails the comparison, which would prove nothing
timing() { awk -F'\t' '{for (i = 2; i <= NF; i++) if ($i ~ /(^| )timeout( |$)/) { print $1; break }}' "$1" "$2" | sort -u; }
but() { awk -F'\t' 'NR == FNR { t[$0]; next } !($1 in t)' "$1" -; }
butr() { awk 'NR == FNR { t["[\"" $0 "\""]; next } !($1 in t)' "$1" -; }
# same L R WHAT [ID]: R's rows and results.edn L's, ID (a planted crash) and the timing-bound programs aside; the same ids, once
same() {
  local l=$kt/$1 r=$kt/$2 t=$kt/$2.timing x=${4:-} n
  echo "== $2 against $1$3: rows $(wc -l < "$r/rows.tsv") ($1 $(wc -l < "$l/rows.tsv")), duplicate ids $(cut -f1 "$r/rows.tsv" | sort | uniq -d | wc -l)"
  { diff <(cut -f1 "$l/rows.tsv" | sort) <(cut -f1 "$r/rows.tsv" | sort) > /dev/null && [ -z "$(cut -f1 "$r/rows.tsv" | sort | uniq -d)" ]; } || { bad=1; echo "   FAIL: the ids differ from $1's, or one has two rows"; }
  n=$(timing "$l/rows.tsv" "$r/rows.tsv" | wc -l)
  [ "$n" = 0 ] || echo "   timing-bound, one row each but not compared ($n): $(timing "$l/rows.tsv" "$r/rows.tsv" | tr '\n' ' ')"
  [ $((n * 4)) -le "$(wc -l < "$l/rows.tsv")" ] || { bad=1; echo "   FAIL: more than a quarter of the rows timing-bound"; }
  { timing "$l/rows.tsv" "$r/rows.tsv"; [ -z "$x" ] || echo "$x"; } > "$t"
  if diff <(norm "$l/rows.tsv" | but "$t") <(norm "$r/rows.tsv" | but "$t") > "$kt/$2.rows.diff"; then echo "   rows: $1's"; else bad=1; echo "   rows differ:"; head -20 "$kt/$2.rows.diff"; fi
  if diff <(normr "$l/results.edn" | butr "$t") <(normr "$r/results.edn" | butr "$t") > "$kt/$2.results.diff"; then echo "   results.edn: $1's"; else bad=1; echo "   results differ:"; head -20 "$kt/$2.results.diff"; fi
}
step=${1:-all} bad=0
if [ "$step" = A ] || [ "$step" = all ]; then
  rm -rf "$kt/A"; echo "== A: uninterrupted $(date -u +%T)"; run A > "$kt/A.log" 2>&1; echo "A exit $?"
fi
if [ "$step" = B ] || [ "$step" = all ]; then
  rm -rf "$kt/B"; echo "== B: the process group SIGKILLed mid-shard $(date -u +%T)"
  CGO_CORPUS_WORK=$kt/B setsid bin/core-kernel cgo "${args[@]}" > "$kt/B1.log" 2>&1 & pg=$!
  # mid-shard: shard 1 raised (cgo.tsv) and at least 5 of its rows done
  until [ -s "$kt/B/shard/cgo.tsv" ] && [ "$(find "$kt/B/done" -name '*.tsv' 2>/dev/null | wc -l)" -ge 5 ]; do sleep 1; kill -0 $pg 2>/dev/null || break; done
  echo "B: killing process group $pg with $(find "$kt/B/done" -name '*.tsv' | wc -l) rows done, at $(date -u +%T)"
  kill -9 -- -"$pg"; wait $pg 2>/dev/null
  sleep 2
  echo "B: after the kill: $(find "$kt/B/done" -name '*.tsv' | wc -l) rows, $(find "$kt/B/done" -name '*.tsv.*' | wc -l) temporary; half rows: $(cat "$kt"/B/done/*.tsv | awk -F'\t' 'NF != 22' | wc -l)"
  echo "B: resume"; run B --resume > "$kt/B2.log" 2>&1; echo "B resume exit $?"
fi
if [ "$step" = C ] || [ "$step" = all ]; then
  rm -rf "$kt/C"; echo "== C: shard 2's raiser alone SIGKILLed $(date -u +%T)"
  CGO_CORPUS_WORK=$kt/C setsid bin/core-kernel cgo "${args[@]}" > "$kt/C1.log" 2>&1 & pg=$!
  rp=
  until [ -n "$rp" ]; do
    sleep 1; kill -0 $pg 2>/dev/null || break
    grep -q 'shard 1:' "$kt/C1.log" 2>/dev/null || continue
    rp=$(pgrep -g "$pg" -f "arbace.kernel.cgo sample .*$kt/C/shard" | head -1)
  done
  sleep 5
  echo "C: killing the raiser $rp (process group $pg) at $(date -u +%T)"; [ -n "$rp" ] && kill -9 "$rp"
  wait $pg; echo "C first exit $?"
  echo "C: after: $(find "$kt/C/done" -name '*.tsv' | wc -l) rows"
  grep 'killed from outside\|stopped' "$kt/C1.log"
  echo "C: resume"; run C --resume > "$kt/C2.log" 2>&1; echo "C resume exit $?"
fi
x3=$(sed -n 3p "$kt/A/list.tsv" 2>/dev/null | cut -f1)
if [ "$step" = D ] || [ "$step" = all ]; then
  rm -rf "$kt/D"; echo "== D: the raiser crashing on $x3 (CGO_CRASH) $(date -u +%T)"
  CGO_CRASH=$x3 run D > "$kt/D1.log" 2>&1; echo "D exit $?"
  grep 'failed on its own\|crashed on this program' "$kt/D1.log" | cut -c1-260
  echo "D: resume, the crash still planted"; CGO_CRASH=$x3 run D --resume > "$kt/D2.log" 2>&1; echo "D resume exit $?"
  grep 'programs listed' "$kt/D2.log"
fi
if [ "$step" = E ] || [ "$step" = all ]; then
  rm -rf "$kt/E"; echo "== E: the raiser crashing on $x3, a lone raiser of the split SIGKILLed $(date -u +%T)"
  CGO_CRASH=$x3 CGO_CORPUS_WORK=$kt/E setsid bin/core-kernel cgo "${args[@]}" > "$kt/E1.log" 2>&1 & pg=$!
  rp=
  until [ -n "$rp" ]; do
    sleep 1; kill -0 $pg 2>/dev/null || break
    rp=$(pgrep -g "$pg" -f "arbace.kernel.cgo sample .*$kt/E/shard/one" | head -1)
  done
  sleep 3
  echo "E: killing the lone raiser $rp ($(pgrep -g "$pg" -af "arbace.kernel.cgo sample" | grep -o 'shard/one[0-9]*' | head -1)) at $(date -u +%T)"; [ -n "$rp" ] && kill -9 "$rp"
  wait $pg; echo "E first exit $?"
  echo "E: after: $(find "$kt/E/done" -name '*.tsv' | wc -l) rows"
  grep 'killed from outside\|stopped\|failed on its own' "$kt/E1.log" | cut -c1-200
  echo "E: resume, the crash still planted"; CGO_CRASH=$x3 run E --resume > "$kt/E2.log" 2>&1; echo "E resume exit $?"
fi
if [ "$step" = cmp ] || [ "$step" = all ]; then
  for x in B C; do same A $x ""; done
  # D: every row A's but the crashing program's, an error row with the fatal line; its resume ran nothing; E: D's rows
  same A D ", but $x3" "$x3"
  r=$(awk -F'\t' -v x="$x3" '$1 == x' "$kt/D/rows.tsv")
  echo "   $x3: $(cut -f2 <<< "$r") $(cut -f20 <<< "$r" | cut -c1-200)"
  { [ "$(cut -f2 <<< "$r")" = error ] && grep -q 'fatal error: stack overflow' <<< "$r"; } || { bad=1; echo "   FAIL: $x3 not an error row with the fatal line"; }
  grep -qF "[\"$x3\" :fail :cgo-raise " "$kt/D/results.edn" || { bad=1; echo "   FAIL: $x3 not classed cgo-raise in D's results.edn"; }
  grep -q ', 0 to run)' "$kt/D2.log" || { bad=1; echo "   FAIL: D's resume ran programs again"; }
  grep -q 'the raiser failed on its own' "$kt/D2.log" && { bad=1; echo "   FAIL: D's resume raised the crashing program again"; }
  same D E ""
  grep 'core.kernel cgo: all' "$kt/A.log" "$kt/B2.log" "$kt/C2.log" "$kt/D1.log" "$kt/D2.log" "$kt/E2.log" | cut -c1-260
fi
echo "cgo-resume-test: $( [ $bad = 0 ] && echo ok || echo FAIL)"
exit $bad
