// Names of the runner's support library which the lowering must link (mlir/lib/ExecutionEngine/RunnerUtils.cpp at llvmorg-23.1.5):
// verifyMemRefInd, whose elements are 64-bit integers, and nanoTime. The verify must tell what differs: one element, an element
// whose upper half alone differs, all of them, and another shape (doc/core/SPEC.md §35)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func private @verifyMemRefInd(memref<*xindex>, memref<*xindex>) -> i64 attributes { llvm.emit_c_interface }
func.func private @nanoTime() -> i64 attributes { llvm.emit_c_interface }
func.func @fill(%m : memref<2x3xindex>, %from : index) {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c2 = arith.constant 2 : index
  %c3 = arith.constant 3 : index
  scf.for %i = %c0 to %c2 step %c1 {
    scf.for %j = %c0 to %c3 step %c1 {
      %r = arith.muli %i, %c3 : index
      %s = arith.addi %r, %j : index
      %v = arith.addi %s, %from : index
      memref.store %v, %m[%i, %j] : memref<2x3xindex>
    }
  }
  return
}
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c2 = arith.constant 2 : index
  %c7 = arith.constant 7 : index
  %c8 = arith.constant 8 : index
  %a = memref.alloc() : memref<2x3xindex>
  %b = memref.alloc() : memref<2x3xindex>
  %d = memref.alloc() : memref<3x2xindex>
  call @fill(%a, %c7) : (memref<2x3xindex>, index) -> ()
  call @fill(%b, %c7) : (memref<2x3xindex>, index) -> ()
  %ua = memref.cast %a : memref<2x3xindex> to memref<*xindex>
  %ub = memref.cast %b : memref<2x3xindex> to memref<*xindex>
  %ud = memref.cast %d : memref<3x2xindex> to memref<*xindex>
  // CHECK: 0
  %0 = call @verifyMemRefInd(%ua, %ub) : (memref<*xindex>, memref<*xindex>) -> i64
  vector.print %0 : i64
  // the last element, 12, is 13
  %c13 = arith.constant 13 : index
  memref.store %c13, %b[%c1, %c2] : memref<2x3xindex>
  // CHECK-NEXT: 1
  %1 = call @verifyMemRefInd(%ua, %ub) : (memref<*xindex>, memref<*xindex>) -> i64
  vector.print %1 : i64
  // the first, 7, is 2^32 + 7
  %big = arith.constant 4294967303 : index
  memref.store %big, %b[%c0, %c0] : memref<2x3xindex>
  // CHECK-NEXT: 2
  %2 = call @verifyMemRefInd(%ua, %ub) : (memref<*xindex>, memref<*xindex>) -> i64
  vector.print %2 : i64
  // CHECK-NEXT: 6
  call @fill(%b, %c8) : (memref<2x3xindex>, index) -> ()
  %3 = call @verifyMemRefInd(%ua, %ub) : (memref<*xindex>, memref<*xindex>) -> i64
  vector.print %3 : i64
  // CHECK-NEXT: -1
  %4 = call @verifyMemRefInd(%ua, %ud) : (memref<*xindex>, memref<*xindex>) -> i64
  vector.print %4 : i64
  // the nanoseconds since 1970: after 2026 began, and never backwards
  %t0 = call @nanoTime() : () -> i64
  %t1 = call @nanoTime() : () -> i64
  %y = arith.constant 1767225600000000000 : i64
  %p = arith.cmpi sgt, %t0, %y : i64
  %q = arith.cmpi sge, %t1, %t0 : i64
  // CHECK-NEXT: 1
  vector.print %p : i1
  // CHECK-NEXT: 1
  vector.print %q : i1
  return
}
