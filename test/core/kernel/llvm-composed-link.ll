; A module whose composed program C's link refuses (llvm-direct-cures-1223): llvm.powi on a path its run never takes. The direct
; emission calls the library's __builtin_powi as its natives resolve it; the composed path's C calls the builtin
; __builtin_powi, which ci's builder implements not (a program's own definition is its function: test/rust/runtime/ci/
; builtins.c), and C's link refuses it by name. composed-side had dropped such a refusal (is.fpclass of mask 1,
; __builtin_issignaling, before ci built it), the composed run then failing only for want of its nodes; it is a bar problem by
; its class and message now, and bin/core-kernel llvm-direct requires the direct emission's row to name it ("the composed
; path's link: builtin: ... __builtin_powi"); when ci builds it, the row wants another builtin the link refuses.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@x = global i32 1
@.r = private constant [4 x i8] c"%d\0A\00"
declare i32 @printf(ptr, ...)
declare double @llvm.powi.f64.i32(double, i32)
define i32 @main() {
  %v = load volatile i32, ptr @x
  %t = icmp eq i32 %v, 0
  br i1 %t, label %never, label %out
never:
  %p = call double @llvm.powi.f64.i32(double 2.0, i32 %v)
  %a = fptosi double %p to i32
  br label %out
out:
  %r = phi i32 [ %a, %never ], [ %v, %0 ]
  call i32 (ptr, ...) @printf(ptr @.r, i32 %r)
  ret i32 0
}
