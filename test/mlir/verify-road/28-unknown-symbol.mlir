// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): func.call of a symbol no function defines
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 10:8: 'func.call' op 'nowhere' does not reference a valid function (mlir/lib/Dialect/Func/IR/FuncOps.cpp:71, CallOp::verifySymbolUses)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 7 : i64
  %r = func.call @nowhere(%c) : (i64) -> i64
  vector.print %r : i64
  return
}
