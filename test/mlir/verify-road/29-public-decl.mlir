// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a public function declaration (no body) called
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 8:1: 'func.func' op symbol declaration cannot have public visibility (mlir/include/mlir/IR/SymbolInterfaces.td:172, SymbolOpInterface's verify)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @ext(i64) -> i64
func.func @main() {
  %c = arith.constant 7 : i64
  %r = func.call @ext(%c) : (i64) -> i64
  vector.print %r : i64
  return
}
