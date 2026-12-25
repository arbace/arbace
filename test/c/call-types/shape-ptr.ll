; clang 23.1.6's IR (-O2 -S -emit-llvm -std=gnu++20) of the C++ half of shape-ptr.c's program: callbacks with a struct by value, both ways
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.pt = type { float, float, float }
%struct.mix = type { i64, double }

@__const.main.ps = private unnamed_addr constant [2 x %struct.pt] [%struct.pt { float 1.000000e+00, float 2.000000e+00, float 3.000000e+00 }, %struct.pt { float 4.000000e+00, float 5.000000e+00, float 6.000000e+00 }], align 16
@.str = private unnamed_addr constant [10 x i8] c"%g %g %g\0A\00", align 1
@__const.main.ms = private unnamed_addr constant [2 x %struct.mix] [%struct.mix { i64 2, double 1.500000e+00 }, %struct.mix { i64 3, double 5.000000e-01 }], align 16
@.str.1 = private unnamed_addr constant [4 x i8] c"%g\0A\00", align 1

; Function Attrs: mustprogress norecurse sspstrong uwtable
define dso_local noundef i32 @main() local_unnamed_addr #0 {
  %1 = alloca [2 x %struct.pt], align 16
  %2 = alloca float, align 4
  %3 = alloca [2 x %struct.mix], align 16
  %4 = alloca i32, align 4
  call void @llvm.lifetime.start.p0(ptr nonnull %1) #7
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 16 dereferenceable(24) %1, ptr noundef nonnull align 16 dereferenceable(24) @__const.main.ps, i64 24, i1 false)
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #7
  store float 2.000000e+00, ptr %2, align 4, !tbaa !9
  call void @each(ptr noundef nonnull %1, i32 noundef 2, ptr noundef nonnull @_ZL5scale2ptPv, ptr noundef nonnull %2)
  %5 = load float, ptr %1, align 16, !tbaa !11
  %6 = fpext float %5 to double
  %7 = getelementptr inbounds nuw i8, ptr %1, i64 4
  %8 = load float, ptr %7, align 4, !tbaa !13
  %9 = fpext float %8 to double
  %10 = getelementptr inbounds nuw i8, ptr %1, i64 8
  %11 = load float, ptr %10, align 8, !tbaa !14
  %12 = fpext float %11 to double
  %13 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, double noundef %6, double noundef %9, double noundef %12)
  %14 = getelementptr inbounds nuw i8, ptr %1, i64 12
  %15 = load float, ptr %14, align 4, !tbaa !11
  %16 = fpext float %15 to double
  %17 = getelementptr inbounds nuw i8, ptr %1, i64 16
  %18 = load float, ptr %17, align 16, !tbaa !13
  %19 = fpext float %18 to double
  %20 = getelementptr inbounds nuw i8, ptr %1, i64 20
  %21 = load float, ptr %20, align 4, !tbaa !14
  %22 = fpext float %21 to double
  %23 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, double noundef %16, double noundef %19, double noundef %22)
  call void @llvm.lifetime.start.p0(ptr nonnull %3) #7
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 16 dereferenceable(32) %3, ptr noundef nonnull align 16 dereferenceable(32) @__const.main.ms, i64 32, i1 false)
  %24 = call double @total(ptr noundef nonnull %3, i32 noundef 2, ptr noundef nonnull @"_ZZ4mainEN3$_08__invokeE3mix3rgb")
  %25 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.1, double noundef %24)
  call void @llvm.lifetime.start.p0(ptr nonnull %4) #7
  store i32 10, ptr %4, align 4, !tbaa !15
  %26 = call ptr @pick(i32 noundef 1)
  %27 = load <2 x float>, ptr %14, align 4
  %28 = getelementptr inbounds nuw i8, ptr %1, i64 20
  %29 = load float, ptr %28, align 4, !tbaa !9
  %30 = call { <2 x float>, float } %26(<2 x float> %27, float %29, ptr noundef nonnull %4)
  %31 = extractvalue { <2 x float>, float } %30, 0
  %32 = extractvalue { <2 x float>, float } %30, 1
  %33 = extractelement <2 x float> %31, i64 0
  %34 = fpext float %33 to double
  %35 = extractelement <2 x float> %31, i64 1
  %36 = fpext float %35 to double
  %37 = fpext float %32 to double
  %38 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, double noundef %34, double noundef %36, double noundef %37)
  call void @llvm.lifetime.end.p0(ptr nonnull %4) #7
  call void @llvm.lifetime.end.p0(ptr nonnull %3) #7
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #7
  call void @llvm.lifetime.end.p0(ptr nonnull %1) #7
  ret i32 0
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #1

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #1

declare void @each(ptr noundef, i32 noundef, ptr noundef, ptr noundef) local_unnamed_addr #2

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(argmem: read) uwtable
define internal { <2 x float>, float } @_ZL5scale2ptPv(<2 x float> %0, float %1, ptr nofree noundef readonly captures(none) %2) #3 {
  %4 = load float, ptr %2, align 4, !tbaa !9
  %5 = insertelement <2 x float> poison, float %4, i64 0
  %6 = shufflevector <2 x float> %5, <2 x float> poison, <2 x i32> zeroinitializer
  %7 = fmul <2 x float> %0, %6
  %8 = fsub float %1, %4
  %9 = insertvalue { <2 x float>, float } poison, <2 x float> %7, 0
  %10 = insertvalue { <2 x float>, float } %9, float %8, 1
  ret { <2 x float>, float } %10
}

; Function Attrs: nofree nounwind
declare noundef i32 @printf(ptr noundef readonly captures(none), ...) local_unnamed_addr #4

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #1

declare double @total(ptr noundef, i32 noundef, ptr noundef) local_unnamed_addr #2

declare ptr @pick(i32 noundef) local_unnamed_addr #2

; Function Attrs: inlinehint mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define internal noundef double @"_ZZ4mainEN3$_08__invokeE3mix3rgb"(i64 %0, double %1, i24 %2) #5 align 2 {
  %4 = lshr i24 %2, 8
  %5 = lshr i24 %2, 16
  %6 = sitofp i64 %0 to double
  %7 = and i24 %2, 255
  %8 = uitofp nneg i24 %7 to double
  %9 = tail call double @llvm.fmuladd.f64(double %6, double %1, double %8)
  %10 = and i24 %4, 255
  %11 = mul nuw nsw i24 %10, %5
  %12 = uitofp nneg i24 %11 to double
  %13 = fadd double %9, %12
  ret double %13
}

; Function Attrs: mustprogress nocallback nocreateundeforpoison nofree nosync nounwind speculatable willreturn memory(none)
declare double @llvm.fmuladd.f64(double, double, double) #6

attributes #0 = { mustprogress norecurse sspstrong uwtable "min-legal-vector-width"="64" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #2 = { "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(argmem: read) uwtable "min-legal-vector-width"="64" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { nofree nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { inlinehint mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #6 = { mustprogress nocallback nocreateundeforpoison nofree nosync nounwind speculatable willreturn memory(none) }
attributes #7 = { nounwind }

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
!8 = !{!"Simple C++ TBAA"}
!9 = !{!10, !10, i64 0}
!10 = !{!"float", !7, i64 0}
!11 = !{!12, !10, i64 0}
!12 = !{!"_ZTS2pt", !10, i64 0, !10, i64 4, !10, i64 8}
!13 = !{!12, !10, i64 4}
!14 = !{!12, !10, i64 8}
!15 = !{!6, !6, i64 0}
