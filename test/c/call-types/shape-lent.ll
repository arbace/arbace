; shape-lent's C++ half by clang 23.1.6 (-O0 -S -emit-llvm):
; #include <stdio.h>
; extern "C" { typedef float v4 __attribute__((vector_size(16)));
; struct L { long double x; }; struct A { alignas(16) int a; }; union V { v4 v; float f[4]; };
; L c_l(int, short); A c_a(int); V c_v(double); L (*g_l(void))(int, short); A (*g_a(void))(int); V (*g_v(void))(double); }
; static A own(int k) { return A{k + 1}; }
; int main() {
;   V v = c_v(0.5), w = g_v()(-2.25);
;   printf("%Lg %Lg\n", c_l(-3, -2).x, g_l()(7, -1).x);
;   A (*f[])(int) = {g_a(), own};
;   printf("%d %d %d\n", c_a(-3).a, f[0](6), f[1](6));
;   printf("%g %g %g %g\n", v.f[0], v.f[3], w.f[0], w.f[3]);
; }
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%union.V = type { <4 x float> }
%struct.L = type { x86_fp80 }
%struct.A = type { i32, [12 x i8] }

@.str = private unnamed_addr constant [9 x i8] c"%Lg %Lg\0A\00", align 1
@.str.1 = private unnamed_addr constant [10 x i8] c"%d %d %d\0A\00", align 1
@.str.2 = private unnamed_addr constant [13 x i8] c"%g %g %g %g\0A\00", align 1

; Function Attrs: mustprogress noinline norecurse optnone sspstrong uwtable
define dso_local noundef i32 @main() #0 {
  %1 = alloca %union.V, align 16
  %2 = alloca %union.V, align 16
  %3 = alloca %struct.L, align 16
  %4 = alloca %struct.L, align 16
  %5 = alloca [2 x ptr], align 16
  %6 = alloca %struct.A, align 16
  %7 = alloca %struct.A, align 16
  %8 = alloca %struct.A, align 16
  %9 = call { double, double } @c_v(double noundef 5.000000e-01)
  %10 = getelementptr inbounds nuw %union.V, ptr %1, i32 0, i32 0
  %11 = getelementptr inbounds nuw { double, double }, ptr %10, i32 0, i32 0
  %12 = extractvalue { double, double } %9, 0
  store double %12, ptr %11, align 16
  %13 = getelementptr inbounds nuw { double, double }, ptr %10, i32 0, i32 1
  %14 = extractvalue { double, double } %9, 1
  store double %14, ptr %13, align 8
  %15 = call ptr @g_v()
  %16 = call { double, double } %15(double noundef -2.250000e+00)
  %17 = getelementptr inbounds nuw %union.V, ptr %2, i32 0, i32 0
  %18 = getelementptr inbounds nuw { double, double }, ptr %17, i32 0, i32 0
  %19 = extractvalue { double, double } %16, 0
  store double %19, ptr %18, align 16
  %20 = getelementptr inbounds nuw { double, double }, ptr %17, i32 0, i32 1
  %21 = extractvalue { double, double } %16, 1
  store double %21, ptr %20, align 8
  %22 = call x86_fp80 @c_l(i32 noundef -3, i16 noundef signext -2)
  store x86_fp80 %22, ptr %3, align 16
  %23 = getelementptr inbounds nuw %struct.L, ptr %3, i32 0, i32 0
  %24 = load x86_fp80, ptr %23, align 16
  %25 = call ptr @g_l()
  %26 = call x86_fp80 %25(i32 noundef 7, i16 noundef signext -1)
  store x86_fp80 %26, ptr %4, align 16
  %27 = getelementptr inbounds nuw %struct.L, ptr %4, i32 0, i32 0
  %28 = load x86_fp80, ptr %27, align 16
  %29 = call i32 (ptr, ...) @printf(ptr noundef @.str, x86_fp80 noundef %24, x86_fp80 noundef %28)
  %30 = call ptr @g_a()
  store ptr %30, ptr %5, align 8
  %31 = getelementptr inbounds ptr, ptr %5, i64 1
  store ptr @_ZL3owni, ptr %31, align 8
  %32 = call i32 @c_a(i32 noundef -3)
  %33 = getelementptr inbounds nuw %struct.A, ptr %6, i32 0, i32 0
  store i32 %32, ptr %33, align 16
  %34 = getelementptr inbounds nuw %struct.A, ptr %6, i32 0, i32 0
  %35 = load i32, ptr %34, align 16
  %36 = getelementptr inbounds [2 x ptr], ptr %5, i64 0, i64 0
  %37 = load ptr, ptr %36, align 16
  %38 = call i32 %37(i32 noundef 6)
  %39 = getelementptr inbounds nuw %struct.A, ptr %7, i32 0, i32 0
  store i32 %38, ptr %39, align 16
  %40 = getelementptr inbounds [2 x ptr], ptr %5, i64 0, i64 1
  %41 = load ptr, ptr %40, align 8
  %42 = call i32 %41(i32 noundef 6)
  %43 = getelementptr inbounds nuw %struct.A, ptr %8, i32 0, i32 0
  store i32 %42, ptr %43, align 16
  %44 = getelementptr inbounds nuw %struct.A, ptr %7, i32 0, i32 0
  %45 = load i32, ptr %44, align 16
  %46 = getelementptr inbounds nuw %struct.A, ptr %8, i32 0, i32 0
  %47 = load i32, ptr %46, align 16
  %48 = call i32 (ptr, ...) @printf(ptr noundef @.str.1, i32 noundef %35, i32 %45, i32 %47)
  %49 = getelementptr inbounds [4 x float], ptr %1, i64 0, i64 0
  %50 = load float, ptr %49, align 16
  %51 = fpext float %50 to double
  %52 = getelementptr inbounds [4 x float], ptr %1, i64 0, i64 3
  %53 = load float, ptr %52, align 4
  %54 = fpext float %53 to double
  %55 = getelementptr inbounds [4 x float], ptr %2, i64 0, i64 0
  %56 = load float, ptr %55, align 16
  %57 = fpext float %56 to double
  %58 = getelementptr inbounds [4 x float], ptr %2, i64 0, i64 3
  %59 = load float, ptr %58, align 4
  %60 = fpext float %59 to double
  %61 = call i32 (ptr, ...) @printf(ptr noundef @.str.2, double noundef %51, double noundef %54, double noundef %57, double noundef %60)
  ret i32 0
}

declare { double, double } @c_v(double noundef) #1

declare ptr @g_v() #1

declare i32 @printf(ptr noundef, ...) #1

declare x86_fp80 @c_l(i32 noundef, i16 noundef signext) #1

declare ptr @g_l() #1

declare ptr @g_a() #1

; Function Attrs: mustprogress noinline nounwind optnone sspstrong uwtable
define internal i32 @_ZL3owni(i32 noundef %0) #2 {
  %2 = alloca %struct.A, align 16
  %3 = alloca i32, align 4
  store i32 %0, ptr %3, align 4
  %4 = getelementptr inbounds nuw %struct.A, ptr %2, i32 0, i32 0
  %5 = load i32, ptr %3, align 4
  %6 = add nsw i32 %5, 1
  store i32 %6, ptr %4, align 16
  %7 = getelementptr inbounds nuw %struct.A, ptr %2, i32 0, i32 0
  %8 = load i32, ptr %7, align 16
  ret i32 %8
}

declare i32 @c_a(i32 noundef) #1

attributes #0 = { mustprogress noinline norecurse optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { mustprogress noinline nounwind optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 7, !"uwtable", i32 2}
!3 = !{i32 7, !"frame-pointer", i32 2}
!4 = !{!"Alpine clang version 23.1.6"}
