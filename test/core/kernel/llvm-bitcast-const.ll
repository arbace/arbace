; Constant bitcasts between a float's and an integer's bits, in initializers and operands (fault-classes-1223): the direct emission
; had written the double's eight bytes for `bitcast (float 1.0 to i32)`, the field after it overwritten, and given an integer where a
; double is meant. LLVM folds them when it reads a module, so only one written by hand holds them. bin/core-kernel llvm-direct runs
; it on ci, on CR3's evaluator and by the composed path, bin/core-kernel llvm-composed by llvmi, its output
;   fields 3f800000 11223344 c0000000 7fc00001
;   wide bff0000000000000 1.500000 0.250000
;   operands 40490fdb 400921fb54442d18 -2.500000 2.000000
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@s = global { i32, i32, i32, i32 } { i32 bitcast (float 1.0 to i32), i32 287454020, i32 bitcast (float -2.0 to i32), i32 bitcast (float bitcast (i32 2143289345 to float) to i32) }, align 4
@w = global i64 bitcast (double -1.0 to i64), align 8
@d = global double bitcast (i64 4609434218613702656 to double), align 8
@f = global [2 x float] [float bitcast (i32 1048576000 to float), float 7.0], align 4
@.fields = private constant [22 x i8] c"fields %x %08x %x %x\0A\00"
@.wide = private constant [17 x i8] c"wide %lx %f %f\0A\00\00"
@.ops = private constant [23 x i8] c"operands %x %lx %f %f\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %a = load i32, ptr @s, align 4
  %b = load i32, ptr getelementptr ({ i32, i32, i32, i32 }, ptr @s, i32 0, i32 1), align 4
  %c = load i32, ptr getelementptr ({ i32, i32, i32, i32 }, ptr @s, i32 0, i32 2), align 4
  %e = load i32, ptr getelementptr ({ i32, i32, i32, i32 }, ptr @s, i32 0, i32 3), align 4
  %r0 = call i32 (ptr, ...) @printf(ptr @.fields, i32 %a, i32 %b, i32 %c, i32 %e)
  %w = load i64, ptr @w, align 8
  %d = load double, ptr @d, align 8
  %f = load float, ptr @f, align 4
  %fd = fpext float %f to double
  %r1 = call i32 (ptr, ...) @printf(ptr @.wide, i64 %w, double %d, double %fd)
  %x = add i32 bitcast (float 0x400921FB60000000 to i32), 0
  %y = add i64 bitcast (double 0x400921FB54442D18 to i64), 0
  %z = fadd float bitcast (i32 -1071644672 to float), 0.0
  %zd = fpext float %z to double
  %r2 = call i32 (ptr, ...) @printf(ptr @.ops, i32 %x, i64 %y, double %zd, double bitcast (i64 4611686018427387904 to double))
  ret i32 0
}
