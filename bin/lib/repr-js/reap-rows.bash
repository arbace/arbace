# bin/repr-js reap-rows: the adapter of JavaScript's REAP row for bin/reap (doc/js/ROW.md), sourced by bin/repr-js with its variables
# (root, ...) and the verb's arguments. Not run on its own.
#
#   bin/repr-js reap-rows [--check]
#       the read records (test/js/read-results.edn, ts-results.edn: counts by corpus and verdict) and their known files
#       (read-known.edn, ts-known.edn, ts-strip-errors.edn) written as test/js/read-reap.edn and print-reap.edn, rows
#       [ID {:stated N :met N :by {CLASS N}}], the shape bin/reap's :asm-counts reads (the read and print cells), each known
#       entry in the class test/js/divergences-read.edn or -print.edn gives it; no run. Run it after bin/repr-js check --record
#       or a change to a known or classes file. --check: the files must equal the regeneration, the counts must agree, and the
#       controls of test/js/controls-reap-rows.edn must be caught (test/js/reap_rows.ae)
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

cd "$root" || exit 1
. "$root/bin/lib/tools.bash"
case ${1:-} in
  ""|--check) ARBACE_ROOT=$root arbace_tool -p "$root/test" -m js.reap-rows ${1:+"$1"} ;;
  -h|--help) sed -n '4,11p' "$root/bin/lib/repr-js/reap-rows.bash" | sed 's/^# \{0,1\}//' ;;
  *) echo "usage: bin/repr-js reap-rows [--check]" >&2; exit 2 ;;
esac
