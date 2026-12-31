#!/bin/bash
# tools/unxz.ae on the tools' host (stage 0, or ARBACE_HOST_EXE): one stream, and two after one another as xz -d reads them, unpacked byte
# for byte; a stream cut short, one with a changed byte and a file that is no xz refused with status 1 and their reason.
# The streams are in this file, so no xz is asked. About 10 s (stage 0 reads the node program from the checkout at each of the five starts), 300 MB.
# Usage: test/bin/unxz-test.bash [TOOL]      (TOOL: another in its place, a changed copy that must fail)
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd); tool=${1:-$root/tools/unxz.ae}
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/unxz-test.XXXXXX") || exit 2; trap 'rm -rf "${T:?}"' EXIT
. "$root/bin/lib/host.bash"
exe=$(arbace_host_exe "$root") || exit 2
n=0 bad=0
base64 -d <<< '/Td6WFoAAATm1rRGBMANCSEBFgAAAAAAAAAAAF9PM+QBAAhoZWxsbyB4egoAAAAAwUk6+mNSFFoAASkJZJIcHR+2830BAAAAAARZWg==' > "$T/one"   # "hello xz\n"
cat "$T/one" "$T/one" > "$T/two"; head -c 40 "$T/one" > "$T/cut"; printf 'no xz, a line of text\n' > "$T/text"
{ head -c 30 "$T/one"; printf 'H'; tail -c +32 "$T/one"; } > "$T/changed"
check() { # NAME STATUS OUTPUT-OR-REASON
  local st out; n=$((n + 1)); rm -f "$T/out"
  ARBACE_PATH=$root timeout 100 "$exe" "$tool" "$T/$1" "$T/out" > "$T/log" 2>&1; st=$?
  if [ "$2" = 0 ]; then out=$(cat "$T/out" 2>&1); else out=$(grep '^xz: ' "$T/log"); fi
  if [ "$st" = "$2" ] && [ "$out" = "$3" ]; then echo "ok:   $1"; else bad=$((bad + 1)); echo "FAIL $1: status $st, '$out', not $2, '$3'"; tail -3 "$T/log"; fi
}
check one 0 "hello xz"
check two 0 $'hello xz\nhello xz'
check cut 1 "xz: cut short"
check changed 1 "xz: damaged data"
check text 1 "xz: not xz data"
echo "unxz-test: $n checks, $bad failed"; [ "$bad" = 0 ]
