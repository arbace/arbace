// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, in the words
// mlirflat refuses f64's with (arbace.kernel.mlirflat's fp-round), where a rounding mode would be silently wrong. The CHECK
// lines are Arbace's own (LICENSE.md):
//   mliri holds a float's value as a float64, and f80's and f128's not at all (doc/core/LIMITS.md §13): an arith rounding mode
//   (ArithOps.td:96-127) on either, an operand or the result, is refused, arith.addf and arith.truncf alike.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e trunc -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s --check-prefix=TRUNC
// CHECK: mliri: attr: arith.addf of f80 at a rounding mode of its own
// TRUNC: mliri: attr: arith.truncf of f80 at a rounding mode of its own
func.func @main() {
  %a = arith.constant 1.0 : f80
  %b = arith.constant 8.673617379884035e-19 : f80
  %s = arith.addf %a, %b upward : f80
  %d = arith.truncf %s : f80 to f64
  vector.print %d : f64
  return
}

func.func @trunc() {
  %a = arith.constant 1.0 : f80
  %d = arith.truncf %a downward : f80 to f64
  vector.print %d : f64
  return
}
