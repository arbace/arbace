// mliri's own test (queue 633, N7; doc/mlir/MLIRI.md §10, "Enum attributes"): the two bugs track S's synthetic corpus found
// (its :mliri-bug rows), which no file of test/mlir/mliri-files.txt showed. index.cmp's predicate is printed in the index
// dialect's own form, `#index<cmp_predicate eq>`, the attribute's mnemonic before its keyword (mliri read the mnemonic too and
// matched no predicate: every comparison false); a complex op's fastmath flags are its attribute's keyword list, and
// `#arith.fastmath<none>` (the generic print's default) sets none (mliri read "fast" in it: contract, nnan and ninf on every
// complex op). The CHECK lines are computed by hand (Arbace's own, LICENSE.md):
//   index.cmp eq, ne, slt, sle, sgt, sge, ult, ule, ugt, uge of -1 and 2: -1 < 2 signed, 2^64 - 1 > 2 unsigned:
//   0, 1, 1, 1, 0, 0, 0, 0, 1, 1; of 3 and 3: 1, 0, 0, 1, 0, 1, 0, 1, 0, 1;
//   complex.mul (3 - 4i)(M + Mi), M the largest f32 (ComplexToStandard.cpp's MulOpConversion: re = 3M - (-4)M, im = (-4)M + 3M),
//   each product rounded to f32: 3M = inf, -4M = -inf, so re = inf - (-inf) = inf and im = -inf + inf, a NaN (1 for
//   `arith.cmpf uno`); with fastmath<contract> im = fma(3, M, (-4)M) = fma(3, M, -inf) = -inf;
//   complex.sqrt(-inf + 1i) (SqrtOpConversion's special cases, which fastmath<nnan,ninf> leaves out): a real part of -inf with
//   a finite imaginary part gives re 0 and im copysign(inf, 1), inf.
// RUN: mlir-opt %s -convert-complex-to-standard -test-lower-to-llvm | \
// RUN: mlir-runner -e entry -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s

func.func @cmps(%a: index, %b: index) -> vector<10xi1> {
  %0 = index.cmp eq(%a, %b)
  %1 = index.cmp ne(%a, %b)
  %2 = index.cmp slt(%a, %b)
  %3 = index.cmp sle(%a, %b)
  %4 = index.cmp sgt(%a, %b)
  %5 = index.cmp sge(%a, %b)
  %6 = index.cmp ult(%a, %b)
  %7 = index.cmp ule(%a, %b)
  %8 = index.cmp ugt(%a, %b)
  %9 = index.cmp uge(%a, %b)
  %v = vector.from_elements %0, %1, %2, %3, %4, %5, %6, %7, %8, %9 : vector<10xi1>
  return %v : vector<10xi1>
}

func.func @entry() {
  // CHECK: ( 0, 1, 1, 1, 0, 0, 0, 0, 1, 1 )
  // CHECK-NEXT: ( 1, 0, 0, 1, 0, 1, 0, 1, 0, 1 )
  %m1 = index.constant -1
  %c2 = index.constant 2
  %c3 = index.constant 3
  %v1 = func.call @cmps(%m1, %c2) : (index, index) -> vector<10xi1>
  vector.print %v1 : vector<10xi1>
  %v2 = func.call @cmps(%c3, %c3) : (index, index) -> vector<10xi1>
  vector.print %v2 : vector<10xi1>

  // CHECK-NEXT: inf
  // CHECK-NEXT: 1
  // CHECK-NEXT: -inf
  %three = arith.constant 3.0 : f32
  %mfour = arith.constant -4.0 : f32
  %max = arith.constant 3.40282347e+38 : f32
  %a = complex.create %three, %mfour : complex<f32>
  %b = complex.create %max, %max : complex<f32>
  %p = complex.mul %a, %b : complex<f32>
  %pre = complex.re %p : complex<f32>
  %pim = complex.im %p : complex<f32>
  %pnan = arith.cmpf uno, %pim, %pim : f32
  vector.print %pre : f32
  vector.print %pnan : i1
  %q = complex.mul %a, %b fastmath<contract> : complex<f32>
  %qim = complex.im %q : complex<f32>
  vector.print %qim : f32

  // CHECK-NEXT: 0
  // CHECK-NEXT: inf
  %ninf = arith.constant 0xFF800000 : f32
  %one = arith.constant 1.0 : f32
  %z = complex.create %ninf, %one : complex<f32>
  %s = complex.sqrt %z : complex<f32>
  %sre = complex.re %s : complex<f32>
  %sim = complex.im %s : complex<f32>
  vector.print %sre : f32
  vector.print %sim : f32
  return
}
