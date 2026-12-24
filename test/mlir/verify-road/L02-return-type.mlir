// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.return's operand type against the function's result
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:3: 'llvm.return' op mismatching result types (mlir/lib/Dialect/LLVMIR/IR/LLVMDialect.cpp:2235, ReturnOp::verify)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @f(%a: i32) -> i64 {
  llvm.return %a : i32
}
llvm.func @main() {
  %c = llvm.mlir.constant(7 : i32) : i32
  %r = llvm.call @f(%c) : (i32) -> i64
  llvm.call @printI64(%r) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
