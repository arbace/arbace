// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): arith.addi on operands of differing types (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:8: 'arith.addi' op requires the same type for all operands and results (mlir/lib/IR/Operation.cpp:1123, OpTrait::impl::verifySameOperandsAndResultType)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %a = arith.constant 40 : i64
  %b = arith.constant 2 : i32
  %s = "arith.addi"(%a, %b) : (i64, i32) -> i64
  vector.print %s : i64
  return
}
