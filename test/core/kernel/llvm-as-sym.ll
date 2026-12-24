; A symbolic address space (llvm-silent-1224, W4): addrspace("A") is the layout's alloca address space, A5, whose pointers
; p5:32:32 are 32 bits wide (LangRef's "Data Layout"; the pinned opt gives 4 for the size below). repr/llvm keeps the name as
; the string, which the direct emission's address-space check and layout-neutral? skipped: both roads printed 8. Resolved by the
; layout now (lower/dl-space), and refused as a 32-bit address space is: direct/datalayout on the direct road, datalayout by the
; composed path's lowering; the control layout-any emits it.
target datalayout = "e-m:e-p5:32:32-A5-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [5 x i8] c"%ld\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %r = ptrtoint ptr getelementptr (ptr addrspace("A"), ptr null, i64 1) to i64
  call i32 (ptr, ...) @printf(ptr @.f, i64 %r)
  ret i32 0
}
