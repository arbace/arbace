// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, in mlirflat's
// words (arbace.kernel.mlirflat's narrow, class float). The CHECK line is Arbace's own (LICENSE.md): mliri holds a value in 64
// bits, as a float64, and held f80's as NaN: 1.0 + 2^-60 printed nan and ended 0 (entry plain). A module with an f80 anywhere (an
// operand, a result, an argument, an element) is refused before its entry runs. Entries main and trunc carry a rounding mode,
// which mliri refuses on f80 or f128 too (`attr: arith.addf of f80 at a rounding mode of its own`); the type is refused first.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e trunc -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e plain -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: float: the float type f80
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

func.func @plain() {
  %a = arith.constant 1.0 : f80
  %b = arith.constant 8.673617379884035e-19 : f80
  %s = arith.addf %a, %b : f80
  %d = arith.truncf %s : f80 to f64
  vector.print %d : f64
  return
}
