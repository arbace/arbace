; ci-call-types-1223: r2 through a pointer in IR: the module takes the address of a C function of ci's library (musl's abs) and
; calls it through the pointer with an i32 -5.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-musl"

@.fmt = private constant [7 x i8] c"%d %d\0A\00"
@fp = global ptr @abs

declare i32 @abs(i32)
declare i32 @printf(ptr, ...)

define i32 @main() {
  %f = load volatile ptr, ptr @fp
  %b = call i32 %f(i32 -5)
  %c = icmp eq i32 %b, 5
  %r = zext i1 %c to i32
  call i32 (ptr, ...) @printf(ptr @.fmt, i32 %r, i32 %b)
  ret i32 0
}
