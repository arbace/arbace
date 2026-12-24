// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a use in a block its definition's block does not dominate
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 17:3: operand #0 does not dominate this use (mlir/lib/IR/Verifier.cpp:470, diagnoseInvalidOperandDominance)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %t = llvm.mlir.constant(false) : i1
  llvm.cond_br %t, ^bb1, ^bb2
^bb1:
  %v = llvm.mlir.constant(5 : i64) : i64
  llvm.br ^bb2
^bb2:
  llvm.call @printI64(%v) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
