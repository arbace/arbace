; LLVM 23's spellings of a floating constant's NaNs and infinities, as its printer writes them (llvm-as and llvm-dis 23.1.5 give
; each back unchanged): `+snan(0x200000)` a signaling NaN by its payload, `+nan(0x1)` a quiet one by its payload (the fraction
; less the quiet bit), `+qnan` and `-qnan` the quiet NaN without, `+inf` and `-inf`; a float's and a double's, in a global's
; initializer and as a bitcast's operand, each read back as its integer's bits (llvm-direct-cures-1223: the emission's fp-bits
; refused the payload's spelling, direct/float, and took the rest). bin/core-kernel llvm-direct runs it on ci, on CR3's
; evaluator and by the composed path, each run's status 0, its error output empty and its output (llubi 23.1.5's)
;   f 7fa00000 ff800001 7fc00001 7fc00000 ffc00000 7f800000
;   d 7ff4000000000001 fff0000000000001 7ff8000000000001 fff8000000000000 7ff0000000000000 fff0
;   g 7fa00000 ff800001 7fc00001 7fc00000 ffc00000 ff800000
;   e 7ff4000000000001 fff0000000000001 7ff8000000000001 fff8000000000000 7ff0000000000000 7ff8000000000000

target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@f = global [7 x float] [float +snan(0x200000), float -snan(0x1), float +nan(0x1), float +qnan, float -qnan, float +inf, float -inf]
@d = global [6 x double] [double +snan(0x4000000000001), double -snan(0x1), double +nan(0x1), double -qnan, double +inf, double -inf]
@.f = private constant [31 x i8] c"f %08x %08x %08x %08x %08x %x\0A\00"
@.d = private constant [31 x i8] c"d %llx %llx %llx %llx %llx %x\0A\00"
@.g = private constant [31 x i8] c"g %08x %08x %08x %08x %08x %x\0A\00"
@.e = private constant [33 x i8] c"e %llx %llx %llx %llx %llx %llx\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %f0 = load i32, ptr @f
  %p1 = getelementptr i32, ptr @f, i64 1
  %f1 = load i32, ptr %p1
  %p2 = getelementptr i32, ptr @f, i64 2
  %f2 = load i32, ptr %p2
  %p3 = getelementptr i32, ptr @f, i64 3
  %f3 = load i32, ptr %p3
  %p4 = getelementptr i32, ptr @f, i64 4
  %f4 = load i32, ptr %p4
  %p5 = getelementptr i32, ptr @f, i64 5
  %f5 = load i32, ptr %p5
  call i32 (ptr, ...) @printf(ptr @.f, i32 %f0, i32 %f1, i32 %f2, i32 %f3, i32 %f4, i32 %f5)
  %d0 = load i64, ptr @d
  %q1 = getelementptr i64, ptr @d, i64 1
  %d1 = load i64, ptr %q1
  %q2 = getelementptr i64, ptr @d, i64 2
  %d2 = load i64, ptr %q2
  %q3 = getelementptr i64, ptr @d, i64 3
  %d3 = load i64, ptr %q3
  %q4 = getelementptr i64, ptr @d, i64 4
  %d4 = load i64, ptr %q4
  %q5 = getelementptr i64, ptr @d, i64 5
  %d5 = load i64, ptr %q5
  %d5h = lshr i64 %d5, 48
  %d5t = trunc i64 %d5h to i32
  call i32 (ptr, ...) @printf(ptr @.d, i64 %d0, i64 %d1, i64 %d2, i64 %d3, i64 %d4, i32 %d5t)
  %g0 = bitcast float +snan(0x200000) to i32
  %g1 = bitcast float -snan(0x1) to i32
  %g2 = bitcast float +nan(0x1) to i32
  %g3 = bitcast float +qnan to i32
  %g4 = bitcast float -qnan to i32
  %g5 = bitcast float -inf to i32
  call i32 (ptr, ...) @printf(ptr @.g, i32 %g0, i32 %g1, i32 %g2, i32 %g3, i32 %g4, i32 %g5)
  %e0 = bitcast double +snan(0x4000000000001) to i64
  %e1 = bitcast double -snan(0x1) to i64
  %e2 = bitcast double +nan(0x1) to i64
  %e3 = bitcast double -qnan to i64
  %e4 = bitcast double +inf to i64
  %e5 = bitcast double +qnan to i64
  call i32 (ptr, ...) @printf(ptr @.e, i64 %e0, i64 %e1, i64 %e2, i64 %e3, i64 %e4, i64 %e5)
  ret i32 0
}
