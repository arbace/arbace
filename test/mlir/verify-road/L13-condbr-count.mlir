// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.cond_br's false operands against the block's arguments
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 13:3: branch has 0 operands for successor #1, but target block has 1 (mlir/lib/Interfaces/ControlFlowInterfaces.cpp:89, LLVMOps.td:1126-1129's BranchOpInterface)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %c = llvm.mlir.constant(7 : i64) : i64
  %t = llvm.mlir.constant(false) : i1
  llvm.cond_br %t, ^bb1(%c : i64), ^bb1
^bb1(%x: i64):
  llvm.call @printI64(%x) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
