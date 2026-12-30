// The one NaN of the FNUZ formats is the byte 0x80, minus zero's: read, it is a NaN without a sign (APFloat::convert,
// llvm/lib/Support/APFloat.cpp:2539-2543 at llvmorg-23.1.5), from a bitcast byte, a constant and arith.extf alike; the numbers
// with the top bit set keep their sign, and f8E4M3FN's NaN, its code all ones below the sign, does too (doc/core/SPEC.md §35)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %b = arith.constant dense<[-128, -1, -127, 127]> : vector<4xi8>
  // CHECK: ( nan, -240, -0.000976562, 240 )
  %0 = arith.bitcast %b : vector<4xi8> to vector<4xf8E4M3FNUZ>
  vector.print %0 : vector<4xf8E4M3FNUZ>
  // CHECK-NEXT: ( nan, -57344, -7.62939e-06, 57344 )
  %1 = arith.bitcast %b : vector<4xi8> to vector<4xf8E5M2FNUZ>
  vector.print %1 : vector<4xf8E5M2FNUZ>
  // CHECK-NEXT: ( nan, -30, -0.00012207, 30 )
  %2 = arith.bitcast %b : vector<4xi8> to vector<4xf8E4M3B11FNUZ>
  vector.print %2 : vector<4xf8E4M3B11FNUZ>
  // CHECK-NEXT: ( -0, -nan, -0.00195312, nan )
  %3 = arith.bitcast %b : vector<4xi8> to vector<4xf8E4M3FN>
  vector.print %3 : vector<4xf8E4M3FN>
  // widened to f32: the quiet NaN 0x7FC00000, and -240
  // CHECK-NEXT: ( 2143289344, -1016070144, -1166016512, 1131413504 )
  %4 = arith.extf %0 : vector<4xf8E4M3FNUZ> to vector<4xf32>
  %5 = arith.bitcast %4 : vector<4xf32> to vector<4xi32>
  vector.print %5 : vector<4xi32>
  // the constants, folded by the lowering
  // CHECK-NEXT: ( nan, -240 )
  %6 = arith.constant dense<[0x80, -240.0]> : vector<2xf8E4M3FNUZ>
  vector.print %6 : vector<2xf8E4M3FNUZ>
  // CHECK-NEXT: ( nan, -57344 )
  %7 = arith.constant dense<[0x80, -57344.0]> : vector<2xf8E5M2FNUZ>
  vector.print %7 : vector<2xf8E5M2FNUZ>
  // and back: the byte 0x80 again
  // CHECK-NEXT: ( -128, -1 )
  %8 = arith.bitcast %6 : vector<2xf8E4M3FNUZ> to vector<2xi8>
  vector.print %8 : vector<2xi8>
  return
}
