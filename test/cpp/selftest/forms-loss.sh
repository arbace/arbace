# needs-host
# queue 872: the print of a C++ program's forms has the source's tokens (test/cpp/selftest/forms/, forms-head/ and
# forms-loss.ae): one process under
# 1.5 GiB, no corpus, no compiler. forms-loss.sh --print DIR writes the prints to DIR, for a compiler to run beside the originals.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/forms-loss.ae" "$@" "$root"/test/cpp/selftest/forms/*.cpp "$root"/test/cpp/selftest/forms-head/*.cpp 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
