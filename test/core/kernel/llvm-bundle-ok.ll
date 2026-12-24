; The harmless operand bundles (llvm-silent-1224, R2's control): deopt on a call and align on llvm.assume (LangRef's "Operand
; Bundles": a deoptimization's state, a fact) change nothing a run observes, and stay taken. bin/core-kernel llvm-direct runs it
; on ci, on CR3's evaluator and by the composed path, each run's status 0, its error output empty and its output (lli 23.1.5's)
;   bundles 5
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [12 x i8] c"bundles %d\0A\00"
@x = global i64 5, align 8

declare i32 @printf(ptr, ...)
declare void @llvm.assume(i1)

define i32 @five() {
  ret i32 5
}

define i32 @main() {
  call void @llvm.assume(i1 true) [ "align"(ptr @x, i64 8) ]
  %v = call i32 @five() [ "deopt"(i32 1) ]
  call i32 (ptr, ...) @printf(ptr @.f, i32 %v)
  ret i32 0
}
