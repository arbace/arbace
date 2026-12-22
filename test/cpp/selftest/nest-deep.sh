# needs-host
# queue 855 (after-tag 170; doc/cpp/SPEC.md §18.4): the native parse's nesting bound at its default, 2,000 levels, on the four
# paths whose evaluated parse is quadratic (nested classes, function-pointer parameter lists, template argument lists,
# if-statements; rtcheck's nest-test holds the others): 1,990 deep read and converted by arbace.repr.cpp/read-cpp-native, 2,010
# deep refused by name, :nest-limit. Evaluated,
# each overflowed the evaluator's own stack (its StackOverflowError, no message) below the bound before the red zone
# (arbace.repr.cpp.stack); compiled, each reads and is refused the same.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1500MiB} GOMAXPROCS=${GOMAXPROCS:-2}
unset REPR_CPP_MAX_NEST
w=$root/.tmp/cpp-selftest/nest-deep; [ "$w" != / ] && rm -rf "$w" && mkdir -p "$w" || exit 2
arbace_tool "$root/test/cpp/selftest/nest-deep.ae" "$w" 2>&1 | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
