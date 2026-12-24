// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a use before its definition in the same block
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 12:8: operand #0 does not dominate this use (mlir/lib/IR/Verifier.cpp:470, diagnoseInvalidOperandDominance)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %one = llvm.mlir.constant(1 : i64) : i64
  %s = llvm.add %t, %one : i64
  %t = llvm.mlir.constant(41 : i64) : i64
  llvm.call @printI64(%s) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
