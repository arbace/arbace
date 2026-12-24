; A float's decimal constant whose exponent no int holds, overflowing (x87-inf-1224): 1.0e2147483648. LLVM 23's parser refuses
; it ("floating-point constant overflowed type", llvm-as 23.1.5); both roads refused it already (a float's parse gives an
; infinity), kept beside llvm-fp-huge-under.ll, whose exponent threw "Exponent overflow." (BigDecimal) on both. Both roads
; refuse it before any lowering, by LLVM's checks in its words (llvm-verify-1224): "verify: floating-point constant overflowed
; type" on the direct road, the class verify on the composed path's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [5 x i8] c"%lx\0A\00"
@f = global float 1.0e2147483648
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load float, ptr @f
  %b = bitcast float %v to i32
  %w = zext i32 %b to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %w)
  ret i32 0
}
