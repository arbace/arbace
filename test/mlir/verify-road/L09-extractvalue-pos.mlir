// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): llvm.extractvalue's position out of the struct's range
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 14:8: 'llvm.extractvalue' op position out of bounds: 5 (mlir/lib/Dialect/LLVMIR/IR/LLVMDialect.cpp:1922, getInsertExtractValueElementType)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %u = llvm.mlir.undef : !llvm.struct<(i64, i64)>
  %c = llvm.mlir.constant(7 : i64) : i64
  %s = llvm.insertvalue %c, %u[0] : !llvm.struct<(i64, i64)>
  %e = "llvm.extractvalue"(%s) <{position = array<i64: 5>}> : (!llvm.struct<(i64, i64)>) -> i64
  llvm.call @printI64(%e) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
