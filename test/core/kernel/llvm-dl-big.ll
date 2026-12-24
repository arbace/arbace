; A big-endian data layout (llvm-silent-1224, W1): `E`, which lower's dl-parse had skipped, so layout-neutral? took the module and
; both roads ran it little-endian (1, where LangRef's "Data Layout" and the pinned opt give 0: the byte at the lowest address of
; an i32 holding 1 is its most significant). Refused now, direct/datalayout on the direct road and datalayout by the composed
; path's lowering; the control layout-any emits it.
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
