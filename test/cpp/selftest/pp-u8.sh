# needs-host
# fault-classes-1223: the sign of a u8 character constant and of `!` in #if (pp-u8.ae): one process, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/pp-u8.ae" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
