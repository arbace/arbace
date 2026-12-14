// mliri's own test (queue 633, N4; doc/mlir/MLIRI.md §4, "complex"): the complex ops as -convert-complex-to-standard
// lowers them (ComplexToStandard.cpp and ComplexCommon/DivisionConverter.cpp at llvmorg-23.1.5), each pattern's arith and
// math ops on the element type with its special cases; -convert-math-to-libm then makes the math ops the C library's calls
// (expm1 and log1p too, which -convert-math-to-llvm would make exp(x) - 1 and log(1 + x)), as mliri's kernels are. The CHECK
// lines are computed by hand (Arbace's own, LICENSE.md): the mathematical values by CPython's cmath printed as %g (exp(710)'s
// by decimal: exp(710) sqrt(1/2) = 1.57967e+308); where the lowering's formula is not the mathematical value, it is reasoned.
// The range handling, which Go's math/cmplx (mliri before N4; the control complex-naive, mliridriver --complex-naive,
// test/mlir/controls-eval.edn) does not have, so that the control must fail this file:
//   exp(710 + i pi/4): exp(710) overflows f64; ExpOpConversion's exp(x/2) cos(y) exp(x/2) is finite (math/cmplx: inf).
//   expm1(1e-15): expm1(a) cos(b) + cosm1(b) is 1e-15 (exp(z) - 1: 1.11022e-15, 1 + 1e-15 rounded).
//   log1p(1e-15): log1p of the real part when 1 + re > |im|, 1e-15 (log(1 + z): 1.11022e-15).
//   tanh(400 + i): expm1(800) overflows, the select's limit copysign(1, re) = 1, the imaginary part 4 cos 1 sin 1 / inf = 0
//   (math/cmplx: sinh(800) / (cosh(800) + cos 2) = inf / inf, nan).
//   tan(1 + 400i) = -i tanh(-400 + i): ( 0, 1 ).
//   (1e300 + 1e300 i) / (1e300 + 1e300 i): Smith's range reduction (the pass's default complex-range, improved) gives
//   ( 1, 0 ); the algebraic formula (complex-range basic) squares the denominator's parts, inf, and gives nan (the
//   control complex-range-basic, mliridriver --complex-range basic, must fail this file).
// The formulas' own values:
//   sqrt(-4): |z|^(1/2) (cos, sin) of atan2(0, -4) / 2 = pi/2 in f64, cos(pi/2) = 6.12323e-17, so the real part is
//   2 cos(pi/2) = 1.22465e-16, not 0; in f32 atan2f(0, -4) / 2 = 1.5707963705062866, cosf of it -4.37114e-08, times 2:
//   -8.74228e-08.
//   pow(1 + i, 2): |z|^2 = 2.0000000000000004, q = 2 atan2(1, 1) = pi/2: the real part 2.0000000000000004 cos(pi/2) =
//   1.22465e-16, the imaginary 2.
// RUN: mlir-opt %s --convert-complex-to-standard --convert-math-to-libm -test-lower-to-llvm | \
// RUN: mlir-runner -e entry -entry-point-result=void  \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s

func.func @show(%z: complex<f64>) {
  %re = complex.re %z : complex<f64>
  %im = complex.im %z : complex<f64>
  %v = vector.from_elements %re, %im : vector<2xf64>
  vector.print %v : vector<2xf64>
  return
}

func.func @show32(%z: complex<f32>) {
  %re = complex.re %z : complex<f32>
  %im = complex.im %z : complex<f32>
  %v = vector.from_elements %re, %im : vector<2xf32>
  vector.print %v : vector<2xf32>
  return
}

func.func @entry() {
  // CHECK: ( 1.57967e+308, 1.57967e+308 )
  %e0 = complex.constant [710.0 : f64, 0.78539816339744828 : f64] : complex<f64>
  %e1 = complex.exp %e0 : complex<f64>
  call @show(%e1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1e-15, 0 )
  %m0 = complex.constant [1.0e-15 : f64, 0.0 : f64] : complex<f64>
  %m1 = complex.expm1 %m0 : complex<f64>
  call @show(%m1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1e-15, 0 )
  %l1 = complex.log1p %m0 : complex<f64>
  call @show(%l1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1, 0 )
  %t0 = complex.constant [400.0 : f64, 1.0 : f64] : complex<f64>
  %t1 = complex.tanh %t0 : complex<f64>
  call @show(%t1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 0, 1 )
  %u0 = complex.constant [1.0 : f64, 400.0 : f64] : complex<f64>
  %u1 = complex.tan %u0 : complex<f64>
  call @show(%u1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1, 0 )
  %d0 = complex.constant [1.0e300 : f64, 1.0e300 : f64] : complex<f64>
  %d1 = complex.div %d0, %d0 : complex<f64>
  call @show(%d1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1, 3 )
  %q0 = complex.constant [4.0 : f64, 2.0 : f64] : complex<f64>
  %q1 = complex.constant [1.0 : f64, -1.0 : f64] : complex<f64>
  %q2 = complex.div %q0, %q1 : complex<f64>
  call @show(%q2) : (complex<f64>) -> ()
  // CHECK-NEXT: ( inf, inf )
  %z0 = complex.constant [1.0 : f64, 2.0 : f64] : complex<f64>
  %zz = complex.constant [0.0 : f64, 0.0 : f64] : complex<f64>
  %z1 = complex.div %z0, %zz : complex<f64>
  call @show(%z1) : (complex<f64>) -> ()

  %a = complex.constant [3.0 : f64, 4.0 : f64] : complex<f64>
  %b = complex.constant [1.0 : f64, 2.0 : f64] : complex<f64>
  // CHECK-NEXT: ( 1.60944, 0.927295 )
  %r0 = complex.log %a : complex<f64>
  call @show(%r0) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 3.16578, 1.9596 )
  %r1 = complex.sin %b : complex<f64>
  call @show(%r1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 2.03272, -3.0519 )
  %r2 = complex.cos %b : complex<f64>
  call @show(%r2) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 0.0338128, 1.01479 )
  %r3 = complex.tan %b : complex<f64>
  call @show(%r3) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1.16674, -0.243458 )
  %r4 = complex.tanh %b : complex<f64>
  call @show(%r4) : (complex<f64>) -> ()
  // CHECK-NEXT: ( -1.1312, 2.47173 )
  %r5 = complex.exp %b : complex<f64>
  call @show(%r5) : (complex<f64>) -> ()
  // CHECK-NEXT: ( -2.1312, 2.47173 )
  %r6 = complex.expm1 %b : complex<f64>
  call @show(%r6) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1.03972, 0.785398 )
  %r7 = complex.log1p %b : complex<f64>
  call @show(%r7) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 0.4, -0.2 )
  %r8 = complex.rsqrt %a : complex<f64>
  call @show(%r8) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 0.6, 0.8 )
  %r9 = complex.sign %a : complex<f64>
  call @show(%r9) : (complex<f64>) -> ()
  // CHECK-NEXT: 5
  %ab = complex.abs %a : complex<f64>
  vector.print %ab : f64
  // CHECK-NEXT: 0.927295
  %an = complex.angle %a : complex<f64>
  vector.print %an : f64
  // CHECK-NEXT: ( 0.553574, 0.402359 )
  %y = complex.constant [1.0 : f64, 1.0 : f64] : complex<f64>
  %x = complex.constant [2.0 : f64, 0.0 : f64] : complex<f64>
  %at = complex.atan2 %y, %x : complex<f64>
  call @show(%at) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1.22465e-16, 2 )
  %s0 = complex.constant [-4.0 : f64, 0.0 : f64] : complex<f64>
  %s1 = complex.sqrt %s0 : complex<f64>
  call @show(%s1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1.22465e-16, 2 )
  %two = complex.constant [2.0 : f64, 0.0 : f64] : complex<f64>
  %p0 = complex.pow %y, %two : complex<f64>
  call @show(%p0) : (complex<f64>) -> ()
  // CHECK-NEXT: ( -2, 2 )
  %c3 = arith.constant 3 : i32
  %p1 = complex.powi %y, %c3 : complex<f64>, i32
  call @show(%p1) : (complex<f64>) -> ()
  // CHECK-NEXT: ( 1, -2 )
  %cj = complex.conj %b : complex<f64>
  call @show(%cj) : (complex<f64>) -> ()
  // CHECK-NEXT: ( -1, -2 )
  %ng = complex.neg %b : complex<f64>
  call @show(%ng) : (complex<f64>) -> ()
  // CHECK-NEXT: 1
  %eq = complex.eq %b, %b : complex<f64>
  vector.print %eq : i1
  // CHECK-NEXT: 0
  %ne = complex.neq %b, %b : complex<f64>
  vector.print %ne : i1

  // CHECK-NEXT: ( -8.74228e-08, 2 )
  %f0 = complex.constant [-4.0 : f32, 0.0 : f32] : complex<f32>
  %f1 = complex.sqrt %f0 : complex<f32>
  call @show32(%f1) : (complex<f32>) -> ()
  // CHECK-NEXT: ( 1.60944, 0.927295 )
  %g0 = complex.constant [3.0 : f32, 4.0 : f32] : complex<f32>
  %g1 = complex.log %g0 : complex<f32>
  call @show32(%g1) : (complex<f32>) -> ()
  return
}
