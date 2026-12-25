// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): what the lowering to LLVM
// takes from an attribute mliri once read and dropped in silence. The CHECK lines are computed by hand (Arbace's own,
// LICENSE.md):
//   arith's rounding modes (ArithOps.td:96-127; ArithToLLVM.cpp:92-110, 158-162, 193-197: llvm.intr.experimental.constrained.*
//   in that mode), f32's bits printed: 1.0000001 (1 + 2^-23) + 1.0 is 2 + 2^-23, upward 0x40000001, downward 0x40000000
//   (canonicalize.mlir:2986-3002 folds the same); 1.0000001 - (-1.0) the same; (1 + 2^-23)^2 = 1 + 2^-22 + 2^-46, upward
//   0x3F800003, toward_zero 0x3F800002; 1 / 3 downward 0x3EAAAAAA, upward 0x3EAAAAAB; 1 + 2^-24, a tie, to_nearest_even
//   0x3F800000 and to_nearest_away 0x3F800001; in f64, 1 + 2^-60 upward 0x3FF0000000000001, downward 0x3FF0000000000000;
//   arith.truncf of 1 + 2^-30 (f64) to f32 upward 0x3F800001, to nearest 0x3F800000 (ArithToLLVM.cpp:204-210);
//   math.log1p and math.expm1 as MathToLLVM lowers them (MathToLLVM.cpp:266-329 log(1 + x), approximate-log1p's default
//   true, Passes.td:846; 201-264 exp(x) - 1; math-to-llvm.mlir:55-75, 130-160), each step rounded to f32: 1 + 1e-10 is 1, so
//   both are 0 (the C library's log1p and expm1 would give the better 1e-10); a store to a constant memref.global, undefined
//   (MemRefOps.td:1170-1173, 1202-1204) and in the lowered program a write to read-only memory, faults.
// RUN: mlir-opt %s -convert-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils | FileCheck %s
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e store_const -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s --check-prefix=STORE
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e vstore_const -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s --check-prefix=VSTORE
// RUN: mlir-opt %s -convert-to-llvm | mlir-runner -e odd -entry-point-result=void -shared-libs=%mlir_c_runner_utils | FileCheck %s --check-prefix=ODD
// RUN: mlir-opt %s -convert-to-llvm | mlir-runner -e tiny -entry-point-result=void -shared-libs=%mlir_c_runner_utils | FileCheck %s --check-prefix=TINY
// Entry odd (Arbace's own, LICENSE.md): a mode rounds the exact value once (IEEE 754 4.3): 1 - (2^-53 - 2^-77), the
// operand 0xA4FFFFFF, downward and toward_zero is 1 - 2^-24, 0x3F7FFFFF, where the double nearest, 1 - 2^-53, rounded again
// would give 1.0; 1 + (2^-52 - 2^-76), 0x257FFFFF, upward is 1 + 2^-23, 0x3F800001, the double nearest being 1 + 2^-52; subf
// of the negated operand the same; bf16's 1 - (2^-53 - 2^-61), 0xA4FF, downward 1 - 2^-8, 0x3F7F; the same in a
// vector<2xf32>, each lane once. The bits were computed by hand, and gcc 15.2 gives the same (fesetround, -frounding-math, the
// same sums in f32 and __bf16: all 19 rows alike); to_nearest_away, which C has not, is by hand alone.
// Entry tiny (Arbace's own, after the reading's probe): -2^-149 (0x80000001, the least negative subnormal) times 0.5 or
// over 2 is exactly -2^-150, halfway to -0: downward and to_nearest_away (away from zero) give -2^-149, upward -0; the same
// in bf16 and f16 (0x8001, printed as i16 -32767), and arith.truncf of -2^-150 (f64 0xB690000000000000) to f32; the
// positive mirrors (1, 1, 0) are guards. In f64: overflow by mode, a tie away from zero, -2^-1075 downward and away. The
// values are exact rationals (the reading's, on stage 0); the downward and upward products and quotients are gcc 15.2's too.

memref.global "private" constant @c : memref<2xf32> = dense<[1.0, 2.0]>

func.func @main() {
  %a = arith.constant 1.0000001 : f32
  %one = arith.constant 1.0 : f32
  %mone = arith.constant -1.0 : f32
  %three = arith.constant 3.0 : f32
  %tie = arith.constant 5.9604644775390625e-08 : f32
  %0 = arith.addf %a, %one upward : f32
  %1 = arith.addf %a, %one downward : f32
  %2 = arith.subf %a, %mone upward : f32
  %3 = arith.subf %a, %mone downward : f32
  %4 = arith.mulf %a, %a upward : f32
  %5 = arith.mulf %a, %a toward_zero : f32
  %6 = arith.divf %one, %three downward : f32
  %7 = arith.divf %one, %three upward : f32
  %8 = arith.addf %one, %tie to_nearest_even : f32
  %9 = arith.addf %one, %tie to_nearest_away : f32
  %r = vector.from_elements %0, %1, %2, %3, %4, %5, %6, %7, %8, %9 : vector<10xf32>
  %ri = arith.bitcast %r : vector<10xf32> to vector<10xi32>
  // CHECK: ( 1073741825, 1073741824, 1073741825, 1073741824, 1065353219, 1065353218, 1051372202, 1051372203, 1065353216, 1065353217 )
  vector.print %ri : vector<10xi32>
  %d1 = arith.constant 1.0 : f64
  %ds = arith.constant 8.673617379884035e-19 : f64
  %du = arith.addf %d1, %ds upward : f64
  %dd = arith.addf %d1, %ds downward : f64
  %dui = arith.bitcast %du : f64 to i64
  %ddi = arith.bitcast %dd : f64 to i64
  // CHECK-NEXT: 4607182418800017409
  vector.print %dui : i64
  // CHECK-NEXT: 4607182418800017408
  vector.print %ddi : i64
  %x = arith.constant 1.0000000009313226 : f64
  %tu = arith.truncf %x upward : f64 to f32
  %tn = arith.truncf %x : f64 to f32
  %tui = arith.bitcast %tu : f32 to i32
  %tni = arith.bitcast %tn : f32 to i32
  // CHECK-NEXT: 1065353217
  vector.print %tui : i32
  // CHECK-NEXT: 1065353216
  vector.print %tni : i32
  %e = arith.constant 1.0e-10 : f32
  %l = math.log1p %e : f32
  %m = math.expm1 %e : f32
  // CHECK-NEXT: {{^}}0{{$}}
  vector.print %l : f32
  // CHECK-NEXT: {{^}}0{{$}}
  vector.print %m : f32
  return
}

func.func @store_const() {
  %g = memref.get_global @c : memref<2xf32>
  %c0 = arith.constant 0 : index
  %f = arith.constant 5.0 : f32
  // STORE: mliri: global: a store to the constant global @c
  memref.store %f, %g[%c0] : memref<2xf32>
  return
}

func.func @vstore_const() {
  %g = memref.get_global @c : memref<2xf32>
  %c0 = arith.constant 0 : index
  %v = arith.constant dense<[5.0, 6.0]> : vector<2xf32>
  // VSTORE: mliri: global: a store to the constant global @c
  vector.store %v, %g[%c0] : memref<2xf32>, vector<2xf32>
  return
}

func.func @odd() {
  %one = arith.constant 1.0 : f32
  %n = arith.constant 0xA4FFFFFF : f32
  %p = arith.constant 0x257FFFFF : f32
  %pn = arith.constant 0x24FFFFFF : f32
  %np = arith.constant 0xA57FFFFF : f32
  %0 = arith.addf %one, %n downward : f32
  %1 = arith.addf %one, %n toward_zero : f32
  %2 = arith.addf %one, %n upward : f32
  %3 = arith.addf %one, %n to_nearest_away : f32
  %4 = arith.addf %one, %p upward : f32
  %5 = arith.addf %one, %p downward : f32
  %6 = arith.subf %one, %pn downward : f32
  %7 = arith.subf %one, %np upward : f32
  %r = vector.from_elements %0, %1, %2, %3, %4, %5, %6, %7 : vector<8xf32>
  %ri = arith.bitcast %r : vector<8xf32> to vector<8xi32>
  // ODD: ( 1065353215, 1065353215, 1065353216, 1065353216, 1065353217, 1065353216, 1065353215, 1065353217 )
  vector.print %ri : vector<8xi32>
  %b1 = arith.constant 1.0 : bf16
  %bn = arith.constant 0xA4FF : bf16
  %b0 = arith.addf %b1, %bn downward : bf16
  %b2 = arith.addf %b1, %bn upward : bf16
  %bv = vector.from_elements %b0, %b2 : vector<2xbf16>
  %bi = arith.bitcast %bv : vector<2xbf16> to vector<2xi16>
  // ODD-NEXT: ( 16255, 16256 )
  vector.print %bi : vector<2xi16>
  %vo = vector.from_elements %one, %one : vector<2xf32>
  %vy = vector.from_elements %n, %p : vector<2xf32>
  %vd = arith.addf %vo, %vy downward : vector<2xf32>
  %vu = arith.addf %vo, %vy upward : vector<2xf32>
  %vdi = arith.bitcast %vd : vector<2xf32> to vector<2xi32>
  %vui = arith.bitcast %vu : vector<2xf32> to vector<2xi32>
  // ODD-NEXT: ( 1065353215, 1065353216 )
  vector.print %vdi : vector<2xi32>
  // ODD-NEXT: ( 1065353216, 1065353217 )
  vector.print %vui : vector<2xi32>
  return
}

func.func @tiny() {
  %n = arith.constant 0x80000001 : f32
  %p = arith.constant 0x00000001 : f32
  %half = arith.constant 0.5 : f32
  %two = arith.constant 2.0 : f32
  %0 = arith.mulf %n, %half downward : f32
  %1 = arith.mulf %n, %half to_nearest_away : f32
  %2 = arith.divf %n, %two downward : f32
  %3 = arith.divf %n, %two to_nearest_away : f32
  %4 = arith.mulf %n, %half upward : f32
  %5 = arith.mulf %p, %half upward : f32
  %6 = arith.mulf %p, %half to_nearest_away : f32
  %7 = arith.divf %p, %two downward : f32
  %r = vector.from_elements %0, %1, %2, %3, %4, %5, %6, %7 : vector<8xf32>
  %ri = arith.bitcast %r : vector<8xf32> to vector<8xi32>
  // TINY: ( -2147483647, -2147483647, -2147483647, -2147483647, -2147483648, 1, 1, 0 )
  vector.print %ri : vector<8xi32>
  %bn = arith.constant 0x8001 : bf16
  %bp = arith.constant 0x0001 : bf16
  %bh = arith.constant 0.5 : bf16
  %bt = arith.constant 2.0 : bf16
  %b0 = arith.mulf %bn, %bh downward : bf16
  %b1 = arith.mulf %bn, %bh to_nearest_away : bf16
  %b2 = arith.divf %bn, %bt downward : bf16
  %b3 = arith.divf %bn, %bt to_nearest_away : bf16
  %b4 = arith.mulf %bn, %bh upward : bf16
  %b5 = arith.mulf %bp, %bh upward : bf16
  %b6 = arith.mulf %bp, %bh to_nearest_away : bf16
  %b7 = arith.divf %bp, %bt downward : bf16
  %bv = vector.from_elements %b0, %b1, %b2, %b3, %b4, %b5, %b6, %b7 : vector<8xbf16>
  %bi = arith.bitcast %bv : vector<8xbf16> to vector<8xi16>
  // TINY-NEXT: ( -32767, -32767, -32767, -32767, -32768, 1, 1, 0 )
  vector.print %bi : vector<8xi16>
  %hn = arith.constant 0x8001 : f16
  %hp = arith.constant 0x0001 : f16
  %hh = arith.constant 0.5 : f16
  %ht = arith.constant 2.0 : f16
  %h0 = arith.mulf %hn, %hh downward : f16
  %h1 = arith.mulf %hn, %hh to_nearest_away : f16
  %h2 = arith.divf %hn, %ht downward : f16
  %h3 = arith.divf %hn, %ht to_nearest_away : f16
  %h4 = arith.mulf %hn, %hh upward : f16
  %h5 = arith.mulf %hp, %hh upward : f16
  %h6 = arith.mulf %hp, %hh to_nearest_away : f16
  %h7 = arith.divf %hp, %ht downward : f16
  %hv = vector.from_elements %h0, %h1, %h2, %h3, %h4, %h5, %h6, %h7 : vector<8xf16>
  %hi = arith.bitcast %hv : vector<8xf16> to vector<8xi16>
  // TINY-NEXT: ( -32767, -32767, -32767, -32767, -32768, 1, 1, 0 )
  vector.print %hi : vector<8xi16>
  %t = arith.constant 0xB690000000000000 : f64
  %tp = arith.constant 0x3690000000000000 : f64
  %t1 = arith.truncf %t downward : f64 to f32
  %t2 = arith.truncf %t to_nearest_away : f64 to f32
  %t3 = arith.truncf %t upward : f64 to f32
  %t4 = arith.truncf %tp upward : f64 to f32
  %t5 = arith.truncf %tp to_nearest_away : f64 to f32
  %t6 = arith.truncf %tp downward : f64 to f32
  %tv = vector.from_elements %t1, %t2, %t3, %t4, %t5, %t6 : vector<6xf32>
  %ti = arith.bitcast %tv : vector<6xf32> to vector<6xi32>
  // TINY-NEXT: ( -2147483647, -2147483647, -2147483648, 1, 1, 0 )
  vector.print %ti : vector<6xi32>
  %mx = arith.constant 0x7FEFFFFFFFFFFFFF : f64
  %nmx = arith.constant 0xFFEFFFFFFFFFFFFF : f64
  %one = arith.constant 1.0 : f64
  %h = arith.constant 0x3CA0000000000000 : f64
  %ms = arith.constant 0x8000000000000001 : f64
  %dh = arith.constant 0.5 : f64
  %d0 = arith.addf %mx, %mx downward : f64
  %d1 = arith.addf %mx, %mx upward : f64
  %d2 = arith.addf %mx, %mx toward_zero : f64
  %d3 = arith.addf %nmx, %nmx upward : f64
  %d4 = arith.addf %one, %h to_nearest_away : f64
  %d5 = arith.mulf %ms, %dh downward : f64
  %d6 = arith.mulf %ms, %dh to_nearest_away : f64
  %dv = vector.from_elements %d0, %d1, %d2, %d3, %d4, %d5, %d6 : vector<7xf64>
  %di = arith.bitcast %dv : vector<7xf64> to vector<7xi64>
  // TINY-NEXT: ( 9218868437227405311, 9218868437227405312, 9218868437227405311, -4503599627370497, 4607182418800017409, -9223372036854775807, -9223372036854775807 )
  vector.print %di : vector<7xi64>
  return
}
