# needs-host
# cpp-dead-case-1224 (main's reviews of 765e58b391 and 01b248d004): the checker's reading of noreturn (sema's noreturn-node?, read by
# template.ae's noret-check!): test/cpp/selftest/noreturn/*.C, judged by concepts-diag.ae as the concept rules' cases are, Arbace's
# own front end at gnu++20, each case's error lines its dg-error lines, a *-control.C failing. n01 is g++ 15.2's refusal
# (a99929's run), n02 the checker's rule for GNU's noreturn, n03 template/pr34938-1.C's. Run by the gate's cpp-selftest (--full)
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-700MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool -s arbace.c.dg -s arbace.repr.cpp.dg "$root/test/cpp/selftest/concepts-diag.ae" "$root"/test/cpp/selftest/noreturn/*.C 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
