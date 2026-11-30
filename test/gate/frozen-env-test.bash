#!/bin/bash
# GTS112 (b): every step that uses the frozen JVM (the :frozen host, or a :cmd whose bin/ script sources
# bin/lib/frozen.bash: bin/oracle's record, harvest and check --jvm or of jvm, not its check on stage 0 since 2026-11-30) declares the variables that choose
# its jar and class path in :env, so that a pass records them (audit 041). Needs an Arbace executable:
# ARBACE_HOST_EXE=EXE test/gate/frozen-env-test.bash
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
exe=${ARBACE_HOST_EXE:-$src/target/seed/amd64/arbace}
[ -x "$exe" ] || { echo "frozen-env-test: no executable $exe" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$TMPDIR/frozen-env-test.ae
cat > "$t" <<'F'
(let [steps (read-string (slurp (first *command-line-args*)))
      need #{"ARBACE_FROZEN_JAVA_HOME" "FROZEN_CP" "FROZEN_TAG" "ARBACE_ORACLE_JAR" "ARBACE_ORACLE_TAG"}
      steps (filter map? (if (map? steps) (:steps steps) steps))
      ;; bin/oracle and bin/j2g-edge themselves, not bin/oracle-records (which sources no frozen.bash): \b matched before its -;
      ;; bin/oracle's check runs on stage 0 since 2026-11-30: its frozen paths are record, harvest, check --jvm and check jvm
      sources? (fn [s] (let [c (str (:cmd s))]
                         (or (re-find #"bin/oracle(?![\w-])\s+(record|harvest)" c)
                             (re-find #"bin/oracle(?![\w-])\s+check[^;&|]*(--jvm|\s\"?jvm\b)" c)
                             (re-find #"bin/j2g-edge(?![\w-])" c))))
      ;; the classifier itself: bin/oracle's check on stage 0 is no frozen path, its --jvm and record are
      _ (when-not (and (not (sources? {:cmd "bin/oracle check \"$GATE_EXE -\" --expected x"}))
                       (sources? {:cmd "bin/oracle check \"$GATE_EXE -\" --jvm"}) (sources? {:cmd "bin/oracle check jvm"})
                       (sources? {:cmd "bin/oracle record forms"}) (not (sources? {:cmd "bin/oracle-records verify"})))
          (println "FAIL: the classifier of bin/oracle's frozen paths") (System/exit 1))
      frozen (filter #(or (some #{:frozen} (:hosts %)) (sources? %)) steps)
      bad (remove #(every? (set (:env %)) need) frozen)]
  (println (count frozen) "steps use the frozen JVM:" (apply str (interpose " " (map :name frozen))))
  (doseq [s bad] (println "FAIL:" (:name s) "lacks" (remove (set (:env s)) need)))
  (System/exit (if (or (empty? frozen) (seq bad)) 1 0)))
F
"$exe" "$t" "$src/test/gate/steps.edn"; st=$?
[ $st = 0 ] && echo "frozen-env-test: passed" || echo "frozen-env-test: failed"
exit $st
