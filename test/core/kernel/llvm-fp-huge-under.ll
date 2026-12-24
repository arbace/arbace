; A float's decimal constant whose exponent no int holds, underflowing (x87-inf-1224): 1.0e-2147483649. LLVM 23's parser
; refuses it ("floating-point constant underflowed type", llvm-as 23.1.5); the direct road threw "Exponent overflow."
; (BigDecimal) and the composed path's lowering crashed. Both roads refuse it before any lowering, by LLVM's checks in its
; words (llvm-verify-1224): "verify: floating-point constant underflowed type" on the direct road, the class verify on the
; composed path's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [5 x i8] c"%lx\0A\00"
@f = global float 1.0e-2147483649
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load float, ptr @f
  %b = bitcast float %v to i32
  %w = zext i32 %b to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %w)
  ret i32 0
}
