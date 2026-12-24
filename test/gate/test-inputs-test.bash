#!/bin/bash
# What a test names of the checkout lies in the inputs of the step that runs it (gate-light-1223): a step whose key lacks a script its
# test cuts a function out of keeps its old pass when that script changes. The rule is test/gate/test-inputs.ae (what it reads as
# named, and what it does not see, there); what it excuses, with the reason, test/gate/test-inputs-exceptions.edn.
#   1. the checkout: no fault
#   2. the checkout's table with bin/ out of gate-tests and of gate-tests-light: core-cures-test's native-floor and judge-audit-test's drivers named
#   3. a made-up tree, each form of a name and each fault; then the rule's mutants, each of which must change its answer
# About a minute, no build.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$root/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "test-inputs-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/tools.bash"
w=$(mktemp -d "$TMPDIR/test-inputs-test.XXXXXX"); trap 'rm -rf "$w"' EXIT
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
# rule SCRIPT ROOT TRACKED [STEPS EXCEPTIONS ELSEWHERE]: its answer in $w/out
rule() { arbace_tool -p "$root/test" "$@" > "$w/out" 2> "$w/err" || { echo "the rule did not run: $(head -3 "$w/err" | tr '\n' ' ')" >> "$w/out"; return 1; }; }
R=$root/test/gate/test-inputs.ae X=$root/test/gate/test-inputs-exceptions.edn E=$root/test/gate/elsewhere.txt

# ---- 1. the checkout
git -C "$root" ls-files > "$w/tracked" || bad "git ls-files"
rule "$R" "$root" "$w/tracked"
if [ "$(grep -c . "$w/out")" = 1 ] && grep -qE '^looked at [0-9]{3,} tests of [0-9]{2,} steps, [0-9]{3,} paths$' "$w/out"; then ok "the checkout: $(cat "$w/out"), each declared"
else bad "named by a test and not in its step's :inputs (STEP TEST PATH, the first file missing):"; sed 's/^/     /' "$w/out"; fi

# ---- 2. the checkout's table without bin/
sed -E 's/"bin\/(lib\/)?(core\/)?"//g' "$root/test/gate/steps.edn" > "$w/nobin.edn"
rule "$R" "$root" "$w/tracked" "$w/nobin.edn" "$X" "$E"
grep -q $'^gate-tests\ttest/gate/core-cures-test.bash\tbin/lib/core/native-exe\t' "$w/out" && grep -q $'^gate-tests-light\ttest/gate/judge-audit-test.bash\tbin/lib/core/' "$w/out" \
  && ok "control: a table without bin/, bin/lib/ and bin/lib/core/: the drivers of core-cures-test and of judge-audit-test named" || bad "control: bin/ out of the table: $(head -3 "$w/out")"

# ---- 3. a made-up tree
t=$w/tree; mkdir -p "$t"/test/{gate,x} "$t"/bin/lib/core "$t/data"
for f in a b c d excluded; do : > "$t/bin/lib/core/$f"; done; : > "$t/bin/tool"; : > "$t/data/one.txt"; : > "$t/data/two.txt"; : > "$t/said.txt"; : > "$t/made.txt"; : > "$t/VERSION"
head='here=$(cd "$(dirname "$0")/../.." && pwd); t=$here/.tmp/x'
{ echo "$head"; cat <<'T'
# "$here/said.txt" in a comment names nothing
lib=$here/bin/lib/core; src=${SRC:-$here}
[ -f "$here/VERSION" ] && . "$lib/a"
fn b "$src/bin/lib/core/b"; d=$here/data
cat "$d/one.txt"
d=$here/bin; "$d/tool"
f() {
  local src=$t/made
  cp x "$src/made.txt"
}
arbace_tool -p "$here/test" -m x
T
} > "$t/test/gate/plain-test.bash"
{ echo "$head"; echo 'for s in a b; do . "$here/bin/lib/core/$s"; done'; } > "$t/test/gate/dir-test.bash"
{ echo "$head"; echo '# gate-tests: light'; echo 'cat "$here"/data/{one,two}.txt "$here/bin/tool"'; } > "$t/test/gate/light-test.bash"
{ echo "$head"; echo 'cat "$here/data/two.txt"'; } > "$t/test/x/else-test.bash"
{ echo "$head"; echo 'cat "$here/data/"*.txt'; } > "$t/test/x/own-test.bash"
printf ';; rows\ntest/x/else-test.bash here\n' > "$t/else.txt"
cat > "$t/steps.edn" <<'T'
{:groups {:core ["bin/lib/core/" "!bin/lib/core/excluded"]}
 :steps [{:name gate-tests :inputs [:core "!bin/lib/core/b" "test/gate/" "test/x/else-test.bash"]}
         {:name gate-tests-light :inputs ["test/gate/light-test.bash" "data/one.txt" "bin/tool"]}
         {:name own :cmd "env A=1 test/x/own-test.bash" :inputs ["data/two.txt" "test/x/own-test.bash"]}
         {:name always :kind :always :cmd "test/x/own-test.bash"}]}
T
echo '{"test/gate/dir-test.bash" {"bin/lib/core/" "a reason of some length"} "test/gate/light-test.bash" {"bin/tool" "excuses nothing here"} "test/gate/plain-test.bash" {"bin/tool" "a second value of a name"}}' > "$t/exc.edn"
(cd "$t" && find bin data test VERSION said.txt made.txt -type f | LC_ALL=C sort) > "$w/made"
LC_ALL=C sort > "$w/want" <<'T'
gate-tests	test/gate/plain-test.bash	bin/lib/core/b	bin/lib/core/b
gate-tests	test/gate/plain-test.bash	data/one.txt	data/one.txt
gate-tests-light	test/gate/light-test.bash	data/two.txt	data/two.txt
gate-tests	test/x/else-test.bash	data/two.txt	data/two.txt
own	test/x/own-test.bash	data/	data/one.txt
exception	test/gate/light-test.bash	bin/tool	excuses nothing
T
made() { rule "$1" "$t" "$w/made" "$t/steps.edn" "${2:-$t/exc.edn}" "$t/else.txt"; grep -v '^looked at' "$w/out" | LC_ALL=C sort > "$w/got"; }
made "$R"; cmp -s "$w/got" "$w/want" && ok "a made-up tree: a file, a brace's, a directory's by a star, one a rule takes out again, a row here, a command's test, a stale exception: each named, nothing else" \
  || { bad "the made-up tree:"; diff "$w/want" "$w/got" | sed 's/^/     /'; }
echo '{"test/gate/dir-test.bash" {"bin/lib/core/" ""}}' > "$t/exc2.edn"
made "$R" "$t/exc2.edn"; grep -q 'has no reason$' "$w/got" && ok "an exception without a reason: a fault" || bad "an exception without a reason passed"
echo '{}' > "$t/exc3.edn"
made "$R" "$t/exc3.edn"; grep -q $'^gate-tests\ttest/gate/dir-test.bash\tbin/lib/core/\tbin/lib/core/b$' "$w/got" && ok "a name that ends in a variable: its directory whole" || bad "a name that ends in a variable: $(cat "$w/got")"
mutant() { # NAME SED: the rule changed so must answer otherwise on the made-up tree
  sed -E "$2" "$R" > "$w/mutant.ae"
  if cmp -s "$R" "$w/mutant.ae"; then bad "mutant $1 changes nothing"; return; fi
  if made "$w/mutant.ae" && cmp -s "$w/got" "$w/want"; then bad "mutant $1 survives"; else ok "mutant $1 caught"; fi; }
mutant "a directory not opened"      's/\(subseq files > y < [^;]*\)   ;/[]   ;/'
mutant "every step's inputs enough"  's/\(remove #\(contains\? d %\) fs\)/(remove (constantly true) fs)/'
mutant "comments read"               's/\(vec \(remove #\(re-find #"\^\\s\*#" %\)/(vec (remove #(re-find #"^NONE" %)/'
mutant "a function's own name kept"  's/:else \(conj h v\)/:else h/'
mutant "a name's first value kept"   's/\(assoc m v q\)/(merge {v q} m)/'
mutant "the light mark not read"     's/\^# gate-tests: light/^# gate-tests: nolight/'
mutant "exceptions not held"         's/\(when-not \(contains\? @used \[f y\]\)/(when-not true/'
[ $fail = 0 ] && echo "test-inputs-test: passed"
exit $fail
