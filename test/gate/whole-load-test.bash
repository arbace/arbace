#!/bin/bash
# gate-tests: light
# bin/lib/whole-load.ae (arbace_tool's first form, tokcast-1230): an embedded namespace equal to the checkout's over one that is changed
# there runs from the checkout. On a scratch tree put before the checkout, the executable's own copies of arbace/repr/{c,cpp}, whatever
# this checkout's are, and in it lex.ae with F-UDL's value changed:
#   the constant   arbace.repr.cpp.host/feature-mask, equal and compiled, gives a mask with the new F-UDL
#   the type       arbace.repr.c.pedantic/notes, equal and compiled, reads the changed lexer's tokens (Tok defined anew)
#   the control    with ARBACE_MIXED_LOAD=1 (the prelude left out) the constant is the old one and the cast fails: the same two rows
#   unchanged      on the executable's own copies both answer, and no namespace of repr/ is evaluated from source
#   the audit      test/stage0/mixed.ae, over the same two trees, names the constant and the type taken from the older lexer, and nothing
#                  in the unchanged one
# The changed tree comes first by ARBACE_PATH on the executable itself, since arbace_tool puts the checkout first.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/host.bash"
exe=$(arbace_host_exe)
t=$(mktemp -d "$TMPDIR/whole-load.XXXXXX"); trap 'rm -rf "$t"' EXIT
bad=0; ok() { echo "ok: $1"; }; no() { echo "FAIL: $1"; bad=1; }
cat > "$t/own.ae" <<'P'
(doseq [d ["c" "cpp"] ^java.io.File f (.listFiles (java.io.File. (str (first *command-line-args*) "/arbace/repr/" d)))
        :let [rel (str "arbace/repr/" d "/" (.getName f)) r (arbace.java.io/resource rel)] :when (and r (= "jar" (.getProtocol r)))
        t (rest *command-line-args*)]
  (.mkdirs (.getParentFile (java.io.File. (str t "/" rel))))
  (spit (str t "/" rel) (slurp r)))
P
env -u ARBACE_PATH "$exe" "$t/own.ae" "$root" "$t/same" "$t/tree"
sed -i 's/(def ^:const F-UDL 16)/(def ^:const F-UDL 1073741824)/' "$t/tree/arbace/repr/c/lex.ae"
! cmp -s "$t/same/arbace/repr/c/lex.ae" "$t/tree/arbace/repr/c/lex.ae" || no "the plant changed nothing (lex.ae's F-UDL is no longer 16?)"
cat > "$t/p.ae" <<'P'
(require '[arbace.repr.c.lex :as lex] '[arbace.repr.cpp.host :as host] '[arbace.repr.c.pedantic :as pedantic])
(println "const" (if (zero? (bit-and (host/feature-mask "c++20" false false) lex/F-UDL)) "old" "current"))
(println "type" (try (pr-str (vec (map first (pedantic/notes "a.c" (.getBytes "int a = 0o7;\nint b;\n") :c23 false false))))
                     (catch ClassCastException e "ClassCastException")))
(flush) (System/exit 0)
P
run() { # PATH [ENV...]: the program's two lines; the executable's errors in $t/err
  local p=$1; shift
  env -u ARBACE_NO_AOT -u ARBACE_PATH_FIRST -u ARBACE_MIXED_LOAD ARBACE_PATH="$p" ARBACE_LOAD_TIMES=1 "$@" "$exe" \
    -e "(load-file \"$root/bin/lib/whole-load.ae\")" "$t/p.ae" 2> "$t/err" || echo "status $?"
}
want=$'const current\ntype [1]'
o=$(run "$t/tree:$root"); [ "$o" = "$want" ] && grep -q '^load arbace/repr/c/pedantic.ae' "$t/err" && ok "over a changed lexer: the constant and the type are the checkout's" || no "over a changed lexer: $o $(tail -3 "$t/err")"
o=$(run "$t/tree:$root" ARBACE_MIXED_LOAD=1); [ "$o" = $'const old\ntype ClassCastException' ] && ok "control: without the prelude the old constant and the cast that fails" || no "control: $o"
grep -q '^load arbace/repr/c/pedantic.ae' "$t/err" && no "control: pedantic.ae evaluated" || true
o=$(run "$t/same:$root"); [ "$o" = "$want" ] && ! grep -q '^load arbace/repr/' "$t/err" && ok "nothing changed: both answer, all compiled" \
  || no "nothing changed: $o $(grep '^load' "$t/err" | head -3; tail -3 "$t/err")"
audit() { env -u ARBACE_NO_AOT -u ARBACE_PATH_FIRST ARBACE_PATH="$root/test" "$exe" -m stage0.mixed "$1" > "$t/audit" 2> "$t/err" || echo "status $?" >> "$t/audit"; }
audit "$t/tree"
grep -qx 'SILENT arbace.repr.cpp.host: const arbace.repr.c.lex/F-UDL, changed' "$t/audit" && grep -q '^TYPE   arbace.repr.c.pedantic: arbace.repr.c.lex.Tok, ' "$t/audit" \
  && ok "the audit names both" || no "the audit of the changed lexer: $(tail -3 "$t/audit" "$t/err")"
audit "$t/same"; grep -q '^stage0.mixed: 0 mixed, 0 silent, 0 types' "$t/audit" && ok "the audit of the unchanged copies names nothing" || no "the audit of the unchanged: $(tail -3 "$t/audit" "$t/err")"
grep -q 'arbace_tool' "$root/bin/lib/tools.bash" && grep -q 'load-file .*whole-load\.ae' "$root/bin/lib/tools.bash" && ok "arbace_tool runs it first" || no "arbace_tool does not run whole-load.ae"
exit $bad
