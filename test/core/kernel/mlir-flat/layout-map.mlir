// lowered: a memref layout by an affine map that is strided, its strides and offset the map's coefficients and constant term
// (BuiltinAttributeInterfaces.cpp's getStridesAndOffset: one result, a sum of dimensions times constants or symbols; a
// symbol's term dynamic), as a strided<> layout's (doc/core/SPEC.md §35.3; mlir-ops-1225). Refused before by name (layout).
// A buffer of 0..11: the column 2 of a 3x4 row-major view through (d0) -> (d0 * 4 + 2): 2, 6, 10; a 3x2 column-major view
// through (d0, d1) -> (d1 * 3 + d0) passed to a function, its element [2, 1]: 5, [1, 0]: 1; a view at a dynamic offset 7
// through (d0)[s0] -> (d0 * 2 + s0), its element 2: 11.
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
#col = affine_map<(d0) -> (d0 * 4 + 2)>
#cm = affine_map<(d0, d1) -> (d1 * 3 + d0)>
#dyn = affine_map<(d0)[s0] -> (d0 * 2 + s0)>
func.func @at(%v: memref<3x2xi32, #cm>, %i: index, %j: index) -> i32 {
  %x = memref.load %v[%i, %j] : memref<3x2xi32, #cm>
  return %x : i32
}
func.func @main() {
  %m = memref.alloc() : memref<12xi32>
  affine.for %k = 0 to 12 {
    %v = arith.index_cast %k : index to i32
    memref.store %v, %m[%k] : memref<12xi32>
  }
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c2 = arith.constant 2 : index
  %s = memref.reinterpret_cast %m to offset: [2], sizes: [3], strides: [4] : memref<12xi32> to memref<3xi32, strided<[4], offset: 2>>
  %col = memref.cast %s : memref<3xi32, strided<[4], offset: 2>> to memref<3xi32, #col>
  affine.for %i = 0 to 3 {
    %x = memref.load %col[%i] : memref<3xi32, #col>
    vector.print %x : i32
  }
  %t = memref.reinterpret_cast %m to offset: [0], sizes: [3, 2], strides: [1, 3] : memref<12xi32> to memref<3x2xi32, strided<[1, 3]>>
  %cmv = memref.cast %t : memref<3x2xi32, strided<[1, 3]>> to memref<3x2xi32, #cm>
  %a = func.call @at(%cmv, %c2, %c1) : (memref<3x2xi32, #cm>, index, index) -> i32
  vector.print %a : i32
  %b = func.call @at(%cmv, %c1, %c0) : (memref<3x2xi32, #cm>, index, index) -> i32
  vector.print %b : i32
  %c7 = arith.constant 7 : index
  %d = memref.reinterpret_cast %m to offset: [%c7], sizes: [3], strides: [2] : memref<12xi32> to memref<3xi32, strided<[2], offset: ?>>
  %dv = memref.cast %d : memref<3xi32, strided<[2], offset: ?>> to memref<3xi32, #dyn>
  %y = memref.load %dv[%c2] : memref<3xi32, #dyn>
  vector.print %y : i32
  memref.dealloc %m : memref<12xi32>
  return
}
// CHECK:      2
// CHECK-NEXT: 6
// CHECK-NEXT: 10
// CHECK-NEXT: 5
// CHECK-NEXT: 1
// CHECK-NEXT: 11
