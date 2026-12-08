# bin/repr-mlir format-test: ML4's declarative op format engine's unit cases (doc/mlir/FORMAT.md), sourced by bin/repr-mlir with its
# variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir format-test  test/mlir/format_unit.ae: arbace.repr.mlir.format on test/mlir/format-cases.edn (canonical prints equal to
#                              the tests' CHECK lines, custom and generic texts read to the same forms, MLIR's error messages), then the
#                              negative controls of test/mlir/controls-format.edn (each `_control/` must fail, each `_check/` hold)
cd "$root"
arbace_tool -e "(do (load-file \"$root/test/mlir/format_unit.ae\") nil)" -e "(mlir.format-unit/main)"
