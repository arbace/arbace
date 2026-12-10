# bin/repr-mlir asm-test: ML4's custom syntax API's unit cases (doc/mlir/ASM-API.md, doc/mlir/FORMAT.md), sourced by bin/repr-mlir
# with its variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir asm-test     test/mlir/asm_unit.ae: arbace.repr.mlir.asm's parser functions on small texts, a toy dialect registered
#                              by hand read into the forms its generic text gives and judged (:full byte for byte, the .ae, the generic
#                              and the canonical prints read again), the errors' messages, and the negative controls (each must fail)
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
arbace_tool -e "(do (load-file \"$root/test/mlir/asm_unit.ae\") nil)" -e "(mlir.asm-unit/main)"
