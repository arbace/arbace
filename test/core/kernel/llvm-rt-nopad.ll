; native-runtime-1222 (doc/core/BACKEND-PILOT.md §34): a program with no landing pad, invoke or resume, whose call of operator new
; throws: the exception leaves the caller and main, and std::terminate writes it, status 134. Without the test after the call (the
; module does not unwind by itself: emit/*unwind-all*) the program goes on and prints "after".
;   before
;!    what():  std::bad_alloc
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.before = private constant [7 x i8] c"before\00"
@.after = private constant [6 x i8] c"after\00"

declare i32 @puts(ptr) nounwind
declare i32 @fflush(ptr) nounwind
declare ptr @_Znwm(i64)

define internal ptr @take(i64 %n) noinline {
  %p = call ptr @_Znwm(i64 %n)
  %a = call i32 @puts(ptr @.after)
  ret ptr %p
}

define i32 @main() {
  %a = call i32 @puts(ptr @.before)
  %b = call i32 @fflush(ptr null)
  %p = call ptr @take(i64 9223372036854775807)
  %c = call i32 @puts(ptr @.after)
  ret i32 0
}
