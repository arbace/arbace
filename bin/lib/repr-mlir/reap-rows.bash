# bin/repr-mlir reap-rows: ML11's adapter for bin/reap (queue 633, D6, write-ahead; doc/mlir/ROW.md, DECISION 633-D15), sourced by
# bin/repr-mlir with its variables (root, ...) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir reap-rows [--check]
#       test/mlir/runner-results.edn's :runs (bin/repr-mlir runner check --record) written as test/mlir/runner-reap.edn, rows
#       [ID :pass ""] or [ID CLASS "RESULT: REASON"], CLASS the class the runner's own judge gives the run
#       (test/mlir/divergences-runner.edn), the shape bin/reap's :asm-rows :class-of :result reads (MLIR's eval cell); run it
#       after the runner's --record or a change to its classes. --check: the file must equal the regeneration, and the controls
#       of test/mlir/controls-reap-rows.edn must be caught (test/mlir/reap_rows.ae)
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cd "$root" || exit 1
case ${1:-} in
  ""|--check) ARBACE_ROOT=$root arbace_tool -p "$root/test" -m mlir.reap-rows ${1:+"$1"} ;;
  -h|--help) sed -n '4,10p' "$root/bin/lib/repr-mlir/reap-rows.bash" | sed 's/^# \{0,1\}//' ;;
  *) echo "usage: bin/repr-mlir reap-rows [--check]" >&2; exit 2 ;;
esac
