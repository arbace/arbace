// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): cf.br's operand type against the block's argument
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 10:3: type mismatch for bb argument #0 of successor #0 (mlir/lib/Interfaces/ControlFlowInterfaces.cpp:106, detail::verifyBranchSuccessorOperands)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 7 : i32
  cf.br ^bb1(%c : i32)
^bb1(%x: i64):
  vector.print %x : i64
  return
}
