; shape-cx.cpp by clang 23.1.6 (-O2 -S -emit-llvm -std=gnu++20, libstdc++ 15.2's headers): C++'s half of shape-lib.c's program
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%struct.big = type { i64, double, i32 }
%struct.c9 = type { [9 x i8] }

@.str = private unnamed_addr constant [10 x i8] c"%g %g %g\0A\00", align 1
@.str.1 = private unnamed_addr constant [7 x i8] c"%g %g\0A\00", align 1
@.str.2 = private unnamed_addr constant [9 x i8] c"%.8s %d\0A\00", align 1
@.str.3 = private unnamed_addr constant [7 x i8] c"%d %g\0A\00", align 1
@.str.4 = private unnamed_addr constant [11 x i8] c"%ld %g %d\0A\00", align 1
@.str.5 = private unnamed_addr constant [8 x i8] c"%ld %g\0A\00", align 1
@.str.6 = private unnamed_addr constant [4 x i8] c"%g\0A\00", align 1
@.str.7 = private unnamed_addr constant [7 x i8] c"%d %d\0A\00", align 1
@.str.8 = private unnamed_addr constant [10 x i8] c"%g %d %g\0A\00", align 1
@.str.9 = private unnamed_addr constant [4 x i8] c"%d \00", align 1
@.str.10 = private unnamed_addr constant [4 x i8] c"%c\0A\00", align 1

; Function Attrs: mustprogress sspstrong uwtable
define dso_local { <2 x float>, float } @x_f3(<2 x float> %0, float %1, i32 noundef %2) local_unnamed_addr #0 {
  %4 = add nsw i32 %2, 1
  %5 = tail call { <2 x float>, float } @c_f3(<2 x float> %0, float %1, i32 noundef %4)
  ret { <2 x float>, float } %5
}

declare { <2 x float>, float } @c_f3(<2 x float>, float, i32 noundef) local_unnamed_addr #1

; Function Attrs: mustprogress sspstrong uwtable
define dso_local { i64, i8 } @x_c9(i64 %0, i8 %1) local_unnamed_addr #2 {
  %3 = tail call { i64, i8 } @c_c9(i64 %0, i8 %1)
  %4 = extractvalue { i64, i8 } %3, 0
  %5 = extractvalue { i64, i8 } %3, 1
  %6 = tail call { i64, i8 } @c_c9(i64 %4, i8 %5)
  ret { i64, i8 } %6
}

declare { i64, i8 } @c_c9(i64, i8) local_unnamed_addr #1

; Function Attrs: mustprogress sspstrong uwtable
define dso_local void @x_big(ptr dead_on_unwind noalias writable sret(%struct.big) align 8 %0, i32 noundef %1, ptr nofree noundef byval(%struct.big) align 8 captures(none) %2) local_unnamed_addr #2 {
  %4 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %5 = load double, ptr %4, align 8, !tbaa !9
  %6 = fneg double %5
  store double %6, ptr %4, align 8, !tbaa !9
  %7 = shl nsw i32 %1, 1
  tail call void @c_big(ptr dead_on_unwind writable sret(%struct.big) align 8 %0, i32 noundef %7, ptr noundef nonnull byval(%struct.big) align 8 %2)
  ret void
}

declare void @c_big(ptr dead_on_unwind writable sret(%struct.big) align 8, i32 noundef, ptr noundef byval(%struct.big) align 8) local_unnamed_addr #1

; Function Attrs: mustprogress sspstrong uwtable
define dso_local { i64, double } @x_s16(i64 %0, double %1, i64 %2, double %3, i64 %4, double %5, i64 %6, double %7) local_unnamed_addr #2 {
  %9 = tail call { i64, double } @c_s16(i64 %6, double %7, i64 %4, double %5, i64 %2, double %3, i64 %0, double %1)
  ret { i64, double } %9
}

declare { i64, double } @c_s16(i64, double, i64, double, i64, double, i64, double) local_unnamed_addr #1

; Function Attrs: mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable
define dso_local { i64, float } @x_nest(i64 %0, float %1) local_unnamed_addr #3 {
  %3 = shl i64 %0, 1
  %4 = and i64 %3, -8589934592
  %5 = and i64 %0, 4294967295
  %6 = or disjoint i64 %4, %5
  %7 = insertvalue { i64, float } poison, i64 %6, 0
  %8 = insertvalue { i64, float } %7, float %1, 1
  ret { i64, float } %8
}

; Function Attrs: mustprogress sspstrong uwtable
define dso_local i32 @x_num(i32 %0, i32 noundef %1) local_unnamed_addr #2 {
  %3 = tail call i32 @c_num(i32 %0, i32 noundef %1)
  %4 = tail call i32 @c_num(i32 %3, i32 noundef %1)
  ret i32 %4
}

declare i32 @c_num(i32, i32 noundef) local_unnamed_addr #1

; Function Attrs: mustprogress norecurse sspstrong uwtable
define dso_local noundef i32 @main() local_unnamed_addr #4 {
  %1 = alloca %struct.c9, align 8
  %2 = alloca %struct.big, align 8
  %3 = alloca %struct.big, align 8
  %4 = tail call { <2 x float>, float } @c_f3(<2 x float> <float 1.000000e+00, float 2.000000e+00>, float 3.000000e+00, i32 noundef 4)
  %5 = extractvalue { <2 x float>, float } %4, 0
  %6 = extractvalue { <2 x float>, float } %4, 1
  %7 = extractelement <2 x float> %5, i64 0
  %8 = fpext float %7 to double
  %9 = extractelement <2 x float> %5, i64 1
  %10 = fpext float %9 to double
  %11 = fpext float %6 to double
  %12 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str, double noundef %8, double noundef %10, double noundef %11)
  %13 = tail call { double, float } @c_df(i8 noundef signext 3, double 1.500000e+00, float 2.500000e+00, float noundef 2.500000e-01)
  %14 = extractvalue { double, float } %13, 0
  %15 = extractvalue { double, float } %13, 1
  %16 = fpext float %15 to double
  %17 = tail call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.1, double noundef %14, double noundef %16)
  call void @llvm.lifetime.start.p0(ptr nonnull %1) #7
  %18 = tail call { i64, i8 } @c_c9(i64 7523094288207667809, i8 127)
  %19 = extractvalue { i64, i8 } %18, 0
  %20 = extractvalue { i64, i8 } %18, 1
  store i64 %19, ptr %1, align 8
  %21 = getelementptr inbounds nuw i8, ptr %1, i64 8
  store i8 %20, ptr %21, align 8
  %22 = sext i8 %20 to i32
  %23 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.2, ptr noundef nonnull %1, i32 noundef %22)
  %24 = call i64 @c_intf(i64 4593671619917905921, i64 4647714815446351874)
  %25 = trunc i64 %24 to i32
  %26 = lshr i64 %24, 32
  %27 = trunc nuw i64 %26 to i32
  %28 = bitcast i32 %27 to float
  %29 = fpext float %28 to double
  %30 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.3, i32 noundef %25, double noundef %29)
  call void @llvm.lifetime.start.p0(ptr nonnull %2) #7
  store i64 1, ptr %3, align 8, !tbaa !13
  %31 = getelementptr inbounds nuw i8, ptr %3, i64 8
  store double 2.500000e+00, ptr %31, align 8, !tbaa !9
  %32 = getelementptr inbounds nuw i8, ptr %3, i64 16
  store i32 3, ptr %32, align 8, !tbaa !14
  call void @c_big(ptr dead_on_unwind nonnull writable sret(%struct.big) align 8 %2, i32 noundef 7, ptr noundef nonnull byval(%struct.big) align 8 %3)
  %33 = load i64, ptr %2, align 8, !tbaa !13
  %34 = getelementptr inbounds nuw i8, ptr %2, i64 8
  %35 = load double, ptr %34, align 8, !tbaa !9
  %36 = getelementptr inbounds nuw i8, ptr %2, i64 16
  %37 = load i32, ptr %36, align 8, !tbaa !14
  %38 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.4, i64 noundef %33, double noundef %35, i32 noundef %37)
  %39 = call { i64, double } @c_s16(i64 1, double 1.000000e+00, i64 2, double 2.000000e+00, i64 3, double 3.000000e+00, i64 4, double 4.000000e+00)
  %40 = extractvalue { i64, double } %39, 0
  %41 = extractvalue { i64, double } %39, 1
  %42 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.5, i64 noundef %40, double noundef %41)
  %43 = call float @c_one(float 5.000000e+00)
  %44 = fpext float %43 to double
  %45 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6, double noundef %44)
  %46 = call i32 @c_sh(i32 8355840)
  %47 = shl i32 %46, 16
  %48 = ashr exact i32 %47, 16
  %49 = shl i32 %46, 8
  %50 = ashr i32 %49, 24
  %51 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.7, i32 noundef %48, i32 noundef %50)
  %52 = call { i64, float } @c_nest(i64 9655287808, float 3.000000e+00)
  %53 = extractvalue { i64, float } %52, 0
  %54 = trunc i64 %53 to i32
  %55 = lshr i64 %53, 32
  %56 = trunc nuw i64 %55 to i32
  %57 = extractvalue { i64, float } %52, 1
  %58 = bitcast i32 %54 to float
  %59 = fpext float %58 to double
  %60 = fpext float %57 to double
  %61 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.8, double noundef %59, i32 noundef %56, double noundef %60)
  %62 = call i32 @c_num(i32 14, i32 noundef 0)
  %63 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.9, i32 noundef %62)
  %64 = call i32 @c_num(i32 1075838976, i32 noundef 1)
  %65 = bitcast i32 %64 to float
  %66 = fpext float %65 to double
  %67 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.6, double noundef %66)
  %68 = call { i64, i64 } @c_wide(i64 81, i64 undef)
  %69 = extractvalue { i64, i64 } %68, 1
  %70 = lshr i64 %69, 24
  %71 = trunc i64 %70 to i8
  %72 = sext i8 %71 to i32
  %73 = call i32 (ptr, ...) @printf(ptr noundef nonnull dereferenceable(1) @.str.10, i32 noundef %72)
  call void @c_drives()
  call void @llvm.lifetime.end.p0(ptr nonnull %2) #7
  call void @llvm.lifetime.end.p0(ptr nonnull %1) #7
  ret i32 0
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #5

; Function Attrs: nofree nounwind
declare noundef i32 @printf(ptr noundef readonly captures(none), ...) local_unnamed_addr #6

declare { double, float } @c_df(i8 noundef signext, double, float, float noundef) local_unnamed_addr #1

declare i64 @c_intf(i64, i64) local_unnamed_addr #1

declare float @c_one(float) local_unnamed_addr #1

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #5

declare i32 @c_sh(i32) local_unnamed_addr #1

declare { i64, float } @c_nest(i64, float) local_unnamed_addr #1

declare { i64, i64 } @c_wide(i64, i64) local_unnamed_addr #1

declare void @c_drives() local_unnamed_addr #1

attributes #0 = { mustprogress sspstrong uwtable "min-legal-vector-width"="64" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { mustprogress sspstrong uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #3 = { mustprogress nofree norecurse nosync nounwind sspstrong willreturn memory(none) uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { mustprogress norecurse sspstrong uwtable "min-legal-vector-width"="64" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #6 = { nofree nounwind "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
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
!9 = !{!10, !12, i64 8}
!10 = !{!"_ZTS3big", !11, i64 0, !12, i64 8, !6, i64 16}
!11 = !{!"long", !7, i64 0}
!12 = !{!"double", !7, i64 0}
!13 = !{!10, !11, i64 0}
!14 = !{!10, !6, i64 16}
