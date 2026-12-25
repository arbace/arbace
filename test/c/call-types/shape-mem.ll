; shape-mem's C++ half by clang 23.1.6 (-O0 -S -emit-llvm):
; #include <stdio.h>
; extern "C" { struct S { long a, b, c; };
; S c_g(int k); S c_u(short x, unsigned char y, int z); void c_calls(void);
; S x_g(int k) { return S{1, 2, k}; }
; S x_u(short x, unsigned char y, int z) { return S{x, y, z}; } }
; int main() { S r = c_g(-3); printf("%ld %ld %ld\n", r.a, r.b, r.c); r = c_u(-2, 200, -5); printf("%ld %ld %ld\n", r.a, r.b, r.c); c_calls(); }
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.S = type { i64, i64, i64 }

@.str = private unnamed_addr constant [13 x i8] c"%ld %ld %ld\0A\00", align 1

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define dso_local void @x_g(ptr dead_on_unwind noalias writable sret(%struct.S) align 8 %0, i32 noundef %1) #0 {
  %3 = alloca i32, align 4
  store i32 %1, ptr %3, align 4
  %4 = getelementptr inbounds nuw %struct.S, ptr %0, i32 0, i32 0
  store i64 1, ptr %4, align 8
  %5 = getelementptr inbounds nuw %struct.S, ptr %0, i32 0, i32 1
  store i64 2, ptr %5, align 8
  %6 = getelementptr inbounds nuw %struct.S, ptr %0, i32 0, i32 2
  %7 = load i32, ptr %3, align 4
  %8 = sext i32 %7 to i64
  store i64 %8, ptr %6, align 8
  ret void
}

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define dso_local void @x_u(ptr dead_on_unwind noalias writable sret(%struct.S) align 8 %0, i16 noundef signext %1, i8 noundef zeroext %2, i32 noundef %3) #0 {
  %5 = alloca i16, align 2
  %6 = alloca i8, align 1
  %7 = alloca i32, align 4
  store i16 %1, ptr %5, align 2
  store i8 %2, ptr %6, align 1
  store i32 %3, ptr %7, align 4
  %8 = getelementptr inbounds nuw %struct.S, ptr %0, i32 0, i32 0
  %9 = load i16, ptr %5, align 2
  %10 = sext i16 %9 to i64
  store i64 %10, ptr %8, align 8
  %11 = getelementptr inbounds nuw %struct.S, ptr %0, i32 0, i32 1
  %12 = load i8, ptr %6, align 1
  %13 = zext i8 %12 to i64
  store i64 %13, ptr %11, align 8
  %14 = getelementptr inbounds nuw %struct.S, ptr %0, i32 0, i32 2
  %15 = load i32, ptr %7, align 4
  %16 = sext i32 %15 to i64
  store i64 %16, ptr %14, align 8
  ret void
}

; Function Attrs: mustprogress noinline norecurse optnone sspstrong uwtable
define dso_local noundef i32 @main() #1 {
  %1 = alloca %struct.S, align 8
  %2 = alloca %struct.S, align 8
  call void @c_g(ptr dead_on_unwind writable sret(%struct.S) align 8 %1, i32 noundef -3)
  %3 = getelementptr inbounds nuw %struct.S, ptr %1, i32 0, i32 0
  %4 = load i64, ptr %3, align 8
  %5 = getelementptr inbounds nuw %struct.S, ptr %1, i32 0, i32 1
  %6 = load i64, ptr %5, align 8
  %7 = getelementptr inbounds nuw %struct.S, ptr %1, i32 0, i32 2
  %8 = load i64, ptr %7, align 8
  %9 = call i32 (ptr, ...) @printf(ptr noundef @.str, i64 noundef %4, i64 noundef %6, i64 noundef %8)
  call void @c_u(ptr dead_on_unwind writable sret(%struct.S) align 8 %2, i16 noundef signext -2, i8 noundef zeroext -56, i32 noundef -5)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %1, ptr align 8 %2, i64 24, i1 false)
  %10 = getelementptr inbounds nuw %struct.S, ptr %1, i32 0, i32 0
  %11 = load i64, ptr %10, align 8
  %12 = getelementptr inbounds nuw %struct.S, ptr %1, i32 0, i32 1
  %13 = load i64, ptr %12, align 8
  %14 = getelementptr inbounds nuw %struct.S, ptr %1, i32 0, i32 2
  %15 = load i64, ptr %14, align 8
  %16 = call i32 (ptr, ...) @printf(ptr noundef @.str, i64 noundef %11, i64 noundef %13, i64 noundef %15)
  call void @c_calls()
  ret i32 0
}

declare void @c_g(ptr dead_on_unwind writable sret(%struct.S) align 8, i32 noundef) #2

declare i32 @printf(ptr noundef, ...) #2

declare void @c_u(ptr dead_on_unwind writable sret(%struct.S) align 8, i16 noundef signext, i8 noundef zeroext, i32 noundef) #2

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #3

declare void @c_calls() #2

attributes #0 = { mustprogress noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { mustprogress noinline norecurse optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 7, !"uwtable", i32 2}
!3 = !{i32 7, !"frame-pointer", i32 2}
!4 = !{!"Alpine clang version 23.1.6"}
