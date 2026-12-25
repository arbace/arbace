// mliri's own test (mlir-ops-1225; doc/mlir/MLIRI.md): refused by name, affine.parallel with reductions (their kinds and
// order not taken, as the core refuses them). The CHECK line is Arbace's own (LICENSE.md).
// RUN: mlir-opt %s -test-lower-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: unsupported operation 'affine.parallel' with reductions
func.func @main() {
  %r = affine.parallel (%i) = (0) to (4) reduce ("addi") -> (i64) {
    %v = arith.index_cast %i : index to i64
    affine.yield %v : i64
  }
  vector.print %r : i64
  return
}
