; An unguarded call through a pointer that holds an undefined extern_weak function's null (doc/core/SPEC.md §13.11, 833-5 (b)): it ends
; the run by the address, `call of a non-function at 0x0`, on ci, on CR3's evaluator and by the composed path (bin/core-kernel
; llvm-direct); a pointer no longer has the name.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@tab = global [1 x ptr] [ptr @weak_absent]

declare extern_weak void @weak_absent()

define i32 @main() {
  %f = load volatile ptr, ptr @tab
  call void %f()
  ret i32 0
}
