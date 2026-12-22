# needs-host
# 843's review, M1: the native parse's nesting bound (arbace.repr.cpp.parse/*max-nest*, REPR_CPP_MAX_NEST=40 here) refused by
# name, :nest-limit, by each caller of the native parse beside read-cpp-native (whose own checks are rtcheck's nest-test): the dg
# check's own front end (arbace.repr.cpp.diag/diagnose and read-map: status :refused), the tree check
# (arbace.repr.cpp.tcheck/compare-file: native-refused) and cppi's code generator (arbace.cpp.codegen/gen-one: gen.refused's class
# nest-limit), where each classed it a crash; with the control that a file one level under the bound is read by each
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1500MiB} GOMAXPROCS=${GOMAXPROCS:-2} REPR_CPP_MAX_NEST=40
w=$root/.tmp/cpp-selftest/nest-refusal; [ "$w" != / ] && rm -rf "$w" && mkdir -p "$w" || exit 2
arbace_tool "$root/test/cpp/selftest/nest-refusal.ae" "$w" 2>&1 | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
