; ci-call-types-1223, the limit: musl's srand(unsigned) given 2^31 + 1 through a pointer reads it sign-extended (rand's next value differs)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-musl"
@.fmt = private constant [7 x i8] c"%d %d\0A\00"
@fp = global ptr @srand
declare void @srand(i32)
declare i32 @rand()
declare i32 @printf(ptr, ...)
define i32 @main() {
  call void @srand(i32 -2147483647)
  %a = call i32 @rand()
  %f = load volatile ptr, ptr @fp
  call void %f(i32 -2147483647)
  %b = call i32 @rand()
  call i32 (ptr, ...) @printf(ptr @.fmt, i32 %a, i32 %b)
  ret i32 0
}
