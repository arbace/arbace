// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): func.return's operand type against the function's result
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 9:3: type of return operand 0 ('i32') doesn't match function result type ('i64') in function @f (mlir/lib/Dialect/Func/IR/FuncOps.cpp:311, ReturnOp::verify)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @f(%a: i32) -> i64 {
  return %a : i32
}
func.func @main() {
  %c = arith.constant 7 : i32
  %r = func.call @f(%c) : (i32) -> i64
  vector.print %r : i64
  return
}
