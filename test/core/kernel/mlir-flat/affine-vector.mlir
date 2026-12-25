// lowered: affine.vector_load and affine.vector_store, their indices by their maps (LowerAffine makes them vector.load and
// vector.store at the map's results; doc/core/SPEC.md §35.2; mlir-ops-1225). Refused before by name. A 2x8 memref of zeros;
// (1, 2, 3, 4) stored at [1, %j + 2] for j = 1 (columns 3..6 of row 1); read 4 at [%i, %j * 2] for i = 1, j = 1 (columns 2..5):
// ( 0, 1, 2, 3 ); row 0 untouched: ( 0, 0, 0, 0 ).
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<2x8xi32>
  %z = arith.constant dense<0> : vector<8xi32>
  affine.vector_store %z, %m[0, 0] : memref<2x8xi32>, vector<8xi32>
  affine.vector_store %z, %m[1, 0] : memref<2x8xi32>, vector<8xi32>
  %c1 = arith.constant 1 : index
  %v = arith.constant dense<[1, 2, 3, 4]> : vector<4xi32>
  affine.vector_store %v, %m[1, %c1 + 2] : memref<2x8xi32>, vector<4xi32>
  %r = affine.vector_load %m[%c1, %c1 * 2] : memref<2x8xi32>, vector<4xi32>
  // CHECK: ( 0, 1, 2, 3 )
  vector.print %r : vector<4xi32>
  %r0 = affine.vector_load %m[%c1 - 1, 3] : memref<2x8xi32>, vector<4xi32>
  // CHECK: ( 0, 0, 0, 0 )
  vector.print %r0 : vector<4xi32>
  memref.dealloc %m : memref<2x8xi32>
  return
}
