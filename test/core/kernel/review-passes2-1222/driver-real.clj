(require '[arbace.kernel :as k] '[arbace.kernel.passes :as p] '[arbace.kernel.c :as kc] '[arbace.c.run :as run] '[arbace.repr.c.host :as host])
(let [root (System/getenv "root")
      src (str root "/.tmp/rv-passes2/src")
      out (str root "/.tmp/rv-passes2/out")
      h (host/load-host (str root "/test/c/host"))]
  (doseq [nm ["rv-sret" "rv-escape" "rv-setjmp" "rv-flags" "rv-memparam"]]
    (try
      (let [u (run/read-unit h [] src (str src "/" nm ".c"))]
        (if (not= :ok (:status u))
          (println "FAIL read" nm (:status u) (:message u))
          (let [r (binding [run/*musl* nil] (run/nodes [u]))]
            (if (not= :ok (:status r))
              (println "FAIL nodes" nm (pr-str (dissoc r :text)))
              (let [_ (spit (str out "/" nm ".nodes") (:text r))
                    unit (kc/raise (kc/read-program (:text r)) (str nm ".nodes") {:crop :c :nodes nm})
                    _ (spit (str out "/" nm ".core") (k/print-unit unit))
                    u2 (k/read-unit (slurp (str out "/" nm ".core")))
                    [v st] (binding [p/*defs* (p/read-defs root)] (p/run-passes u2 p/pipeline))]
                (spit (str out "/" nm ".real.core") (k/print-unit v))
                (println "ok real" nm (p/summary st)))))))
      (catch Throwable e (println "FAIL" nm (.getMessage e))))
    (flush)))
