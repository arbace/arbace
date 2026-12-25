# needs-host
# checker-right.sh [PREFIX]: right C++ programs that Arbace's checker (arbace.repr.cpp.diag) had refused, one small program a file in
# checker-right/, taken by g++ 15.2 and clang++ 23, and beside each cause wrong ones in checker-right/wrong/, refused by both, that must
# stay refused by the diagnosis named in their last comment (cpp-checker-share-1224)
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
. "$root/bin/lib/repr-cpp/sysroot.bash"
cpp_sysroot || exit 1 # (some of the programs include libstdc++'s headers)
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1500MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/checker-right.ae" "$root/test/cpp/selftest/checker-right" "$@" 2>&1 | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning\|Performance warning'
exit "${PIPESTATUS[0]}"
