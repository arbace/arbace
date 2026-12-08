# bin/repr-mlir linalg-named: mlir/linalg-named-ops.edn, Linalg's named structured ops as arbace.repr.mlir.ops.linalg's
# parsers need them (ML4, queue 633 track E2; doc/mlir/OPS-E2.md), from the pinned LinalgNamedStructuredOps.yaml through
# arbace.mlir.linalg-yaml's read-configs. Sourced by bin/repr-mlir with its variables (root, main, src, mlir_dir) and the
# verb's arguments. Not run on its own.
#
#   bin/repr-mlir linalg-named gen      writes mlir/linalg-named-ops.edn (test/mlir/linalg_named.ae)
#   bin/repr-mlir linalg-named check    generates it again and compares byte for byte, then the negative control (the YAML
#                                       with an edited fn_name must give another table)
ln_yaml=$mlir_dir/include/mlir/Dialect/Linalg/IR/LinalgNamedStructuredOps.yaml
ln_out=$root/mlir/linalg-named-ops.edn
[ -f "$ln_yaml" ] || { echo "linalg-named: no $ln_yaml (bin/repr-mlir corpus src first)" >&2; exit 2; }
case ${1:-} in
  gen) arbace_tool -e "(do (load-file \"$root/test/mlir/linalg_named.ae\") nil)" -e "(mlir.linalg-named/gen \"$ln_yaml\" \"$ln_out\")" ;;
  check) arbace_tool -e "(do (load-file \"$root/test/mlir/linalg_named.ae\") nil)" \
           -e "(let [rc (mlir.linalg-named/check \"$ln_yaml\" \"$ln_out\")] (System/exit rc))" ;;
  *) echo "usage: bin/repr-mlir linalg-named gen|check" >&2; exit 2 ;;
esac
