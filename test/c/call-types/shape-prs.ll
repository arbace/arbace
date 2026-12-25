; shape-prs.rs by rustc 1.99.1 (--crate-type lib -Copt-level=2 -Cpanic=abort -Ccodegen-units=1 -Cno-prepopulate-passes --emit=llvm-ir): Rust's half of shape-ptr.c's program
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

%Pt = type { float, float, float }
%Mix = type { i64, double }

@alloc_5ec99cc3781f6049d317bf775061bd53 = private unnamed_addr constant [10 x i8] c"%g %g %g\0A\00", align 1, !guid !0
@alloc_cc3f4854091bc35cf0f792f4744815f8 = private unnamed_addr constant [4 x i8] c"%g\0A\00", align 1, !guid !1

; shape_prs::show
; Function Attrs: nounwind nonlazybind uwtable
define internal void @_RNvCs12KiQVR2Mgh_9shape_prs4show(ptr noalias nofree noundef readonly align 4 captures(address, read_provenance) dereferenceable(12) %p) unnamed_addr #0 !guid !6 {
start:
  %_6 = load float, ptr %p, align 4, !noundef !7
  %_5 = fpext float %_6 to double
  %0 = getelementptr inbounds i8, ptr %p, i64 4
  %_8 = load float, ptr %0, align 4, !noundef !7
  %_7 = fpext float %_8 to double
  %1 = getelementptr inbounds i8, ptr %p, i64 8
  %_10 = load float, ptr %1, align 4, !noundef !7
  %_9 = fpext float %_10 to double
  %_2 = call noundef i32 (ptr, ...) @printf(ptr noundef @alloc_5ec99cc3781f6049d317bf775061bd53, double noundef %_5, double noundef %_7, double noundef %_9) #2
  ret void
}

; shape_prs::scale
; Function Attrs: nounwind nonlazybind uwtable
define internal { double, float } @_RNvCs12KiQVR2Mgh_9shape_prs5scale({ double, float } %0, ptr noundef %ctx) unnamed_addr #0 !guid !8 {
start:
  %_0 = alloca [16 x i8], align 4
  %1 = alloca [16 x i8], align 8
  %p = alloca [12 x i8], align 4
  call void @llvm.lifetime.start.p0(ptr %1)
  store { double, float } %0, ptr %1, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %p, ptr align 8 %1, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %1)
  %k = load float, ptr %ctx, align 4, !noundef !7
  %_6 = load float, ptr %p, align 4, !noundef !7
  %_5 = fmul float %_6, %k
  %2 = getelementptr inbounds i8, ptr %p, i64 4
  %_8 = load float, ptr %2, align 4, !noundef !7
  %_7 = fmul float %_8, %k
  %3 = getelementptr inbounds i8, ptr %p, i64 8
  %_10 = load float, ptr %3, align 4, !noundef !7
  %_9 = fsub float %_10, %k
  store float %_5, ptr %_0, align 4
  %4 = getelementptr inbounds i8, ptr %_0, i64 4
  store float %_7, ptr %4, align 4
  %5 = getelementptr inbounds i8, ptr %_0, i64 8
  store float %_9, ptr %5, align 4
  %6 = load { double, float }, ptr %_0, align 4
  ret { double, float } %6
}

; shape_prs::weigh
; Function Attrs: nounwind nonlazybind uwtable
define internal noundef double @_RNvCs12KiQVR2Mgh_9shape_prs5weigh({ i64, double } %0, i24 %1) unnamed_addr #0 !guid !9 {
start:
  %2 = alloca [4 x i8], align 4
  %c = alloca [3 x i8], align 1
  %3 = alloca [16 x i8], align 8
  %m = alloca [16 x i8], align 8
  call void @llvm.lifetime.start.p0(ptr %3)
  store { i64, double } %0, ptr %3, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %m, ptr align 8 %3, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %3)
  call void @llvm.lifetime.start.p0(ptr %2)
  store i24 %1, ptr %2, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 1 %c, ptr align 4 %2, i64 3, i1 false)
  call void @llvm.lifetime.end.p0(ptr %2)
  %_6 = load i64, ptr %m, align 8, !noundef !7
  %_5 = sitofp i64 %_6 to double
  %4 = getelementptr inbounds i8, ptr %m, i64 8
  %_7 = load double, ptr %4, align 8, !noundef !7
  %_4 = fmul double %_5, %_7
  %_9 = load i8, ptr %c, align 1, !noundef !7
  %_8 = uitofp i8 %_9 to double
  %_3 = fadd double %_4, %_8
  %5 = getelementptr inbounds i8, ptr %c, i64 1
  %_12 = load i8, ptr %5, align 1, !noundef !7
  %_11 = uitofp i8 %_12 to double
  %6 = getelementptr inbounds i8, ptr %c, i64 2
  %_14 = load i8, ptr %6, align 1, !noundef !7
  %_13 = uitofp i8 %_14 to double
  %_10 = fmul double %_11, %_13
  %_0 = fadd double %_3, %_10
  ret double %_0
}

; Function Attrs: nounwind nonlazybind uwtable
define noundef i32 @main() unnamed_addr #0 !guid !10 {
start:
  %0 = alloca [16 x i8], align 8
  %1 = alloca [16 x i8], align 8
  %_32 = alloca [12 x i8], align 4
  %_31 = alloca [12 x i8], align 4
  %_26 = alloca [8 x i8], align 8
  %ms = alloca [32 x i8], align 8
  %z = alloca [4 x i8], align 4
  %k = alloca [4 x i8], align 4
  %_3 = alloca [12 x i8], align 4
  %_2 = alloca [12 x i8], align 4
  %ps = alloca [24 x i8], align 4
  call void @llvm.lifetime.start.p0(ptr %ps)
  call void @llvm.lifetime.start.p0(ptr %_2)
  store float 1.000000e+00, ptr %_2, align 4
  %2 = getelementptr inbounds i8, ptr %_2, i64 4
  store float 2.000000e+00, ptr %2, align 4
  %3 = getelementptr inbounds i8, ptr %_2, i64 8
  store float 3.000000e+00, ptr %3, align 4
  call void @llvm.lifetime.start.p0(ptr %_3)
  store float 4.000000e+00, ptr %_3, align 4
  %4 = getelementptr inbounds i8, ptr %_3, i64 4
  store float 5.000000e+00, ptr %4, align 4
  %5 = getelementptr inbounds i8, ptr %_3, i64 8
  store float 6.000000e+00, ptr %5, align 4
  %6 = getelementptr inbounds nuw %Pt, ptr %ps, i64 0
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %6, ptr align 4 %_2, i64 12, i1 false)
  %7 = getelementptr inbounds nuw %Pt, ptr %ps, i64 1
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %7, ptr align 4 %_3, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %_3)
  call void @llvm.lifetime.end.p0(ptr %_2)
  call void @llvm.lifetime.start.p0(ptr %k)
  store float 2.000000e+00, ptr %k, align 4
  call void @llvm.lifetime.start.p0(ptr %z)
  store i32 10, ptr %z, align 4
  call void @each(ptr noundef %ps, i32 noundef 2, ptr noundef nonnull @_RNvCs12KiQVR2Mgh_9shape_prs5scale, ptr noundef %k) #2
  %_14 = getelementptr inbounds nuw %Pt, ptr %ps, i64 0
; call shape_prs::show
  call void @_RNvCs12KiQVR2Mgh_9shape_prs4show(ptr noalias nofree noundef readonly align 4 captures(address, read_provenance) dereferenceable(12) %_14) #2
  %_16 = getelementptr inbounds nuw %Pt, ptr %ps, i64 1
; call shape_prs::show
  call void @_RNvCs12KiQVR2Mgh_9shape_prs4show(ptr noalias nofree noundef readonly align 4 captures(address, read_provenance) dereferenceable(12) %_16) #2
  call void @llvm.lifetime.start.p0(ptr %ms)
  %8 = getelementptr inbounds nuw %Mix, ptr %ms, i64 0
  store i64 2, ptr %8, align 8
  %9 = getelementptr inbounds i8, ptr %8, i64 8
  store double 1.500000e+00, ptr %9, align 8
  %10 = getelementptr inbounds nuw %Mix, ptr %ms, i64 1
  store i64 3, ptr %10, align 8
  %11 = getelementptr inbounds i8, ptr %10, i64 8
  store double 5.000000e-01, ptr %11, align 8
  %_21 = call noundef double @total(ptr noundef %ms, i32 noundef 2, ptr noundef nonnull @_RNvCs12KiQVR2Mgh_9shape_prs5weigh) #2
  %_18 = call noundef i32 (ptr, ...) @printf(ptr noundef @alloc_cc3f4854091bc35cf0f792f4744815f8, double noundef %_21) #2
  call void @llvm.lifetime.start.p0(ptr %_26)
  %12 = call noundef ptr @pick(i32 noundef 1) #2
  store ptr %12, ptr %_26, align 8
  %13 = load ptr, ptr %_26, align 8, !noundef !7
  %14 = ptrtoint ptr %13 to i64
  %15 = icmp eq i64 %14, 0
  %_27 = select i1 %15, i64 0, i64 1
  %16 = trunc nuw i64 %_27 to i1
  br i1 %16, label %bb7, label %bb10

bb7:                                              ; preds = %start
  %f = load ptr, ptr %_26, align 8, !nonnull !7, !noundef !7
  call void @llvm.lifetime.start.p0(ptr %_31)
  call void @llvm.lifetime.start.p0(ptr %_32)
  %17 = getelementptr inbounds nuw %Pt, ptr %ps, i64 1
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_32, ptr align 4 %17, i64 12, i1 false)
  call void @llvm.lifetime.start.p0(ptr %1)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %1, ptr align 4 %_32, i64 12, i1 false)
  %18 = load { double, float }, ptr %1, align 8
  call void @llvm.lifetime.end.p0(ptr %1)
  %19 = call { double, float } %f({ double, float } %18, ptr noundef %z) #2
  call void @llvm.lifetime.start.p0(ptr %0)
  store { double, float } %19, ptr %0, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_31, ptr align 8 %0, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %0)
  call void @llvm.lifetime.end.p0(ptr %_32)
; call shape_prs::show
  call void @_RNvCs12KiQVR2Mgh_9shape_prs4show(ptr noalias nofree noundef readonly align 4 captures(address, read_provenance) dereferenceable(12) %_31) #2
  call void @llvm.lifetime.end.p0(ptr %_31)
  br label %bb10

bb10:                                             ; preds = %bb7, %start
  call void @llvm.lifetime.end.p0(ptr %ms)
  call void @llvm.lifetime.end.p0(ptr %_26)
  call void @llvm.lifetime.end.p0(ptr %z)
  call void @llvm.lifetime.end.p0(ptr %k)
  call void @llvm.lifetime.end.p0(ptr %ps)
  ret i32 0

bb11:                                             ; No predecessors!
  unreachable
}

; Function Attrs: nounwind nonlazybind uwtable
declare noundef i32 @printf(ptr noundef, ...) unnamed_addr #0

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #1

; Function Attrs: nounwind nonlazybind uwtable
declare void @each(ptr noundef, i32 noundef, ptr noundef nonnull, ptr noundef) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare noundef double @total(ptr noundef, i32 noundef, ptr noundef nonnull) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare noundef ptr @pick(i32 noundef) unnamed_addr #0

attributes #0 = { nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #1 = { nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #2 = { nounwind }

!llvm.module.flags = !{!2, !3, !4}

!0 = !{i64 3957119930056547991}
!1 = !{i64 -8033333173635262076}
!2 = !{i32 8, !"PIC Level", i32 2}
!3 = !{i32 2, !"RtLibUseGOT", i32 1}
!4 = !{i32 7, !"uwtable", i32 2}
!5 = !{!"rustc version 1.99.1 (58cf8f9c3 2026-10-13) (Alpine Linux Rust 1.99.1-r0)"}
!6 = !{i64 8055058650733873615}
!7 = !{}
!8 = !{i64 -2778112055934082934}
!9 = !{i64 -3822979835152709066}
!10 = !{i64 -2624081020897602054}
