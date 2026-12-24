; ci's classification natives called with an x86_fp80 (x87-inf-1224): clang's call of a builtin it does not know, declared
; implicitly (torture-execute/pr39228.c's `call i32 (x86_fp80, ...) @__builtin_isinfl`), each answering as the builtin called
; directly answers of the value. The natives read a double, which an x86_fp80 argument does not have: every value answered as
; 0.0. Each line one value (+inf, -inf, NaN, -NaN, 1, -max, a subnormal, 0, -0): isnanl isinfl isinf_sign finitel isnormal
; signbitl fpclassify(0..4) isunordered(x, 1.0); its output
;   0 0 1 1 0 0 0 1 0
;   1 0 1 -1 0 0 1 1 0
;   2 1 0 0 0 0 0 0 1
;   3 1 0 0 0 0 1 0 1
;   4 0 0 0 1 1 0 2 0
;   5 0 0 0 1 1 1 2 0
;   6 0 0 0 1 0 0 3 0
;   7 0 0 0 1 0 0 4 0
;   8 0 0 0 1 0 1 4 0
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@v = global [9 x x86_fp80] [x86_fp80 0xK7FFF8000000000000000, x86_fp80 0xKFFFF8000000000000000, x86_fp80 0xK7FFFC000000000000000,
                            x86_fp80 0xKFFFFC000000000000000, x86_fp80 0xK3FFF8000000000000000, x86_fp80 0xKFFFEFFFFFFFFFFFFFFFF,
                            x86_fp80 0xK00004000000000000000, x86_fp80 0xK00000000000000000000, x86_fp80 0xK80000000000000000000], align 16
@.f = private constant [28 x i8] c"%d %d %d %d %d %d %d %d %d\0A\00"

declare i32 @printf(ptr, ...)
declare i32 @__builtin_isnanl(...)
declare i32 @__builtin_isinfl(...)
declare i32 @__builtin_isinf_sign(...)
declare i32 @__builtin_finitel(...)
declare i32 @__builtin_isnormal(...)
declare i32 @__builtin_signbitl(...)
declare i32 @__builtin_fpclassify(...)
declare i32 @__builtin_isunordered(...)

define i32 @main() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %n, %loop ]
  %p = getelementptr [9 x x86_fp80], ptr @v, i64 0, i64 %i
  %x = load x86_fp80, ptr %p, align 16
  %a = call i32 (x86_fp80, ...) @__builtin_isnanl(x86_fp80 noundef %x)
  %b = call i32 (x86_fp80, ...) @__builtin_isinfl(x86_fp80 noundef %x)
  %c = call i32 (x86_fp80, ...) @__builtin_isinf_sign(x86_fp80 noundef %x)
  %d = call i32 (x86_fp80, ...) @__builtin_finitel(x86_fp80 noundef %x)
  %e = call i32 (x86_fp80, ...) @__builtin_isnormal(x86_fp80 noundef %x)
  %f = call i32 (x86_fp80, ...) @__builtin_signbitl(x86_fp80 noundef %x)
  %s = icmp ne i32 %f, 0
  %g = zext i1 %s to i32
  %h = call i32 (i32, i32, i32, i32, i32, x86_fp80, ...) @__builtin_fpclassify(i32 0, i32 1, i32 2, i32 3, i32 4, x86_fp80 noundef %x)
  %u = call i32 (x86_fp80, double, ...) @__builtin_isunordered(x86_fp80 noundef %x, double 1.0)
  %k = trunc i64 %i to i32
  %r = call i32 (ptr, ...) @printf(ptr @.f, i32 %k, i32 %a, i32 %b, i32 %c, i32 %d, i32 %e, i32 %g, i32 %h, i32 %u)
  %n = add i64 %i, 1
  %z = icmp eq i64 %n, 9
  br i1 %z, label %done, label %loop
done:
  ret i32 0
}
