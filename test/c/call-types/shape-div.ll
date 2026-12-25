; clang 23.1.6's IR (-O0) of a C++ program alone that calls std::div, std::ldiv, std::imaxdiv and inet_ntoa, musl's C: a struct in registers
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.div_t = type { i32, i32 }
%struct.ldiv_t = type { i64, i64 }
%struct.imaxdiv_t = type { i64, i64 }
%struct.in_addr = type { i32 }

@.str = private unnamed_addr constant [15 x i8] c"%d %d %ld %ld\0A\00", align 1
@.str.1 = private unnamed_addr constant [9 x i8] c"%jd %jd\0A\00", align 1
@.str.2 = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1

; Function Attrs: mustprogress noinline norecurse optnone sspstrong uwtable
define dso_local noundef i32 @main() #0 {
  %1 = alloca %struct.div_t, align 4
  %2 = alloca %struct.ldiv_t, align 8
  %3 = alloca %struct.imaxdiv_t, align 8
  %4 = alloca %struct.in_addr, align 4
  %5 = alloca %struct.in_addr, align 4
  %6 = call i64 @div(i32 noundef -17, i32 noundef 5)
  store i64 %6, ptr %1, align 4
  %7 = call { i64, i64 } @ldiv(i64 noundef 100000000007, i64 noundef 10)
  %8 = getelementptr inbounds nuw { i64, i64 }, ptr %2, i32 0, i32 0
  %9 = extractvalue { i64, i64 } %7, 0
  store i64 %9, ptr %8, align 8
  %10 = getelementptr inbounds nuw { i64, i64 }, ptr %2, i32 0, i32 1
  %11 = extractvalue { i64, i64 } %7, 1
  store i64 %11, ptr %10, align 8
  %12 = getelementptr inbounds nuw %struct.div_t, ptr %1, i32 0, i32 0
  %13 = load i32, ptr %12, align 4
  %14 = getelementptr inbounds nuw %struct.div_t, ptr %1, i32 0, i32 1
  %15 = load i32, ptr %14, align 4
  %16 = getelementptr inbounds nuw %struct.ldiv_t, ptr %2, i32 0, i32 0
  %17 = load i64, ptr %16, align 8
  %18 = getelementptr inbounds nuw %struct.ldiv_t, ptr %2, i32 0, i32 1
  %19 = load i64, ptr %18, align 8
  %20 = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %13, i32 noundef %15, i64 noundef %17, i64 noundef %19)
  %21 = call { i64, i64 } @imaxdiv(i64 noundef 9, i64 noundef -4)
  %22 = getelementptr inbounds nuw { i64, i64 }, ptr %3, i32 0, i32 0
  %23 = extractvalue { i64, i64 } %21, 0
  store i64 %23, ptr %22, align 8
  %24 = getelementptr inbounds nuw { i64, i64 }, ptr %3, i32 0, i32 1
  %25 = extractvalue { i64, i64 } %21, 1
  store i64 %25, ptr %24, align 8
  %26 = getelementptr inbounds nuw %struct.imaxdiv_t, ptr %3, i32 0, i32 0
  %27 = load i64, ptr %26, align 8
  %28 = getelementptr inbounds nuw %struct.imaxdiv_t, ptr %3, i32 0, i32 1
  %29 = load i64, ptr %28, align 8
  %30 = call i32 (ptr, ...) @printf(ptr noundef @.str.1, i64 noundef %27, i64 noundef %29)
  %31 = call i32 @htonl(i32 noundef 167772673)
  %32 = getelementptr inbounds nuw %struct.in_addr, ptr %4, i32 0, i32 0
  store i32 %31, ptr %32, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %5, ptr align 4 %4, i64 4, i1 false)
  %33 = getelementptr inbounds nuw %struct.in_addr, ptr %5, i32 0, i32 0
  %34 = load i32, ptr %33, align 4
  %35 = call ptr @inet_ntoa(i32 %34)
  %36 = call i32 (ptr, ...) @printf(ptr noundef @.str.2, ptr noundef %35)
  ret i32 0
}

declare i64 @div(i32 noundef, i32 noundef) #1

declare { i64, i64 } @ldiv(i64 noundef, i64 noundef) #1

declare i32 @printf(ptr noundef, ...) #1

declare { i64, i64 } @imaxdiv(i64 noundef, i64 noundef) #1

declare i32 @htonl(i32 noundef) #1

declare ptr @inet_ntoa(i32) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #2

attributes #0 = { mustprogress noinline norecurse optnone sspstrong uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }

!llvm.module.flags = !{!0, !1, !2, !3}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 7, !"uwtable", i32 2}
!3 = !{i32 7, !"frame-pointer", i32 2}
!4 = !{!"Alpine clang version 23.1.6"}
