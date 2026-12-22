#!/bin/bash
# requiring-resolve on two threads while one loads the namespace (test/clojure/requiring_resolve_race.ae, CLJ-2735); run:
# test/clojure/requiring-resolve-race.bash [ROUNDS] (default 100) on the tools' host (ARBACE_HOST_EXE, else stage 0). Exit status 0
# when every round held.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
arbace_tool -p "$root/test" -m clojure.requiring-resolve-race "${1:-100}"
