# needs-host
# queue 876: a file the preprocessor leaves before its end (a header not found) is refused by name with the place, never read as the
# forms of its beginning (test/cpp/selftest/pp-stop/, pp-stop.ae): one process under 1.5 GiB, no corpus, no compiler.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
. "$root/bin/lib/repr-cpp/sysroot.bash"; cpp_sysroot || exit 1 # a header is looked for in C++'s own tree, not the host's
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1200MiB} GOMAXPROCS=${GOMAXPROCS:-2}
arbace_tool "$root/test/cpp/selftest/pp-stop.ae" "$root/test/cpp/selftest/pp-stop" 2>&1 \
  | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning'
exit "${PIPESTATUS[0]}"
