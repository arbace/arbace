; item 226 (doc/core/SPEC.md §15.22): globals in .init_array and .fini_array, as rustc writes a #[used] #[link_section] static
; (c2r's entries of GNU's constructors and destructors): each entry lowered to a C constructor (destructor) of the section's
; priority, in the globals' order, where the lowering once dropped the section and kept the value alone
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
@ia = global <{ ptr, ptr }> <{ ptr @two, ptr @one }>, section ".init_array.00200", align 8
@ib = global ptr @three, section ".init_array", align 8
@fa = global [1 x ptr] [ptr @four], section ".fini_array.00101", align 8
@other = global i32 7, section ".data.other", align 4
define void @one() {
  ret void
}
define void @two() {
  ret void
}
define ptr @three() {
  ret ptr null
}
define void @four() {
  ret void
}
