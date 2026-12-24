// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.br's operand type against the block's argument
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 12:3: type mismatch for bb argument #0 of successor #0 (mlir/lib/Interfaces/ControlFlowInterfaces.cpp:106, LLVMOps.td:1106-1107's BranchOpInterface)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %c = llvm.mlir.constant(7 : i32) : i32
  llvm.br ^bb1(%c : i32)
^bb1(%x: i64):
  llvm.call @printI64(%x) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
