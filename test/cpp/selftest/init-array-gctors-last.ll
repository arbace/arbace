; item 226's fix round (F5): a section entry before llvm.global_ctors in the module, as clang writes both forms of the review's
; q4-order.c (the ctors list last, CodeGenModule::Release): one (the section's) first, then two
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
@ia = global ptr @one, section ".init_array", align 8
@llvm.global_ctors = appending global [1 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @two, ptr null }]
define void @one() {
  ret void
}
define void @two() {
  ret void
}
