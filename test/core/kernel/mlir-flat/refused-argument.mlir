// refused by name: a result of a function by a pointer of its own (llvm.sret) (doc/core/SPEC.md §35.3)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @f(%p: !llvm.ptr {llvm.sret = i32}) {
  return
}
func.func @main() {
  %a = arith.constant 1 : i32
  // CHECK: 1
  vector.print %a : i32
  return
}
