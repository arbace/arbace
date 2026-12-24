// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): func.return's operand count against the function's results
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:3: 'func.return' op has 1 operands, but enclosing function (@main) returns 0 (mlir/lib/Dialect/Func/IR/FuncOps.cpp:305, ReturnOp::verify)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 7 : i64
  vector.print %c : i64
  return %c : i64
}
