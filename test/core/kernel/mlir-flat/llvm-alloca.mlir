// lowered: llvm.alloca in a func.func beside the other dialects, its count times its element type's bytes in the frame, the
// pointer its address, read and written through llvm.getelementptr, llvm.store and llvm.load (doc/core/SPEC.md §35.2;
// mlir-ops-1225). Refused before by name (op:llvm.alloca). Two allocations, the first's last element written before the
// second's: one too small would be overwritten.
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %n = llvm.mlir.constant(8 : i64) : i64
  %a = llvm.alloca %n x i32 {alignment = 16 : i64} : (i64) -> !llvm.ptr
  %b = llvm.alloca %n x i32 : (i64) -> !llvm.ptr
  %c7 = llvm.mlir.constant(7 : i32) : i32
  %c9 = llvm.mlir.constant(9 : i32) : i32
  %a7 = llvm.getelementptr %a[7] : (!llvm.ptr) -> !llvm.ptr, i32
  llvm.store %c7, %a7 : i32, !llvm.ptr
  %b0 = llvm.getelementptr %b[0] : (!llvm.ptr) -> !llvm.ptr, i32
  llvm.store %c9, %b0 : i32, !llvm.ptr
  %b3 = llvm.getelementptr %b[3] : (!llvm.ptr) -> !llvm.ptr, i32
  llvm.store %c9, %b3 : i32, !llvm.ptr
  %x = llvm.load %a7 : !llvm.ptr -> i32
  %z = llvm.getelementptr %a[2] : (!llvm.ptr) -> !llvm.ptr, i32
  %y = llvm.load %z : !llvm.ptr -> i32
  %p = llvm.mul %x, %c9 : i32
  // CHECK: 7
  vector.print %x : i32
  // CHECK-NEXT: 0
  vector.print %y : i32
  // CHECK-NEXT: 63
  vector.print %p : i32
  return
}
