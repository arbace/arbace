# needs-host
# cpp-enum-bool-1224: what an enumeration refuses and takes, one over bool (`enum E : bool`) as any other:
# test/cpp/selftest/enum-bool/*.C, judged by concepts-diag.ae as the concept rules' cases are, Arbace's own front end at gnu++20,
# each case's error lines its dg-error lines, a *-control.C failing. Run by the gate's cpp-selftest (--full)
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-700MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool -s arbace.c.dg -s arbace.repr.cpp.dg "$root/test/cpp/selftest/concepts-diag.ae" "$root"/test/cpp/selftest/enum-bool/*.C 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
