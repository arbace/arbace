; item 226's fix round (F3): an entry of .init_array that is no function but a string of bytes, NUL among them: refused by name,
; the refusal's line printable (no raw byte)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
@ia = global [4 x i8] c"a\00\01b", section ".init_array", align 8
