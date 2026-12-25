; A global's alignment (c-align16-1224, doc/core/SPEC.md §13.9): as LLVM gives it, on both roads. Stated less than C's builder would
; give by the size (@c8, @c16, @c40: align 1), stated more (@m8), and none stated (LLVM's preferred: 16 past 128 bits, a structure's 8).
; An `align` line below is a global's alignment as the pinned llc 23.1.5 writes it (.p2align), held on both roads' objects by bin/core-kernel
; llvm-direct; the run's output is an address's low bits where they are certain, and the bytes.
;   0 0 0 0 0 0
;   seven b 15 bytes long.. forty bytes of a constant, stated at one
; align c8 1
; align c16 1
; align c40 1
; align m8 64
; align n8 1
; align n16 1
; align n17 16
; align n40 16
; align i2 4
; align s1 8
; align s4 8
; align p5 8
; align as3 8
; align v3 16
; align i64l 8
; align w128 16
; align t40 16
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
%s1 = type { i8 }
%s4 = type { i32, i32 }
%p5 = type <{ i32, i8 }>
@c8 = constant [8 x i8] c"seven b\00", align 1
@c16 = constant [16 x i8] c"15 bytes long..\00", align 1
@c40 = constant [40 x i8] c"forty bytes of a constant, stated at one", align 1
@m8 = global [8 x i8] c"at 64..\00", align 64
@n8 = global [8 x i8] zeroinitializer
@n16 = global [16 x i8] zeroinitializer
@n17 = global [17 x i8] zeroinitializer
@n40 = constant [40 x i8] zeroinitializer
@i2 = global [2 x i32] zeroinitializer
@s1 = global %s1 zeroinitializer
@s4 = global %s4 zeroinitializer
@p5 = global %p5 zeroinitializer
@as3 = global [3 x %s1] zeroinitializer
@v3 = global <3 x i32> zeroinitializer
@i64l = global i64 0, align 2
@w128 = global i128 0
@t40 = thread_local global [40 x i8] zeroinitializer
@.f = private constant [19 x i8] c"%d %d %d %d %d %d\0A\00", align 1
@.g = private constant [13 x i8] c"%s %s %.40s\0A\00", align 1

declare i32 @printf(ptr, ...)

define i32 @low(ptr %p, i32 %m) {
  %a = ptrtoint ptr %p to i64
  %b = trunc i64 %a to i32
  %c = and i32 %b, %m
  ret i32 %c
}

define i32 @main() {
  %a = call i32 @low(ptr @m8, i32 63)
  %b = call i32 @low(ptr @n17, i32 15)
  %c = call i32 @low(ptr @n40, i32 15)
  %d = call i32 @low(ptr @s1, i32 7)
  %e = call i32 @low(ptr @as3, i32 7)
  %f = call i32 @low(ptr @v3, i32 15)
  call i32 (ptr, ...) @printf(ptr @.f, i32 %a, i32 %b, i32 %c, i32 %d, i32 %e, i32 %f)
  call i32 (ptr, ...) @printf(ptr @.g, ptr @c8, ptr @c16, ptr @c40)
  ret i32 0
}
