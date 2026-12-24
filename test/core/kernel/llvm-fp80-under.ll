; An x86_fp80's decimal constant of a finite one's power of ten that rounds to 0 (a9a3's X1 on x87-inf-1224): 1.0e-4951, below
; half the least subnormal (2^-16446, 1.8225e-4951). LLVM 23's parser refuses it ("floating-point constant underflowed type",
; llvm-as 23.1.5); the power-of-ten guard passed it: the composed path ran it as 0, the direct road refused it as out of the
; normal range (direct/wide). Both roads refuse it before any lowering, by LLVM's checks in its words (llvm-verify-1224):
; "verify: floating-point constant underflowed type" on the direct road, the class verify on the composed path's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [5 x i8] c"%lx\0A\00"
@f = global x86_fp80 1.0e-4951
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load x86_fp80, ptr @f
  %b = bitcast x86_fp80 %v to i80
  %w = trunc i80 %b to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %w)
  ret i32 0
}
