# needs-host
# cpp-checker-road-1224: the code generator's builds refuse a program for the diagnoses of arbace.repr.cpp.diag/road-diagnoses (wrong
# programs it had built without a word): one program a row and more in road-check/, their right neighbours in road-check/right.cpp, and
# CPP_GEN_CHECK=0, which leaves the question out and says so
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1500MiB} GOMAXPROCS=${GOMAXPROCS:-2}
w=$root/.tmp/cpp-selftest/road-check; [ "$w" != / ] && rm -rf "$w" && mkdir -p "$w" || exit 2
arbace_tool "$root/test/cpp/selftest/road-check.ae" "$root/test/cpp/selftest/road-check" "$w" 2>&1 | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning\|Performance warning'
exit "${PIPESTATUS[0]}"
