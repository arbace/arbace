; An x86_fp80's decimal constant of a finite one's power of ten that rounds to an infinity (a9a3's X1 on x87-inf-1224):
; 1.2e4932, above the largest x86_fp80 (1.18973149535723176502e4932) by more than half its unit. LLVM 23's parser refuses it
; ("floating-point constant overflowed type", llvm-as 23.1.5); the power-of-ten guard passed it: the composed path ran it as an
; infinity, the direct road refused it as out of the normal range (direct/wide). Both roads refuse it before any lowering, by
; LLVM's checks in its words (llvm-verify-1224): "verify: floating-point constant overflowed type" on the direct road, the
; class verify on the composed path's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [5 x i8] c"%lx\0A\00"
@f = global x86_fp80 1.2e4932
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load x86_fp80, ptr @f
  %b = bitcast x86_fp80 %v to i80
  %w = trunc i80 %b to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %w)
  ret i32 0
}
