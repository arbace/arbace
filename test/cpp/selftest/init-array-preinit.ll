; item 226: an entry of .preinit_array, which musl's static start code does not run: refused by name
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
@pa = global ptr @one, section ".preinit_array", align 8
define void @one() {
  ret void
}
