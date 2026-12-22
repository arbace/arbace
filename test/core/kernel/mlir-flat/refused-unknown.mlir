// refused by name: an attribute the table does not have (doc/core/SPEC.md §35.3)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %a = arith.constant 1 : i32
  %r = arith.addi %a, %a {test.wraps = 7 : i32} : i32
  // CHECK: 2
  vector.print %r : i32
  return
}
