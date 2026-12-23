; An unguarded call of an extern_weak function nothing defines (doc/core/SPEC.md §13.11, 833-5 (b)): no return, and no silence; it
; ends the run by its name, `undefined function weak_absent`, on ci, on CR3's evaluator and by the composed path (bin/core-kernel
; llvm-direct), where a machine jumps to address 0 and dies of SIGSEGV.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare extern_weak void @weak_absent()

define i32 @main() {
  call void @weak_absent()
  ret i32 0
}
