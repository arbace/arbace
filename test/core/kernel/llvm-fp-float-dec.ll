; A float's decimal constants as clang writes them (a80665d's F1 on llvm-direct-cures-1223): LLVM 23's parser converts a decimal
; at the float type, rounded once to nearest ("permit inexact literals"): `float 8.000000e-01` is 0.8f, 0x3f4ccccd, and
; 1.000000059604644785390625 (above the tie between 1 and the next float) rounds up, 0x3f800001, where a double first would
; round to the tie and then to even, 1.0. The direct road had held the decimal's double for a float (fpext gave 0.8's
; 3fe999999999999a) and dc97890544 refused every inexact one; both roads round it now, the hex form beside it exact.
; bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator and by the composed path, each run's status 0, its error output
; empty and its output (llubi 23.1.5's)
;   g 3f4ccccd 3dcccccd 3f800001
;   e 3fe99999a0000000 3feccccce0000000 3ff0000020000000 3f4ccccd

target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@f = global [3 x float] [float 8.000000e-01, float 0x3FB99999A0000000, float 1.000000059604644785390625]
@.g = private constant [18 x i8] c"g %08x %08x %08x\0A\00"
@.e = private constant [23 x i8] c"e %llx %llx %llx %08x\0A\00"

declare i32 @printf(ptr, ...)

define double @widen(float %x) {
  %d = fpext float %x to double
  ret double %d
}

define i32 @main() {
  %g0 = load i32, ptr @f
  %p1 = getelementptr i32, ptr @f, i64 1
  %g1 = load i32, ptr %p1
  %p2 = getelementptr i32, ptr @f, i64 2
  %g2 = load i32, ptr %p2
  call i32 (ptr, ...) @printf(ptr @.g, i32 %g0, i32 %g1, i32 %g2)
  %w0 = call double @widen(float 8.000000e-01)
  %b0 = bitcast double %w0 to i64
  %s = fadd float 8.000000e-01, 1.000000e-01
  %ws = fpext float %s to double
  %bs = bitcast double %ws to i64
  %w2 = call double @widen(float 1.000000059604644785390625)
  %b2 = bitcast double %w2 to i64
  %i = bitcast float 8.000000e-01 to i32
  call i32 (ptr, ...) @printf(ptr @.e, i64 %b0, i64 %bs, i64 %b2, i32 %i)
  ret i32 0
}
