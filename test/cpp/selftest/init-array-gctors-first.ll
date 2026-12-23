; item 226's fix round (F5): llvm.global_ctors before a section entry of the same priority in the module. llc writes each global
; where it stands, so the object's .init_array holds two (the ctors list's) first, then one (the section's) (llc and lld 23.1.5,
; the review's ctors-first.ll): lowered in that order
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
@llvm.global_ctors = appending global [1 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @two, ptr null }]
@ia = global ptr @one, section ".init_array", align 8
define void @one() {
  ret void
}
define void @two() {
  ret void
}
