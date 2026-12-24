// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a function's second block empty
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 8:1: empty block: expect at least a terminator (mlir/lib/IR/Verifier.cpp:226, OperationVerifier::verifyOnEntrance)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 7 : i64
  vector.print %c : i64
  cf.br ^bb1
^bb1:
}
