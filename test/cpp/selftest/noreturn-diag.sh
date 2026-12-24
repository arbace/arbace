# needs-host
# cpp-dead-case-1224 (main's reviews of 765e58b391, 01b248d004 and fd51800e90): template.ae's noret-check! (cpp-tmpl-c), which refuses
# every function as the argument of a parameter typed as a pointer to a non-returning function, as g++ 15.2 does:
# test/cpp/selftest/noreturn/*.C, judged by concepts-diag.ae as the concept rules' cases are, Arbace's own front end at gnu++20,
# each case's error lines its dg-error lines, a *-control.C failing. Run by the gate's cpp-selftest (--full)
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-700MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool -s arbace.c.dg -s arbace.repr.cpp.dg "$root/test/cpp/selftest/concepts-diag.ae" "$root"/test/cpp/selftest/noreturn/*.C 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
