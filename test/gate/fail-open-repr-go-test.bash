#!/bin/bash
# repr-go native-check's controls cannot pass unjudged (fail-open-2-1222, the sweep's item 3; main's rule: every step of the final
# proof must be able to fail). A control whose levels were all left (no level held or passed: its subject's own comparison did
# not pass, a subject excused by native-known.edn, a dump the corpus no longer has) printed "CONTROL left" and the check passed.
# arbace.repr.go.annotate/control-unjudged: such a control whose subject and reference are both in the run (their corpora among the
# run's, in the --only set when there is one) fails the check, unless the control states :left-why; one whose pair is not in the
# run stays left. On planted verdicts (stage 0), and the records' reading: every control's corpus is equal at every level in
# test/repr/go/native-check-results.edn, so a right run judges each control (not run here: it needs the helper's dumps).
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-repr-go-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-repr-go-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"
cu() { # CONTROLS VERDICTS RUN-NAMES ONLY: control-unjudged's ids, one a line
  (cd "$here" && arbace_tool -e "(do (require 'arbace.repr.go.annotate) (doseq [[id] ((resolve 'arbace.repr.go.annotate/control-unjudged) $1 $2 $3 $4)] (println \"UNJUDGED\" id)) nil)") 2>&1 | grep '^UNJUDGED\|rror' > "$t/o"
}
C='[{:id "c1" :subject "amd64/errors" :reference "amd64/io"} {:id "c2" :subject "test/a.go" :reference "test/b.go"} {:id "c3" :subject "amd64/x" :reference "amd64/y" :left-why "a planted reason"}]'
V='[{:id "c1" :held [] :passed [] :left [:tree :ann :forms]} {:id "c2" :held [] :passed [] :left [:tree]} {:id "c3" :held [] :passed [] :left [:tree]}]'
cu "$C" "$V" '#{"amd64"}' nil
[ "$(cat "$t/o")" = "UNJUDGED c1" ] && ok "a control left whole with its pair in the run fails; one of a corpus not run, and one with :left-why, stay left" || no "control-unjudged: $(cat "$t/o")"
cu "$C" "$V" '#{"amd64"}' '#{"amd64/io"}'
[ ! -s "$t/o" ] && ok "--only without the subject: the control is not in the run, left" || no "--only: $(cat "$t/o")"
cu "$C" '[{:id "c1" :held [:tree] :passed [] :left [:ann]} {:id "c2" :held [] :passed [] :left []}]' '#{"amd64" "test"}' nil
[ "$(cat "$t/o")" = "UNJUDGED c2" ] && ok "a control with a level held passes; c2 left whole in the run fails" || no "held: $(cat "$t/o")"
f=$here/arbace/repr/go/annotate.ae
grep -q 'control-failed (+ (count (filter #(seq (:passed %)) verdicts)) (count unjudged))' "$f" && grep -q 'println "CONTROL NOT JUDGED" id why' "$f" \
  && ok "native-check counts an unjudged control among the failed, said" || no "native-check: control-unjudged not counted"
# the records: each control's corpus equal at every level (so each subject passes its own comparison in a right run)
bad=""
for c in $(sed -n 's/.*:subject "\([^/"]*\)\/.*/\1/p' "$here/test/repr/go/native-controls.edn" | sort -u); do
  l=$(grep -F "{:corpus \"$c\" " "$here/test/repr/go/native-check-results.edn")
  d=$(sed -n 's/.*:dumps \([0-9]*\).*/\1/p' <<< "$l"); e=$(sed -n 's/.* :equal \([0-9]*\).*/\1/p' <<< "$l")
  r=$(sed -n 's/.* :rejected \([0-9]*\).*/\1/p' <<< "$l"); a=$(sed -n 's/.* :rejected-agree \([0-9]*\).*/\1/p' <<< "$l")
  [ -n "$d" ] && [ "$r" = "$a" ] && [ $((e + r)) -ge "$d" ] || bad="$bad $c"
done
[ -z "$bad" ] && ok "the records: each control's corpus equal at every level (its rejected files agreeing)" || no "the records: not whole for:$bad"
echo "fail-open-repr-go-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
