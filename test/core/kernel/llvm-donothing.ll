; An invoke that cannot unwind (after-tag 46, queue 833; doc/core/SPEC.md §13.11): an invoke of llvm.donothing (one of the
; intrinsics LLVM lets an invoke call) and one of an empty asm, each with a phi on its normal block, which is not the next one.
; LLVM takes the normal edge. arbace.cpp.lower's intrinsic branch returned before the invoke's edges, so the composed program
; fell into the landing pad (820's review: status 139, a fault in cx$match); the direct emission took the edge. bin/core-kernel
; llvm-direct runs it on ci, on CR3's evaluator and by the composed path (linked with arbace/cpp/rt/eh.c.ae's layer), each
; run's status 0, its error output empty and its output
;   normal 1
;   asm normal 2
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.n = private constant [11 x i8] c"normal %d\0A\00"
@.a = private constant [15 x i8] c"asm normal %d\0A\00"
@.l = private constant [12 x i8] c"landing pad\00"

declare i32 @printf(ptr, ...) nounwind
declare i32 @puts(ptr) nounwind
declare i32 @__gxx_personality_v0(...)
declare void @llvm.donothing() nounwind

define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @llvm.donothing() to label %ok unwind label %lp
lp:
  %p = landingpad { ptr, i32 } catch ptr null
  %r0 = call i32 @puts(ptr @.l)
  ret i32 1
ok:
  %k = phi i32 [ 1, %entry ]
  %r1 = call i32 (ptr, ...) @printf(ptr @.n, i32 %k)
  invoke void asm sideeffect "", ""() to label %ok2 unwind label %lp
ok2:
  %k2 = phi i32 [ 2, %ok ]
  %r2 = call i32 (ptr, ...) @printf(ptr @.a, i32 %k2)
  ret i32 0
}
