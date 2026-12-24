; param-width-1224: an i32 of 2^31 through a pointer to musl's alarm (unsigned): the second call gives the seconds left, 0 where it was refused
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-musl"
@.fmt = private constant [4 x i8] c"%u\0A\00"
@fp = global ptr @alarm
declare i32 @alarm(i32)
declare i32 @printf(ptr, ...)
define i32 @main() {
  %f = load volatile ptr, ptr @fp
  %a = call i32 %f(i32 -2147483648)
  %b = call i32 %f(i32 0)
  call i32 (ptr, ...) @printf(ptr @.fmt, i32 %b)
  ret i32 0
}
