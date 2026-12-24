// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a use in a block its definition's block does not dominate
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 15:3: operand #0 does not dominate this use (mlir/lib/IR/Verifier.cpp:470, diagnoseInvalidOperandDominance)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %t = arith.constant false
  cf.cond_br %t, ^bb1, ^bb2
^bb1:
  %v = arith.constant 5 : i64
  cf.br ^bb2
^bb2:
  vector.print %v : i64
  return
}
