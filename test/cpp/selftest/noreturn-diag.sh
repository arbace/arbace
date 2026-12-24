# needs-host
# cpp-dead-case-1224 (main's review of 765e58b391): the checker's reading of a standard [[noreturn]] (sema's noreturn-node?, read by
# template.ae's noret-check!): test/cpp/selftest/noreturn/*.C, judged by concepts-diag.ae as the concept rules' cases are, Arbace's
# own front end at gnu++20, each case's error lines its dg-error lines, a *-control.C failing. The accepted cases follow the
# checker's rule for GNU's noreturn and g++'s one handler of both spellings; no compiler ran them here
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-700MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool -s arbace.c.dg -s arbace.repr.cpp.dg "$root/test/cpp/selftest/concepts-diag.ae" "$root"/test/cpp/selftest/noreturn/*.C 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
