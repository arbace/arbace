; A module whose composed program C's link refuses (llvm-direct-cures-1223): the composed path lowers is.fpclass of mask 1 (a
; signaling NaN) to __builtin_issignaling, which ci implements not, and C's link refuses the builtin by name. composed-side had
; dropped the refusal, the composed run then failing only for want of its nodes; the refusal is a bar problem by its class and
; message now. bin/core-kernel llvm-direct requires the direct emission's row to name it ("the composed path's link: builtin:
; ... __builtin_issignaling"); when ci takes the builtin, the row wants another the link refuses.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@x = global float 1.0
@.r = private constant [4 x i8] c"%d\0A\00"

declare i32 @printf(ptr, ...)
declare i1 @llvm.is.fpclass.f32(float, i32 immarg)

define i32 @main() {
  %v = load volatile float, ptr @x
  %c = call i1 @llvm.is.fpclass.f32(float %v, i32 1)
  %z = zext i1 %c to i32
  %r = call i32 (ptr, ...) @printf(ptr @.r, i32 %z)
  ret i32 0
}
