#!/bin/bash
# The core steps' inputs against their drivers (core-steps-1222, the review's F1-F4; doc/core/SPEC.md §37.4): for each step of
# test/gate/steps.edn named core-*, every literal path under test/ or tools/ of each driver it declares (its inputs' files under
# bin/lib/core/; lines that are not comments) lies under its declared inputs, the groups expanded with their exclusions. A
# literal followed by a variable, a brace or a star ("$d/$n.out" after d=$root/test/core/kernel, test/core/kernel/$n.sps) is the
# directory it names, which a file of it does not cover: the review's missed fixtures. Paths read by none of the step's verbs
# are listed in test/gate/core-inputs-exceptions.edn, each with its reason. Not checked: bin/core-kernel itself (its functions
# name every verb's files) and what a namespace or c_list computes (bin/gate --audit's, main's ruling).
# Then the negative control: a made-up step declaring managed-compile with one fixture by name, not test/core/kernel/, must be
# flagged; with the directory it must not. Last, the compilers' list :managedc against their closure
# (section 3), and its control. Seconds, no build, no gate run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
exe=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$exe" ] || { echo "core-inputs-test: no executable $exe" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
w=$(mktemp -d "$TMPDIR/core-inputs-test.XXXXXX"); trap 'rm -rf "$w"' EXIT
fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=1; }
cat > "$w/check.ae" <<'F'
(let [[steps-file root exc-file only] *command-line-args*
      t (read-string (slurp steps-file))
      groups (:groups t)
      exc (if (and exc-file (.isFile (java.io.File. ^String exc-file))) (read-string (slurp exc-file)) {})
      exists? (fn [p] (.exists (java.io.File. (str root "/" p))))
      dir? (fn [p] (.isDirectory (java.io.File. (str root "/" p))))
      glob-re (fn [^String g] (re-pattern (str "^" (-> g (.replace "." "\\.") (.replace "*" "[^/]*")) "$")))
      ;; a rule R holds the path P (P ends with / when it is a directory)
      holds (fn [^String r ^String p]
              (cond (.contains r "*") (boolean (re-find (glob-re r) p))
                    (.endsWith r "/") (.startsWith p r)
                    :else (= r p)))
      covers (fn covers [rules ^String p]
               (let [inc (remove #(and (string? %) (.startsWith ^String % "!")) rules)
                     exs (keep #(when (and (string? %) (.startsWith ^String % "!")) (subs % 1)) rules)]
                 (and (some (fn [r] (if (keyword? r) (covers (get groups r []) p) (holds r p))) inc)
                      (not (some #(holds % p) exs)))))
      ;; a path at the checkout's root: after $root/ or $main/, or standing alone (not inside another path: .tmp/oi/test/...)
      lit-re #"(?:\$\{?root\}?/|\$\{?main\}?/|(?<![A-Za-z0-9_./$-]))((?:test|tools)/[A-Za-z0-9_./*-]*)(.?)"
      ;; a glob's files as the checkout has them (its last part's star)
      glob-files (fn [^String g]
                   (let [i (.lastIndexOf g "/") d (subs g 0 (inc i)) re (glob-re (subs g (inc i)))
                         fs (.listFiles (java.io.File. (str root "/" d)))]
                     (sort (for [^java.io.File f (or fs []) :when (and (.isFile f) (re-find re (.getName f)))] (str d (.getName f))))))
      literals (fn [file]
                 (set (for [l0 (.split ^String (slurp file) "\n")
                            :when (not (re-find #"^\s*#" l0))
                            ;; a comment after the code (" # ..."), and a brace's alternatives written out: test/core/{a,b}.edn
                            :let [l1 (.replaceAll ^String l0 "\\s#\\s.*$" "")
                                  bre #"((?:test|tools)/[A-Za-z0-9_./-]*)\{([A-Za-z0-9_.,-]+)\}([A-Za-z0-9_.-]*)"
                                  l (apply str (.replaceAll (re-matcher bre l1) "")
                                           (for [[_ a alts z] (re-seq bre l1) alt (.split ^String alts ",")] (str " " a alt z " ")))]
                            [_ ^String m nxt] (re-seq lit-re l)
                            :let [m (if (.endsWith m ".") (subs m 0 (dec (count m))) m)
                                  var? (contains? #{"$" "{"} nxt)
                                  p (cond (.contains m "*") (if (.contains (subs m (inc (.lastIndexOf m "/"))) "*") m
                                                              (subs m 0 (inc (.indexOf m "*"))))
                                          (.endsWith m "/") m
                                          var? (subs m 0 (inc (.lastIndexOf m "/")))
                                          (dir? m) (str m "/")
                                          :else m)]
                            :when (and (> (count p) 5) (or (.endsWith ^String p "/") (.contains ^String p "*") (exists? p)))]
                        p)))
      ;; a literal held: a glob by each of its files, else itself
      held? (fn [ins ^String p] (if (.contains p "*") (every? #(covers ins %) (glob-files p)) (covers ins p)))
      excused? (fn [m ^String p] (some (fn [[e _]] (or (= e p) (holds e p))) m))
      steps (filter #(and (.startsWith (str (:name %)) "core-") (or (nil? only) (= only (str (:name %))))) (:steps t))]
  (doseq [s steps
          :let [n (str (:name s)) ins (:inputs s)
                drivers (filter #(and (string? %) (.startsWith ^String % "bin/lib/core/") (not (.endsWith ^String % "/"))) ins)]
          d drivers
          p (sort (literals (str root "/" d)))
          :when (not (held? ins p))
          :when (not (excused? (get exc (symbol n) {}) p))
          :when (not (excused? (get exc :all {}) p))]
    (println (str n "\t" d "\t" p))))
F
check() { "$exe" "$w/check.ae" "$@"; }

# 1. the checkout's table
check "$here/test/gate/steps.edn" "$here" "$here/test/gate/core-inputs-exceptions.edn" > "$w/out" 2> "$w/err"; st=$?
if [ $st = 0 ] && [ ! -s "$w/out" ]; then ok "every core step's drivers' literal test/ and tools/ paths lie under its inputs (or are excepted with a reason)"
else bad "core steps whose driver reads a path they do not declare (status $st; STEP DRIVER PATH):"; sed 's/^/     /' "$w/out" "$w/err" | head -200; fi
n=$(grep -c '{:name core-' "$here/test/gate/steps.edn"); [ "${n:-0}" -gt 0 ] || bad "test/gate/steps.edn has no step core-*: nothing is looked at"
# every exception names a step of the table, or :all, and gives its reason
"$exe" -e "(let [t (read-string (slurp \"$here/test/gate/steps.edn\")) ns (set (map :name (:steps t))) e (read-string (slurp \"$here/test/gate/core-inputs-exceptions.edn\"))]
  (doseq [[k m] e [p why] m :when (or (not (or (= k :all) (ns k))) (not (string? why)) (< (count why) 10))] (println k p)))" > "$w/exc" 2>&1
[ ! -s "$w/exc" ] && ok "every exception names a step (or :all) and its reason" || bad "exceptions without a step or a reason: $(head -3 "$w/exc")"

# 2. the negative control: the review's F1 planted, a fixture by name where the driver takes the directory
cat > "$w/bad.edn" <<'E'
{:groups {:g ["test/core/*.edn"]}
 :steps [{:name core-planted :inputs [:g "bin/lib/core/managed-compile" "test/core/kernel/managed-compile.sps" "tools/managedrun/"]}]}
E
check "$w/bad.edn" "$here" /dev/null > "$w/bad.out" 2>&1
grep -q $'^core-planted\tbin/lib/core/managed-compile\ttest/core/kernel/$' "$w/bad.out" \
  && ok "control: a fixture by name, not test/core/kernel/, is flagged" || bad "control not flagged: $(head -3 "$w/bad.out")"
sed 's|"test/core/kernel/managed-compile.sps"|"test/core/kernel/"|' "$w/bad.edn" > "$w/good.edn"
check "$w/good.edn" "$here" /dev/null > "$w/good.out" 2>&1
[ ! -s "$w/good.out" ] && ok "control: the directory declared, nothing flagged" || bad "control with the directory flagged: $(head -3 "$w/good.out")"
# an exclusion holds: the review's F3, :c's "!test/c/ref-gcc15.edn" does not cover what it excludes
mkdir -p "$w/root/test/c" "$w/root/bin/lib/core"; : > "$w/root/test/c/ref-gcc15.edn"
printf '%s\n' '# a driver' 'grep no-build "$root/test/c/ref-gcc15.edn"' > "$w/root/bin/lib/core/fake"
printf '%s\n' '{:groups {:c ["test/c/" "!test/c/ref-gcc15.edn"]} :steps [{:name core-x :inputs [:c "bin/lib/core/fake"]}]}' > "$w/ex.edn"
check "$w/ex.edn" "$w/root" /dev/null > "$w/ex.out" 2>&1
grep -q $'^core-x\tbin/lib/core/fake\ttest/c/ref-gcc15.edn$' "$w/ex.out" && ok "control: a group's exclusion is not coverage" \
  || bad "control: the excluded file was taken as covered ($(head -2 "$w/ex.out"))"

# a brace's alternatives are each a path: test/core/{flat,cstruct}.edn with only flat.edn declared flags cstruct.edn
: > "$w/root/test/flat.edn"; : > "$w/root/test/cstruct.edn"; : > "$w/root/test/never.edn"
printf '%s\n' 'cat "$root"/test/{flat,cstruct}.edn # test/never.edn' > "$w/root/bin/lib/core/brace"
printf '%s\n' '{:steps [{:name core-y :inputs ["bin/lib/core/brace" "test/flat.edn"]}]}' > "$w/br.edn"
check "$w/br.edn" "$w/root" /dev/null > "$w/br.out" 2>&1
[ "$(cat "$w/br.out")" = $'core-y\tbin/lib/core/brace\ttest/cstruct.edn' ] && ok "control: a brace's alternatives each checked, a comment after the code not" \
  || bad "control: braces or comments misread ($(head -3 "$w/br.out"))"


# 3. the compilers' one list (test/gate/steps.edn's :managedc: bin/lib/core/bound-build's compiled key and core-bound-compiled's
# inputs; mc-bound-hs-1223, moved here from bound-sample compiled at main's ask so every landing runs it): it covers what
# arbace.kernel.managedc's six targets load (Wasm's the sixth, wasm-gc-1223), their namespaces' closure as the executable loads
# it (bin/lib/core/ns-closure); the control: the list without one file of that closure (arbace/kernel/haskell.ae, Haskell's
# target's) fails by that name
root=$here; . "$here/bin/lib/core/ns-closure"
sed -n 's/^  :managedc \[\(.*\)\]$/\1/p' "$here/test/gate/steps.edn" | grep -o '"[^"]*"' | tr -d '"' > "$w/mlist"
# LIST FILES: the files of FILES no path of LIST covers (a path, or a directory ending in /)
uncovered() { awk 'NR == FNR { r[$0] = 1; next } { c = 0; for (x in r) if ($0 == x || (x ~ /\/$/ && index($0, x) == 1)) c = 1; if (!c) print }' "$1" "$2"; }
if [ ! -s "$w/mlist" ]; then bad "no list :managedc in test/gate/steps.edn"
elif ! ns_closure_files "$exe" "$here" arbace.kernel.managedc.scheme arbace.kernel.managedc.ocaml arbace.kernel.managedc.python \
       arbace.kernel.managedc.js arbace.kernel.managedc.haskell arbace.kernel.managedc.wasm > "$w/mclosure"; then bad "the compilers' closure not read"
else
  miss=$(uncovered "$w/mlist" "$w/mclosure" | tr '\n' ' ')
  [ -z "$miss" ] && ok "the compilers' list (:managedc, $(wc -l < "$w/mlist") paths) covers their six targets' closure ($(wc -l < "$w/mclosure") files)" \
    || bad "the compilers' list (:managedc) misses what their targets load: $miss"
  grep -vx 'arbace/kernel/haskell.ae' "$w/mlist" > "$w/mlist-less"
  [ "$(grep -cx 'arbace/kernel/haskell.ae' "$w/mclosure")" = 1 ] && [ "$(uncovered "$w/mlist-less" "$w/mclosure" | tr '\n' ' ')" = "$miss"'arbace/kernel/haskell.ae ' ] \
    && ok "control: the list without arbace/kernel/haskell.ae (Haskell's target loads it) fails by that name" \
    || bad "control: a list without arbace/kernel/haskell.ae was not found by name ($(uncovered "$w/mlist-less" "$w/mclosure" | tr '\n' ' '))"
fi

[ $fail = 0 ] && echo "core-inputs-test: ok" || echo "core-inputs-test: FAILED"
exit $fail
