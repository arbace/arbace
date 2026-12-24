; signext on a variadic argument (llvm-silent-1224, W5): LangRef's "Parameter Attributes" has the caller extend the value as the
; target's ABI asks (x86-64's: to 32 bits), so printf's %d reads an i8 signext -1 as -1 and an i16 signext -2 as -2. Both roads
; had passed them as held, zero-extended, and printed 255 and 65534; a zeroext i8 255 is 255 either way. bin/core-kernel
; llvm-direct runs it on ci, on CR3's evaluator and by the composed path, each run's status 0, its error output empty and its
; output (lli 23.1.5's)
;   sext -1 -2 255
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [15 x i8] c"sext %d %d %d\0A\00"

declare i32 @printf(ptr, ...)

define i32 @main() {
  call i32 (ptr, ...) @printf(ptr @.f, i8 signext -1, i16 signext -2, i8 zeroext -1)
  ret i32 0
}
