// arith's rounding modes, math.clampf's NaN and a narrow NaN's payload on the core (doc/core/SPEC.md §35)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @bits(%x: f32) {
  %i = arith.bitcast %x : f32 to i32
  vector.print %i : i32
  return
}
func.func @main() {
  %one = arith.constant 1.0 : f32
  %mone = arith.constant -1.0 : f32
  %e = arith.constant 1.0e-9 : f32
  %three = arith.constant 3.0 : f32
  %x = arith.constant 0.1 : f32
  // CHECK: 1065353217
  %0 = arith.addf %one, %e upward : f32
  func.call @bits(%0) : (f32) -> ()
  // CHECK-NEXT: 1065353216
  %1 = arith.addf %one, %e : f32
  func.call @bits(%1) : (f32) -> ()
  // CHECK-NEXT: 1065353215
  %2 = arith.subf %one, %e downward : f32
  func.call @bits(%2) : (f32) -> ()
  // CHECK-NEXT: 1051372202
  %3 = arith.divf %one, %three toward_zero : f32
  func.call @bits(%3) : (f32) -> ()
  // CHECK-NEXT: 1051372203
  %4 = arith.divf %one, %three upward : f32
  func.call @bits(%4) : (f32) -> ()
  // CHECK-NEXT: 1008981770
  %5 = arith.mulf %x, %x downward : f32
  func.call @bits(%5) : (f32) -> ()
  // CHECK-NEXT: 1008981771
  %6 = arith.mulf %x, %x upward : f32
  func.call @bits(%6) : (f32) -> ()
  // a zero sum of unlike signs is -0 when rounding down
  // CHECK-NEXT: -2147483648
  %7 = arith.addf %one, %mone downward : f32
  func.call @bits(%7) : (f32) -> ()
  // 1 + 2^-12 in f16
  // CHECK-NEXT: 15361
  %h1 = arith.constant 1.0 : f16
  %h2 = arith.constant 0.000244140625 : f16
  %h = arith.addf %h1, %h2 upward : f16
  %hi = arith.bitcast %h : f16 to i16
  vector.print %hi : i16
  // CHECK-NEXT: 15360
  %g = arith.addf %h1, %h2 : f16
  %gi = arith.bitcast %g : f16 to i16
  vector.print %gi : i16
  // minimumf(x, max) and then maximumf(.., min): a NaN stays
  // CHECK-NEXT: nan
  %n = arith.constant 0x7FC00000 : f32
  %hiv = arith.constant 2.0 : f32
  %c = math.clampf %n to [%one, %hiv] : f32
  vector.print %c : f32
  // CHECK-NEXT: 2
  %d = math.clampf %three to [%one, %hiv] : f32
  vector.print %d : f32
  // CHECK-NEXT: 32257
  %p = arith.constant 32257 : i16
  %pf = arith.bitcast %p : i16 to f16
  %pi = arith.bitcast %pf : f16 to i16
  vector.print %pi : i16
  // CHECK-NEXT: ( 0, 0 )( 1, 1 )
  %v = arith.constant dense<[0.0, 0.0]> : vector<2xf32>
  %s, %cs = math.sincos %v : vector<2xf32>
  vector.print %s : vector<2xf32> punctuation <no_punctuation>
  vector.print %cs : vector<2xf32>
  return
}
