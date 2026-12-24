// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): cf.br's operand count against the block's arguments
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 10:3: branch has 1 operands for successor #0, but target block has 2 (mlir/lib/Interfaces/ControlFlowInterfaces.cpp:89, detail::verifyBranchSuccessorOperands)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 7 : i64
  cf.br ^bb1(%c : i64)
^bb1(%x: i64, %y: i64):
  %s = arith.addi %x, %y : i64
  vector.print %s : i64
  return
}
