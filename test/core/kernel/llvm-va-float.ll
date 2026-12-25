; A float among the variadic arguments of the IR, which clang writes for a class's eightbyte, `struct { long a; float b; }`
; (c-va-align-cx-1224): its four bytes, where C's promotion had made a double of it and va_arg read that one's lower half.
; bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator and by the composed path; its output (lli 23.1.5's)
;   1 2.5 3.5 4.5 0.1 0.1 7
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%V = type { i32, i32, ptr, ptr }

@f = private constant [22 x i8] c"%ld %g %g %g %g %g %d\00", align 16
@n = private constant [2 x i8] c"\0A\00"

define void @g(i32 %z, ...) {
  %ap = alloca %V, align 16
  call void @llvm.va_start.p0(ptr %ap)
  %a = va_arg ptr %ap, i64
  %b = va_arg ptr %ap, float
  %c = va_arg ptr %ap, float
  %d = va_arg ptr %ap, double
  %e = va_arg ptr %ap, float
  %h = va_arg ptr %ap, double
  %i = va_arg ptr %ap, i32
  call void @llvm.va_end.p0(ptr %ap)
  %b1 = fpext float %b to double
  %c1 = fpext float %c to double
  %e1 = fpext float %e to double
  %s = call i32 (ptr, ...) @printf(ptr @f, i64 %a, double %b1, double %c1, double %d, double %e1, double %h, i32 %i)
  %t = call i32 (ptr, ...) @printf(ptr @n)
  ret void
}

define float @half(float %x) {
  %r = fmul float %x, 5.000000e-01
  ret float %r
}

define i32 @main() {
  %x = call float @half(float 7.000000e+00)
  call void (i32, ...) @g(i32 0, i64 1, float 2.500000e+00, float %x, double 4.500000e+00, float 0x3FB99999A0000000, double 1.000000e-01, i32 7)
  ret i32 0
}

declare void @llvm.va_start.p0(ptr)
declare void @llvm.va_end.p0(ptr)
declare i32 @printf(ptr, ...)
