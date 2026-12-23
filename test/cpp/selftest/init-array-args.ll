; item 226: an entry of .init_array taking parameters (glibc's extension passes argc, argv and envp; musl's start code nothing):
; refused by name
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
@ia = global ptr @init, section ".init_array.00099", align 8
define void @init(i32 %argc, ptr %argv) {
  ret void
}
