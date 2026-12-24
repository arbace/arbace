// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): arith.addf on integers (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:8: 'arith.addf' op operand #0 must be floating-point-like, but got 'i64' (mlir/lib/TableGen/CodeGenHelpers.cpp:193, the type constraint of ArithOps.td's AddFOp)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %a = arith.constant 40 : i64
  %b = arith.constant 2 : i64
  %s = "arith.addf"(%a, %b) : (i64, i64) -> i64
  vector.print %s : i64
  return
}
