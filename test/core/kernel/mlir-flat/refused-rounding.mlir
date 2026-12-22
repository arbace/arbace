// refused by name: an f64 at a rounding mode of its own (doc/core/SPEC.md §35.3)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %a = arith.constant 1.0 : f64
  %r = arith.addf %a, %a upward : f64
  // CHECK: 2
  vector.print %r : f64
  return
}
