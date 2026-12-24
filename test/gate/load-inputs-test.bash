#!/bin/bash
# The namespaces a step's entry points require lie in its inputs (gate-inputs-1224): a step whose key lacks a namespace its
# run loads keeps its old pass when that file changes (core-asm-flat-arm64 lacked arbace/repr/asm/, which :tools excludes by
# name). The rule is test/gate/load-inputs.ae (what it reads, and what it does not see, there); what a shared script names and
# a step does not load, with the reason, test/gate/load-inputs-exceptions.edn.
#   1. the checkout: no fault, and every exception names a step
#   3. (fail-open-4-1224) the shell libraries a step's scripts source lie in its inputs too (test/gate/sourced-libs.ae; the pairs
#      unheld when the rule came, test/gate/sourced-libs-known.edn), and its control
#   2. a made-up checkout: a verb's script names a namespace, which requires another; the step declares the first alone and the
#      second is named; declared, or excepted, nothing is
# About half a minute, no build.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$root/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "load-inputs-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/tools.bash"
w=$(mktemp -d "$TMPDIR/load-inputs-test.XXXXXX"); trap 'rm -rf "${w:?}"' EXIT
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
# rule TABLE ROOT TRACKED EXCEPTIONS: its answer in $w/out, the status the run's
rule() { arbace_tool -p "$root/test" "$root/test/gate/load-inputs.ae" "$@" > "$w/out" 2> "$w/err"; }
X=$root/test/gate/load-inputs-exceptions.edn

git -C "$root" ls-files > "$w/tracked" || bad "git ls-files"
if rule "$root/test/gate/steps.edn" "$root" "$w/tracked" "$X" && [ ! -s "$w/out" ]; then ok "the checkout: what each step's entry points require lies in its inputs"
else bad "loaded and not in the step's :inputs (STEP FILE, and what names it):"; sed 's/^/     /' "$w/out" "$w/err" | head -100; fi
"$ARBACE_HOST_EXE" -e "(let [t (read-string (slurp \"$root/test/gate/steps.edn\")) ns (set (map :name (:steps t)))]
  (doseq [[k m] (read-string (slurp \"$X\")) [p why] m :when (or (not (ns k)) (not (string? why)) (< (count why) 10))] (println k p)))" > "$w/exc" 2>&1
[ ! -s "$w/exc" ] && ok "every exception names a step and its reason" || bad "exceptions without a step or a reason: $(head -3 "$w/exc")"

m=$w/root; mkdir -p "$m/bin/lib/core" "$m/arbace/x" "$m/test/gate"
printf '%s\n' '#!/bin/bash' 'case ${1:-} in' '  go) "$root/bin/lib/core/go-it" ;;' 'esac' > "$m/bin/core-kernel"
printf '%s\n' 'arbace_tool -m arbace.x.one "$@"  # arbace.x.never' > "$m/bin/lib/core/go-it"
printf '%s\n' '(ns arbace.x.one (:require [arbace.x [two :as t]]))' > "$m/arbace/x/one.ae"
printf '%s\n' '(ns arbace.x.two)' > "$m/arbace/x/two.ae"; printf '%s\n' '(ns arbace.x.never)' > "$m/arbace/x/never.ae"
printf '%s\n' bin/core-kernel bin/lib/core/go-it arbace/x/one.ae arbace/x/two.ae arbace/x/never.ae > "$w/mtracked"
table() { printf '{:groups {:g ["arbace/x/one.ae"]} :steps [{:name s :cmd "bin/core-kernel go" :inputs [:g %s]}]}\n' "$1" > "$w/table.edn"; }
echo '{}' > "$w/none.edn"
table ''; rule "$w/table.edn" "$m" "$w/mtracked" "$w/none.edn"
[ "$(cat "$w/out")" = $'s\tarbace/x/two.ae\tarbace/x/one.ae' ] && ok "control: a required namespace not declared is named, a comment's not" \
  || bad "control: not found by name: $(head -3 "$w/out" "$w/err")"
table '"arbace/x/"'; rule "$w/table.edn" "$m" "$w/mtracked" "$w/none.edn" && [ ! -s "$w/out" ] && ok "control: declared, nothing named" || bad "control, declared: $(head -3 "$w/out" "$w/err")"
table ''; echo '{s {"arbace/x/two.ae" "a made-up reason"}}' > "$w/some.edn"; rule "$w/table.edn" "$m" "$w/mtracked" "$w/some.edn" && [ ! -s "$w/out" ] \
  && ok "control: excepted, nothing named" || bad "control, excepted: $(head -3 "$w/out" "$w/err")"

# 3. the libraries sourced (fail-open-4-1224)
libs() { arbace_tool -p "$root/test" "$root/test/gate/sourced-libs.ae" "$@" > "$w/out" 2> "$w/err"; }
if libs "$root/test/gate/steps.edn" "$root" "$w/tracked" "$root/test/gate/sourced-libs-known.edn" && [ ! -s "$w/out" ]; then
  ok "the checkout: a library a step's script sources lies in its inputs, but for the pairs known"
else bad "a sourced library not in a step's :inputs (SCRIPT LIB STEP; stale: a known pair no step has):"; sed 's/^/     /' "$w/out" "$w/err" | head -60; fi
mkdir -p "$m/bin/lib"; printf '%s\n' '#!/bin/bash' '. "$root/bin/lib/one.bash" && x' > "$m/bin/s"; : > "$m/bin/lib/two.bash"
printf '%s\n' '# . "$root/bin/lib/never.bash"' 'source "$root/bin/lib/two.bash"' > "$m/bin/lib/one.bash"; : > "$m/bin/lib/never.bash"
printf '%s\n' bin/s bin/lib/one.bash bin/lib/two.bash bin/lib/never.bash > "$w/ltracked"
ltable() { printf '{:steps [{:name s :cmd "bin/s" :inputs ["bin/s" %s]}]}\n' "$1" > "$w/ltable.edn"; }
ltable ''; libs "$w/ltable.edn" "$m" "$w/ltracked" "$w/none.edn"
[ "$(cat "$w/out")" = $'bin/s\tbin/lib/one.bash\ts' ] && ok "control: a sourced library not declared is named" || bad "control: not found by name: $(head -3 "$w/out" "$w/err")"
ltable '"bin/lib/one.bash"'; libs "$w/ltable.edn" "$m" "$w/ltracked" "$w/none.edn"
[ "$(cat "$w/out")" = $'bin/lib/one.bash\tbin/lib/two.bash\ts' ] && ok "control: what the declared library sources is named, a comment's not" \
  || bad "control, the second link: $(head -3 "$w/out" "$w/err")"
ltable '"bin/lib/"'; echo '{"bin/s" ["bin/lib/one.bash"]}' > "$w/k.edn"; libs "$w/ltable.edn" "$m" "$w/ltracked" "$w/k.edn"
[ "$(cat "$w/out")" = $'stale\tbin/s\tbin/lib/one.bash' ] && ok "control: a known pair no step has is stale" || bad "control, stale: $(head -3 "$w/out" "$w/err")"

[ "$fail" = 0 ] && echo "load-inputs-test: passed" || echo "load-inputs-test: FAILED"
exit "$fail"
