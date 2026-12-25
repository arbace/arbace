; A variadic argument aligned at 16 bytes after one int (cpp-loud-1224; clang 23.1.5's -O1, its llvm.ptrmask written as an and): the callee finds the long double at the
; next multiple of 16 (x86-64 psABI 3.5.7). ci laid variadic arguments every 8 bytes, unpadded, and both roads had printed 100, then refused it by name;
; since c-va-align-1224 ci starts each at the next multiple of its alignment. Its output (lli 23.1.5's)
;   139
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%struct.__va_list_tag = type { i32, i32, ptr, ptr }

@.str = private unnamed_addr constant [4 x i8] c"%d\0A\00", align 1

define dso_local i32 @f(i32 %0, ...) local_unnamed_addr #0 {
  %2 = alloca [1 x %struct.__va_list_tag], align 16
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #6
  call void @llvm.va_start.p0(ptr nonnull %2)
  %3 = load i32, ptr %2, align 16
  %4 = icmp ult i32 %3, 41
  br i1 %4, label %5, label %11

5:                                                ; preds = %1
  %6 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %7 = load ptr, ptr %6, align 16
  %8 = zext nneg i32 %3 to i64
  %9 = getelementptr i8, ptr %7, i64 %8
  %10 = add nuw nsw i32 %3, 8
  store i32 %10, ptr %2, align 16
  br label %15

11:                                               ; preds = %1
  %12 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %13 = load ptr, ptr %12, align 8
  %14 = getelementptr i8, ptr %13, i64 8
  store ptr %14, ptr %12, align 8
  br label %15

15:                                               ; preds = %11, %5
  %16 = phi ptr [ %9, %5 ], [ %13, %11 ]
  %17 = load i32, ptr %16, align 4, !tbaa !9
  %18 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %19 = load ptr, ptr %18, align 8
  %20 = getelementptr inbounds nuw i8, ptr %19, i64 15
  %m1 = ptrtoint ptr %20 to i64
  %n1 = and i64 %m1, -16
  %21 = inttoptr i64 %n1 to ptr
  %22 = getelementptr i8, ptr %21, i64 16
  store ptr %22, ptr %18, align 8
  %23 = load x86_fp80, ptr %21, align 16, !tbaa !10
  %24 = load i32, ptr %2, align 16
  %25 = icmp ult i32 %24, 41
  br i1 %25, label %26, label %32

26:                                               ; preds = %15
  %27 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %28 = load ptr, ptr %27, align 16
  %29 = zext nneg i32 %24 to i64
  %30 = getelementptr i8, ptr %28, i64 %29
  %31 = add nuw nsw i32 %24, 8
  store i32 %31, ptr %2, align 16
  br label %34

32:                                               ; preds = %15
  %33 = getelementptr i8, ptr %21, i64 24
  store ptr %33, ptr %18, align 8
  br label %34

34:                                               ; preds = %32, %26
  %35 = phi ptr [ %30, %26 ], [ %22, %32 ]
  %36 = mul nsw i32 %17, 10
  %37 = fptosi x86_fp80 %23 to i32
  %38 = add nsw i32 %36, %37
  %39 = mul nsw i32 %38, 10
  %40 = load i32, ptr %35, align 4, !tbaa !9
  %41 = add nsw i32 %40, %39
  call void @llvm.va_end.p0(ptr %2)
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #6
  ret i32 %41
}

declare void @llvm.lifetime.start.p0(ptr captures(none)) #1

declare void @llvm.va_start.p0(ptr) #2

declare void @llvm.va_end.p0(ptr) #2

declare void @llvm.lifetime.end.p0(ptr captures(none)) #1

define dso_local noundef i32 @main() local_unnamed_addr #4 {
  %1 = tail call i32 (i32, ...) @f(i32 poison, i32 noundef 1, x86_fp80 noundef 3.000000e+00, i32 noundef 9)
  %2 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, i32 noundef %1)
  ret i32 0
}

declare noundef i32 @printf(ptr noundef readonly captures(none), ...) local_unnamed_addr #5

attributes #0 = { mustprogress nofree noinline norecurse nosync nounwind sspstrong willreturn "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #2 = { mustprogress nocallback nofree nosync nounwind willreturn }
attributes #3 = { mustprogress nocallback nocreateundeforpoison nofree nosync nounwind speculatable willreturn memory(none) }
attributes #4 = { nofree nounwind sspstrong "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { nofree nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { nounwind }

!llvm.module.flags = !{!0, !1, !2}
!llvm.errno.tbaa = !{!4}

!0 = !{i32 4, !"probe-stack", !"inline-asm"}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!4 = !{!5, !6, i64 0}
!5 = !{!"__libc_errno", !6, i64 0}
!6 = !{!"int", !7, i64 0}
!7 = !{!"omnipotent char", !8, i64 0}
!8 = !{!"Simple C/C++ TBAA"}
!9 = !{!6, !6, i64 0}
!10 = !{!11, !11, i64 0}
!11 = !{!"long double", !7, i64 0}
