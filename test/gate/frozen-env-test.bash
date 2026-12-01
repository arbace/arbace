#!/bin/bash
# GTS112 (b): every step that uses the frozen JVM (the :frozen host, or a :cmd whose bin/ script sources
# bin/lib/frozen.bash at its top level: bin/oracle's record, harvest and check --jvm or of jvm, not its check on stage 0 since
# 2026-11-30; bin/j2g-edge --jvm and trace, not its verify and update since its own record, 2026-11-30; bin/javac-vendor's edge
# --jvm and edge-verify --jvm, not its verify, convert, edge and edge-verify since javac's edge's own record, 2026-11-30; bin/repr-java check
# --suite, not its plain check since the suite's record, 2026-12-01) declares the variables that choose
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
      ;; bin/oracle's check runs on stage 0 since 2026-11-30: its frozen paths are record, harvest, check --jvm and check jvm;
      ;; bin/j2g-edge's frozen paths (--jvm, trace) since its own record (2026-11-30): its verify and update read no frozen.bash
      sources? (fn [s] (let [c (str (:cmd s))]
                         (or (re-find #"bin/oracle(?![\w-])\s+(record|harvest)" c)
                             (re-find #"bin/oracle(?![\w-])\s+check[^;&|]*(--jvm|\s\"?jvm\b)" c)
                             (re-find #"bin/j2g-edge(?![\w-])[^;&|]*(--jvm|trace)" c)
                             (re-find #"bin/javac-vendor(?![\w-])\s+edge(-verify)?\s[^;&|]*--jvm" c)
                             ;; bin/repr-java check sources frozen.bash for --suite alone (step 4, the oracle tier's since 2026-12-01)
                             (re-find #"bin/repr-java(?![\w-])\s+check\s[^;&|]*--suite" c))))
      ;; the classifier itself: bin/oracle's check on stage 0 is no frozen path, its --jvm and record are; bin/j2g-edge's verify
      ;; is none, its --jvm and trace are; bin/javac-vendor's verify and edge-verify are none, their edge --jvm and edge-verify --jvm are;
      ;; bin/repr-java's check is none, its check --suite is
      _ (when-not (and (not (sources? {:cmd "bin/oracle check \"$GATE_EXE -\" --expected x"}))
                       (sources? {:cmd "bin/oracle check \"$GATE_EXE -\" --jvm"}) (sources? {:cmd "bin/oracle check jvm"})
                       (sources? {:cmd "bin/oracle record forms"}) (not (sources? {:cmd "bin/oracle-records verify"}))
                       (not (sources? {:cmd "bin/j2g-edge verify"})) (sources? {:cmd "bin/j2g-edge verify --jvm"})
                       (sources? {:cmd "bin/j2g-edge trace X"})
                       (not (sources? {:cmd "env REPR_JAVA_EXE=\"$GATE_JAVAC\" bin/javac-vendor verify"}))
                       (not (sources? {:cmd "bin/javac-vendor edge-verify"}))
                       (sources? {:cmd "bin/javac-vendor edge-verify --jvm"}) (sources? {:cmd "bin/javac-vendor edge --jvm"})
                       (not (sources? {:cmd "env REPR_JAVA_EXE=\"$GATE_JAVAC\" bin/repr-java check"}))
                       (not (sources? {:cmd "bin/repr-java check --jdk"}))
                       (sources? {:cmd "env REPR_JAVA_EXE=\"$GATE_JAVAC\" REPR_JAVA_TEST_JOBS=\"$GATE_JOBS\" bin/repr-java check --suite"}))
          (println "FAIL: the classifier of the frozen paths (bin/oracle's, bin/j2g-edge's, bin/javac-vendor's, bin/repr-java's)") (System/exit 1))
      frozen (filter #(or (some #{:frozen} (:hosts %)) (sources? %)) steps)
      bad (remove #(every? (set (:env %)) need) frozen)]
  (println (count frozen) "steps use the frozen JVM:" (apply str (interpose " " (map :name frozen))))
  (doseq [s bad] (println "FAIL:" (:name s) "lacks" (remove (set (:env s)) need)))
  (System/exit (if (or (empty? frozen) (seq bad)) 1 0)))
F
"$exe" "$t" "$src/test/gate/steps.edn"; st=$?
[ $st = 0 ] && echo "frozen-env-test: passed" || echo "frozen-env-test: failed"
exit $st
