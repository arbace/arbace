; A module whose composed program C's link refuses (llvm-direct-cures-1223): it calls __builtin_arbace_absent, a builtin's name
; nothing implements, on a path its run never takes. The direct emission calls it as any declared function; the composed path's
; C calls a builtin, and C's link refuses the builtin by name (arbace.c.build's unimplemented-builtin). composed-side had dropped
; such a refusal (is.fpclass of mask 1, __builtin_issignaling, before ci built it), the composed run then failing only for want
; of its nodes; it is a bar problem by its class and message now, and bin/core-kernel llvm-direct requires the direct emission's
; row to name it ("the composed path's link: builtin: ... __builtin_arbace_absent").
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@x = global i32 1
@.r = private constant [4 x i8] c"%d\0A\00"

declare i32 @printf(ptr, ...)
declare i32 @__builtin_arbace_absent(i32)

define i32 @main() {
  %v = load volatile i32, ptr @x
  %t = icmp eq i32 %v, 0
  br i1 %t, label %never, label %out
never:
  %a = call i32 @__builtin_arbace_absent(i32 %v)
  br label %out
out:
  %r = phi i32 [ %a, %never ], [ %v, %0 ]
  call i32 (ptr, ...) @printf(ptr @.r, i32 %r)
  ret i32 0
}
