; A double's decimal constant that overflows a double (x87-inf-1224): 1.0e400. LLVM 23's parser refuses it ("floating-point
; constant overflowed type", llvm-as 23.1.5); both roads took the infinity Double/parseDouble gave. Both roads refuse it before
; any lowering, by LLVM's checks in its words (llvm-verify-1224): "verify: floating-point constant overflowed type" on the
; direct road, the class verify on the composed path's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [5 x i8] c"%lx\0A\00"
@f = global double 1.0e400
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load double, ptr @f
  %b = bitcast double %v to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %b)
  ret i32 0
}
