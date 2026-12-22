# needs-host
# review 495's F2: a macro's parenthesised value in the native C++ reader's forms (arbace.repr.cpp.convert/macro-form's CP73 (c)
# wrap): no paren mark in the forms, the .ae text reads back, the C++ print as it was; test/cpp/selftest/macro-paren/,
# macro-paren.ae: one process under 1.5 GiB, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/macro-paren.ae" "$root/test/cpp/selftest/macro-paren" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
