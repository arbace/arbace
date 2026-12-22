# needs-host
# after-tag 444 and 443: the operand of a __has_* operator as libcpp reads it (gcc-15.2.0's gcc/c-family/c-lex.cc, through
# cpp_get_token): over several lines outside a directive, and macro-expanded; test/cpp/selftest/has-operand/, has-operand.ae: one
# process under 1.5 GiB, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/has-operand.ae" "$root/test/cpp/selftest/has-operand" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
