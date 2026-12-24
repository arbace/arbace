// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a call's operand count against its callee's
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 14:8: 'func.call' op incorrect number of operands for callee (mlir/lib/Dialect/Func/IR/FuncOps.cpp:76, CallOp::verifySymbolUses)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @f(%a: i64, %b: i64) -> i64 {
  %s = arith.addi %a, %b : i64
  return %s : i64
}
func.func @main() {
  %c = arith.constant 7 : i64
  %r = func.call @f(%c) : (i64) -> i64
  vector.print %r : i64
  return
}
