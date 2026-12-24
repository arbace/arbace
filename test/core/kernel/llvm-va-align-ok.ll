; Variadic arguments aligned at 16 bytes where ci lays them right (cpp-loud-1224): a long double, an __int128 and a class of a long double
; whose place among the 8-byte slots is a multiple of 16 already, and a long double for musl's printf, whose C reads ci's own layout.
; clang 23.1.5's -O1, its llvm.ptrmask written as an and; its output (lli 23.1.5's)
;   239 439 239
;   1 2.5
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%struct.L = type { x86_fp80 }
%struct.__va_list_tag = type { i32, i32, ptr, ptr }

@__const.main.l = private unnamed_addr constant %struct.L { x86_fp80 3.000000e+00 }, align 16
@.str = private unnamed_addr constant [10 x i8] c"%d %d %d\0A\00", align 1
@.str.1 = private unnamed_addr constant [10 x i8] c"%d %.1Lf\0A\00", align 1

define dso_local i32 @f(i32 noundef %0, ...) local_unnamed_addr #0 {
  %2 = alloca [1 x %struct.__va_list_tag], align 16
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #6
  call void @llvm.va_start.p0(ptr nonnull %2)
  %3 = icmp sgt i32 %0, 0
  br i1 %3, label %4, label %12

4:                                                ; preds = %1
  %5 = load i32, ptr %2, align 16
  %6 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %7 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %8 = load ptr, ptr %7, align 16
  %9 = load ptr, ptr %6, align 8
  br label %22

10:                                               ; preds = %34
  %11 = mul nsw i32 %39, 10
  br label %12

12:                                               ; preds = %10, %1
  %13 = phi i32 [ 0, %1 ], [ %11, %10 ]
  %14 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %15 = load ptr, ptr %14, align 8
  %16 = getelementptr inbounds nuw i8, ptr %15, i64 15
  %m1 = ptrtoint ptr %16 to i64
  %n1 = and i64 %m1, -16
  %17 = inttoptr i64 %n1 to ptr
  %18 = getelementptr i8, ptr %17, i64 16
  store ptr %18, ptr %14, align 8
  %19 = load x86_fp80, ptr %17, align 16, !tbaa !9
  %20 = load i32, ptr %2, align 16
  %21 = icmp ult i32 %20, 41
  br i1 %21, label %42, label %48

22:                                               ; preds = %4, %34
  %23 = phi ptr [ %9, %4 ], [ %35, %34 ]
  %24 = phi i32 [ 0, %4 ], [ %39, %34 ]
  %25 = phi i32 [ 0, %4 ], [ %40, %34 ]
  %26 = phi i32 [ %5, %4 ], [ %36, %34 ]
  %27 = icmp ult i32 %26, 41
  br i1 %27, label %28, label %32

28:                                               ; preds = %22
  %29 = zext nneg i32 %26 to i64
  %30 = getelementptr i8, ptr %8, i64 %29
  %31 = add nuw nsw i32 %26, 8
  store i32 %31, ptr %2, align 16
  br label %34

32:                                               ; preds = %22
  %33 = getelementptr i8, ptr %23, i64 8
  store ptr %33, ptr %6, align 8
  br label %34

34:                                               ; preds = %32, %28
  %35 = phi ptr [ %23, %28 ], [ %33, %32 ]
  %36 = phi i32 [ %31, %28 ], [ %26, %32 ]
  %37 = phi ptr [ %30, %28 ], [ %23, %32 ]
  %38 = load i32, ptr %37, align 4, !tbaa !11
  %39 = add nsw i32 %38, %24
  %40 = add nuw nsw i32 %25, 1
  %41 = icmp eq i32 %40, %0
  br i1 %41, label %10, label %22, !llvm.loop !12

42:                                               ; preds = %12
  %43 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %44 = load ptr, ptr %43, align 16
  %45 = zext nneg i32 %20 to i64
  %46 = getelementptr i8, ptr %44, i64 %45
  %47 = add nuw nsw i32 %20, 8
  store i32 %47, ptr %2, align 16
  br label %50

48:                                               ; preds = %12
  %49 = getelementptr i8, ptr %17, i64 24
  store ptr %49, ptr %14, align 8
  br label %50

50:                                               ; preds = %48, %42
  %51 = phi ptr [ %46, %42 ], [ %18, %48 ]
  %52 = fptosi x86_fp80 %19 to i32
  %53 = add nsw i32 %13, %52
  %54 = mul nsw i32 %53, 10
  %55 = load i32, ptr %51, align 4, !tbaa !11
  %56 = add nsw i32 %55, %54
  call void @llvm.va_end.p0(ptr %2)
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #6
  ret i32 %56
}

declare void @llvm.lifetime.start.p0(ptr captures(none)) #1

declare void @llvm.va_start.p0(ptr) #2

declare void @llvm.lifetime.end.p0(ptr captures(none)) #1

declare void @llvm.va_end.p0(ptr) #2

define dso_local i32 @g(i32 noundef %0, ...) local_unnamed_addr #0 {
  %2 = alloca [1 x %struct.__va_list_tag], align 16
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #6
  call void @llvm.va_start.p0(ptr nonnull %2)
  %3 = icmp sgt i32 %0, 0
  br i1 %3, label %4, label %12

4:                                                ; preds = %1
  %5 = load i32, ptr %2, align 16
  %6 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %7 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %8 = load ptr, ptr %7, align 16
  %9 = load ptr, ptr %6, align 8
  br label %16

10:                                               ; preds = %28
  %11 = mul nsw i32 %33, 10
  br label %12

12:                                               ; preds = %10, %1
  %13 = phi i32 [ 0, %1 ], [ %11, %10 ]
  %14 = load i32, ptr %2, align 16
  %15 = icmp ult i32 %14, 33
  br i1 %15, label %36, label %44

16:                                               ; preds = %4, %28
  %17 = phi ptr [ %9, %4 ], [ %29, %28 ]
  %18 = phi i32 [ 0, %4 ], [ %33, %28 ]
  %19 = phi i32 [ 0, %4 ], [ %34, %28 ]
  %20 = phi i32 [ %5, %4 ], [ %30, %28 ]
  %21 = icmp ult i32 %20, 41
  br i1 %21, label %22, label %26

22:                                               ; preds = %16
  %23 = zext nneg i32 %20 to i64
  %24 = getelementptr i8, ptr %8, i64 %23
  %25 = add nuw nsw i32 %20, 8
  store i32 %25, ptr %2, align 16
  br label %28

26:                                               ; preds = %16
  %27 = getelementptr i8, ptr %17, i64 8
  store ptr %27, ptr %6, align 8
  br label %28

28:                                               ; preds = %26, %22
  %29 = phi ptr [ %17, %22 ], [ %27, %26 ]
  %30 = phi i32 [ %25, %22 ], [ %20, %26 ]
  %31 = phi ptr [ %24, %22 ], [ %17, %26 ]
  %32 = load i32, ptr %31, align 4, !tbaa !11
  %33 = add nsw i32 %32, %18
  %34 = add nuw nsw i32 %19, 1
  %35 = icmp eq i32 %34, %0
  br i1 %35, label %10, label %16, !llvm.loop !15

36:                                               ; preds = %12
  %37 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %38 = load ptr, ptr %37, align 16
  %39 = zext nneg i32 %14 to i64
  %40 = getelementptr i8, ptr %38, i64 %39
  %41 = load i128, ptr %40, align 8
  %42 = add nuw nsw i32 %14, 16
  store i32 %42, ptr %2, align 16
  %43 = trunc i128 %41 to i32
  br label %52

44:                                               ; preds = %12
  %45 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %46 = load ptr, ptr %45, align 8
  %47 = getelementptr inbounds nuw i8, ptr %46, i64 15
  %m2 = ptrtoint ptr %47 to i64
  %n2 = and i64 %m2, -16
  %48 = inttoptr i64 %n2 to ptr
  %49 = getelementptr i8, ptr %48, i64 16
  store ptr %49, ptr %45, align 8
  %50 = load i128, ptr %48, align 16, !tbaa !16
  %51 = trunc i128 %50 to i32
  br label %52

52:                                               ; preds = %44, %36
  %53 = phi i32 [ %51, %44 ], [ %43, %36 ]
  %54 = load i32, ptr %2, align 16
  %55 = icmp ult i32 %54, 41
  br i1 %55, label %56, label %62

56:                                               ; preds = %52
  %57 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %58 = load ptr, ptr %57, align 16
  %59 = zext nneg i32 %54 to i64
  %60 = getelementptr i8, ptr %58, i64 %59
  %61 = add nuw nsw i32 %54, 8
  store i32 %61, ptr %2, align 16
  br label %66

62:                                               ; preds = %52
  %63 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %64 = load ptr, ptr %63, align 8
  %65 = getelementptr i8, ptr %64, i64 8
  store ptr %65, ptr %63, align 8
  br label %66

66:                                               ; preds = %62, %56
  %67 = phi ptr [ %60, %56 ], [ %64, %62 ]
  %68 = add nsw i32 %53, %13
  %69 = mul nsw i32 %68, 10
  %70 = load i32, ptr %67, align 4, !tbaa !11
  %71 = add nsw i32 %70, %69
  call void @llvm.va_end.p0(ptr %2)
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #6
  ret i32 %71
}

define dso_local i32 @h(i32 noundef %0, ...) local_unnamed_addr #0 {
  %2 = alloca [1 x %struct.__va_list_tag], align 16
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #6
  call void @llvm.va_start.p0(ptr nonnull %2)
  %3 = icmp sgt i32 %0, 0
  br i1 %3, label %4, label %12

4:                                                ; preds = %1
  %5 = load i32, ptr %2, align 16
  %6 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %7 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %8 = load ptr, ptr %7, align 16
  %9 = load ptr, ptr %6, align 8
  br label %22

10:                                               ; preds = %34
  %11 = mul nsw i32 %39, 10
  br label %12

12:                                               ; preds = %10, %1
  %13 = phi i32 [ 0, %1 ], [ %11, %10 ]
  %14 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %15 = load ptr, ptr %14, align 8
  %16 = getelementptr inbounds nuw i8, ptr %15, i64 15
  %m3 = ptrtoint ptr %16 to i64
  %n3 = and i64 %m3, -16
  %17 = inttoptr i64 %n3 to ptr
  %18 = getelementptr i8, ptr %17, i64 16
  store ptr %18, ptr %14, align 8
  %19 = load x86_fp80, ptr %17, align 16
  %20 = load i32, ptr %2, align 16
  %21 = icmp ult i32 %20, 41
  br i1 %21, label %42, label %48

22:                                               ; preds = %4, %34
  %23 = phi ptr [ %9, %4 ], [ %35, %34 ]
  %24 = phi i32 [ 0, %4 ], [ %39, %34 ]
  %25 = phi i32 [ 0, %4 ], [ %40, %34 ]
  %26 = phi i32 [ %5, %4 ], [ %36, %34 ]
  %27 = icmp ult i32 %26, 41
  br i1 %27, label %28, label %32

28:                                               ; preds = %22
  %29 = zext nneg i32 %26 to i64
  %30 = getelementptr i8, ptr %8, i64 %29
  %31 = add nuw nsw i32 %26, 8
  store i32 %31, ptr %2, align 16
  br label %34

32:                                               ; preds = %22
  %33 = getelementptr i8, ptr %23, i64 8
  store ptr %33, ptr %6, align 8
  br label %34

34:                                               ; preds = %32, %28
  %35 = phi ptr [ %23, %28 ], [ %33, %32 ]
  %36 = phi i32 [ %31, %28 ], [ %26, %32 ]
  %37 = phi ptr [ %30, %28 ], [ %23, %32 ]
  %38 = load i32, ptr %37, align 4, !tbaa !11
  %39 = add nsw i32 %38, %24
  %40 = add nuw nsw i32 %25, 1
  %41 = icmp eq i32 %40, %0
  br i1 %41, label %10, label %22, !llvm.loop !18

42:                                               ; preds = %12
  %43 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %44 = load ptr, ptr %43, align 16
  %45 = zext nneg i32 %20 to i64
  %46 = getelementptr i8, ptr %44, i64 %45
  %47 = add nuw nsw i32 %20, 8
  store i32 %47, ptr %2, align 16
  br label %50

48:                                               ; preds = %12
  %49 = getelementptr i8, ptr %17, i64 24
  store ptr %49, ptr %14, align 8
  br label %50

50:                                               ; preds = %48, %42
  %51 = phi ptr [ %46, %42 ], [ %18, %48 ]
  %52 = fptosi x86_fp80 %19 to i32
  %53 = add nsw i32 %13, %52
  %54 = mul nsw i32 %53, 10
  %55 = load i32, ptr %51, align 4, !tbaa !11
  %56 = add nsw i32 %55, %54
  call void @llvm.va_end.p0(ptr %2)
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #6
  ret i32 %56
}

define dso_local noundef i32 @main() local_unnamed_addr #4 {
  %1 = tail call i32 (i32, ...) @f(i32 noundef 2, i32 noundef 1, i32 noundef 1, x86_fp80 noundef 3.000000e+00, i32 noundef 9)
  %2 = tail call i32 (i32, ...) @g(i32 noundef 4, i32 noundef 1, i32 noundef 1, i32 noundef 1, i32 noundef 1, i128 noundef 3, i32 noundef 9)
  %3 = tail call i32 (i32, ...) @h(i32 noundef 2, i32 noundef 1, i32 noundef 1, ptr noundef nonnull byval(%struct.L) align 16 @__const.main.l, i32 noundef 9)
  %4 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, i32 noundef %1, i32 noundef %2, i32 noundef %3)
  %5 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.1, i32 noundef 1, x86_fp80 noundef 2.500000e+00)
  ret i32 0
}

declare noundef i32 @printf(ptr noundef readonly captures(none), ...) local_unnamed_addr #5

attributes #0 = { nofree noinline norecurse nosync nounwind sspstrong "min-legal-vector-width"="0" "no-trapping-math"="true" "probe-stack"="inline-asm" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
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
!9 = !{!10, !10, i64 0}
!10 = !{!"long double", !7, i64 0}
!11 = !{!6, !6, i64 0}
!12 = distinct !{!12, !13, !14}
!13 = !{!"llvm.loop.mustprogress"}
!14 = !{!"llvm.loop.unroll.disable"}
!15 = distinct !{!15, !13, !14}
!16 = !{!17, !17, i64 0}
!17 = !{!"__int128", !7, i64 0}
!18 = distinct !{!18, !13, !14}
