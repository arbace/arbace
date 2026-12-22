#!/bin/bash
# Review 181 L4 (GT8.4, GTS81 (a)): every rotated step's :always holds the subjects of its family's negative controls,
# so that the subset and every slice judge them (a control whose subject is not in a run is "left", not failed: a
# :subset or a slice without it would leave the control unexercised, quietly). Read from test/gate/steps.edn and the
# families' control files: C's :run controls (test/c/controls.edn) for c-check and c-aot, goi's interp and aot ones
# (test/goi/controls.txt) for goi-check-full and goi-aot, Java's by level (test/java/controls.edn's :levels) for its
# rotated level steps. A subject outside the step's record (another corpus's) is not required. Seconds.
# The other crops' rotated steps (2026-12-17, doc/AGENDA.md's "Left by JS11.4"), each family's subjects from its control file and
# its record's ids read as the planner reads them (the :rotate's :id-re, else [\"ID\" ...] lines; :id-as applied): wasm-roundtrip
# (test/wasm/controls.txt), x86i-check and a64i-check (LEVEL/SUBJECT of test/asm/controls-x86i.txt, controls-a64i.txt) and
# haskell-lib-stg (test/haskell/lib-stg-controls.txt), asm-amd64-encode (subject and reference), ocaml-roundtrip (its rotated
# parts' corpora, one control each, the opam part's in an opam-* corpus), oi-check, oi-aot and oi-suite-aot (the judged subjects), python-native (its rotated parts'
# crossed pairs), llvmi-check and mliri-aot (eval's controls of the kinds the AOT judge runs, a :swap-check's :other too, and m2g's),
# all held. Steps whose control is waived or a crossed pair of samples outside the record (C++'s, Scheme's) hold none.
# rt-controls-1222: a control that no part of any step can judge fails too (C's, test/c/controls.edn: data against data, the
# corpora of its subject and reference against the corpora of each run of the steps that judge its level; a :run control's
# reference is the recorded gcc run, its subject's corpus alone). A step's --only list is not read (c-tokens-ref's).
# Usage: test/gate/rotation-controls-test.bash [STEPS]
# needs: exe (the check on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
steps=${1:-$here/test/gate/steps.edn}
root=$here; . "$here/bin/lib/tools.bash"
cd "$here" || exit 2
arbace_tool -e "
(let [steps (:steps (read-string (slurp \"$steps\")))
      c-run (for [c (read-string (slurp \"test/c/controls.edn\")) :when (= :run (:level c))] (:subject c))
      goi (for [l (arbace.string/split-lines (slurp \"test/goi/controls.txt\"))
                :let [[lv _ s] (arbace.string/split (arbace.string/trim l) #\"\\s+\")]
                :when (and (not (arbace.string/starts-with? l \"#\")) s)] [lv s])
      java (read-string (slurp \"test/java/controls.edn\"))
      jlevel {\"java-interp\" :interp \"java-classes\" :classes \"java-diagnostics\" :diagnostics
              \"java-compiled-full\" :compiled \"java-print\" :print}
      need (fn [nm]
             (cond (#{\"c-check\" \"c-aot\"} nm) c-run
                   (= nm \"goi-check-full\") (for [[lv s] goi :when (= lv \"interp\")] s)
                   (= nm \"goi-aot\") (for [[lv s] goi :when (= lv \"aot\")] s)
                   (jlevel nm) (for [c java :when (some #{(jlevel nm)} (:levels c))] (:subject c))
                   :else nil))
      in-record? (fn [r s] (arbace.string/includes? (slurp (:universe r)) (str \"\\\"\" s \"\\\"\")))
      bad (for [s steps :let [r (:rotate s) nm (str (:name s))] :when r
                x (need nm) :when (and (in-record? r x) (not (some #{x} (map str (:always r)))))]
            (str nm \": the control subject \" x \" is not in :always\"))
      ;; the other crops (2026-12-17): a control file's lines as fields
      fields (fn [f] (for [l (arbace.string/split-lines (slurp f))
                           :let [t (arbace.string/trim l)]
                           :when (and (seq t) (not (arbace.string/starts-with? t \"#\")) (not (arbace.string/starts-with? t \";\")))]
                       (arbace.string/split t #\"\\s+\")))
      edn (fn [f] (read-string (slurp f)))
      base (fn [f] (last (arbace.string/split f #\"/\")))
      crop-need (fn [nm r]
                  (case nm
                    ;; the subject alone: bin/repr-wasm roundtrip reads a reference's bytes from its corpus's whole list, run or not
                    \"wasm-roundtrip\" (map second (fields \"test/wasm/controls.txt\"))
                    \"x86i-check\" (map #(str (nth % 1) \"/\" (nth % 2)) (fields \"test/asm/controls-x86i.txt\"))
                    \"a64i-check\" (map #(str (nth % 1) \"/\" (nth % 2)) (fields \"test/asm/controls-a64i.txt\"))
                    \"haskell-lib-stg\" (map first (fields \"test/haskell/lib-stg-controls.txt\"))
                    ;; the round trip's controls (rt_controls: subject and reference in the list, else left) of the rotated parts' corpora
                    ;; alone: samples' and stdlib's are ocaml-read's, never rotated (GDS28 (a)); the part opam runs the opam-* corpora, one control each (2026-12-17)
                    \"ocaml-roundtrip\" (let [ps (set (map #(str (:part %)) (:parts (first (filter #(= nm (str (:name %))) steps)))))]
                                          (for [x (fields \"test/ocaml/roundtrip-controls.txt\") :when (or (ps (first x)) (and (ps \"opam\") (arbace.string/starts-with? (first x) \"opam-\"))) y [(nth x 2) (nth x 3)]]
                                            (str (first x) \"/\" y)))
                    ;; oi's judge lines of the step's record (controls-ok: the subject in the run, else left), the subjects the record
                    ;; runs and judges (\"pass\" or \"fail\"): a classed one has no judgment of its own, left in any run
                    (\"oi-check\" \"oi-aot\" \"oi-suite-aot\")
                    (let [judged (set (for [l (arbace.string/split-lines (slurp (:universe r)))
                                            :let [m (re-find #\"^\\s*\\[\\\"([^\\\"]+)\\\" \\\"(?:pass|fail)\\\"\" l)] :when m] (second m)))]
                      (for [x (fields \"test/ocaml/controls.txt\") :when (and (= \"judge\" (first x)) (= (nth x 1) (base (:universe r))))
                            :let [y (nth x 3)] :when (judged y)] y))
                    ;; python-native: test/python/controls-read.edn's crossed pairs of the rotated parts' corpora (the lex and parse checks'
                    ;; --controls: subject and reference both in the run); the rotated parts are the corpora with a :subset-native (stdlib,
                    ;; lib-test, site-packages): samples' corpus is no part, lex-errors' and syntax-errors' parts run whole
                    \"python-native\" (let [ps (set (for [c (:corpora (edn \"test/python/corpora.edn\")) :when (:subset-native c)] (name (:id c))))]
                                        (for [c (edn \"test/python/controls-read.edn\") :when (ps (:corpus c)) y [(:subject c) (:reference c)]]
                                          (str (:corpus c) \"/\" y)))
                    ;; llvmi: arbace.llvm.check's judge, the subject's run against the reference's recorded one
                    \"llvmi-check\" (map :subject (edn \"test/llvm/controls.edn\"))
                    \"asm-amd64-encode\" (for [f [\"test/asm/controls-encode.txt\" \"test/asm/controls-print.txt\" \"test/asm/controls-cross.txt\"]
                                              x (fields f) y [(nth x 1) (nth x 2)]] (arbace.string/replace y #\"^mc-x86/\" \"\"))
                    ;; mliri's AOT judge (arbace/mlir/mliri.ae): eval's controls of the kinds it runs at AOT (a :swap-check's :other too) and
                    ;; m2g's, each left when its subject is not in the run; the record's ids are files (#N stripped)
                    \"mliri-aot\" (let [k #{:positive :swap-check :break :driver-flags :rv-mutate :no-rv :no-yaml :yaml-mutate :asm-mutate :no-asm}
                                      f (fn [x] (first (arbace.string/split x #\"#\")))]
                                  (concat (for [c (edn \"test/mlir/controls-eval.edn\") :when (k (:kind c))
                                                y (cons (:subject c) (when (= :swap-check (:kind c)) [(:other c)]))]
                                            (f y))
                                          (for [c (edn \"test/mlir/controls-eval-aot.edn\") :when (:subject c)] (f (:subject c)))))
                    nil))
      ;; the record's ids as the planner reads them: the :id-re's group 1 (else [\"ID\" ...]), :id-as its replacement
      ids (fn [r] (let [re (re-pattern (or (:id-re r) \"^\\\\s*\\\\[\\\"([^\\\"]+)\\\"\"))]
                    (set (for [l (arbace.string/split-lines (slurp (:universe r)))
                               :let [m (re-matcher re l)] :when (.find m)]
                           (if (:id-as r) (.replaceFirst (re-matcher re (.group m)) ^String (:id-as r)) (.group m 1))))))
      crop-rot (for [s steps p (cons s (:parts s)) :let [r (:rotate p) nm (str (:name s))] :when (and r (crop-need nm r))] [nm r])
      crop-bad (for [[nm r] crop-rot :let [u (ids r)]
                     x (distinct (crop-need nm r)) :when (and (u x) (not (some #{x} (map str (:always r)))))]
                 (str nm \": the control subject \" x \" is not in :always\"))
      crop-held (for [[nm r] crop-rot :let [u (ids r)] x (distinct (crop-need nm r)) :when (u x)] x)
      bad (concat bad crop-bad)
      ;; rt-controls-1222: the controls no part judges. A level's judge: the command's pattern, and what else it needs
      judges {:run [\"bin/ci check \"] :dg [\"bin/ci dg\"] :annot [\"bin/ci annotations \"] :tree [\"repr-c parse-check \"]
              :lex [\"repr-c check --tokens \"] :pp [\"repr-c check --tokens \"]
              :gcc-digest [\"repr-c check --tokens \" \"ARBACE_C_JUDGE=gcc\"] :ref-digest [\"repr-c check --tokens \" \"REPR_C_PP_JUDGE=own\"]
              :roundtrip [\"repr-c roundtrip \" \"ARBACE_C_JUDGE=gcc\"] :roundtrip-forms [\"repr-c roundtrip \"]
              :roundtrip-full [\"repr-c roundtrip \"] :roundtrip-own [\"repr-c roundtrip \"]}
      ;; a run: the corpora one command of a step holds, :all without --corpus
      runs (vec (for [s steps p (or (seq (:parts s)) [{}])
                      :let [cmd (str (or (:cmd p) (:cmd s)))
                            cs (second (re-find #\"--corpus +([^ &;]+)\" cmd))]
                      :when (not (arbace.string/includes? cmd \"--mutants-only\"))]
                  {:cmd (str cmd \" \") :corpora (cond (nil? cs) :all
                                                   (= cs \"{part}\") #{(str (:part p))}
                                                   :else (set (arbace.string/split cs #\",\")))}))
      corpus (fn [f] (first (arbace.string/split (str f) #\"/\")))
      judged? (fn [{:keys [level subject reference]}]
                (boolean (some (fn [{:keys [cmd corpora]}]
                                 (and (judges level) (every? #(arbace.string/includes? cmd %) (judges level))
                                      (or (= :all corpora)
                                          (and (corpora (corpus subject)) (or (= :run level) (corpora (corpus reference)))))))
                               runs)))
      ;; the controls no step judges, each with its reason; an entry that is judged or gone fails
      unjudged {\"_control/tokens-gcc/fannkuchredux-vs-fasta-8\"
                \"the gcc -E digest is judged only by check --tokens under ARBACE_C_JUDGE=gcc, which no step runs: by hand\"}
      cc (edn \"test/c/controls.edn\")
      planted {:id \"_planted/cross-corpus\" :level :roundtrip-own :subject \"gcc-va-opt/a.c\" :reference \"gcc-cpp-c23/b.c\"}
      lost (fn [cs] (for [c cs :when (and (not (judged? c)) (not (unjudged (:id c))))] (:id c)))
      c-bad (concat (for [i (lost cc)] (str \"the control \" i \" (test/c/controls.edn) is judged by no part of any step\"))
                    (for [i (keys unjudged) :when (not (some (fn [c] (and (= i (:id c)) (not (judged? c)))) cc))]
                      (str \"the unjudged entry \" i \" is judged or not a control: remove it\"))
                    (when-not (= [(:id planted)] (vec (lost [planted]))) [\"the planted cross-corpus control was not caught\"]))
      _ (println (str \"     C's controls: \" (count cc) \", \" (count (filter judged? cc)) \" judged by a part, \" (count unjudged) \" by none\"))
      bad (concat bad c-bad)
      rotated (+ (count (filter :rotate steps)) (count (filter :rotate (mapcat :parts steps))))]
  (println (str \"     the other crops: \" (count crop-rot) \" rotated steps (\" (arbace.string/join \" \" (map first crop-rot)) \"), \" (count crop-held) \" control subjects in their records\"))
  (doseq [b bad] (println \"FAIL\" b))
  (println (str (if (seq bad) \"FAIL\" \"ok  \") \" rotation-controls: \" rotated \" rotated steps, \" (count bad) \" failures (subjects missing from :always, controls no part judges)\"))
  (System/exit (if (seq bad) 1 0)))"
