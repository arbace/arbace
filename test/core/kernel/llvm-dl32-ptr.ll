; The counterpart of llvm-dl32.ll (queue 867, doc/core/SPEC.md §13.12): i686's data layout and a pointer stored in memory, which
; that layout lays out in 4 bytes: the direct emission refuses it (direct/datalayout), as the lowering does. bin/core-kernel
; llvm-direct requires that refusal.
target datalayout = "e-p:32:32:32-i1:8:8-i8:8:8-i16:16:16-i32:32:32-i64:32:64-f32:32:32-f64:32:64-v64:64:64-v128:128:128-a0:0:64-f80:32:32"
target triple = "i686-pc-linux-gnu"

@.s = private constant [6 x i8] c"dl32\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %a = alloca ptr, align 4
  store ptr @.s, ptr %a, align 4
  %p = load ptr, ptr %a, align 4
  %r = call i32 (ptr, ...) @printf(ptr %p)
  ret i32 0
}
