; llvm-loop-switch-1225 (doc/c/SPEC.md, ci's preemption budget): loops made of branches between blocks, with no
; call in them, that wait for a flag a timer's handler or another thread sets. None ended while ci's switch points were
; calls and a structured loop's turns. A loop of one block; of two, a phi counting its turns; one with an inner loop, its flag looked at by the outer
; one; the blocks of a switch; indirectbr's; an atomic flag; two threads that hand a flag to and fro; and a turn's phi summed over 100000 turns.
;   handler: one block 1
;   handler: two blocks 1
;   handler: an inner loop 1
;   handler: a switch 1
;   handler: indirectbr 1
;   handler: atomic 1
;   thread: one block 1
;   thread: atomic 1
;   threads to and fro 50
;   sum 4999950000
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%timer = type { i64, i64, i64, i64 }
@soon = constant %timer { i64 0, i64 0, i64 0, i64 2000 }, align 8
@flag = global i32 0, align 4
@turn = global i32 0, align 4
@s1 = constant [23 x i8] c"handler: one block %d\0A\00"
@s2 = constant [24 x i8] c"handler: two blocks %d\0A\00"
@s3 = constant [27 x i8] c"handler: an inner loop %d\0A\00"
@s4 = constant [22 x i8] c"handler: a switch %d\0A\00"
@s5 = constant [24 x i8] c"handler: indirectbr %d\0A\00"
@s6 = constant [20 x i8] c"handler: atomic %d\0A\00"
@s7 = constant [22 x i8] c"thread: one block %d\0A\00"
@s8 = constant [19 x i8] c"thread: atomic %d\0A\00"
@s9 = constant [23 x i8] c"threads to and fro %d\0A\00"
@s10 = constant [9 x i8] c"sum %ld\0A\00"

declare i32 @printf(ptr, ...)
declare ptr @signal(i32, ptr)
declare i32 @setitimer(i32, ptr, ptr)
declare i32 @usleep(i32)
declare i32 @pthread_create(ptr, ptr, ptr, ptr)
declare i32 @pthread_join(i64, ptr)

define void @tick(i32 %s) {
  store atomic i32 1, ptr @flag seq_cst, align 4
  ret void
}

define void @arm() {
  store volatile i32 0, ptr @flag, align 4
  %a = call ptr @signal(i32 14, ptr @tick)
  %b = call i32 @setitimer(i32 0, ptr @soon, ptr null)
  ret void
}

define ptr @setter(ptr %x) {
  %a = call i32 @usleep(i32 1000)
  store atomic i32 1, ptr @flag seq_cst, align 4
  ret ptr null
}

define i32 @one(ptr %f) {
  br label %l
l:
  %v = load volatile i32, ptr %f, align 4
  %c = icmp eq i32 %v, 0
  br i1 %c, label %l, label %out
out:
  ret i32 %v
}

define i32 @two(ptr %f) {
  br label %head
head:
  %n = phi i64 [ 0, %0 ], [ %m, %body ]
  %v = load volatile i32, ptr %f, align 4
  %c = icmp eq i32 %v, 0
  br i1 %c, label %body, label %out
body:
  %m = add i64 %n, 1
  br label %head
out:
  ret i32 %v
}

define i32 @inner(ptr %f) {
  br label %head
head:
  br label %in
in:
  %j = phi i32 [ 0, %head ], [ %k, %in ]
  %k = add i32 %j, 1
  %d = icmp slt i32 %k, 3
  br i1 %d, label %in, label %test
test:
  %v = load volatile i32, ptr %f, align 4
  %c = icmp eq i32 %v, 0
  br i1 %c, label %head, label %out
out:
  ret i32 %v
}

define i32 @switched(ptr %f) {
  br label %head
head:
  %v = load volatile i32, ptr %f, align 4
  switch i32 %v, label %out [ i32 0, label %again
                              i32 7, label %head ]
again:
  br label %head
out:
  ret i32 %v
}

@places = constant [2 x ptr] [ ptr blockaddress(@indirect, %head), ptr blockaddress(@indirect, %out) ], align 8

define i32 @indirect(ptr %f) {
  br label %head
head:
  %v = load volatile i32, ptr %f, align 4
  %w = sext i32 %v to i64
  %p = getelementptr [2 x ptr], ptr @places, i64 0, i64 %w
  %a = load ptr, ptr %p, align 8
  indirectbr ptr %a, [ label %head, label %out ]
out:
  ret i32 %v
}

define i32 @atomic(ptr %f) {
  br label %l
l:
  %v = load atomic i32, ptr %f acquire, align 4
  %c = icmp eq i32 %v, 0
  br i1 %c, label %l, label %out
out:
  ret i32 %v
}

; the flag's holder: %me waits for it to be its own, 50 times, and gives it to the other
define void @hand(i32 %me) {
  br label %head
head:
  %n = phi i32 [ 0, %0 ], [ %m, %mine ]
  br label %wait
wait:
  %v = load atomic i32, ptr @turn acquire, align 4
  %c = icmp eq i32 %v, %me
  br i1 %c, label %mine, label %wait
mine:
  %o = xor i32 %me, 1
  store atomic i32 %o, ptr @turn release, align 4
  %m = add i32 %n, 1
  %e = icmp eq i32 %m, 50
  br i1 %e, label %out, label %head
out:
  ret void
}
define ptr @other(ptr %x) {
  call void @hand(i32 1)
  ret ptr null
}

define i64 @sum(i64 %top) {
  br label %l
l:
  %i = phi i64 [ 0, %0 ], [ %j, %l ]
  %s = phi i64 [ 0, %0 ], [ %t, %l ]
  %t = add i64 %s, %i
  %j = add i64 %i, 1
  %c = icmp slt i64 %j, %top
  br i1 %c, label %l, label %out
out:
  ret i64 %t
}

define i32 @main() {
  %t = alloca i64, align 8
  call void @arm()
  %a1 = call i32 @one(ptr @flag)
  %p1 = call i32 (ptr, ...) @printf(ptr @s1, i32 %a1)
  call void @arm()
  %a2 = call i32 @two(ptr @flag)
  %p2 = call i32 (ptr, ...) @printf(ptr @s2, i32 %a2)
  call void @arm()
  %a3 = call i32 @inner(ptr @flag)
  %p3 = call i32 (ptr, ...) @printf(ptr @s3, i32 %a3)
  call void @arm()
  %a4 = call i32 @switched(ptr @flag)
  %p4 = call i32 (ptr, ...) @printf(ptr @s4, i32 %a4)
  call void @arm()
  %a5 = call i32 @indirect(ptr @flag)
  %p5 = call i32 (ptr, ...) @printf(ptr @s5, i32 %a5)
  call void @arm()
  %a6 = call i32 @atomic(ptr @flag)
  %p6 = call i32 (ptr, ...) @printf(ptr @s6, i32 %a6)
  store volatile i32 0, ptr @flag, align 4
  %c1 = call i32 @pthread_create(ptr %t, ptr null, ptr @setter, ptr null)
  %a7 = call i32 @one(ptr @flag)
  %h1 = load i64, ptr %t, align 8
  %j1 = call i32 @pthread_join(i64 %h1, ptr null)
  %p7 = call i32 (ptr, ...) @printf(ptr @s7, i32 %a7)
  store volatile i32 0, ptr @flag, align 4
  %c2 = call i32 @pthread_create(ptr %t, ptr null, ptr @setter, ptr null)
  %a8 = call i32 @atomic(ptr @flag)
  %h2 = load i64, ptr %t, align 8
  %j2 = call i32 @pthread_join(i64 %h2, ptr null)
  %p8 = call i32 (ptr, ...) @printf(ptr @s8, i32 %a8)
  %c3 = call i32 @pthread_create(ptr %t, ptr null, ptr @other, ptr null)
  call void @hand(i32 0)
  %h3 = load i64, ptr %t, align 8
  %j3 = call i32 @pthread_join(i64 %h3, ptr null)
  %p9 = call i32 (ptr, ...) @printf(ptr @s9, i32 50)
  %s = call i64 @sum(i64 100000)
  %p10 = call i32 (ptr, ...) @printf(ptr @s10, i64 %s)
  ret i32 0
}
