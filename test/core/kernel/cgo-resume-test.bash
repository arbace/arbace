#!/bin/bash
# CR4b's resume test (bin/lib/core/cgo's header, "The resume state"): on two corpora's every 4th program (31), an
# uninterrupted run (A); a run whose process group is SIGKILLed mid-shard (shard 1 raised, 5 rows done), then --resume (B);
# a run whose shard-2 raiser alone is SIGKILLed (it must stop, exit 3, its programs unjudged), then --resume (C). The final
# rows.tsv and results.edn of B and C must equal A's (the seconds column aside, the shard's package index normalized), no
# duplicate or missing row. Usage: test/core/kernel/cgo-resume-test.bash [A|B|C|cmp|all]; light (about 15 minutes, --jobs 2).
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
if [ "$step" = cmp ] || [ "$step" = all ]; then
  for x in B C; do
    echo "== $x against A: rows $(wc -l < "$kt/$x/rows.tsv") (A $(wc -l < "$kt/A/rows.tsv")), duplicate ids $(cut -f1 "$kt/$x/rows.tsv" | sort | uniq -d | wc -l)"
    [ "$(wc -l < "$kt/$x/rows.tsv")" = "$(wc -l < "$kt/A/rows.tsv")" ] && [ -z "$(cut -f1 "$kt/$x/rows.tsv" | sort | uniq -d)" ] || bad=1
    if diff <(norm "$kt/A/rows.tsv") <(norm "$kt/$x/rows.tsv") > "$kt/$x.rows.diff"; then echo "   rows: the same"; else bad=1; echo "   rows differ:"; head -20 "$kt/$x.rows.diff"; fi
    if diff <(sed -E 's/cgo_p[0-9]+/cgo_pN/g' "$kt/A/results.edn") <(sed -E 's/cgo_p[0-9]+/cgo_pN/g' "$kt/$x/results.edn") > "$kt/$x.results.diff"; then echo "   results.edn: the same"; else bad=1; echo "   results differ:"; head -20 "$kt/$x.results.diff"; fi
  done
  grep 'core.kernel cgo: all' "$kt/A.log" "$kt/B2.log" "$kt/C2.log" | cut -c1-260
fi
echo "cgo-resume-test: $( [ $bad = 0 ] && echo ok || echo FAIL)"
exit $bad
