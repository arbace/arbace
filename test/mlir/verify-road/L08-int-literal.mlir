// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): an integer literal past its type
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:27: integer constant out of range for attribute (mlir/lib/AsmParser/AttributeParser.cpp:441, the parser)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %c = llvm.mlir.constant(300 : i8) : i8
  %e = llvm.sext %c : i8 to i64
  llvm.call @printI64(%e) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
  llvm.return
}
