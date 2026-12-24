; A float's decimal constant that overflows a float (a80665d's F1 on llvm-direct-cures-1223): 3.5e+38, above the largest float
; (3.4028235e+38) by more than half its last unit, rounds to an infinity. LLVM 23's parser refuses it ("floating-point constant
; overflowed type", llvm-as 23.1.5), while it takes an inexact decimal that rounds to a finite float other than 0. Both roads
; refuse it before any lowering, by LLVM's checks in its words (llvm-verify-1224): "verify: floating-point constant overflowed
; type" on the direct road, the class verify on the composed path's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [4 x i8] c"%x\0A\00"
@f = global float 3.500000e+38
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load float, ptr @f
  %b = bitcast float %v to i32
  call i32 (ptr, ...) @printf(ptr @fmt, i32 %b)
  ret i32 0
}
