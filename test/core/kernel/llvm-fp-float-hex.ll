; A float constant by a double's hex bits that a float cannot hold (ad027's note 2 on llvm-direct-cures-1223): a NaN whose low
; 29 bits are not 0. LLVM's parser refuses it (a float's constant must be exact); the composed path's fp-lit kept the top 22
; bits of the payload and dropped the rest, silently. Both roads refuse it before any lowering, by LLVM's checks in its words
; (llvm-verify-1224): "verify: floating point constant invalid for type" on the direct road, the class verify on the composed
; path's.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [4 x i8] c"%x\0A\00"
@f = global float 0x7FF4000000000001
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load float, ptr @f
  %b = bitcast float %v to i32
  call i32 (ptr, ...) @printf(ptr @fmt, i32 %b)
  ret i32 0
}
