// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): two functions of one name
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 14:1: redefinition of symbol named 'f' (mlir/lib/IR/SymbolTable.cpp:501, detail::verifySymbolTable)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @f() -> i64 {
  %c = llvm.mlir.constant(1 : i64) : i64
  llvm.return %c : i64
}
llvm.func @f() -> i64 {
  %c = llvm.mlir.constant(2 : i64) : i64
  llvm.return %c : i64
}
llvm.func @main() {
  %r = llvm.call @f() : () -> i64
  llvm.call @printI64(%r) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
