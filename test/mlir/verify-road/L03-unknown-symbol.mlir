// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.call of a symbol nothing defines
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 12:8: 'llvm.call' op 'nowhere' does not reference a symbol in the current scope (mlir/lib/Dialect/LLVMIR/IR/LLVMDialect.cpp:1253, CallOp::verifySymbolUses)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %c = llvm.mlir.constant(7 : i64) : i64
  %r = llvm.call @nowhere(%c) : (i64) -> i64
  llvm.call @printI64(%r) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
