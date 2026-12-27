#!/bin/bash
# options-silent-1224 (the coordinator's class, after -traditional-cpp; built as recommended, not ruled by the user): an option a driver
# takes and does not read is refused by its name, never dropped; one it reads changes the answer as the reference compiler's does.
#  - bin/repr-cpp pp and read: each spelling of arbace.repr.cpp.host/unread-options by the standard, a missing argument, an unknown
#    -std=, no file; the ones taken print what they mean; the generator's (gen-file) by read-options at :run
#  - C's allow-list for C++: -fnon-call-exceptions and -fnothrow-opt
#  - bin/repr-rust read, bin/repr-ocaml read, bin/repr-mlir read|print, bin/rsi run --front mir
#  - Haskell: header.ae's asserts-checked?, typecheck.ae's unmodelled-flag and checked-assert, libcheck.ae's unit-flags
#  - the control: with no rows of unread-options the same options are taken in silence again
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "options-silent-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/options-silent-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"
# refused WORDS CMD...: CMD fails and its output holds WORDS
refused() { local w=$1 st; shift; "$@" > "$t/out" 2>&1; st=$?; if [ "$st" != 0 ] && grep -qF -- "$w" "$t/out"; then ok "refused: $w"; else no "refused: $w (status $st)"; tail -3 "$t/out"; fi; }
# gives RE CMD...: CMD passes and a line of its output matches RE
gives() { local r=$1 st; shift; "$@" > "$t/out" 2>&1; st=$?; if [ "$st" = 0 ] && grep -qE -- "$r" "$t/out"; then ok "taken: $r"; else no "taken: $r (status $st)"; tail -3 "$t/out"; fi; }

# ---- the commands
printf 'int main() { return 0; }\n' > "$t/a.cc"; printf 'fn main() { let gen = 1; }\n' > "$t/a.rs"; printf 'let x = 1\n' > "$t/a.ml"; printf 'module {}\n' > "$t/a.mlir"
printf 'A X __OPTIMIZE_SIZE__\n' > "$t/p.cc"
refused "-funsigned-char" "$here/bin/repr-cpp" pp -funsigned-char "$t/a.cc"
refused "option -std=nonsense: not modelled" "$here/bin/repr-cpp" pp -std=nonsense "$t/a.cc"
gives '1:5.preprocessing number.1' "$here/bin/repr-cpp" pp -D X=7 -Os "$t/p.cc"
refused "-fno-char8_t" "$here/bin/repr-cpp" read --reader native "$t/a.cc" --std c++20 -- -fno-char8_t
refused "option --cfg: not modelled" "$here/bin/repr-rust" read --cfg foo "$t/a.rs"
gives '1 converted, 0 misread, 0 failed' "$here/bin/repr-rust" read --edition=2021 -o "$t/rs" "$t/a.rs"   # gen a keyword from 2024
refused "option -keywords: not modelled" "$here/bin/repr-ocaml" read -keywords 5.2 "$t/a.ml"
refused "option --canonicalize: not modelled" "$here/bin/repr-mlir" read --canonicalize "$t/a.mlir"
refused "option --cse: not modelled" "$here/bin/repr-mlir" print --cse "$t/a.mlir"
refused "option -C: not modelled" "$here/bin/rsi" run --front mir -C overflow-checks=on "$t/a.rs"
refused "--edition 2018: not modelled" "$here/bin/rsi" run --front mir --edition 2018 "$t/a.rs"

# ---- the rules
cat > "$t/rules.ae" <<'A'
(require '[arbace.repr.cpp.host :as h] '[arbace.repr.c.host :as ch] '[arbace.repr.haskell.header :as hh] '[arbace.repr.haskell.typecheck :as tc]
         '[arbace.repr.haskell.libcheck :as lc])
(defn check [what ok] (println (str (if ok "ok   " "FAIL ") what)))
(defn names [route std & opts] (mapv first (:refused (h/read-options opts std route))))
(doseq [[route std opts want]
        [[:run "c++20" ["-funsigned-char"] ["-funsigned-char"]] [:run "c++20" ["-funsigned-char" "-fsigned-char"] []]
         [:run "c++17" ["-fno-char8_t"] []] [:run "c++20" ["-fno-char8_t"] ["-fno-char8_t"]]
         [:pp "c++17" ["-fchar8_t"] ["-fchar8_t"]] [:run "c++17" ["-fchar8_t"] []]
         [:run "c++14" ["-faligned-new"] ["-faligned-new=1"]] [:run "c++17" ["-faligned-new"] []] [:run "c++17" ["-faligned-new=32"] ["-faligned-new=32"]]
         [:run "c++14" ["-fno-aligned-new"] []] [:run "c++17" ["-fno-aligned-new"] ["-faligned-new=0"]]
         [:run "c++11" ["-fsized-deallocation"] ["-fsized-deallocation"]] [:run "c++11" ["-fno-sized-deallocation"] []]
         [:run "c++14" ["-fno-sized-deallocation"] ["-fno-sized-deallocation"]] [:pp "c++14" ["-fno-sized-deallocation"] []]
         [:run "c++17" ["-ftrapv"] []] [:pp "c++17" ["-ftrapv"] []] [:run "c++17" ["-fno-elide-constructors"] ["-fno-elide-constructors"]]
         [:run "c++17" ["-isystem" "d"] ["-isystem d"]] [:run "c++17" ["-D"] ["-D"]] [:run "c++17" ["-D" "X=1" "-Wall" "-O2"] []]]]
  (check (str "read-options " route " " std " " opts " refuses " want) (= want (apply names route std opts))))
;; ftrapv-1224: -ftrapv is taken and read: the generator has it from read-options' :opts (arbace.cpp.codegen/gen-file), unless -fwrapv follows it
(doseq [[opts want] [[["-ftrapv"] true] [["-fwrapv" "-ftrapv"] true] [["-ftrapv" "-fwrapv"] false] [[] false]]]
  (check (str "the generator is given -ftrapv by " opts ": " want) (= want (boolean (some #{"-ftrapv"} (:opts (h/read-options opts "c++17" :run)))))))
(check "-std= in the options is the standard" (= ["-fno-char8_t"] (names :run nil "-std=c++20" "-fno-char8_t")))
(doseq [o ["-fnon-call-exceptions" "-fnothrow-opt"]] (check (str "C++'s allow-list refuses " o) (ch/option-refusal o :cpp "c++17")))
(with-redefs [h/unread-options []]
  (check "control: without the rows -fno-elide-constructors and -isystem are taken in silence" (= [] (names :run "c++17" "-fno-elide-constructors" "-isystem" "d"))))
(doseq [[fs want] [[[] true] [["-O"] false] [["-O2"] false] [["-O" "-fno-ignore-asserts"] true] [["-fignore-asserts"] false]
                   [["-fignore-asserts" "-O0"] true] [["-fno-ignore-asserts" "-O"] false]]]
  (check (str "asserts-checked? " fs " " want) (= want (boolean (hh/asserts-checked? fs)))))
(doseq [f ["-F" "-pgmF" "-fplugin=P" "-prof" "-fhpc" "-forig-thunk-info" "-finfo-table-map" "-fcheck-prim-bounds"]] (check (str "Haskell refuses " f) (tc/unmodelled-flag f)))
(doseq [f ["-fno-warn-tabs" "-O" "-fdefer-type-errors"]] (check (str "Haskell takes " f) (nil? (tc/unmodelled-flag f))))
;; an occurrence of assert is assertError's under the name assert, but for asserts ignored; assertError's own and another assert stay
(let [a ["ext" "var" "GHC.Internal.Base" "assert"] e ["ext" "var" "GHC.Internal.IO.Exception" "assertError"] m ["ext" "var" "Main" "assert"] f #'tc/checked-assert]
  (check "assert is assertError, labelled assert" (= [e "assert"] (f a)))
  (check "assertError's own call keeps its name" (= [e nil] (f e)))
  (check "a program's own assert stays" (= [m nil] (f m)))
  (check "ignored: the library's assert" (= [a nil] (binding [tc/*asserts* false] (f a)))))
(doseq [[u want] [["ghc-internal" true] ["base" true] ["base-4.22.0.0-1a2b" true] ["text-2.1.3-1a2b" false] ["base-compat" false] ["Cabal" false]]]
  (check (str "the own library " u (if want " checks" " ignores") " its asserts") (= want (boolean (hh/asserts-checked? (lc/unit-flags u))))))
(println "END")
A
arbace_tool "$t/rules.ae" > "$t/rules.out" 2>&1
grep -E '^(ok  |FAIL) ' "$t/rules.out"
n=$((n + $(grep -cE '^(ok  |FAIL) ' "$t/rules.out")))
grep -q '^FAIL' "$t/rules.out" && fail=1
grep -qx END "$t/rules.out" || { no "the rules' script ended early"; tail -5 "$t/rules.out"; }
echo "options-silent-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
