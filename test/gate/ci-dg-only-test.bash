#!/bin/bash
# gate-tests: light
# bin/ci dg --only LIST and its negative controls (small-tools-1230): a control of test/c/controls.edn whose files LIST does not name was
# "not judged", a failure, so that no run of a list that left them out could pass. It is left now, by name; a control whose files the list
# names and the run lacks still fails, and so does any such in a run of whole groups or of --essential, whose list must hold them.
# arbace.c.dg's own functions, on planted rows (stage 0, seconds). Usage: test/gate/ci-dg-only-test.bash
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "ci-dg-only-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/ci-dg-only-test.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
fail=0
ok() { echo "ok   $*"; }
no() { fail=1; echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"
mkdir -p "$t/none/g" "$t/marked/g"
printf '# a note\ng/a.c\n' > "$t/list-a"; printf 'g/a.c\ng/b.c\n' > "$t/list-ab"; echo "$t/list-a" > "$t/marked/g/subset"
cat > "$t/run.ae" <<'A'
(require 'arbace.c.dg)
;; the group g's directives and reads: a.c's error on line 1, and c.c's on line 2; b.c is not there
(let [[work cid] arbace.core/*command-line-args*
      dgs {"g" {"a.c" {:expect {:error {1 1}}} "c.c" {:expect {:error {2 1}}}}} rds {"g" {"a.c" {:error [{:line 1 :msg "x"}]}}}
      outside? ((resolve 'arbace.c.dg/outside-list) work ["g"])]
  (println "OUT" (outside? "g/a.c") (outside? "g/b.c"))
  (println "CTL" ((resolve 'arbace.c.dg/control-result) nil dgs rds outside? {:subject "g/a.c" :reference "g/b.c"})))
A
run() {  # WANT-OUTSIDE WANT-CONTROL NAME WORK [ENV...]
  local a=$1 b=$2 n=$3 w=$4; shift 4
  (cd "$here" && export "X=1" "$@" && arbace_tool -s arbace.c.dg "$t/run.ae" "$w" x) > "$t/o" 2>&1
  grep -qx "OUT false $a" "$t/o" && grep -qx "CTL $b" "$t/o" && ok "$n: $b" || no "$n: $(grep '^OUT\|^CTL' "$t/o" | tr '\n' ' ') $(grep -i -m2 'error\|exception' "$t/o")"
}
run false :not-judged "whole groups, a control's file missing" "$t/none"
run true :left "--only's list without the control's file" "$t/none" "CI_DG_ONLY=$t/list-a"
run false :not-judged "--only's list with it, the run without" "$t/none" "CI_DG_ONLY=$t/list-ab"
run true :left "a later --judge of such a run (its marker)" "$t/marked"
run false :not-judged "--essential's list without the control's file" "$t/none" "CI_DG_ONLY=$t/list-a" CI_DG_ESSENTIAL=1
[ $fail = 0 ] && echo "ci-dg-only-test: ok" || echo "ci-dg-only-test: FAILED"
exit $fail
