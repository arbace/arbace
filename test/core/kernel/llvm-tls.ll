; Thread-local objects in native code (CR12-P55, doc/core/BACKEND-PILOT.md §26): the main thread's, two threads' one after the
; other and two at once, each its own from the initial value; bin/core-kernel llvm-native runs it natively and on CR3's
; evaluator, each run's output its header's lines. Its controls: flatrun --native-tls off (every thread the main thread's), and
; a wrong template planted in add (amd64) or worker (arm64).
;   main 7 + 10 = 17, third 3
;   thread 1: start 7, sum 507, third 3 -> 101
;   thread 2: start 7, sum 1007, third 3 -> 102
;   main still 17, third 3
;   both: 1507 2007
;   main still 17, third 3
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@tl = internal thread_local global i64 7, align 8
@ta = internal thread_local global [3 x i32] [i32 1, i32 2, i32 3], align 4
@m1 = private constant [31 x i8] c"main %ld + 10 = %ld, third %d\0A\00"
@m2 = private constant [48 x i8] c"thread %ld: start %ld, sum %ld, third %d -> %d\0A\00"
@m3 = private constant [26 x i8] c"main still %ld, third %d\0A\00"
@m4 = private constant [15 x i8] c"both: %ld %ld\0A\00"

declare i32 @printf(ptr, ...)
declare i32 @pthread_create(ptr, ptr, ptr, ptr)
declare i32 @pthread_join(i64, ptr)
declare ptr @llvm.threadlocal.address.p0(ptr)

; n times s added to the thread's own word, through the intrinsic's address and the global's name (s a register: the
; planted wrong template, semantic@add, makes its add a sub)
define internal i64 @add(i64 %n, i64 %s) {
entry:
  %p = call ptr @llvm.threadlocal.address.p0(ptr @tl)
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %v = load i64, ptr %p
  %v2 = add i64 %v, %s
  store i64 %v2, ptr @tl
  %i2 = add i64 %i, 1
  %c = icmp slt i64 %i2, %n
  br i1 %c, label %loop, label %done
done:
  %r = load i64, ptr %p
  ret i64 %r
}

define internal ptr @worker(ptr %arg) {
  %id = ptrtoint ptr %arg to i64
  %start = load i64, ptr @tl
  %n = mul i64 %id, 100
  %sum = call i64 @add(i64 %n, i64 5)
  %q = getelementptr [3 x i32], ptr @ta, i64 0, i64 2
  %third = load i32, ptr %q
  %id32 = trunc i64 %id to i32
  %new = add i32 %id32, 100
  store i32 %new, ptr %q
  %now = load i32, ptr %q
  %u = call i32 (ptr, ...) @printf(ptr @m2, i64 %id, i64 %start, i64 %sum, i32 %third, i32 %now)
  ret ptr null
}

define internal ptr @quiet(ptr %arg) {
  %n = ptrtoint ptr %arg to i64
  %sum = call i64 @add(i64 %n, i64 5)
  %r = inttoptr i64 %sum to ptr
  ret ptr %r
}

define internal void @show() {
  %v = load i64, ptr @tl
  %q = getelementptr [3 x i32], ptr @ta, i64 0, i64 2
  %third = load i32, ptr %q
  %u = call i32 (ptr, ...) @printf(ptr @m3, i64 %v, i32 %third)
  ret void
}

define i32 @main() {
  %t1 = alloca i64, align 8
  %t2 = alloca i64, align 8
  %r1 = alloca ptr, align 8
  %r2 = alloca ptr, align 8
  %a = load i64, ptr @tl
  %b = call i64 @add(i64 2, i64 5)
  %q = getelementptr [3 x i32], ptr @ta, i64 0, i64 2
  %third = load i32, ptr %q
  %u1 = call i32 (ptr, ...) @printf(ptr @m1, i64 %a, i64 %b, i32 %third)
  %c1 = call i32 @pthread_create(ptr %t1, ptr null, ptr @worker, ptr inttoptr (i64 1 to ptr))
  %h1 = load i64, ptr %t1
  %j1 = call i32 @pthread_join(i64 %h1, ptr null)
  %c2 = call i32 @pthread_create(ptr %t1, ptr null, ptr @worker, ptr inttoptr (i64 2 to ptr))
  %h2 = load i64, ptr %t1
  %j2 = call i32 @pthread_join(i64 %h2, ptr null)
  call void @show()
  %c3 = call i32 @pthread_create(ptr %t1, ptr null, ptr @quiet, ptr inttoptr (i64 300 to ptr))
  %c4 = call i32 @pthread_create(ptr %t2, ptr null, ptr @quiet, ptr inttoptr (i64 400 to ptr))
  %h3 = load i64, ptr %t1
  %h4 = load i64, ptr %t2
  %j3 = call i32 @pthread_join(i64 %h3, ptr %r1)
  %j4 = call i32 @pthread_join(i64 %h4, ptr %r2)
  %s1 = load i64, ptr %r1
  %s2 = load i64, ptr %r2
  %u4 = call i32 (ptr, ...) @printf(ptr @m4, i64 %s1, i64 %s2)
  call void @show()
  ret i32 0
}
