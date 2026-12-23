; llvm-left-1223 (arbace.cpp.lower/structors): a null entry ends llvm.global_ctors, the rest never run, and a list may be a zeroinitializer. Both threw
; ("nth not supported on this type: Symbol"). Lines of clang 23.1.5's program; its -O0 IR, the null entry and the empty list written by hand.
;   first
;   main
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

@.str = private unnamed_addr constant [6 x i8] c"first\00", align 1
@.str.1 = private unnamed_addr constant [21 x i8] c"after the null entry\00", align 1
@.str.2 = private unnamed_addr constant [5 x i8] c"last\00", align 1
@.str.3 = private unnamed_addr constant [5 x i8] c"main\00", align 1
@llvm.global_ctors = appending global [3 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 200, ptr @first, ptr null }, { i32, ptr, ptr } { i32 100, ptr null, ptr null }, { i32, ptr, ptr } { i32 300, ptr @after, ptr null }]
@llvm.global_dtors = appending global [0 x { i32, ptr, ptr }] zeroinitializer

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @first() #0 {
  %1 = call i32 @puts(ptr noundef @.str)
  ret void
}

declare i32 @puts(ptr noundef) #1

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @after() #0 {
  %1 = call i32 @puts(ptr noundef @.str.1)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define internal void @last() #0 {
  %1 = call i32 @puts(ptr noundef @.str.2)
  ret void
}

; Function Attrs: noinline nounwind optnone sspstrong uwtable
define dso_local i32 @main() #0 {
  %1 = alloca i32, align 4
  store i32 0, ptr %1, align 4
  %2 = call i32 @puts(ptr noundef @.str.3)
  ret i32 0
}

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
