// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): vector.shuffle's mask index out of range
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:8: 'vector.shuffle' op mask index #2 out of range (mlir/lib/Dialect/Vector/IR/VectorOps.cpp:3335, ShuffleOp::verify)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %a = arith.constant dense<[1, 2]> : vector<2xi64>
  %b = arith.constant dense<[3, 4]> : vector<2xi64>
  %s = vector.shuffle %a, %b [0, 9] : vector<2xi64>, vector<2xi64>
  vector.print %s : vector<2xi64>
  return
}
