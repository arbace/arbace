; Prefix data (llvm-silent-1224, R1): LangRef's "Prefix Data" places the i32 immediately before @f's entry, so the load at @f - 4
; reads 1234 (its own example's form). Both roads dropped it and the load faulted; prologue data (code run at the entry) went
; the same way. Refused by name now: direct/prefix, and prefix by the composed path's lowering.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [4 x i8] c"%d\0A\00"

declare i32 @printf(ptr, ...)

define void @f() prefix i32 1234 {
  ret void
}

define i32 @main() {
  %p = getelementptr i8, ptr @f, i64 -4
  %x = load i32, ptr %p
  call i32 (ptr, ...) @printf(ptr @.f, i32 %x)
  ret i32 0
}
