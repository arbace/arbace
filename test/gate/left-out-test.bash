#!/bin/bash
# What a step leaves out of :tools (test/gate/steps.edn's groups :less-NAME; test/gate/left_out.ae), on a made-up checkout: a step whose
# audited run and scripts say nothing of the part is planned, and a change to the part leaves its key; and the plan is refused, by the
# step, the part and the file that says it, when the part is
#   named by a source the audited run read (a require), by one that such a source names (through a file no step declares), by a name
#   made up at run time, by a script or a test of the step's key, in a string that is code; or read by the audited run itself;
#   and when the step has no audited run, or runs a part of its cases. With no table of audited runs at all nothing is left out.
# Not refused: a comment's name, a docstring's, go/'s forms of the same name, a file of the part that the step declares itself.
# Seconds, no build, no gate run. Usage: test/gate/left-out-test.bash
# needs: exe (the planner on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/left-out-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"
r=$t/root; mkdir -p "$r/test/gate" "$r/bin" "$r/arbace/a" "$r/arbace/b" "$r/arbace/part" "$r/go/arbace/part"
clean() { # the made-up checkout, nothing of which names the part but in words
  printf '#!/bin/bash\n# as arbace.part.one does\narbace_tool -m arbace.a.one go/arbace/part/x.ae\n' > "$r/bin/tool"
  printf '(ns arbace.a.one\n  "Beside arbace.part.one, whose \\"names\\" it reads."\n  (:require [arbace.b.two])) ; not arbace.part.one\n(def c \\") ; arbace.part.one\n(defn f "arbace.part.one" [] 1)\n' > "$r/arbace/a/one.ae"
  printf '(ns arbace.b.two)\n' > "$r/arbace/b/two.ae"
  printf '(ns arbace.part.one)\n' > "$r/arbace/part/one.ae"
  printf '(ns arbace.part.own)\n' > "$r/arbace/part/own.ae"
  echo 'package part' > "$r/go/arbace/part/x.ae"
  echo '{"s" {:from "t" :never [] :reads ["arbace/a/one.ae"]}}' > "$t/loads.edn"
  table ''
}
table() { cat > "$r/test/gate/steps.edn" <<EOF
{:groups {:tools ["arbace/" "!arbace/b/"] :less-part ["!arbace/part/"]}
 :steps [{:name s :phase :essential :cmd "bin/tool" :inputs ["bin/tool" :tools :less-part ${1:-}] :hosts [] ${2:-}}]}
EOF
}
echo 1 > "$r/test/gate/epoch"; echo '{}' > "$t/hosts.edn"; : > "$t/ancestors.txt"
export GATE_STEPS=$r/test/gate/steps.edn GATE_LOADS=$t/loads.edn GATE_CANARY=0
plan() { # plan DIR: its status; DIR.out what it says
  local d=$1; rm -rf "$d"; mkdir -p "$d"; cp "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  (cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$d/files.sha256"
  (cd "$here" && arbace_tool -p "$here/test" -m gate.plan plan "$r" "$d" "$t/store" essential) > "$d.out" 2>&1
}
key() { awk -F'\t' '$1 == "s" {print $3}' "$1/plan.tsv"; }
refused() { # refused CASE WHY: CASE's plan refused, saying WHY, and nothing planned
  if plan "$t/$1"; then no "$1: not refused"
  elif [ ! -e "$t/$1/plan.tsv" ] && grep -qF "REFUSED  s leaves out :less-part, but $2" "$t/$1.out"; then ok "$1: refused ($2)"
  else no "$1: $(cat "$t/$1.out")"; fi
}
clean; plan "$t/a" || no "the clean plan: $(cat "$t/a.out")"
echo '(ns arbace.part.one) (def x 1)' > "$r/arbace/part/one.ae"; plan "$t/b" || no "the plan after the part's change: $(cat "$t/b.out")"
if [ -n "$(key "$t/a")" ] && [ "$(key "$t/a")" = "$(key "$t/b")" ] && ! grep -q 'arbace/part' "$t/b/plan/s.inputs"; then
  ok "words, go/'s forms and comments name the part, no code: planned, and a change to the part leaves the key"
else no "the part's change moved the key, or no plan: $(key "$t/a") $(key "$t/b")"; fi
clean; table ':less-other'; sed -i 's|:less-part \["|:less-other ["!arbace/part/own.ae"] :less-part ["|' "$r/test/gate/steps.edn"
plan "$t/two" && [ -n "$(key "$t/two")" ] && ok "two parts left out" || no "two parts: $(cat "$t/two.out")"
clean; echo '(require (quote arbace.part.one))' >> "$r/arbace/a/one.ae"; refused require "arbace/a/one.ae names arbace/part/one.ae"
clean; echo '(require (quote arbace.part.one))' >> "$r/arbace/b/two.ae"; refused through "arbace/b/two.ae names arbace/part/one.ae"
clean; echo '(defn g [n] (require (symbol (str "arbace.part." n))))' >> "$r/arbace/a/one.ae"; refused made-up 'arbace/a/one.ae says'
clean; echo '(def code "(require (quote arbace.part.one))")' >> "$r/arbace/a/one.ae"; refused string "arbace/a/one.ae names arbace/part/one.ae"
clean; echo 'arbace_tool -m arbace.part.one' >> "$r/bin/tool"; refused script "bin/tool says"
clean; echo 'cat "$root/arbace/part/one.ae"' >> "$r/bin/tool"; refused path "bin/tool says"
clean; sed -i 's|\["arbace/a/one.ae"\]|["arbace/a/one.ae" "arbace/part/one.ae"]|' "$t/loads.edn"; refused read "its audited run read arbace/part/one.ae"
clean; echo '{}' > "$t/loads.edn"; refused unaudited "it has no audited run"
clean; GATE_LOADS=$t/none.edn
if plan "$t/no-table" && grep -q 'arbace/part/one.ae' "$t/no-table/plan/s.inputs"; then ok "no table of audited runs at all: nothing is left out"
else no "no table: $(cat "$t/no-table.out")"; fi
GATE_LOADS=$t/loads.edn
clean; table '' ':spread 3'; sed -i 's|:cmd "bin/tool"|:cmd "bin/tool \\"$GATE_SLICE\\""|' "$r/test/gate/steps.edn"; refused spread "its runs take a part of its cases"
clean; table '"arbace/part/own.ae"'; echo '(require (quote arbace.part.own))' >> "$r/arbace/a/one.ae"
if plan "$t/own" && grep -q 'arbace/part/own.ae' "$t/own/plan/s.inputs" && ! grep -q 'arbace/part/one.ae' "$t/own/plan/s.inputs"; then
  ok "a file of the part that the step declares itself: in its key, and no reason to refuse"
else no "its own file: $(cat "$t/own.out")"; fi

echo "left-out-test: $((n - bad)) of $n ok"
[ "$bad" = 0 ]
