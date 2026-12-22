# needs-host
# after-tag 401 (the user, 2026-12-22): a __has_* question whose name has no recorded answer refuses the native C++ read by name, the
# operator and the name with their place, in #if and outside it, never answered 0 silently (test/cpp/selftest/has-unrecorded/,
# has-unrecorded.ae): one process under 1.5 GiB, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/has-unrecorded.ae" "$root/test/cpp/selftest/has-unrecorded" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
