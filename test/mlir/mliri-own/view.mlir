// mliri's own test (queue 633, N11; doc/mlir/MLIRI.md §14): memref.view, an i8 buffer seen as elements of another type
// (MemRefOps.td's ViewOp), as MemRefToLLVM.cpp's ViewOpLowering lowers it: the source's aligned pointer moved by the byte
// shift, the elements of the target type's size, row-major, little-endian (x86-64's and AArch64's). The CHECK lines are
// computed by hand (Arbace's own, LICENSE.md); the 16 bytes hold 1 to 16:
//   as i32 from byte 0, element 1: bytes 5 6 7 8, 0x08070605 = 134678021;
//   as ?x2 i16 from byte 4 (the size 2 an operand), element (1, 0): bytes 9 10, 0x0a09 = 2569;
//   as i8 from byte 2 (a plain view), element 2: byte 5, 5;
//   1.0 stored as f32 element 1 from byte 8: bytes 12 to 15 become 0 0 0x80 0x3f (printed as i8: 0 0 -128 63);
//   as i64 from byte 8: 9 10 11 12 0 0 0x80 0x3f, 0x3f8000000c0b0a09 = 4575657221610473993;
//   as one i128 from byte 0, loaded as vector<1xi128> and stored into a 32-byte zeroed buffer's i128 view from byte 16: its
//   first 16 bytes stay 0, its last 16 are the source's.
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_runner_utils,%mlir_c_runner_utils | \
// RUN: FileCheck %s

func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c2 = arith.constant 2 : index
  %c4 = arith.constant 4 : index
  %c8 = arith.constant 8 : index
  %c16 = arith.constant 16 : index
  %buf = memref.alloca() : memref<16xi8>
  scf.for %i = %c0 to %c16 step %c1 {
    %i1 = arith.addi %i, %c1 : index
    %v = arith.index_cast %i1 : index to i8
    memref.store %v, %buf[%i] : memref<16xi8>
  }

  %w = memref.view %buf[%c0][] : memref<16xi8> to memref<4xi32>
  %w1 = memref.load %w[%c1] : memref<4xi32>
  // CHECK: 134678021
  vector.print %w1 : i32

  %h = memref.view %buf[%c4][%c2] : memref<16xi8> to memref<?x2xi16>
  %h10 = memref.load %h[%c1, %c0] : memref<?x2xi16>
  // CHECK-NEXT: 2569
  vector.print %h10 : i16

  %b = memref.view %buf[%c2][] : memref<16xi8> to memref<4xi8>
  %b2 = memref.load %b[%c2] : memref<4xi8>
  // CHECK-NEXT: 5
  vector.print %b2 : i8

  %f = memref.view %buf[%c8][] : memref<16xi8> to memref<2xf32>
  %one = arith.constant 1.0 : f32
  memref.store %one, %f[%c1] : memref<2xf32>
  %all = vector.load %buf[%c0] : memref<16xi8>, vector<16xi8>
  // CHECK-NEXT: ( 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, -128, 63 )
  vector.print %all : vector<16xi8>

  %q = memref.view %buf[%c8][] : memref<16xi8> to memref<1xi64>
  %q0 = memref.load %q[%c0] : memref<1xi64>
  // CHECK-NEXT: 4575657221610473993
  vector.print %q0 : i64

  %dst = memref.alloca() : memref<32xi8>
  %z = arith.constant 0 : i8
  linalg.fill ins(%z : i8) outs(%dst : memref<32xi8>)
  %x = memref.view %buf[%c0][] : memref<16xi8> to memref<1xi128>
  %y = memref.view %dst[%c16][] : memref<32xi8> to memref<1xi128>
  %t = vector.load %x[%c0] : memref<1xi128>, vector<1xi128>
  vector.store %t, %y[%c0] : memref<1xi128>, vector<1xi128>
  %d0 = vector.load %dst[%c0] : memref<32xi8>, vector<16xi8>
  %d1 = vector.load %dst[%c16] : memref<32xi8>, vector<16xi8>
  // CHECK-NEXT: ( 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 )
  vector.print %d0 : vector<16xi8>
  // CHECK-NEXT: ( 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, -128, 63 )
  vector.print %d1 : vector<16xi8>
  return
}
