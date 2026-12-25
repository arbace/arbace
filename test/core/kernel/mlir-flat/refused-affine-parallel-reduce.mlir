// refused by name: affine.parallel with reductions (its reductions' order and kinds are not lowered; doc/core/SPEC.md §35.2;
// mlir-ops-1225)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %r = affine.parallel (%i) = (0) to (4) reduce ("addi") -> (i64) {
    %v = arith.index_cast %i : index to i64
    affine.yield %v : i64
  }
  // CHECK: 6
  vector.print %r : i64
  return
}
