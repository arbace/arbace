// refused by name: a volatile load (doc/core/SPEC.md §35.3)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %c = arith.constant 8 : i64
  %p = llvm.inttoptr %c : i64 to !llvm.ptr
  %v = llvm.load volatile %p : !llvm.ptr -> i32
  // CHECK: 0
  vector.print %v : i32
  return
}
