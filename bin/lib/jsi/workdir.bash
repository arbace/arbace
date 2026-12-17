# jsi_work_clear DIR: a check's work directory emptied for a new run by bin/lib/workdir.bash's guard as TOOL jsi (its places,
# .tmp/jsi and .tmp/repr-js: bin/lib/workdir-places.txt); jsi_work_take DIR the same guard, nothing removed. --work names any
# directory, so one that holds something a check did not put there is refused, not removed. Sourced by bin/jsi, bin/repr-js and
# bin/js; every check of the JavaScript crop that takes --work (or a work it is given) clears it here (2026-12-17, the user's ruling:
# the bun checks alone did before; test/js/workdir-test.bash its control)

. "${BASH_SOURCE[0]%/*}/../workdir.bash" || return 1 # arbace_work_clear, the guard shared with the other crops' checks

jsi_work_clear() { arbace_work_clear jsi "$1"; }
jsi_work_take() { arbace_work_take jsi "$1"; } # a check that keeps a cache in its work (bun check --aot's trace)
