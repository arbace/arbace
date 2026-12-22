# needs-host
# queue 872: what the comparison of a declaration's head lets through and what it does not (head-rule.ae): one process, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/head-rule.ae" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
