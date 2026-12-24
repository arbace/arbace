# needs-host
# cpp-packed-ref-1224: GNU's packed attribute's reference bindings (test/cpp/selftest/packed/), judged by concepts-diag.ae as
# the concept rules' cases are: Arbace's own front end at gnu++20, each case's error lines its dg-error lines, g++ 15.2's; the control
# (*-control.C: a const reference's line marked, which g++ takes) failing
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-700MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool -s arbace.c.dg -s arbace.repr.cpp.dg "$root/test/cpp/selftest/concepts-diag.ae" "$root"/test/cpp/selftest/packed/*.C 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
