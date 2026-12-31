#!/bin/bash
# gate-tests: light
# hsi's two pinned trees, each asked for where it is read (small-tools-1230): bin/hsi check unpacks GHC's testsuite alone, and
#  1. bin/hsi own-verdicts took the testsuite's being there for both: with it unpacked and nofib not, nofib was not fetched and its
#     programs came out as no own verdict
#  2. the plan of the corpus nofib (bin/lib/hsi/plan.bash) fetched nothing, and without the tree planned no program
# The scripts' own lines, run beside a stand-in of bin/hsi that says what it was asked. Usage: test/gate/hsi-trees-test.bash   (a second)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/hsi-trees.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }
r=$t/root; mkdir -p "$r/bin/lib/hsi" "$r/bin/lib/repr-haskell"; cp "$here/VERSION" "$r/"; cp "$here/bin/lib/root-guard.bash" "$r/bin/lib/"
cp "$here/bin/lib/hsi/plan.bash" "$r/bin/lib/hsi/"
printf '#!/bin/bash\necho "$*" >> "%s"\nexit "$(cat "%s")"\n' "$t/asked" "$t/status" > "$r/bin/hsi"; chmod +x "$r/bin/hsi"; echo 0 > "$t/status"

# ---- 1. own-verdicts, from its trees' names to its work directory
sed -n '/^tests=.*nofib=/,/^work=/p' "$here/bin/lib/hsi/own-verdicts" | sed '$d' > "$t/trees"
grep -q nofib "$t/trees" || { echo "FAIL own-verdicts' lines not found"; exit 1; }
asks() {  # WANT NAME: what it asks for, parts sorted
  local got
  : > "$t/asked"; root=$r bash -euo pipefail "$t/trees" > "$t/out" 2>&1
  got=$(sed 's/^pins --fetch//; s/^$/src testsuite nofib/' "$t/asked" | tr ' ' '\n' | grep . | grep -vx src | LC_ALL=C sort -u | tr '\n' ' ')
  [ "$got" = "$1" ] && ok "own-verdicts, $2: asks for: ${got:-nothing}" || no "own-verdicts, $2: asks for '$got', not '$1'"
}
ts=$r/.tmp/hsi/ghc-9.14.1/testsuite/tests nf=$r/.tmp/hsi/nofib/.git
asks "nofib testsuite " "neither tree"
mkdir -p "$ts"; asks "nofib " "the testsuite alone"
mkdir -p "$nf"; asks "" "both"
rm -r "${ts:?}"; asks "testsuite " "nofib alone"
rm -r "${nf:?}"

# ---- 2. the plan
plan() {
  (set +eu; root=$r; . "$r/bin/lib/hsi/plan.bash"; nofib_programs() { :; }; mkdir -p "$t/w"; : > "$t/plan"; hsi_plan_corpus nofib "$t/plan" "$t/w") > "$t/out" 2>&1
}
: > "$t/asked"; plan; st=$?; [ $st = 0 ] && grep -qx 'pins --fetch nofib' "$t/asked" && ok "the plan of nofib asks for its tree" || no "the plan of nofib: status $st, asked: $(cat "$t/asked")"
echo 1 > "$t/status"; plan; st=$?; [ $st = 1 ] && ok "a fetch that fails fails the plan" || no "a fetch that fails: the plan's status $st"
[ $bad = 0 ] && echo "hsi-trees-test: ok" || echo "hsi-trees-test: $bad failed"
[ $bad = 0 ]
