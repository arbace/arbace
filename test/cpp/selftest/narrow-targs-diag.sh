# needs-host
# cpp-narrow-targs-1224: converted constant expressions ([expr.const]/12), what each place that asks one refuses and takes:
# test/cpp/selftest/narrow-targs/*.C, judged by concepts-diag.ae as the concept rules' cases are, Arbace's own front end at gnu++23,
# each case's error lines its dg-error lines, a *-control.C failing; and silent/spec-keys.cpp, which the checker takes (cpp-spec-key-1224). Run by the gate's cpp-selftest (--full)
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-700MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool -s arbace.c.dg -s arbace.repr.cpp.dg "$root/test/cpp/selftest/concepts-diag.ae" "$root"/test/cpp/selftest/narrow-targs/*.C "$root/test/cpp/selftest/silent/spec-keys.cpp" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
