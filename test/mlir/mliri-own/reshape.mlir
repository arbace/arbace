// mliri's own test (queue 633, N7; doc/mlir/MLIRI.md §10, "R2's two gaps"): memref.reshape and the runtime function
// printMemrefVector4x4xf32, the two gaps track R2's mlir-runner check found (mlir-runner/memref-reshape.mlir#1,
// mlir-runner/utils.mlir#4). memref.reshape (MemRefOps.td's ReshapeOp) views the source's buffer in the shape its shape operand
// holds, with row-major strides; MemRefToLLVM.cpp's MemRefReshapeOpLowering gives a ranked result its type's static sizes and
// offset (0, the identity layout) and an unranked one the shape operand's length as its rank and the source's offset. The
// printer is RunnerUtils.h's VectorDataPrinter for Vector2D<4, 4, float>: "(" the first row, ", ", the two middle rows each
// after 2 spaces and before ", ", the last after 1 space, ")"; a row likewise with no spaces; impl::printMemRef's "Memref "
// prefix (a StridedMemRefType). The CHECK lines are computed by hand (Arbace's own, LICENSE.md), with --strict-whitespace:
//   %src = 0, 1, ..., 11 in a 3x4 memref; reshaped by the shape (2, 6): rows 0..5 and 6..11, strides [6, 1];
//   by (12) through an unranked source into an unranked result: rank 1, strides [1];
//   by (2, 2, 3), a 2x2x3 result: [[0, 1, 2], [3, 4, 5]], [[6, 7, 8], [9, 10, 11]], strides [6, 3, 1];
//   a store through the 2x6 view at (1, 2) of 100: %src's element 8, (2, 0), is 100;
//   a 1x2 memref of vector<4x4xf32>, the first the lanes 0..15 row by row, the second all -1: its print on one line (the
//   memref's last dimension), the two vectors after ", " and 2 spaces.
// RUN: mlir-opt %s -pass-pipeline="builtin.module(func.func(convert-scf-to-cf,memref-expand,convert-arith-to-llvm),finalize-memref-to-llvm,convert-func-to-llvm,convert-cf-to-llvm,reconcile-unrealized-casts)" \
// RUN: | mlir-runner -e main -entry-point-result=void \
// RUN: -shared-libs=%mlir_runner_utils,%mlir_c_runner_utils \
// RUN: | FileCheck %s --strict-whitespace

func.func private @printMemrefF32(memref<*xf32>) attributes { llvm.emit_c_interface }
func.func private @printMemrefVector4x4xf32(memref<?x?xvector<4x4xf32>>) attributes { llvm.emit_c_interface }

func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c2 = arith.constant 2 : index
  %c3 = arith.constant 3 : index
  %c4 = arith.constant 4 : index
  %c6 = arith.constant 6 : index
  %c12 = arith.constant 12 : index
  %src = memref.alloc() : memref<3x4xf32>
  scf.for %i = %c0 to %c3 step %c1 {
    scf.for %j = %c0 to %c4 step %c1 {
      %p = arith.muli %i, %c4 : index
      %v = arith.addi %p, %j : index
      %v64 = arith.index_cast %v : index to i64
      %f = arith.sitofp %v64 : i64 to f32
      memref.store %f, %src[%i, %j] : memref<3x4xf32>
    }
  }

  // CHECK: rank = 2 offset = 0 sizes = [2, 6] strides = [6, 1] data =
  // CHECK-NEXT: {{^\[\[}}0,   1,   2,   3,   4,   5], {{$}}
  // CHECK-NEXT: {{^}} [6,   7,   8,   9,   10,   11]]{{$}}
  %s26 = memref.alloc() : memref<2xindex>
  memref.store %c2, %s26[%c0] : memref<2xindex>
  memref.store %c6, %s26[%c1] : memref<2xindex>
  %r26 = memref.reshape %src(%s26) : (memref<3x4xf32>, memref<2xindex>) -> memref<2x6xf32>
  %u26 = memref.cast %r26 : memref<2x6xf32> to memref<*xf32>
  call @printMemrefF32(%u26) : (memref<*xf32>) -> ()

  // CHECK: rank = 1 offset = 0 sizes = [12] strides = [1] data =
  // CHECK-NEXT: {{^}}[0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10,  11]{{$}}
  %s12 = memref.alloc() : memref<1xindex>
  memref.store %c12, %s12[%c0] : memref<1xindex>
  %d12 = memref.cast %s12 : memref<1xindex> to memref<?xindex>
  %usrc = memref.cast %src : memref<3x4xf32> to memref<*xf32>
  %r12 = memref.reshape %usrc(%d12) : (memref<*xf32>, memref<?xindex>) -> memref<*xf32>
  call @printMemrefF32(%r12) : (memref<*xf32>) -> ()

  // CHECK: rank = 3 offset = 0 sizes = [2, 2, 3] strides = [6, 3, 1] data =
  // CHECK-NEXT: {{^\[\[\[}}0,    1,    2], {{$}}
  // CHECK-NEXT: {{^}}  [3,    4,    5]], {{$}}
  // CHECK-NEXT: {{^ \[\[}}6,    7,    8], {{$}}
  // CHECK-NEXT: {{^}}  [9,    10,    11]]]{{$}}
  %s223 = memref.alloc() : memref<3xindex>
  memref.store %c2, %s223[%c0] : memref<3xindex>
  memref.store %c2, %s223[%c1] : memref<3xindex>
  memref.store %c3, %s223[%c2] : memref<3xindex>
  %r223 = memref.reshape %src(%s223) : (memref<3x4xf32>, memref<3xindex>) -> memref<?x?x?xf32>
  %u223 = memref.cast %r223 : memref<?x?x?xf32> to memref<*xf32>
  call @printMemrefF32(%u223) : (memref<*xf32>) -> ()

  // CHECK: rank = 2 offset = 0 sizes = [3, 4] strides = [4, 1] data =
  // CHECK-NEXT: {{^\[\[}}0,   1,   2,   3], {{$}}
  // CHECK-NEXT: {{^}} [4,   5,   6,   7], {{$}}
  // CHECK-NEXT: {{^}} [100,   9,   10,   11]]{{$}}
  %h = arith.constant 100.0 : f32
  memref.store %h, %r26[%c1, %c2] : memref<2x6xf32>
  %usrc2 = memref.cast %src : memref<3x4xf32> to memref<*xf32>
  call @printMemrefF32(%usrc2) : (memref<*xf32>) -> ()

  // CHECK: Memref base@ = {{.*}} rank = 2 offset = 0 sizes = [1, 2] strides = [2, 1] data =
  // CHECK-NEXT: {{^\[\[}}((0, 1, 2, 3),   (4, 5, 6, 7),   (8, 9, 10, 11),  (12, 13, 14, 15)),   ((-1, -1, -1, -1),   (-1, -1, -1, -1),   (-1, -1, -1, -1),  (-1, -1, -1, -1))]]{{$}}
  %vs = memref.alloc() : memref<1x2xvector<4x4xf32>>
  %lanes = arith.constant dense<[[0.0, 1.0, 2.0, 3.0], [4.0, 5.0, 6.0, 7.0], [8.0, 9.0, 10.0, 11.0], [12.0, 13.0, 14.0, 15.0]]> : vector<4x4xf32>
  %m1 = arith.constant dense<-1.0> : vector<4x4xf32>
  memref.store %lanes, %vs[%c0, %c0] : memref<1x2xvector<4x4xf32>>
  memref.store %m1, %vs[%c0, %c1] : memref<1x2xvector<4x4xf32>>
  %dvs = memref.cast %vs : memref<1x2xvector<4x4xf32>> to memref<?x?xvector<4x4xf32>>
  call @printMemrefVector4x4xf32(%dvs) : (memref<?x?xvector<4x4xf32>>) -> ()

  memref.dealloc %vs : memref<1x2xvector<4x4xf32>>
  memref.dealloc %s223 : memref<3xindex>
  memref.dealloc %s12 : memref<1xindex>
  memref.dealloc %s26 : memref<2xindex>
  memref.dealloc %src : memref<3x4xf32>
  return
}
