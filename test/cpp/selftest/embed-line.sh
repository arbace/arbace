# needs-host
# after-tag 263: an #embed line outside any initializer is kept whole, a directive of its own line, and (243) one inside an attribute's
# arguments too (embed-line.ae, the programs of test/cpp/selftest/embed/): one process, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/embed-line.ae" "$root/test/cpp/selftest/embed" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
