# needs-host
# after-tag 231: a form with a macro's spelling is the macro's expansion (macro-expanded.ae): the forms of test/cpp/selftest/macro-expanded/
# and forms/, their macro spellings removed, print the tokens the native parser read; one process under 1.5 GiB, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/macro-expanded.ae" "$root"/test/cpp/selftest/macro-expanded/*.cpp "$root"/test/cpp/selftest/forms/*.cpp 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
