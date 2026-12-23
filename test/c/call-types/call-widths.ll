; ci-call-types-1223: an IR module's i32, lowered as unsigned, across ci's calls to a library whose int is signed.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-musl"

@.m1 = private constant [3 x i8] c"-1\00"
@.fmt = private constant [16 x i8] c"%d %d %d %d %d\0A\00"
@fp = global ptr @takes

declare i32 @atoi(ptr)
declare i32 @abs(i32)
declare void @qsort(ptr, i64, i64, ptr)
declare i32 @printf(ptr, ...)

; a comparator returning -1 at i32
define internal i32 @cmp(ptr %p, ptr %q) {
  %x = load i32, ptr %p
  %y = load i32, ptr %q
  %lt = icmp slt i32 %x, %y
  %gt = icmp sgt i32 %x, %y
  %g = zext i1 %gt to i32
  %r = select i1 %lt, i32 -1, i32 %g
  ret i32 %r
}

; called through a pointer whose type passes an i64: the callee reads its i32
define i32 @takes(i32 %x) {
  %e = icmp eq i32 %x, -1
  %r = zext i1 %e to i32
  ret i32 %r
}

define i32 @main() {
  %a = alloca [4 x i32]
  store i32 3, ptr %a
  %a1 = getelementptr i32, ptr %a, i64 1
  store i32 1, ptr %a1
  %a2 = getelementptr i32, ptr %a, i64 2
  store i32 2, ptr %a2
  %a3 = getelementptr i32, ptr %a, i64 3
  store i32 0, ptr %a3
  ; 1. a result: atoi's int -1
  %n = call i32 @atoi(ptr @.m1)
  %c1 = icmp eq i32 %n, -1
  %r1 = zext i1 %c1 to i32
  ; 2. an argument: abs of -5
  %b = call i32 @abs(i32 -5)
  %c2 = icmp eq i32 %b, 5
  %r2 = zext i1 %c2 to i32
  ; 3. a callback: qsort with cmp
  call void @qsort(ptr %a, i64 4, i64 4, ptr @cmp)
  %s0 = load i32, ptr %a
  %s3 = load i32, ptr %a3
  %o0 = icmp eq i32 %s0, 0
  %o3 = icmp eq i32 %s3, 3
  %o = and i1 %o0, %o3
  %r3 = zext i1 %o to i32
  ; 4. through a pointer of another type
  %f = load ptr, ptr @fp
  %r4 = call i32 %f(i64 -1)
  call i32 (ptr, ...) @printf(ptr @.fmt, i32 %r1, i32 %r2, i32 %r3, i32 %r4, i32 %n)
  ret i32 0
}
