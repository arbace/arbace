# needs-host
# cpp-iter-concepts-1223: a constraint's && and || short-circuit, the atoms each case evaluates counted (constraint-atoms-count.ae,
# test/cpp/selftest/constraint-atoms-count/), one process under 1 GiB, no corpus; both.C the counter's control (two atoms).
# cpp-slow-1225: a NAME.cpp case is built, not checked: the atoms the code generator evaluates while a class an answer looks at is
# unfinished (unfinished.cpp: 17 for each of two members, the first one's declaration changing the class) or never defined
# (undefined-member.cpp, what made <span> slow: 17), 3064 before
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-700MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool -s arbace.c.dg "$root/test/cpp/selftest/constraint-atoms-count.ae" "$root"/test/cpp/selftest/constraint-atoms-count/*.{C,cpp} 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
