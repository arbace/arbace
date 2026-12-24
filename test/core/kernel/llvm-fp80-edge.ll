; An x86_fp80's decimal constant just below the overflow's cut-off (a9a3's X1 on x87-inf-1224): 1.18973149535723176505e4932, above
; the largest x86_fp80 by less than half its unit, rounds to it, as LLVM 23's parser takes it (llvm-dis 23.1.5:
; f0x7FFEFFFFFFFFFFFFFFFF; 1.18973149535723176506e4932 it refuses, "overflowed type"). The value after rounding decides, on all
; three roads; its output
;   7ffe ffffffffffffffff
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@x = global x86_fp80 1.18973149535723176505e4932, align 16
@.g = private constant [13 x i8] c"%04x %016lx\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  %m = load i64, ptr @x, align 16
  %h = getelementptr i8, ptr @x, i64 8
  %e = load i16, ptr %h, align 8
  %z = zext i16 %e to i32
  %r = call i32 (ptr, ...) @printf(ptr @.g, i32 %z, i64 %m)
  ret i32 0
}
