// ORC's constructors and destructors as the runner runs them (doc/core/SPEC.md §35.12): the constructors by priority, a stable
// order (not the module's), the entry, then the destructors by priority; the control ctor-priority runs them in the module's order
// RUN: mlir-runner %s -e entry -entry-point-result=void -shared-libs=%mlir_c_runner_utils | FileCheck %s
module {
  llvm.func @printI64(i64)
  llvm.func @printNewline()
  llvm.mlir.global_ctors ctors = [@c2, @c0, @c1, @c0b], priorities = [2 : i32, 0 : i32, 1 : i32, 0 : i32], data = [#llvm.zero, #llvm.zero, #llvm.zero, #llvm.zero]
  llvm.mlir.global_dtors dtors = [@d1, @d0], priorities = [1 : i32, 0 : i32], data = [#llvm.zero, #llvm.zero]
  llvm.func @p(%x: i64) {
    llvm.call @printI64(%x) : (i64) -> ()
    llvm.call @printNewline() : () -> ()
    llvm.return
  }
  llvm.func @c0() {
    %0 = llvm.mlir.constant(10 : i64) : i64
    llvm.call @p(%0) : (i64) -> ()
    llvm.return
  }
  llvm.func @c0b() {
    %0 = llvm.mlir.constant(11 : i64) : i64
    llvm.call @p(%0) : (i64) -> ()
    llvm.return
  }
  llvm.func @c1() {
    %0 = llvm.mlir.constant(20 : i64) : i64
    llvm.call @p(%0) : (i64) -> ()
    llvm.return
  }
  llvm.func @c2() {
    %0 = llvm.mlir.constant(30 : i64) : i64
    llvm.call @p(%0) : (i64) -> ()
    llvm.return
  }
  llvm.func @entry() {
    %0 = llvm.mlir.constant(40 : i64) : i64
    llvm.call @p(%0) : (i64) -> ()
    llvm.return
  }
  llvm.func @d0() {
    %0 = llvm.mlir.constant(50 : i64) : i64
    llvm.call @p(%0) : (i64) -> ()
    llvm.return
  }
  llvm.func @d1() {
    %0 = llvm.mlir.constant(60 : i64) : i64
    llvm.call @p(%0) : (i64) -> ()
    llvm.return
  }
}
// CHECK: 10
// CHECK-NEXT: 11
// CHECK-NEXT: 20
// CHECK-NEXT: 30
// CHECK-NEXT: 40
// CHECK-NEXT: 50
// CHECK-NEXT: 60
