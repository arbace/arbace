// mliri's own test (queue 633, N7; doc/mlir/MLIRI.md §10, "vector.mask"): vector.mask (VectorOps.td's MaskOp) around each
// of the maskable ops (MaskableOpInterface) the corpus's programs and the pin's lowerings mask, which no file of
// test/mlir/mliri-files.txt has outside ArmSME's tiles: transfer_read (the mask its own, the padding in the masked-off lanes),
// transfer_write (masked-off lanes not written), reduction (the active lanes folded into the accumulator, or into the kind's
// neutral value: ConvertVectorToLLVM.cpp's MaskedReductionOpConversion; maximumf and minimumf the plain reduction of the lanes
// with the masked-off ones made the mask's neutral value, lowerMaskedReductionWithRegular), multi_reduction (masked-off lanes
// add nothing), contract (masked-off points of the iteration space add nothing), outerproduct (masked-off lanes the
// accumulator's, without one the product: LowerVectorContract.cpp's OuterProductOpLowering), gather (the vector.mask's mask
// and zeros, LowerVectorMask.cpp's MaskedGatherOpPattern), and an empty vector.mask. The CHECK lines are computed by hand
// (Arbace's own, LICENSE.md):
//   %buf after the write of 1..8: the read under the mask of 5 lanes is 1..5, then the padding -1;
//   the write of 10, 20, ..., 80 under the mask of 3 lanes: 10, 20, 30, then 4..8 as they were;
//   add over the 5 first lanes of 1..8: 15, with the accumulator 100: 115; mul over 4: 1 * 2 * 3 * 4 = 24;
//   maxsi over 1, 2, 3 (the others INT_MIN): 3; minsi over no lane: INT_MAX, 2147483647; and over no lane: all ones, -1;
//   maximumf of -5 and seven masked-off lanes made -(the smallest denormal), 1.40129846e-45: that, printed with printF32's
//   6 digits, -1.4013e-45; minimumf over no lane: the largest f32, 3.40282347e+38, printed 3.40282e+38;
//   multi_reduction <add> of [[1, 2, 3], [4, 5, 6]] along dimension 1 under the mask 2x2: 1 + 2 = 3, 4 + 5 = 9;
//   contract of [[1, 2], [3, 4]] and (1, 1) into (10, 20), the iteration space (i, k) masked to k = 0: 10 + 1 = 11,
//   20 + 3 = 23;
//   outerproduct of (1, 2) and (1, 2, 3) with the accumulator 10 under the mask 1x2: row 0 10 + 1, 10 + 2, then 10;
//   row 1 all 10; without an accumulator the product in every lane: (1, 2, 3), (2, 4, 6);
//   gather of %buf (10, 20, 30, 4, 5, 6, 7, 8) at 7, 6, 5, 4 under the mask of 2 lanes: 8, 7, 0, 0 (no passthru: mlir-opt's
//   MaskOp::verify, VectorOps.cpp:7983-7985, refuses the one on a gather this file held until mlir-verify-road-1224);
//   an empty vector.mask yields its value: 1..8.
// RUN: mlir-opt %s -lower-vector-mask -test-lower-to-llvm | \
// RUN: mlir-runner -e entry -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s

func.func @entry() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c2 = arith.constant 2 : index
  %c3 = arith.constant 3 : index
  %c4 = arith.constant 4 : index
  %c5 = arith.constant 5 : index
  %pad = arith.constant -1.0 : f32
  %v8 = arith.constant dense<[1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0]> : vector<8xf32>
  %w8 = arith.constant dense<[10.0, 20.0, 30.0, 40.0, 50.0, 60.0, 70.0, 80.0]> : vector<8xf32>
  %i8 = arith.constant dense<[1, 2, 3, 4, 5, 6, 7, 8]> : vector<8xi32>
  %n8 = arith.constant dense<[-5.0, -7.0, -2.0, -3.0, -4.0, -6.0, -8.0, -9.0]> : vector<8xf32>
  %m0 = vector.create_mask %c0 : vector<8xi1>
  %m1 = vector.create_mask %c1 : vector<8xi1>
  %m3 = vector.create_mask %c3 : vector<8xi1>
  %m4 = vector.create_mask %c4 : vector<8xi1>
  %m5 = vector.create_mask %c5 : vector<8xi1>
  %buf = memref.alloc() : memref<8xf32>
  vector.transfer_write %v8, %buf[%c0] : vector<8xf32>, memref<8xf32>

  // CHECK: ( 1, 2, 3, 4, 5, -1, -1, -1 )
  %r1 = vector.mask %m5 { vector.transfer_read %buf[%c0], %pad : memref<8xf32>, vector<8xf32> } : vector<8xi1> -> vector<8xf32>
  vector.print %r1 : vector<8xf32>

  // CHECK-NEXT: ( 10, 20, 30, 4, 5, 6, 7, 8 )
  vector.mask %m3 { vector.transfer_write %w8, %buf[%c0] : vector<8xf32>, memref<8xf32> } : vector<8xi1>
  %r2 = vector.transfer_read %buf[%c0], %pad : memref<8xf32>, vector<8xf32>
  vector.print %r2 : vector<8xf32>

  // CHECK-NEXT: 15
  // CHECK-NEXT: 115
  // CHECK-NEXT: 24
  %f100 = arith.constant 100.0 : f32
  %s1 = vector.mask %m5 { vector.reduction <add>, %v8 : vector<8xf32> into f32 } : vector<8xi1> -> f32
  vector.print %s1 : f32
  %s2 = vector.mask %m5 { vector.reduction <add>, %v8, %f100 : vector<8xf32> into f32 } : vector<8xi1> -> f32
  vector.print %s2 : f32
  %s3 = vector.mask %m4 { vector.reduction <mul>, %v8 : vector<8xf32> into f32 } : vector<8xi1> -> f32
  vector.print %s3 : f32

  // CHECK-NEXT: 3
  // CHECK-NEXT: 2147483647
  // CHECK-NEXT: -1
  %s4 = vector.mask %m3 { vector.reduction <maxsi>, %i8 : vector<8xi32> into i32 } : vector<8xi1> -> i32
  vector.print %s4 : i32
  %s5 = vector.mask %m0 { vector.reduction <minsi>, %i8 : vector<8xi32> into i32 } : vector<8xi1> -> i32
  vector.print %s5 : i32
  %s6 = vector.mask %m0 { vector.reduction <and>, %i8 : vector<8xi32> into i32 } : vector<8xi1> -> i32
  vector.print %s6 : i32

  // CHECK-NEXT: -1.4013e-45
  // CHECK-NEXT: 3.40282e+38
  %s7 = vector.mask %m1 { vector.reduction <maximumf>, %n8 : vector<8xf32> into f32 } : vector<8xi1> -> f32
  vector.print %s7 : f32
  %s8 = vector.mask %m0 { vector.reduction <minimumf>, %v8 : vector<8xf32> into f32 } : vector<8xi1> -> f32
  vector.print %s8 : f32

  // CHECK-NEXT: ( 3, 9 )
  %v23 = arith.constant dense<[[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]]> : vector<2x3xf32>
  %z2 = arith.constant dense<0.0> : vector<2xf32>
  %mr = vector.create_mask %c2, %c2 : vector<2x3xi1>
  %r3 = vector.mask %mr { vector.multi_reduction <add>, %v23, %z2 [1] : vector<2x3xf32> to vector<2xf32> } : vector<2x3xi1> -> vector<2xf32>
  vector.print %r3 : vector<2xf32>

  // CHECK-NEXT: ( 11, 23 )
  %a22 = arith.constant dense<[[1.0, 2.0], [3.0, 4.0]]> : vector<2x2xf32>
  %x2 = arith.constant dense<1.0> : vector<2xf32>
  %acc2 = arith.constant dense<[10.0, 20.0]> : vector<2xf32>
  %mc = vector.create_mask %c2, %c1 : vector<2x2xi1>
  %r4 = vector.mask %mc {
    vector.contract {indexing_maps = [affine_map<(i, k) -> (i, k)>, affine_map<(i, k) -> (k)>, affine_map<(i, k) -> (i)>],
                     iterator_types = ["parallel", "reduction"], kind = #vector.kind<add>}
      %a22, %x2, %acc2 : vector<2x2xf32>, vector<2xf32> into vector<2xf32>
  } : vector<2x2xi1> -> vector<2xf32>
  vector.print %r4 : vector<2xf32>

  // CHECK-NEXT: ( ( 11, 12, 10 ), ( 10, 10, 10 ) )
  // CHECK-NEXT: ( ( 1, 2, 3 ), ( 2, 4, 6 ) )
  %p2 = arith.constant dense<[1.0, 2.0]> : vector<2xf32>
  %p3 = arith.constant dense<[1.0, 2.0, 3.0]> : vector<3xf32>
  %acc23 = arith.constant dense<10.0> : vector<2x3xf32>
  %mo = vector.create_mask %c1, %c2 : vector<2x3xi1>
  %r5 = vector.mask %mo { vector.outerproduct %p2, %p3, %acc23 : vector<2xf32>, vector<3xf32> } : vector<2x3xi1> -> vector<2x3xf32>
  vector.print %r5 : vector<2x3xf32>
  %r6 = vector.mask %mo { vector.outerproduct %p2, %p3 : vector<2xf32>, vector<3xf32> } : vector<2x3xi1> -> vector<2x3xf32>
  vector.print %r6 : vector<2x3xf32>

  // CHECK-NEXT: ( 8, 7, 0, 0 )
  %idx = arith.constant dense<[7, 6, 5, 4]> : vector<4xi32>
  %t4 = arith.constant dense<true> : vector<4xi1>
  %pt = arith.constant dense<[-1.0, -2.0, -3.0, -4.0]> : vector<4xf32>
  %mg = vector.create_mask %c2 : vector<4xi1>
  %r7 = vector.mask %mg { vector.gather %buf[%c0] [%idx], %t4, %pt : memref<8xf32>, vector<4xi32>, vector<4xi1>, vector<4xf32> into vector<4xf32> } : vector<4xi1> -> vector<4xf32>
  vector.print %r7 : vector<4xf32>

  // CHECK-NEXT: ( 1, 2, 3, 4, 5, 6, 7, 8 )
  %r8 = vector.mask %m3 { vector.yield %v8 : vector<8xf32> } : vector<8xi1> -> vector<8xf32>
  vector.print %r8 : vector<8xf32>

  memref.dealloc %buf : memref<8xf32>
  return
}
