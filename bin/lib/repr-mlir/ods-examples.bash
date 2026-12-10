# bin/repr-mlir ods-examples: queue 633, L13, the ODS tables of mlir/examples' own dialects (doc/mlir/ODS.md, "L13: the examples'
# own dialects (as built)"), arbace.mlir.ods-examples on arbace.mlir.ods's part and merge (arbace.asm.tablegen's read-td), on the
# tools' host. Sourced by bin/repr-mlir with the arguments after `ods-examples` (it needs bin/repr-mlir's root and mlir_dir):
#
#   ods-examples gen     mlir/ods-examples/NAME.edn made afresh, one a table of mlir/ods-examples/tools.edn's :tables (each
#                        chapter's Ops.td or MyExtension.td read alone, its include directories as mlir_tablegen's)
#   ods-examples check   the same into .tmp/repr-mlir/ods-examples/out, byte for byte against the committed tables; each table's
#                        keys shared with mlir/ods.edn the same entries; then the negative controls
#                        (test/mlir/controls-ods-examples.edn: a table made with its file edited must differ)
#
# One process, under GOMEMLIMIT. mlir/ods.edn and its generator (bin/lib/repr-mlir/ods.bash) are not touched.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
oe_work=$root/.tmp/repr-mlir/ods-examples
[ -d "$mlir_dir/examples" ] || { echo "repr-mlir ods-examples: no $mlir_dir/examples (the pinned sources, \$REPR_MLIR_SRC)" >&2; exit 2; }
mkdir -p "$oe_work"
case ${1:-} in
  gen) arbace_tool -m arbace.mlir.ods-examples gen "$root" "$mlir_dir" "$oe_work" ;;
  check) arbace_tool -m arbace.mlir.ods-examples check "$root" "$mlir_dir" "$oe_work" "$root/test/mlir/controls-ods-examples.edn" ;;
  *) echo "bin/repr-mlir ods-examples gen|check" >&2; exit 2 ;;
esac
