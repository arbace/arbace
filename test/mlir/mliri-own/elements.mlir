// mliri's own test (queue 633, N8; doc/mlir/MLIRI.md §11, "S2's bugs"): vector.to_elements and memref.expand_shape of a
// rank-0 memref, two defects track S2's synthetic corpus found (vector-shape/elements.mlir, memref-views/collapse-expand.mlir).
// vector.to_elements (VectorOps.td's ToElementsOp) gives the source's elements, one result each, in row-major order, a 0-d
// vector's one element too. A rank-0 memref expanded (MemRefOps.td's ExpandShapeOp with no reassociation group) has every
// size and stride 1 (ExpandStridedMetadata.cpp's getExpandedStridedMetadata, "the special case of 0-D", run by
// -test-lower-to-llvm's expand-strided-metadata). The CHECK lines are computed by hand (Arbace's own, LICENSE.md):
//   the 2x3 vector 1..6 taken apart and made again in reverse: 6, 5, 4, 3, 2, 1;
//   the 0-d vector of 7.5: 7.5;
//   a memref<f32> holding 2.5 expanded into memref<1x1x1xf32>: rank 3, offset 0, sizes and strides [1, 1, 1], its element 2.5,
//   and 4.5 stored through the view at (0, 0, 0) is the source's element.
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_runner_utils,%mlir_c_runner_utils | \
// RUN: FileCheck %s

func.func private @printMemrefF32(memref<*xf32>) attributes { llvm.emit_c_interface }

func.func @main() {
  %v = arith.constant dense<[[1, 2, 3], [4, 5, 6]]> : vector<2x3xi32>
  %e:6 = vector.to_elements %v : vector<2x3xi32>
  %r = vector.from_elements %e#5, %e#4, %e#3, %e#2, %e#1, %e#0 : vector<6xi32>
  // CHECK: ( 6, 5, 4, 3, 2, 1 )
  vector.print %r : vector<6xi32>

  %z = arith.constant dense<7.5> : vector<f32>
  %s = vector.to_elements %z : vector<f32>
  // CHECK-NEXT: 7.5
  vector.print %s : f32

  %c0 = arith.constant 0 : index
  %m = memref.alloc() : memref<f32>
  %f = arith.constant 2.5 : f32
  memref.store %f, %m[] : memref<f32>
  %x = memref.expand_shape %m [] output_shape [1, 1, 1] : memref<f32> into memref<1x1x1xf32>
  %u = memref.cast %x : memref<1x1x1xf32> to memref<*xf32>
  // CHECK: rank = 3 offset = 0 sizes = [1, 1, 1] strides = [1, 1, 1] data =
  // CHECK-NEXT: {{\[\[\[}}2.5]]]
  call @printMemrefF32(%u) : (memref<*xf32>) -> ()

  %g = arith.constant 4.5 : f32
  memref.store %g, %x[%c0, %c0, %c0] : memref<1x1x1xf32>
  %y = memref.load %m[] : memref<f32>
  // CHECK-NEXT: 4.5
  vector.print %y : f32
  memref.dealloc %m : memref<f32>
  return
}
