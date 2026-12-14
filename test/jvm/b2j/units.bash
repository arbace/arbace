#!/bin/bash
# bin/b2j units: test/jvm/b2j/units.ae's make and check on B2J_EXE (doc/jvm/B2J.md §8). WORK .tmp/b2j/units (B2J_UNITS_WORK).
#   units.bash [NAME...]   the cases and fixtures (all, or those named) assembled afresh and judged
set -euo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
work=${B2J_UNITS_WORK:-$root/.tmp/b2j/units}
rm -rf "$work"; mkdir -p "$work"
cd "$root"
export ARBACE_PATH=$root
"$B2J_EXE" test/jvm/b2j/units.ae make "$work"
exec "$B2J_EXE" test/jvm/b2j/units.ae check "$work" "$@"
