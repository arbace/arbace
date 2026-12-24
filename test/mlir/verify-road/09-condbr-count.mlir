// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): cf.cond_br's false operands against the block's arguments
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:3: branch has 0 operands for successor #1, but target block has 1 (mlir/lib/Interfaces/ControlFlowInterfaces.cpp:89, detail::verifyBranchSuccessorOperands)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 7 : i64
  %t = arith.constant false
  cf.cond_br %t, ^bb1(%c : i64), ^bb1
^bb1(%x: i64):
  vector.print %x : i64
  return
}
