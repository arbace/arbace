; native-runtime-1222 (doc/core/BACKEND-PILOT.md §34; the review's ia.c, ib.c): two C modules (llvm-init-2.ll the second), each with a
; constructor and a destructor function: both modules' run, the destructor functions last, after a handler a constructor gave to
; atexit. Lines of gcc 15.2.0's and clang 23.1.5's programs. IR by clang 23.1.5 -O0 -S -emit-llvm.
;   constructor a
;   constructor b
;   main b=2
;   atexit from a constructor
;   destructor b
;   destructor a
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

@.str = private unnamed_addr constant [14 x i8] c"constructor a\00", align 1
@.str.1 = private unnamed_addr constant [13 x i8] c"destructor a\00", align 1
@.str.2 = private unnamed_addr constant [11 x i8] c"main b=%d\0A\00", align 1
@b = external global i32, align 4
@.str.3 = private unnamed_addr constant [26 x i8] c"atexit from a constructor\00", align 1
@llvm.global_ctors = appending global [1 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @ca, ptr null }]
@llvm.global_dtors = appending global [1 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @da, ptr null }]

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @ca() #0 {
  %1 = call i32 @puts(ptr noundef @.str)
  %2 = call i32 @atexit(ptr noundef @late)
  ret void
}

declare i32 @puts(ptr noundef) #1

declare i32 @atexit(ptr noundef) #1

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @late() #0 {
  %1 = call i32 @puts(ptr noundef @.str.3)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @da() #0 {
  %1 = call i32 @puts(ptr noundef @.str.1)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define dso_local i32 @main() #0 {
  %1 = alloca i32, align 4
  store i32 0, ptr %1, align 4
  %2 = load i32, ptr @b, align 4
  %3 = call i32 (ptr, ...) @printf(ptr noundef @.str.2, i32 noundef %2)
  ret i32 0
}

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
