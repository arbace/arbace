#!/bin/bash
# cpp-dg cannot pass on nothing (fail-open-3-1222, the sweep's item 2; main's rule: every step of the final proof must be able to
# fail). arbace.repr.cpp.dg's lists dropped an --only name g++.dg does not hold, and a part (or dg-error-own's run) that judged no
# file passed; bin/lib/repr-cpp/dg dropped the modules lists' and the read's statuses. only-select on planted names; judge and own
# on a planted empty part (stage 0); the script's wiring.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-cpp-dg-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-cpp-dg-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"
(cd "$here" && arbace_tool -s arbace.c.dg -e "(do (require 'arbace.repr.cpp.dg)
  (let [sel (resolve 'arbace.repr.cpp.dg/only-select) names [\"a.C\" \"b.C\" \"c.C\"] mine [\"a.C\" \"b.C\"]]
    (println \"SEL1\" (pr-str (sel names mine \"a.C\\n# x\\ngxx-dg/b.C\\n\")))
    (println \"SEL2\" (pr-str (sel names mine \"c.C\\n\")))
    (println \"SEL3\" (try (pr-str (sel names mine \"a.C\\nzz.C\\n\")) (catch Throwable e (str \"refused \" (.getMessage e)))))))") > "$t/o" 2>&1
grep -qx 'SEL1 \["a.C" "b.C"\]' "$t/o" && ok "only-select: the part's listed files, by NAME or gxx-dg/NAME" || no "only-select: $(grep SEL1 "$t/o"; grep -i error "$t/o" | head -3)"
grep -qx 'SEL2 \[\]' "$t/o" && ok "only-select: another part's name selects none of this part (its judge fails the empty part)" || no "only-select: $(grep SEL2 "$t/o")"
grep -q '^SEL3 refused --only: 1 names not of gxx-dg: zz.C' "$t/o" && ok "only-select: a name g++.dg does not hold is refused" || no "only-select: $(grep SEL3 "$t/o")"
W=$t/w; mkdir -p "$W/dg-error"; echo '{}' > "$W/dg-error/dg.edn"; echo '{}' > "$W/dg-error/read.edn"
(cd "$here" && arbace_tool -s arbace.c.dg -m arbace.repr.cpp.dg judge "$W" dg-error) > "$t/j" 2>&1; st=$?
[ $st = 1 ] && grep -q '^FAIL dg-error no file judged' "$t/j" && ok "judge: a part that judged no file fails" || no "judge: status $st: $(tail -3 "$t/j")"
(cd "$here" && arbace_tool -s arbace.c.dg -m arbace.repr.cpp.dg own "$W") > "$t/ow" 2>&1; st=$?
[ $st = 1 ] && grep -q '^FAIL dg-error no file judged' "$t/ow" && ok "own (dg-error-own): a run that judged no file fails" || no "own: status $st: $(tail -3 "$t/ow")"
f=$here/bin/lib/repr-cpp/dg
grep -q 'echo "repr-cpp dg: the modules lists failed" >&2; exit 1' "$f" && grep -q 'echo "repr-cpp dg: the read of $part failed" >&2; status=1' "$f" \
  && ok "bin/lib/repr-cpp/dg keeps the modules lists' and the read's statuses" || no "bin/lib/repr-cpp/dg: a status dropped"
echo "fail-open-cpp-dg-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
