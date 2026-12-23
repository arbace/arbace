; Constant bitcasts of vector literals and floats written in a double's hex, in initializers (llvm-diff-1223's default round,
; constexpr seeds 3, 6, 11, 16 and 19): llvmi's lowering wrote a statement-expression for a vector literal's bitcast, no constant
; ("the address of a register place cx$u"), and threw on a float's infinity in a double's hex ("Value out of range for float").
; LLVM folds them when it reads a module, so only one written by hand holds them. bin/core-kernel llvm-composed runs it by llvmi,
; its output (lli 23.1.5's)
;   vectors 1 7fff00007fff8000 7fff3a9d ddff0080ff010100 c00000003f800000
;   floats 7f800000 ff800000 3dcccccd 7f7fffff 7fc00000
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@a = global i64 bitcast (<2 x i32> <i32 1, i32 0> to i64), align 8
@b = global i64 bitcast (<4 x i16> <i16 -32768, i16 32767, i16 0, i16 32767> to i64), align 8
@c = global <4 x i8> bitcast (<2 x i16> <i16 15005, i16 32767> to <4 x i8>), align 4
@d = global <4 x i16> bitcast (<8 x i8> <i8 0, i8 1, i8 1, i8 -1, i8 -128, i8 0, i8 -1, i8 -35> to <4 x i16>), align 8
@e = global i64 bitcast (<2 x float> <float 1.0, float -2.0> to i64), align 8
@f = global [5 x i32] [i32 bitcast (float 0x7FF0000000000000 to i32), i32 bitcast (float 0xFFF0000000000000 to i32), i32 bitcast (float 0x3FB99999A0000000 to i32), i32 bitcast (float 0x47EFFFFFE0000000 to i32), i32 bitcast (float 0x7FF8000000000000 to i32)], align 4
@.v = private constant [28 x i8] c"vectors %lx %lx %x %lx %lx\0A\00"
@.f = private constant [23 x i8] c"floats %x %x %x %x %x\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %a = load i64, ptr @a, align 8
  %b = load i64, ptr @b, align 8
  %c = load i32, ptr @c, align 4
  %d = load i64, ptr @d, align 8
  %e = load i64, ptr @e, align 8
  %r0 = call i32 (ptr, ...) @printf(ptr @.v, i64 %a, i64 %b, i32 %c, i64 %d, i64 %e)
  %f0 = load i32, ptr @f, align 4
  %f1 = load i32, ptr getelementptr ([5 x i32], ptr @f, i32 0, i32 1), align 4
  %f2 = load i32, ptr getelementptr ([5 x i32], ptr @f, i32 0, i32 2), align 4
  %f3 = load i32, ptr getelementptr ([5 x i32], ptr @f, i32 0, i32 3), align 4
  %f4 = load i32, ptr getelementptr ([5 x i32], ptr @f, i32 0, i32 4), align 4
  %r1 = call i32 (ptr, ...) @printf(ptr @.f, i32 %f0, i32 %f1, i32 %f2, i32 %f3, i32 %f4)
  ret i32 0
}
