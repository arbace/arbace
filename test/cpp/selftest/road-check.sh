# needs-host
# cpp-checker-road-1224: the code generator's builds refuse a program for the diagnoses of arbace.repr.cpp.diag/road-diagnoses (wrong
# programs it had built without a word): one program a row and more in road-check/, their right neighbours in road-check/right.cpp; with
# CPP_GEN_CHECK=1, which this test sets. And the default (the user, 2026-12-25): without it, or with 0, private.cpp is built, and with it refused
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
cd "$root"
export GOMEMLIMIT=${GOMEMLIMIT:-1500MiB} GOMAXPROCS=${GOMAXPROCS:-2}
w=$root/.tmp/cpp-selftest/road-check; [ "$w" != / ] && rm -rf "$w" && mkdir -p "$w" || exit 2
export CPP_GEN_CHECK=1
arbace_tool "$root/test/cpp/selftest/road-check.ae" "$root/test/cpp/selftest/road-check" "$w" 2>&1 | grep -v 'recur arg for primitive local\|Auto-boxing loop arg\|Reflection warning\|Performance warning'
st=${PIPESTATUS[0]}
# the switch, each value in a process of its own: unset, empty, 0 and 1
for v in unset empty 0 1; do
  ( case $v in unset) unset CPP_GEN_CHECK ;; empty) CPP_GEN_CHECK= ;; *) CPP_GEN_CHECK=$v ;; esac
    arbace_tool -m arbace.cpp.codegen gen "$root/test/cpp/selftest/road-check/private.cpp" "$w/switch-$v" ) > "$w/switch-$v.log" 2>&1
  got=built; [ -f "$w/switch-$v/gen.refused" ] && got=$(cut -f1 "$w/switch-$v/gen.refused"); [ -f "$w/switch-$v/gen.c" ] || [ "$got" != built ] || got=nothing
  want=built; [ "$v" = 1 ] && want=checker
  if [ "$got" = "$want" ]; then echo "ok:  CPP_GEN_CHECK $v: $got"; else echo "BAD: CPP_GEN_CHECK $v: $got, not $want"; st=1; fi
done
exit "$st"
