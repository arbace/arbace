; shape-x87's C++ half by clang 23.1.6 (-O0 -S -emit-llvm):
; #include <stdio.h>
; extern "C" { struct L { long double x; }; L c_g(int k); }
; int main() { printf("%Lg\n", c_g(-3).x); }
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.L = type { x86_fp80 }

@.str = private unnamed_addr constant [5 x i8] c"%Lg\0A\00", align 1

; Function Attrs: mustprogress noinline norecurse optnone sspstrong uwtable
define dso_local noundef i32 @main() #0 {
  %1 = alloca %struct.L, align 16
  %2 = call x86_fp80 @c_g(i32 noundef -3)
  store x86_fp80 %2, ptr %1, align 16
  %3 = getelementptr inbounds nuw %struct.L, ptr %1, i32 0, i32 0
  %4 = load x86_fp80, ptr %3, align 16
  %5 = call i32 (ptr, ...) @printf(ptr noundef @.str, x86_fp80 noundef %4)
  ret i32 0
}

declare i32 @printf(ptr noundef, ...) #1

declare x86_fp80 @c_g(i32 noundef) #1

attributes #0 = { mustprogress noinline norecurse optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 7, !"uwtable", i32 2}
!3 = !{i32 7, !"frame-pointer", i32 2}
!4 = !{!"Alpine clang version 23.1.6"}
