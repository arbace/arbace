// lowered: affine.parallel without reductions as loops one after another (LowerAffine makes it scf.parallel, whose points
// the lowering runs in order; doc/core/SPEC.md §35.2; mlir-ops-1225): its bounds by their maps, a group's lower bound the
// greatest of its results and its upper bound the least, a step of 2. A 4x6 memref: each (i, j) for i in [0, min(4, 3)) step 1
// and j in [max(0, 1), 6) step 2 gets i * 10 + j, the rest 0; the sum of row i: (i*10+1) + (i*10+3) + (i*10+5) = 30 i + 9
// for i < 3: 9, 39, 69, and row 3: 0.
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<4x6xi64>
  %z = arith.constant 0 : i64
  linalg.fill ins(%z : i64) outs(%m : memref<4x6xi64>)
  %c3 = arith.constant 3 : index
  %c1 = arith.constant 1 : index
  affine.parallel (%i, %j) = (0, max(0, %c1)) to (min(4, %c3), 6) step (1, 2) {
    %ii = arith.index_cast %i : index to i64
    %jj = arith.index_cast %j : index to i64
    %t = arith.constant 10 : i64
    %a = arith.muli %ii, %t : i64
    %b = arith.addi %a, %jj : i64
    memref.store %b, %m[%i, %j] : memref<4x6xi64>
  }
  affine.for %i = 0 to 4 {
    %s = affine.for %j = 0 to 6 iter_args(%acc = %z) -> (i64) {
      %x = memref.load %m[%i, %j] : memref<4x6xi64>
      %y = arith.addi %acc, %x : i64
      affine.yield %y : i64
    }
    vector.print %s : i64
  }
  memref.dealloc %m : memref<4x6xi64>
  return
}
// CHECK:      9
// CHECK-NEXT: 39
// CHECK-NEXT: 69
// CHECK-NEXT: 0
