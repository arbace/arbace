#!/bin/bash
# The judges census's planted faults (doc/JUDGES-CENSUS.md), each script a direct call on the tools' host (stage 0 by default):
#   test/judges-census/run.sh java.ae     (from any directory; scratch under .tmp/judges-census)
# Scripts: java hs rs c rc reap asm cppn misc hsctl (.ae); h.ae is the harness they load.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root" || exit 1
mkdir -p .tmp/judges-census
[ "${1:-}" = cppn.ae ] && { mkdir -p .tmp/judges-census/cppn/work; printf 'int f(int x) { return x + 1; }\nint g;\n' > .tmp/judges-census/cppn/a.cc; }
# (-p test: reap.main reads the rule of test/c/selfref.ae)
arbace_tool -p "$root/test" "test/judges-census/${1:?script}"
