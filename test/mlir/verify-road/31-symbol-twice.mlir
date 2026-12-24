// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): two functions of one name
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 12:1: redefinition of symbol named 'f' (mlir/lib/IR/SymbolTable.cpp:501, detail::verifySymbolTable)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @f() -> i64 {
  %c = arith.constant 1 : i64
  return %c : i64
}
func.func @f() -> i64 {
  %c = arith.constant 2 : i64
  return %c : i64
}
func.func @main() {
  %r = func.call @f() : () -> i64
  vector.print %r : i64
  return
}
