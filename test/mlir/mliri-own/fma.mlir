// mliri's own test (queue 633, N3; doc/mlir/MLIRI.md §4, "fma"): vector.fma rounds once, a*b+c computed exactly and
// rounded to the element type (llvm.intr.fmuladd after -convert-vector-to-llvm, an fma on the runner's targets), not
// through float64 then again to the type. The inputs and the CHECK lines are computed by hand (Arbace's own, LICENSE.md):
//
// f32, lane 0: a = 2^-8 (1 + 2^-15) = 0.00390636920928955078125 (0x3b800100), b = 2^-8 (1 - 2^-15) =
// 0.00390613079071044921875 (0x3b7fff00), c = 256 + 2^-15 = 256.000030517578125 (0x43800001, 256 and one f32 ulp).
// a*b = 2^-16 (1 - 2^-30) = 2^-16 - 2^-46 exactly, so a*b + c = 256 + 3*2^-16 - 2^-46.
//   Rounded once to f32 (ulp 2^-15 in [256, 512)): the neighbours are 256 + 2^-15 and 256 + 2^-14, their midpoint
//   256 + 3*2^-16; the value is 2^-46 below it, so 256 + 2^-15 (0x43800001 = 1132462081; minus 256: 2^-15 = 3.05176e-05).
//   Rounded to float64 first (ulp 2^-44 there): 2^-46 is a quarter ulp, so the double is the midpoint 256 + 3*2^-16
//   itself; rounded again to f32 it is a tie, to even: 256 + 2^-14 (0x43800002 = 1132462082; minus 256: 6.10352e-05).
//   The double rounding is wrong; the control eval-fma-twice (test/mlir/controls-eval.edn, mliridriver --fma-twice) must
//   fail this file.
// f32, lane 1: 1.5 * 2 + 0.25 = 3.25 (0x40500000 = 1078984704), exact either way.
// f64, lane 0: a = 1 + 2^-30, b = 1 - 2^-30, c = -1: a*b = 1 - 2^-60 exactly, a*b + c = -2^-60 = -8.67362e-19
//   (0xbc30000000000000 = -4886405595696988160 as an i64), representable, so the fused result; the product rounded
//   first (1 - 2^-60 is within a quarter ulp, 2^-55, of 1: 1.0) would give 0.
// f64, lane 1: 2 * 0.5 - 1 = 0.
// RUN: mlir-opt %s -test-lower-to-llvm  | \
// RUN: mlir-runner -e entry -entry-point-result=void  \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s

func.func @entry() {
  %a = arith.constant dense<[0.00390636920928955078125, 1.5]> : vector<2xf32>
  %b = arith.constant dense<[0.00390613079071044921875, 2.0]> : vector<2xf32>
  %c = arith.constant dense<[256.000030517578125, 0.25]> : vector<2xf32>
  %base = arith.constant dense<[256.0, 3.0]> : vector<2xf32>
  %r = vector.fma %a, %b, %c : vector<2xf32>
  %d = arith.subf %r, %base : vector<2xf32>
  %bits = arith.bitcast %r : vector<2xf32> to vector<2xi32>
  // CHECK: ( 256, 3.25 )
  vector.print %r : vector<2xf32>
  // CHECK-NEXT: ( 3.05176e-05, 0.25 )
  vector.print %d : vector<2xf32>
  // CHECK-NEXT: ( 1132462081, 1078984704 )
  vector.print %bits : vector<2xi32>

  %x = arith.constant dense<[1.000000000931322574615478515625, 2.0]> : vector<2xf64>
  %y = arith.constant dense<[0.999999999068677425384521484375, 0.5]> : vector<2xf64>
  %z = arith.constant dense<[-1.0, -1.0]> : vector<2xf64>
  %s = vector.fma %x, %y, %z : vector<2xf64>
  %sbits = arith.bitcast %s : vector<2xf64> to vector<2xi64>
  // CHECK-NEXT: ( -8.67362e-19, 0 )
  vector.print %s : vector<2xf64>
  // CHECK-NEXT: ( -4886405595696988160, 0 )
  vector.print %sbits : vector<2xi64>
  return
}
