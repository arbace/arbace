; An aggregate's ABI alignment in the data layout (llvm-silent-1224, W2): `a:64`, which lower's dl-parse had skipped, so a {i8}
; stayed 1 byte and both roads printed 1 for element 1's offset in [2 x {i8}], where LangRef's "Data Layout" and the pinned opt
; give 8 (a non-packed struct aligned at least 64 bits). dl-layout reads it now, the stride differs from x86-64's, and the module
; is refused, direct/datalayout on the direct road and datalayout by the composed path's lowering; the control layout-any emits it.
target datalayout = "e-m:e-a:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [5 x i8] c"%ld\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %r = ptrtoint ptr getelementptr ([2 x {i8}], ptr null, i64 0, i64 1) to i64
  call i32 (ptr, ...) @printf(ptr @.f, i64 %r)
  ret i32 0
}
