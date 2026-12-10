// RUN: mlir-opt %s -test-math-polynomial-approximation | FileCheck %s

// Arbace's own case (queue 633, D-math): the PatternApplicator's order on a tie. ErfPolynomialApproximation matches f16
// and f32 (PolynomialApproximation.cpp's ErfPolynomialApproximation::matchAndRewrite), and so does ReuseF32Expansion<ErfOp>
// for f16; both have benefit 1, and populateMathPolynomialApproximationPatterns adds the f32 expansions first
// (populateMathF32ExpansionPatterns, then the approximations), so the applicator (a stable sort by benefit) takes the
// expansion: f16's erf is extended to f32, approximated in f32 and truncated back, no f16 arithmetic.

// CHECK-LABEL: func @erf_f16
// CHECK-SAME:    (%[[ARG:.*]]: f16) -> f16
// CHECK-NOT:     math.erf
// CHECK:         %[[EXT:.*]] = arith.extf %[[ARG]] : f16 to f32
// CHECK-NOT:     math.erf
// CHECK-NOT:     : f16
// CHECK:         %[[TRUNC:.*]] = arith.truncf %{{.*}} : f32 to f16
// CHECK-NEXT:    return %[[TRUNC]] : f16
func.func @erf_f16(%arg0: f16) -> f16 {
  %0 = math.erf %arg0 : f16
  return %0 : f16
}
