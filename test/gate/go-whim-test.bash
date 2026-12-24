#!/bin/bash
# go-whim's trees by their pin, bin/go-whim test on a fabricated repository (no network, no go-whim read; gate-light-1223: no step
# ran it): the fetch from a local repository, the resolver's order (GOWHIM, the checkout at the pin, the verified fetch), and the
# negative controls (a changed file, a wrong tree id, a wrong commit) refused. Seconds.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
exec "$root/bin/go-whim" test
