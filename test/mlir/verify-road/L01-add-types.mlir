// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.add on operands of differing types (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 13:8: 'llvm.add' op requires the same type for all operands and results (mlir/lib/IR/Operation.cpp:1123, OpTrait::impl::verifySameOperandsAndResultType)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %a = llvm.mlir.constant(40 : i64) : i64
  %b = llvm.mlir.constant(2 : i32) : i32
  %s = "llvm.add"(%a, %b) : (i64, i32) -> i64
  llvm.call @printI64(%s) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
