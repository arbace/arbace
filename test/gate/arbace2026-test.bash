#!/bin/bash
# GG2 (doc/GREAT-GREAT-SURVEY.md §3.2): arbace-2026's history by pin, bin/arbace-2026 test on a fabricated repository (no
# network, no old history read): the fetch by pin from a local place into a shallow store, check, show (by name and by an
# abbreviated commit), a worktree and its removal, an unpinned commit said unpinned, and the negative controls (no place, an
# empty store, a file the commit lacks, a wrong tree id at check and at the fetch, an unknown name, ARBACE2026_OFFLINE=1) refused.
# Seconds.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
exec "$root/bin/arbace-2026" test
