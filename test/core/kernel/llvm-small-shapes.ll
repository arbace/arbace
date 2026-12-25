; mixed-ordinary-1225: a small vector as a call's argument and result and as an aggregate's field (clang's `<2 x float>` of a C struct of
; floats), which the direct emitter refused (direct/vector), and musl's div and ldiv called as clang calls them, their results in
; registers: the definition, C's, gives them at a hidden address (arbace.c.bridge). bin/core-kernel llvm-direct runs it, its output (lli 23.1.5's)
;   5 4 -3
;   3 5 7 11
;   -3 -2 -3 -2
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-musl"

@.f = private constant [10 x i8] c"%g %g %g\0A\00"
@.i = private constant [13 x i8] c"%d %d %d %d\0A\00"

declare i32 @printf(ptr, ...)
declare i64 @div(i32, i32)
declare { i64, i64 } @ldiv(i64, i64)

define { <2 x float>, float } @f3(<2 x float> %xy, float %z, i32 %k) noinline {
  %x = extractelement <2 x float> %xy, i64 0
  %y = extractelement <2 x float> %xy, i64 1
  %kf = sitofp i32 %k to float
  %x1 = fadd float %x, %kf
  %y1 = fmul float %y, 2.0
  %z1 = fneg float %z
  %v0 = insertelement <2 x float> poison, float %x1, i64 0
  %v1 = insertelement <2 x float> %v0, float %y1, i64 1
  %r0 = insertvalue { <2 x float>, float } poison, <2 x float> %v1, 0
  %r1 = insertvalue { <2 x float>, float } %r0, float %z1, 1
  ret { <2 x float>, float } %r1
}

define <4 x i32> @quad(<4 x i32> %a, <2 x i32> %b) noinline {
  %c = shufflevector <2 x i32> %b, <2 x i32> poison, <4 x i32> <i32 0, i32 1, i32 0, i32 1>
  %d = add <4 x i32> %a, %c
  ret <4 x i32> %d
}

define i32 @main() {
  %r = call { <2 x float>, float } @f3(<2 x float> <float 1.0, float 2.0>, float 3.0, i32 4)
  %v = extractvalue { <2 x float>, float } %r, 0
  %z = extractvalue { <2 x float>, float } %r, 1
  %x = extractelement <2 x float> %v, i64 0
  %y = extractelement <2 x float> %v, i64 1
  %xd = fpext float %x to double
  %yd = fpext float %y to double
  %zd = fpext float %z to double
  %p0 = call i32 (ptr, ...) @printf(ptr @.f, double %xd, double %yd, double %zd)
  %q = call <4 x i32> @quad(<4 x i32> <i32 1, i32 2, i32 5, i32 8>, <2 x i32> <i32 2, i32 3>)
  %q0 = extractelement <4 x i32> %q, i64 0
  %q1 = extractelement <4 x i32> %q, i64 1
  %q2 = extractelement <4 x i32> %q, i64 2
  %q3 = extractelement <4 x i32> %q, i64 3
  %p1 = call i32 (ptr, ...) @printf(ptr @.i, i32 %q0, i32 %q1, i32 %q2, i32 %q3)
  %d = call i64 @div(i32 -17, i32 5)
  %dq = trunc i64 %d to i32
  %ds = lshr i64 %d, 32
  %dr = trunc i64 %ds to i32
  %l = call { i64, i64 } @ldiv(i64 -17, i64 5)
  %lq = extractvalue { i64, i64 } %l, 0
  %lr = extractvalue { i64, i64 } %l, 1
  %lqi = trunc i64 %lq to i32
  %lri = trunc i64 %lr to i32
  %p2 = call i32 (ptr, ...) @printf(ptr @.i, i32 %dq, i32 %dr, i32 %lqi, i32 %lri)
  ret i32 0
}
