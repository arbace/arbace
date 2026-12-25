// mliri's own test (mlir-ops-1225; doc/mlir/MLIRI.md): affine.prefetch, affine.vector_load, affine.vector_store and
// affine.parallel without reductions, as LowerAffine lowers them (a hint; vector.load and vector.store at the map's results;
// scf.parallel's points in order, a lower bound the greatest of its group, an upper the least). Each was "unsupported
// operation" before. The CHECK lines are Arbace's own (LICENSE.md).
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<2x8xi32>
  %z = arith.constant dense<0> : vector<8xi32>
  affine.vector_store %z, %m[0, 0] : memref<2x8xi32>, vector<8xi32>
  affine.vector_store %z, %m[1, 0] : memref<2x8xi32>, vector<8xi32>
  %c1 = arith.constant 1 : index
  %c3 = arith.constant 3 : index
  %v = arith.constant dense<[1, 2, 3, 4]> : vector<4xi32>
  affine.vector_store %v, %m[1, %c1 + 2] : memref<2x8xi32>, vector<4xi32>
  affine.prefetch %m[%c1, 2], read, locality<3>, data : memref<2x8xi32>
  %r = affine.vector_load %m[%c1, %c1 * 2] : memref<2x8xi32>, vector<4xi32>
  // CHECK: ( 0, 1, 2, 3 )
  vector.print %r : vector<4xi32>
  %p = memref.alloc() : memref<4x6xi64>
  %z64 = arith.constant 0 : i64
  linalg.fill ins(%z64 : i64) outs(%p : memref<4x6xi64>)
  affine.parallel (%i, %j) = (0, max(0, %c1)) to (min(4, %c3), 6) step (1, 2) {
    %ii = arith.index_cast %i : index to i64
    %jj = arith.index_cast %j : index to i64
    %t = arith.constant 10 : i64
    %a = arith.muli %ii, %t : i64
    %b = arith.addi %a, %jj : i64
    memref.store %b, %p[%i, %j] : memref<4x6xi64>
  }
  affine.for %i = 0 to 4 {
    %s = affine.for %j = 0 to 6 iter_args(%acc = %z64) -> (i64) {
      %x = memref.load %p[%i, %j] : memref<4x6xi64>
      %y = arith.addi %acc, %x : i64
      affine.yield %y : i64
    }
    vector.print %s : i64
  }
  // CHECK-NEXT: 9
  // CHECK-NEXT: 39
  // CHECK-NEXT: 69
  // CHECK-NEXT: 0
  memref.dealloc %p : memref<4x6xi64>
  memref.dealloc %m : memref<2x8xi32>
  return
}
