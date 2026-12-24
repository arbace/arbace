// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): vector.extract's static position out of range
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 10:8: 'vector.extract' op expected position attribute #1 to be a non-negative integer smaller than the corresponding vector dimension or poison (-1) (mlir/lib/Dialect/Vector/IR/VectorOps.cpp:1398, ExtractOp::verify)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %a = arith.constant dense<[1, 2, 3]> : vector<3xi64>
  %e = vector.extract %a[5] : i64 from vector<3xi64>
  vector.print %e : i64
  return
}
