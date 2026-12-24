; Two data layouts (llvm-silent-1224, W3): LLParser keeps the last `target datalayout`, here a big-endian one, where both roads
; took the first, x86-64's own, and ran the module (1, where the pinned opt gives 0). The last is taken now, and refused as
; llvm-dl-big.ll is: direct/datalayout on the direct road, datalayout by the composed path's lowering; the control layout-any
; emits it.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target datalayout = "E-m:e-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [4 x i8] c"%d\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %p = alloca i32
  store i32 1, ptr %p
  %b = load i8, ptr %p
  %r = zext i8 %b to i32
  call i32 (ptr, ...) @printf(ptr @.f, i32 %r)
  ret i32 0
}
