; the C half of shape-rs.rs's program by clang 23.1.6 (-O2 -S -emit-llvm -std=gnu23)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.big = type { i64, double, i32 }
%struct.c9 = type { [9 x i8] }

@.str = private unnamed_addr constant [10 x i8] c"%g %g %g\0A\00", align 1
@.str.3 = private unnamed_addr constant [11 x i8] c"%ld %g %d\0A\00", align 1
@.str.4 = private unnamed_addr constant [8 x i8] c"%ld %g\0A\00", align 1
@.str.5 = private unnamed_addr constant [10 x i8] c"%g %d %g\0A\00", align 1
@.str.6 = private unnamed_addr constant [4 x i8] c"%d \00", align 1
@.str.7 = private unnamed_addr constant [4 x i8] c"%g\0A\00", align 1
@.str.8 = private unnamed_addr constant [4 x i8] c"%g \00", align 1

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local { <2 x float>, float } @c_f3(<2 x float> %0, float %1, i32 noundef %2) local_unnamed_addr #0 {
  %4 = sitofp i32 %2 to float
  %5 = extractelement <2 x float> %0, i64 0
  %6 = fadd float %5, %4
  %7 = insertelement <2 x float> poison, float %6, i64 0
  %8 = extractelement <2 x float> %0, i64 1
  %9 = fmul float %8, 2.000000e+00
  %10 = insertelement <2 x float> %7, float %9, i64 1
  %11 = fneg float %1
  %12 = insertvalue { <2 x float>, float } poison, <2 x float> %10, 0
  %13 = insertvalue { <2 x float>, float } %12, float %11, 1
  ret { <2 x float>, float } %13
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #1

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local { double, float } @c_df(i8 noundef signext %0, double %1, float %2, float noundef %3) local_unnamed_addr #2 {
  %5 = sitofp i8 %0 to double
  %6 = fadd double %1, %5
  %7 = fadd float %2, %3
  %8 = insertvalue { double, float } poison, double %6, 0
  %9 = insertvalue { double, float } %8, float %7, 1
  ret { double, float } %9
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local { i64, i8 } @c_c9(i64 %0, i8 %1) local_unnamed_addr #2 {
  %3 = add i8 %1, 1
  %4 = insertelement <2 x i64> poison, i64 %0, i64 0
  %5 = shufflevector <2 x i64> %4, <2 x i64> poison, <2 x i32> zeroinitializer
  %6 = and <2 x i64> %5, <i64 -1, i64 -72057594037927936>
  %7 = shufflevector <2 x i64> %6, <2 x i64> poison, <8 x i32> <i32 0, i32 0, i32 0, i32 0, i32 0, i32 0, i32 0, i32 1>
  %8 = add <8 x i64> %7, <i64 281474976710656, i64 1099511627776, i64 4294967296, i64 16777216, i64 65536, i64 256, i64 1, i64 72057594037927936>
  %9 = and <8 x i64> %8, <i64 71776119061217280, i64 280375465082880, i64 1095216660480, i64 4278190080, i64 16711680, i64 65280, i64 255, i64 -1>
  %10 = tail call i64 @llvm.vector.reduce.or.v8i64(<8 x i64> %9)
  %11 = insertvalue { i64, i8 } poison, i64 %10, 0
  %12 = insertvalue { i64, i8 } %11, i8 %3, 1
  ret { i64, i8 } %12
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #1

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #1

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local i64 @c_intf(i64 %0, i64 %1) local_unnamed_addr #2 {
  %3 = lshr i64 %0, 32
  %4 = trunc nuw i64 %3 to i32
  %5 = bitcast i32 %4 to float
  %6 = lshr i64 %1, 32
  %7 = trunc nuw i64 %6 to i32
  %8 = bitcast i32 %7 to float
  %9 = add i64 %1, %0
  %10 = fmul float %5, %8
  %11 = bitcast float %10 to i32
  %12 = zext i32 %11 to i64
  %13 = shl nuw i64 %12, 32
  %14 = and i64 %9, 4294967295
  %15 = or disjoint i64 %13, %14
  ret i64 %15
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(argmem: readwrite) uwtable
define dso_local void @c_big(ptr dead_on_unwind noalias nofree writable writeonly sret(%struct.big) align 8 captures(none) initializes((0, 24)) %0, i32 noundef %1, ptr nofree noundef byval(%struct.big) align 8 captures(none) %2) local_unnamed_addr #3 {
  %4 = sext i32 %1 to i64
  %5 = load i64, ptr %2, align 8, !tbaa !9
  %6 = add nsw i64 %5, %4
  store i64 %6, ptr %2, align 8, !tbaa !9
  %7 = sitofp i32 %1 to double
  %8 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %9 = load double, ptr %8, align 8, !tbaa !13
  %10 = fadd double %9, %7
  store double %10, ptr %8, align 8, !tbaa !13
  %11 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %12 = load i32, ptr %11, align 8, !tbaa !14
  %13 = add nsw i32 %12, %1
  store i32 %13, ptr %11, align 8, !tbaa !14
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %0, ptr noundef nonnull align 8 dereferenceable(24) %2, i64 24, i1 false), !tbaa.struct !15
  ret void
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local { i64, double } @c_s16(i64 %0, double %1, i64 %2, double %3, i64 %4, double %5, i64 %6, double %7) local_unnamed_addr #2 {
  %9 = mul nsw i64 %2, 10
  %10 = add nsw i64 %9, %0
  %11 = mul nsw i64 %4, 100
  %12 = add nsw i64 %10, %11
  %13 = mul nsw i64 %6, 1000
  %14 = add nsw i64 %12, %13
  %15 = fadd double %1, %3
  %16 = fadd double %15, %5
  %17 = fadd double %16, %7
  %18 = insertvalue { i64, double } poison, i64 %14, 0
  %19 = insertvalue { i64, double } %18, double %17, 1
  ret { i64, double } %19
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local float @c_one(float %0) local_unnamed_addr #2 {
  %2 = fmul float %0, 5.000000e-01
  ret float %2
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local range(i32 0, 16777216) i32 @c_sh(i32 %0) local_unnamed_addr #2 {
  %2 = add i32 %0, 65535
  %3 = add i32 %0, 65536
  %4 = and i32 %3, 16711680
  %5 = and i32 %2, 65535
  %6 = or disjoint i32 %4, %5
  ret i32 %6
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local { i64, float } @c_nest(i64 %0, float %1) local_unnamed_addr #2 {
  %3 = trunc i64 %0 to i32
  %4 = bitcast i32 %3 to float
  %5 = fadd float %1, %4
  %6 = bitcast float %5 to i32
  %7 = and i64 %0, -4294967296
  %8 = add i64 %7, -4294967296
  %9 = zext i32 %6 to i64
  %10 = or disjoint i64 %8, %9
  %11 = insertvalue { i64, float } poison, i64 %10, 0
  %12 = insertvalue { i64, float } %11, float %1, 1
  ret { i64, float } %12
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local i32 @c_num(i32 %0, i32 noundef %1) local_unnamed_addr #2 {
  %3 = icmp eq i32 %1, 0
  %4 = bitcast i32 %0 to float
  %5 = fmul float %4, 3.000000e+00
  %6 = bitcast float %5 to i32
  %7 = mul nsw i32 %0, 3
  %8 = select i1 %3, i32 %7, i32 %6
  ret i32 %8
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local { i64, i64 } @c_wide(i64 %0, i64 %1) local_unnamed_addr #2 {
  %3 = shl i64 %0, 24
  %4 = and i64 %3, 4278190080
  %5 = and i64 %1, -4278190081
  %6 = or disjoint i64 %5, %4
  %7 = insertvalue { i64, i64 } poison, i64 %0, 0
  %8 = insertvalue { i64, i64 } %7, i64 %6, 1
  ret { i64, i64 } %8
}

; Function Attrs: sspstrong uwtable
define dso_local void @c_drives() local_unnamed_addr #4 {
  %1 = alloca %struct.c9, align 8
  %2 = alloca %struct.big, align 8
  %3 = alloca %struct.big, align 8
  %4 = tail call { <2 x float>, float } @x_f3(<2 x float> <float 1.000000e+00, float 2.000000e+00>, float 3.000000e+00, i32 noundef 4)
  %5 = extractvalue { <2 x float>, float } %4, 0
  %6 = extractvalue { <2 x float>, float } %4, 1
  %7 = extractelement <2 x float> %5, i64 0
  %8 = fpext float %7 to double
  %9 = extractelement <2 x float> %5, i64 1
  %10 = fpext float %9 to double
  %11 = fpext float %6 to double
  %12 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, double noundef %8, double noundef %10, double noundef %11)
  call void @llvm.lifetime.start.p0(ptr nonnull %1) #10
  %13 = tail call { i64, i8 } @x_c9(i64 7523094288207667809, i8 0)
  %14 = extractvalue { i64, i8 } %13, 0
  store i64 %14, ptr %1, align 8
  %15 = getelementptr inbounds nuw i8, ptr %1, i64 8
  store i8 0, ptr %15, align 8, !tbaa !19
  %16 = call i32 @puts(ptr nonnull dereferenceable(1) %1)
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #10
  store i64 1, ptr %3, align 8, !tbaa !9
  %17 = getelementptr inbounds nuw i8, ptr %3, i64 8
  store double 2.500000e+00, ptr %17, align 8, !tbaa !13
  %18 = getelementptr inbounds nuw i8, ptr %3, i64 16
  store i32 3, ptr %18, align 8, !tbaa !14
  %19 = getelementptr inbounds nuw i8, ptr %3, i64 20
  store i32 0, ptr %19, align 4
  call void @x_big(ptr dead_on_unwind nonnull writable sret(%struct.big) align 8 %2, i32 noundef 5, ptr noundef nonnull byval(%struct.big) align 8 %3)
  %20 = load i64, ptr %2, align 8, !tbaa !9
  %21 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %22 = load double, ptr %21, align 8, !tbaa !13
  %23 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %24 = load i32, ptr %23, align 8, !tbaa !14
  %25 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.3, i64 noundef %20, double noundef %22, i32 noundef %24)
  %26 = call { i64, double } @x_s16(i64 1, double 5.000000e-01, i64 2, double 2.500000e-01, i64 3, double 1.000000e+00, i64 4, double 2.000000e+00)
  %27 = extractvalue { i64, double } %26, 0
  %28 = extractvalue { i64, double } %26, 1
  %29 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4, i64 noundef %27, double noundef %28)
  %30 = call { i64, float } @x_nest(i64 31134318592, float 2.500000e+00)
  %31 = extractvalue { i64, float } %30, 0
  %32 = trunc i64 %31 to i32
  %33 = lshr i64 %31, 32
  %34 = trunc nuw i64 %33 to i32
  %35 = extractvalue { i64, float } %30, 1
  %36 = bitcast i32 %32 to float
  %37 = fpext float %36 to double
  %38 = fpext float %35 to double
  %39 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.5, double noundef %37, i32 noundef %34, double noundef %38)
  %40 = call i32 @x_num(i32 5, i32 noundef 0)
  %41 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6, i32 noundef %40)
  %42 = call i32 @x_num(i32 1069547520, i32 noundef 1)
  %43 = bitcast i32 %42 to float
  %44 = fpext float %43 to double
  %45 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.7, double noundef %44)
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #10
  call void @llvm.lifetime.end.p0(ptr nonnull %1) #10
  ret void
}

declare { <2 x float>, float } @x_f3(<2 x float>, float, i32 noundef) local_unnamed_addr #5

; Function Attrs: nofree nounwind
declare noundef i32 @printf(ptr noundef readonly captures(none), ...) local_unnamed_addr #6

declare { i64, i8 } @x_c9(i64, i8) local_unnamed_addr #5

declare void @x_big(ptr dead_on_unwind writable sret(%struct.big) align 8, i32 noundef, ptr noundef byval(%struct.big) align 8) local_unnamed_addr #5

declare { i64, double } @x_s16(i64, double, i64, double, i64, double, i64, double) local_unnamed_addr #5

declare { i64, float } @x_nest(i64, float) local_unnamed_addr #5

declare i32 @x_num(i32, i32 noundef) local_unnamed_addr #5

; Function Attrs: sspstrong uwtable
define dso_local noundef i32 @main() local_unnamed_addr #7 {
  %1 = alloca [12 x double], align 16
  call void @llvm.lifetime.start.p0(ptr nonnull %1) #10
  tail call void @c_drives()
  call void @rust_drives(ptr noundef nonnull %1)
  %2 = load double, ptr %1, align 16, !tbaa !17
  %3 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %2)
  %4 = getelementptr inbounds nuw i8, ptr %1, i64 8
  %5 = load double, ptr %4, align 8, !tbaa !17
  %6 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %5)
  %7 = getelementptr inbounds nuw i8, ptr %1, i64 16
  %8 = load double, ptr %7, align 16, !tbaa !17
  %9 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %8)
  %10 = getelementptr inbounds nuw i8, ptr %1, i64 24
  %11 = load double, ptr %10, align 8, !tbaa !17
  %12 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %11)
  %13 = getelementptr inbounds nuw i8, ptr %1, i64 32
  %14 = load double, ptr %13, align 16, !tbaa !17
  %15 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %14)
  %16 = getelementptr inbounds nuw i8, ptr %1, i64 40
  %17 = load double, ptr %16, align 8, !tbaa !17
  %18 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %17)
  %19 = getelementptr inbounds nuw i8, ptr %1, i64 48
  %20 = load double, ptr %19, align 16, !tbaa !17
  %21 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %20)
  %22 = getelementptr inbounds nuw i8, ptr %1, i64 56
  %23 = load double, ptr %22, align 8, !tbaa !17
  %24 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %23)
  %25 = getelementptr inbounds nuw i8, ptr %1, i64 64
  %26 = load double, ptr %25, align 16, !tbaa !17
  %27 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %26)
  %28 = getelementptr inbounds nuw i8, ptr %1, i64 72
  %29 = load double, ptr %28, align 8, !tbaa !17
  %30 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %29)
  %31 = getelementptr inbounds nuw i8, ptr %1, i64 80
  %32 = load double, ptr %31, align 16, !tbaa !17
  %33 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %32)
  %34 = getelementptr inbounds nuw i8, ptr %1, i64 88
  %35 = load double, ptr %34, align 8, !tbaa !17
  %36 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %35)
  %37 = call i32 @putchar(i32 10)
  call void @llvm.lifetime.end.p0(ptr nonnull %1) #10
  ret i32 0
}

declare void @rust_drives(ptr noundef) local_unnamed_addr #5

; Function Attrs: nofree nounwind
declare noundef i32 @puts(ptr noundef readonly captures(none)) local_unnamed_addr #8

; Function Attrs: nofree nounwind
declare noundef i32 @putchar(i32 noundef) local_unnamed_addr #8

; Function Attrs: nocallback nocreateundeforpoison nofree nosync nounwind speculatable willreturn memory(none)
declare i64 @llvm.vector.reduce.or.v8i64(<8 x i64>) #9

attributes #0 = { mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable "min-legal-vector-width"="64" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #2 = { mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(argmem: readwrite) uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { sspstrong uwtable "min-legal-vector-width"="64" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { nofree nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #8 = { nofree nounwind }
attributes #9 = { nocallback nocreateundeforpoison nofree nosync nounwind speculatable willreturn memory(none) }
attributes #10 = { nounwind }

!llvm.module.flags = !{!0, !1, !2}
!llvm.errno.tbaa = !{!4}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 7, !"uwtable", i32 2}
!3 = !{!"Alpine clang version 23.1.6"}
!4 = !{!5, !6, i64 0}
!5 = !{!"__libc_errno", !6, i64 0}
!6 = !{!"int", !7, i64 0}
!7 = !{!"omnipotent char", !8, i64 0}
!8 = !{!"Simple C/C++ TBAA"}
!9 = !{!10, !11, i64 0}
!10 = !{!"big", !11, i64 0, !12, i64 8, !6, i64 16}
!11 = !{!"long", !7, i64 0}
!12 = !{!"double", !7, i64 0}
!13 = !{!10, !12, i64 8}
!14 = !{!10, !6, i64 16}
!15 = !{i64 0, i64 8, !16, i64 8, i64 8, !17, i64 16, i64 4, !18}
!16 = !{!11, !11, i64 0}
!17 = !{!12, !12, i64 0}
!18 = !{!6, !6, i64 0}
!19 = !{!7, !7, i64 0}
