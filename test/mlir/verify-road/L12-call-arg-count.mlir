// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.call's operand count against its callee's
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 16:8: 'llvm.call' op incorrect number of operands (1) for callee (expecting: 2) (mlir/lib/Dialect/LLVMIR/IR/LLVMDialect.cpp:1283, CallOp::verifySymbolUses)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @f(%a: i64, %b: i64) -> i64 {
  %s = llvm.add %a, %b : i64
  llvm.return %s : i64
}
llvm.func @main() {
  %c = llvm.mlir.constant(7 : i64) : i64
  %r = llvm.call @f(%c) : (i64) -> i64
  llvm.call @printI64(%r) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
