#!/bin/bash
# The core's compiler in the keys of what cf2g makes (doc/core/SPEC.md §12.12; the review of 2026-12-22, R1: bin/pyi-clib kept a
# program made before a change of the kernel). cf2g loads the kernel's files from the checkout; bin/lib/crops/cf2g-kernel.txt lists
# them once (`bin/core-kernel flat-compile-sample` holds the list to what the compiler loads). Here: the gate's group :cf2g-kernel is
# that list, the groups whose steps compile by cf2g have it, and the scripts whose keys name cf2g's sources read it. No executable.
# By hand: test/gate/cf2g-kernel-test.bash [ROOT]   (another checkout, or a copy with one of them altered)
set -uo pipefail
root=${1:-$(cd "$(dirname "$0")/../.." && pwd)}
fails=0
judge() { if [ "$1" = 0 ]; then echo "ok:   $2"; else echo "FAIL: $2"; fails=$((fails + 1)); fi; }
l=bin/lib/crops/cf2g-kernel.txt t=$root/test/gate/steps.edn
list=$({ echo "$l"; cat "$root/$l"; } | sort)
[ -n "$list" ] && [ "$(sed -n 's/^  :cf2g-kernel \[\(.*\)\]$/\1/p' "$t" | tr -d '"' | tr ' ' '\n' | sort)" = "$list" ]; judge $? "steps.edn's :cf2g-kernel is $l and its files"
for g in :c :pytokenizer :pyi :mlir-runner; do
  awk -v g="  $g [" 'index($0, g) == 1 { on = 1 } on { print } on && /\]$/ { exit }' "$t" | grep ':cf2g-kernel' > /dev/null; judge $? "steps.edn's group $g has :cf2g-kernel"
done
paths=$(awk 'index($0, " {:c [") == 1 { on = 1 } on { print } on && /\]$/ { exit }' "$t")
miss=$(for f in $list; do grep -qF "\"$f\"" <<< "$paths" || echo "$f"; done); [ -z "$miss" ]; judge $? "steps.edn's :crop-paths :c has them${miss:+: not $miss}"
for f in arbace/c/aotlib.ae bin/pyi-clib bin/pyi bin/lib/repr-cpp/ppref; do grep -v '^ *[;#]' "$root/$f" | grep -F "$l" > /dev/null; judge $? "$f's key reads the list"; done
[ "$fails" = 0 ] && echo "cf2g-kernel-test: passed" || { echo "cf2g-kernel-test: $fails failed"; exit 1; }
