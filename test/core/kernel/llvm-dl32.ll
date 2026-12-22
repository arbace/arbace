; A module of another data layout (queue 867, doc/core/SPEC.md §13.13): i686's, 32-bit pointers and i64 aligned 4, written as
; ExecutionEngine's MCJIT/2008-06-05-APInt-OverAShr is. It observes nothing the two layouts lay out otherwise (no pointer in
; memory, no ptrtoint, no aggregate laid out otherwise: arbace.cpp.lower's layout-neutral?), so the direct emission takes it as
; the lowering does for ci; the base's refuses it (direct/datalayout). Its counterpart llvm-dl32-ptr.ll, which stores a pointer,
; stays refused. bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator and by the composed path, each run's status 0,
; its error output empty and its output
;   dl32 42 -1
target datalayout = "e-p:32:32:32-i1:8:8-i8:8:8-i16:16:16-i32:32:32-i64:32:64-f32:32:32-f64:32:64-v64:64:64-v128:128:128-a0:0:64-f80:32:32"
target triple = "i686-pc-linux-gnu"

@.s = private constant [13 x i8] c"dl32 %d %d\0A\00\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %a = alloca i64, align 4
  store i64 40, ptr %a, align 4
  %v = load i64, ptr %a, align 4
  %w = add i64 %v, 2
  %t = trunc i64 %w to i32
  %r = call i32 (ptr, ...) @printf(ptr @.s, i32 %t, i32 -1)
  ret i32 0
}
