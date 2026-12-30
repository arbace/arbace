#!/bin/bash
# The C checker for the machine i386 (arbace.c.target, doc/c/SPEC.md §11.3): test/c/target-i386.c, whose numbers are gcc 15.2.0's as its head
# says, holds under i386, and fails under x86-64 and with any one fact of the machine set to x86-64's (test/c/target-i386.ae). No gcc runs.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
(ulimit -v 4194304; arbace_tool "$root/test/c/target-i386.ae" "$root") 2>&1 | grep -v 'Reflection warning\|recur arg\|^Auto-boxing'
exit "${PIPESTATUS[0]}"
