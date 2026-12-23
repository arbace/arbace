; item 226's fix round (F1): a name of .init_array's family gcc never writes, which ld keeps and musl runs: refused by name
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
@ia = global ptr @one, section ".init_array.foo", align 8
define void @one() {
  ret void
}
