; llvm-composed-1223 (doc/core/BACKEND-PILOT.md §34): functions run before main and at exit by priority, from llvm.global_ctors, llvm.global_dtors
; and globals of the module's own in .init_array and .fini_array, with atexit's and a thread's names, which the lowering's layer defines. The direct emission
; dropped the globals' entries, without a word; the composed road did not check (the layer's types). Lines of clang 23.1.5's program. IR by clang 23.1.5 -O0.
;   ctor_150
;   init_200
;   ctor_300
;   init_first
;   init_second
;   ctor_plain
;   thread 3
;   main
;   at_exit
;   fini_plain
;   dtor_300
;   fini_250
;   dtor_150
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

@.str = private unnamed_addr constant [9 x i8] c"ctor_300\00", align 1
@.str.1 = private unnamed_addr constant [11 x i8] c"ctor_plain\00", align 1
@.str.2 = private unnamed_addr constant [9 x i8] c"ctor_150\00", align 1
@.str.3 = private unnamed_addr constant [9 x i8] c"dtor_300\00", align 1
@.str.4 = private unnamed_addr constant [9 x i8] c"dtor_150\00", align 1
@i200 = internal constant ptr @init_200, section ".init_array.00200", align 8
@iplain = internal constant [2 x ptr] [ptr @init_first, ptr @init_second], section ".init_array", align 16
@f250 = internal constant ptr @fini_250, section ".fini_array.00250", align 8
@fplain = internal constant ptr @fini_plain, section ".fini_array", align 8
@.str.5 = private unnamed_addr constant [5 x i8] c"main\00", align 1
@.str.6 = private unnamed_addr constant [9 x i8] c"init_200\00", align 1
@.str.7 = private unnamed_addr constant [11 x i8] c"init_first\00", align 1
@.str.8 = private unnamed_addr constant [12 x i8] c"init_second\00", align 1
@.str.9 = private unnamed_addr constant [9 x i8] c"fini_250\00", align 1
@.str.10 = private unnamed_addr constant [11 x i8] c"fini_plain\00", align 1
@.str.11 = private unnamed_addr constant [8 x i8] c"at_exit\00", align 1
@.str.12 = private unnamed_addr constant [11 x i8] c"thread %d\0A\00", align 1
@llvm.global_ctors = appending global [3 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 300, ptr @ctor_300, ptr null }, { i32, ptr, ptr } { i32 65535, ptr @ctor_plain, ptr null }, { i32, ptr, ptr } { i32 150, ptr @ctor_150, ptr null }]
@llvm.global_dtors = appending global [2 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 300, ptr @dtor_300, ptr null }, { i32, ptr, ptr } { i32 150, ptr @dtor_150, ptr null }]
@llvm.compiler.used = appending global [4 x ptr] [ptr @i200, ptr @iplain, ptr @f250, ptr @fplain], section "llvm.metadata"

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @ctor_300() #0 {
  %1 = call i32 @puts(ptr noundef @.str)
  ret void
}

declare i32 @puts(ptr noundef) #1

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @ctor_plain() #0 {
  %1 = call i32 @puts(ptr noundef @.str.1)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @ctor_150() #0 {
  %1 = call i32 @puts(ptr noundef @.str.2)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @dtor_300() #0 {
  %1 = call i32 @puts(ptr noundef @.str.3)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @dtor_150() #0 {
  %1 = call i32 @puts(ptr noundef @.str.4)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @init_200() #0 {
  %1 = call i32 @puts(ptr noundef @.str.6)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @init_first() #0 {
  %1 = call i32 @puts(ptr noundef @.str.7)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @init_second() #0 {
  %1 = call i32 @puts(ptr noundef @.str.8)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @fini_250() #0 {
  %1 = call i32 @puts(ptr noundef @.str.9)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @fini_plain() #0 {
  %1 = call i32 @puts(ptr noundef @.str.10)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define dso_local i32 @main() #0 {
  %1 = alloca i32, align 4
  %2 = alloca i32, align 4
  %3 = alloca ptr, align 8
  %4 = alloca ptr, align 8
  store i32 0, ptr %1, align 4
  store i32 3, ptr %2, align 4
  %5 = call i32 @atexit(ptr noundef @at_exit)
  %6 = call i32 @pthread_create(ptr noundef %3, ptr noundef null, ptr noundef @w, ptr noundef %2)
  %7 = icmp ne i32 %6, 0
  br i1 %7, label %15, label %8

8:                                                ; preds = %0
  %9 = load ptr, ptr %3, align 8
  %10 = call i32 @pthread_join(ptr noundef %9, ptr noundef %4)
  %11 = icmp ne i32 %10, 0
  br i1 %11, label %15, label %12

12:                                               ; preds = %8
  %13 = load ptr, ptr %4, align 8
  %14 = icmp ne ptr %13, %2
  br i1 %14, label %15, label %16

15:                                               ; preds = %12, %8, %0
  store i32 1, ptr %1, align 4
  br label %18

16:                                               ; preds = %12
  %17 = call i32 @puts(ptr noundef @.str.5)
  store i32 0, ptr %1, align 4
  br label %18

18:                                               ; preds = %16, %15
  %19 = load i32, ptr %1, align 4
  ret i32 %19
}

declare i32 @atexit(ptr noundef) #1

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @at_exit() #0 {
  %1 = call i32 @puts(ptr noundef @.str.11)
  ret void
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) #1

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal ptr @w(ptr noundef %0) #0 {
  %2 = alloca ptr, align 8
  store ptr %0, ptr %2, align 8
  %3 = load ptr, ptr %2, align 8
  %4 = load i32, ptr %3, align 4
  %5 = call i32 (ptr, ...) @printf(ptr noundef @.str.12, i32 noundef %4)
  %6 = load ptr, ptr %2, align 8
  ret ptr %6
}

declare i32 @pthread_join(ptr noundef, ptr noundef) #1

declare i32 @printf(ptr noundef, ...) #1

attributes #0 = { noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 4, !"probe-stack", !"inline-asm"}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"Alpine clang version 23.1.5"}
