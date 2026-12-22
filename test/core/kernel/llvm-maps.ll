; Mapped memory in native code (CR12-P53, doc/core/BACKEND-PILOT.md §25.3, §26): the windows that follow the running thread's stack
; and the slab of the last stepped access. A mapping filled and summed by loops, unmapped, the same address mapped again (its
; bytes zeros, not the old mapping's), two mappings used in turn, a thread's array on its own stack beside a mapping. Each
; run's output its header's lines; bin/core-kernel llvm-native runs it natively and on CR3's evaluator. Its control: flatrun
; --native-windows stale (the window of an unmapped slab kept).
;   filled: 2096128
;   mapped again at the same address: 1, sum 0
;   filled again: 6288384
;   copied: 6288384
;   a thread's stack: 6288384
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@m1 = private constant [13 x i8] c"filled: %ld\0A\00"
@m2 = private constant [47 x i8] c"mapped again at the same address: %d, sum %ld\0A\00"
@m3 = private constant [19 x i8] c"filled again: %ld\0A\00"
@m4 = private constant [13 x i8] c"copied: %ld\0A\00"
@m5 = private constant [23 x i8] c"a thread's stack: %ld\0A\00"

declare i32 @printf(ptr, ...)
declare ptr @mmap(ptr, i64, i32, i32, i32, i64)
declare i32 @munmap(ptr, i64)
declare i32 @pthread_create(ptr, ptr, ptr, ptr)
declare i32 @pthread_join(i64, ptr)

; p[i] = i * k for the 2048 words of p
define internal void @fill(ptr %p, i64 %k) {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %q = getelementptr i64, ptr %p, i64 %i
  %v = mul i64 %i, %k
  store i64 %v, ptr %q
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2048
  br i1 %c, label %loop, label %done
done:
  ret void
}

define internal i64 @sum(ptr %p) {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %s = phi i64 [ 0, %entry ], [ %s2, %loop ]
  %q = getelementptr i64, ptr %p, i64 %i
  %v = load i64, ptr %q
  %s2 = add i64 %s, %v
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2048
  br i1 %c, label %loop, label %done
done:
  ret i64 %s2
}

define internal void @copy(ptr %d, ptr %s) {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %q = getelementptr i64, ptr %s, i64 %i
  %r = getelementptr i64, ptr %d, i64 %i
  %v = load i64, ptr %q
  store i64 %v, ptr %r
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2048
  br i1 %c, label %loop, label %done
done:
  ret void
}

define internal ptr @worker(ptr %m) {
  %a = alloca [2048 x i64], align 16
  call void @copy(ptr %a, ptr %m)
  %s = call i64 @sum(ptr %a)
  %r = inttoptr i64 %s to ptr
  ret ptr %r
}

define i32 @main() {
  %t = alloca i64, align 8
  %r = alloca ptr, align 8
  %a = call ptr @mmap(ptr null, i64 16384, i32 3, i32 34, i32 -1, i64 0)
  call void @fill(ptr %a, i64 1)
  %s1 = call i64 @sum(ptr %a)
  %u1 = call i32 (ptr, ...) @printf(ptr @m1, i64 %s1)
  %s1b = call i64 @sum(ptr %a)
  %n = call i32 @munmap(ptr %a, i64 16384)
  %b = call ptr @mmap(ptr %a, i64 16384, i32 3, i32 34, i32 -1, i64 0)
  %s2 = call i64 @sum(ptr %b)
  %e = icmp eq ptr %a, %b
  %ei = zext i1 %e to i32
  %u2 = call i32 (ptr, ...) @printf(ptr @m2, i32 %ei, i64 %s2)
  call void @fill(ptr %b, i64 3)
  %s3 = call i64 @sum(ptr %b)
  %u3 = call i32 (ptr, ...) @printf(ptr @m3, i64 %s3)
  %d = call ptr @mmap(ptr null, i64 16384, i32 3, i32 34, i32 -1, i64 0)
  call void @copy(ptr %d, ptr %b)
  %s4 = call i64 @sum(ptr %d)
  %u4 = call i32 (ptr, ...) @printf(ptr @m4, i64 %s4)
  %c = call i32 @pthread_create(ptr %t, ptr null, ptr @worker, ptr %d)
  %h = load i64, ptr %t
  %j = call i32 @pthread_join(i64 %h, ptr %r)
  %s5 = load i64, ptr %r
  %u5 = call i32 (ptr, ...) @printf(ptr @m5, i64 %s5)
  ret i32 0
}
