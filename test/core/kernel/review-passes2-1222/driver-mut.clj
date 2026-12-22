(load-file (str (System/getenv "root") "/.tmp/rv-passes2/mut/passes.ae"))
(dosync (commute @#'arbace.core/*loaded-libs* conj 'arbace.kernel.passes))
(require '[arbace.kernel :as k] '[arbace.kernel.passes :as p])
(let [root (System/getenv "root")
      out (str root "/.tmp/rv-passes2/out")
      kd (str root "/test/core/kernel")
      jobs [[out "rv-sret" "fix-sret"] [out "rv-escape" "promote-escape"] [out "rv-setjmp" "promote-setjmp"]
            [out "rv-flags" "cse-fenv"] [out "rv-flags" "cse-call"] [out "rv-memparam" "promote-memparam"]
            [kd "pass2-sample" "fix-sret"] [kd "pass-sample" "fix-sret"] [kd "native-sample" "fix-sret"]
            [out "rv-sret" nil] [out "rv-memparam" "fix-sret"]]]
  (doseq [[dir nm m] jobs]
    (try
      (let [u (k/read-unit (slurp (str dir "/" nm ".core")))
            [v st] (binding [p/*defs* (p/read-defs root) p/*mutant* m] (p/run-passes u p/pipeline))]
        (spit (str out "/" nm "." (or m "copy") ".core") (k/print-unit v))
        (println "ok" nm (or m "copy") (p/summary st)))
      (catch Throwable e (println "FAIL" nm m (.getMessage e))))
    (flush)))
