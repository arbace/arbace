#!/bin/bash
# JO1 (doc/JDK-OPTIONAL-SURVEY.md): jdk26u's tree by its pin, bin/jdk26u test on a fabricated repository (no network, no
# jdk26u read): the fetch from a local repository, the resolver's order (JDK, the checkout at the pin, the verified fetch),
# an archive checked by its tree id, and the negative controls (a changed file, a wrong tree id, a wrong commit, a pin out
# of step with jdk/javac/platform.sha256) refused. Seconds.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
exec "$root/bin/jdk26u" test
