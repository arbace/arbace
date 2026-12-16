#!/bin/bash
# CR4b's resume test (bin/lib/core/cgo's header, "The resume state"): on two corpora's every 4th program (31), an
# uninterrupted run (A); a run whose process group is SIGKILLed mid-shard (shard 1 raised, 5 rows done), then --resume (B);
# a run whose shard-2 raiser alone is SIGKILLed (it must stop, exit 3, its programs unjudged), then --resume (C). The final
# rows.tsv and results.edn of B and C must equal A's (the seconds column aside, the shard's package index normalized), no
# duplicate or missing row. The raiser's own crash (arbace.kernel.cgo's CGO_CRASH=ID: a Go stack overflow, "fatal error:
# stack overflow", status 2, raising ID): D, a run with shard 1's third program crashing (its shard split, its programs raised
# one at a time: ID an error row, class cgo-raise, the fatal line its evidence; every other row A's), then --resume with the
# crash still planted (nothing to run, ID never raised again, the rows D's); E, the same crash with the raiser of one program
# of the split SIGKILLed from outside (exit 3, the shard left without rows), then --resume (the rows D's).
# Usage: test/core/kernel/cgo-resume-test.bash [A|B|C|D|E|cmp|all]; light (about 40 minutes, --jobs 2).
set -u
root=$(cd "$(dirname "$0")/../../.." && pwd); cd "$root" || exit 1
kt=$root/.tmp/cgo-resume-test; mkdir -p "$kt"
args=(--corpus torture-execute-mirror,compcert --sample 4 --jobs 2)
run() { CGO_CORPUS_WORK=$kt/$1 bin/core-kernel cgo "${args[@]}" "${@:2}"; }
norm() { cut -f1-18,20- "$1" | sed -E 's/cgo_p[0-9]+/cgo_pN/g; s/progs\/p[0-9]+/progs\/pN/g'; }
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
  for x in B C; do
    echo "== $x against A: rows $(wc -l < "$kt/$x/rows.tsv") (A $(wc -l < "$kt/A/rows.tsv")), duplicate ids $(cut -f1 "$kt/$x/rows.tsv" | sort | uniq -d | wc -l)"
    [ "$(wc -l < "$kt/$x/rows.tsv")" = "$(wc -l < "$kt/A/rows.tsv")" ] && [ -z "$(cut -f1 "$kt/$x/rows.tsv" | sort | uniq -d)" ] || bad=1
    if diff <(norm "$kt/A/rows.tsv") <(norm "$kt/$x/rows.tsv") > "$kt/$x.rows.diff"; then echo "   rows: the same"; else bad=1; echo "   rows differ:"; head -20 "$kt/$x.rows.diff"; fi
    if diff <(sed -E 's/cgo_p[0-9]+/cgo_pN/g' "$kt/A/results.edn") <(sed -E 's/cgo_p[0-9]+/cgo_pN/g' "$kt/$x/results.edn") > "$kt/$x.results.diff"; then echo "   results.edn: the same"; else bad=1; echo "   results differ:"; head -20 "$kt/$x.results.diff"; fi
  done
  # D: every row A's but the crashing program's, an error row with the fatal line; its resume ran nothing; E: D's rows
  echo "== D against A, but $x3: rows $(wc -l < "$kt/D/rows.tsv") (A $(wc -l < "$kt/A/rows.tsv")), duplicate ids $(cut -f1 "$kt/D/rows.tsv" | sort | uniq -d | wc -l)"
  [ "$(wc -l < "$kt/D/rows.tsv")" = "$(wc -l < "$kt/A/rows.tsv")" ] && [ -z "$(cut -f1 "$kt/D/rows.tsv" | sort | uniq -d)" ] || bad=1
  if diff <(norm "$kt/A/rows.tsv" | awk -F'\t' -v x="$x3" '$1 != x') <(norm "$kt/D/rows.tsv" | awk -F'\t' -v x="$x3" '$1 != x') > "$kt/D.rows.diff"; then echo "   the other rows: A's"; else bad=1; echo "   the other rows differ:"; head -20 "$kt/D.rows.diff"; fi
  r=$(awk -F'\t' -v x="$x3" '$1 == x' "$kt/D/rows.tsv")
  echo "   $x3: $(cut -f2 <<< "$r") $(cut -f20 <<< "$r" | cut -c1-200)"
  { [ "$(cut -f2 <<< "$r")" = error ] && grep -q 'fatal error: stack overflow' <<< "$r"; } || { bad=1; echo "   FAIL: $x3 not an error row with the fatal line"; }
  grep -qF "[\"$x3\" :fail :cgo-raise " "$kt/D/results.edn" || { bad=1; echo "   FAIL: $x3 not classed cgo-raise in D's results.edn"; }
  grep -q ', 0 to run)' "$kt/D2.log" || { bad=1; echo "   FAIL: D's resume ran programs again"; }
  grep -q 'the raiser failed on its own' "$kt/D2.log" && { bad=1; echo "   FAIL: D's resume raised the crashing program again"; }
  if diff <(norm "$kt/D/rows.tsv") <(norm "$kt/E/rows.tsv") > "$kt/E.rows.diff"; then echo "   E's rows: D's"; else bad=1; echo "   E's rows differ from D's:"; head -20 "$kt/E.rows.diff"; fi
  if diff <(sed -E 's/cgo_p[0-9]+/cgo_pN/g' "$kt/D/results.edn") <(sed -E 's/cgo_p[0-9]+/cgo_pN/g' "$kt/E/results.edn") > "$kt/E.results.diff"; then echo "   E's results.edn: D's"; else bad=1; echo "   E's results differ:"; head -20 "$kt/E.results.diff"; fi
  grep 'core.kernel cgo: all' "$kt/A.log" "$kt/B2.log" "$kt/C2.log" "$kt/D1.log" "$kt/D2.log" "$kt/E2.log" | cut -c1-260
fi
echo "cgo-resume-test: $( [ $bad = 0 ] && echo ok || echo FAIL)"
exit $bad
