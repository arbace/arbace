// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.call's operand type against its callee's
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 15:8: 'llvm.call' op operand type mismatch for operand 0: 'i32' != 'i64' (mlir/lib/Dialect/LLVMIR/IR/LLVMDialect.cpp:1296, CallOp::verifySymbolUses)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @f(%a: i64) -> i64 {
  llvm.return %a : i64
}
llvm.func @main() {
  %c = llvm.mlir.constant(7 : i32) : i32
  %r = llvm.call @f(%c) : (i32) -> i64
  llvm.call @printI64(%r) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
