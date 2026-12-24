// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a use before its definition in the same block
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 10:8: operand #0 does not dominate this use (mlir/lib/IR/Verifier.cpp:470, diagnoseInvalidOperandDominance)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %one = arith.constant 1 : i64
  %s = arith.addi %t, %one : i64
  %t = arith.constant 41 : i64
  vector.print %s : i64
  return
}
