; shape-rs.rs by rustc 1.99.1 (--crate-type lib -Copt-level=2 -Cpanic=abort -Cno-prepopulate-passes --emit=llvm-ir): Rust's half
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

; Function Attrs: nounwind nonlazybind uwtable
define void @rust_drives(ptr noalias nofree noundef align 8 dereferenceable(96) %out) unnamed_addr #0 !guid !4 {
start:
  %0 = alloca [4 x i8], align 4
  %1 = alloca [4 x i8], align 4
  %2 = alloca [16 x i8], align 8
  %3 = alloca [16 x i8], align 8
  %4 = alloca [4 x i8], align 4
  %5 = alloca [4 x i8], align 4
  %6 = alloca [16 x i8], align 8
  %7 = alloca [16 x i8], align 8
  %8 = alloca [16 x i8], align 8
  %9 = alloca [16 x i8], align 8
  %10 = alloca [16 x i8], align 8
  %11 = alloca [16 x i8], align 8
  %12 = alloca [16 x i8], align 8
  %13 = alloca [16 x i8], align 8
  %14 = alloca [16 x i8], align 8
  %15 = alloca [16 x i8], align 8
  %16 = alloca [8 x i8], align 8
  %17 = alloca [8 x i8], align 4
  %18 = alloca [8 x i8], align 8
  %19 = alloca [8 x i8], align 4
  %20 = alloca [8 x i8], align 8
  %21 = alloca [8 x i8], align 4
  %22 = alloca [16 x i8], align 8
  %23 = alloca [16 x i8], align 8
  %24 = alloca [16 x i8], align 8
  %25 = alloca [16 x i8], align 8
  %26 = alloca [16 x i8], align 8
  %27 = alloca [16 x i8], align 8
  %28 = alloca [16 x i8], align 8
  %29 = alloca [16 x i8], align 8
  %_47 = alloca [4 x i8], align 4
  %_46 = alloca [4 x i8], align 4
  %_39 = alloca [4 x i8], align 4
  %_38 = alloca [12 x i8], align 4
  %h = alloca [12 x i8], align 4
  %_36 = alloca [4 x i8], align 4
  %_35 = alloca [4 x i8], align 4
  %_22 = alloca [24 x i8], align 8
  %e = alloca [24 x i8], align 8
  %_16 = alloca [9 x i8], align 1
  %_15 = alloca [9 x i8], align 1
  %c = alloca [9 x i8], align 1
  %_3 = alloca [12 x i8], align 4
  %a = alloca [12 x i8], align 4
  call void @llvm.lifetime.start.p0(ptr %a)
  call void @llvm.lifetime.start.p0(ptr %_3)
  store float 1.000000e+00, ptr %_3, align 4
  %30 = getelementptr inbounds i8, ptr %_3, i64 4
  store float 2.000000e+00, ptr %30, align 4
  %31 = getelementptr inbounds i8, ptr %_3, i64 8
  store float 3.000000e+00, ptr %31, align 4
  call void @llvm.lifetime.start.p0(ptr %29)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %29, ptr align 4 %_3, i64 12, i1 false)
  %32 = load { double, float }, ptr %29, align 8
  call void @llvm.lifetime.end.p0(ptr %29)
  %33 = call { double, float } @c_f3({ double, float } %32, i32 noundef 4) #2
  call void @llvm.lifetime.start.p0(ptr %28)
  store { double, float } %33, ptr %28, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %a, ptr align 8 %28, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %28)
  call void @llvm.lifetime.end.p0(ptr %_3)
  %_6 = load float, ptr %a, align 4, !noundef !5
  %34 = getelementptr inbounds i8, ptr %a, i64 4
  %_8 = load float, ptr %34, align 4, !noundef !5
  %_7 = fmul float %_8, 1.000000e+01
  %_5 = fadd float %_6, %_7
  %35 = getelementptr inbounds i8, ptr %a, i64 8
  %_10 = load float, ptr %35, align 4, !noundef !5
  %_9 = fmul float %_10, 1.000000e+02
  %_4 = fadd float %_5, %_9
  %36 = getelementptr inbounds nuw double, ptr %out, i64 0
  %37 = fpext float %_4 to double
  store double %37, ptr %36, align 8
  store double 1.500000e+00, ptr %27, align 8
  %38 = getelementptr inbounds i8, ptr %27, i64 8
  store float 2.500000e+00, ptr %38, align 8
  call void @llvm.lifetime.start.p0(ptr %26)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %26, ptr align 8 %27, i64 16, i1 false)
  %39 = load { double, double }, ptr %26, align 8
  call void @llvm.lifetime.end.p0(ptr %26)
  %40 = call { double, double } @c_df(i8 noundef signext 3, { double, double } %39, float noundef 2.500000e-01) #2
  call void @llvm.lifetime.start.p0(ptr %25)
  call void @llvm.lifetime.start.p0(ptr %24)
  store { double, double } %40, ptr %24, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %25, ptr align 8 %24, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %24)
  %b.0 = load double, ptr %25, align 8, !noundef !5
  %41 = getelementptr inbounds i8, ptr %25, i64 8
  %b.1 = load float, ptr %41, align 8, !noundef !5
  call void @llvm.lifetime.end.p0(ptr %25)
  %42 = getelementptr inbounds nuw double, ptr %out, i64 1
  store double %b.0, ptr %42, align 8
  %43 = getelementptr inbounds nuw double, ptr %out, i64 2
  %44 = fpext float %b.1 to double
  store double %44, ptr %43, align 8
  call void @llvm.lifetime.start.p0(ptr %c)
  call void @llvm.lifetime.start.p0(ptr %_15)
  call void @llvm.lifetime.start.p0(ptr %_16)
  %45 = getelementptr inbounds nuw i8, ptr %_16, i64 0
  store i8 1, ptr %45, align 1
  %46 = getelementptr inbounds nuw i8, ptr %_16, i64 1
  store i8 2, ptr %46, align 1
  %47 = getelementptr inbounds nuw i8, ptr %_16, i64 2
  store i8 3, ptr %47, align 1
  %48 = getelementptr inbounds nuw i8, ptr %_16, i64 3
  store i8 4, ptr %48, align 1
  %49 = getelementptr inbounds nuw i8, ptr %_16, i64 4
  store i8 5, ptr %49, align 1
  %50 = getelementptr inbounds nuw i8, ptr %_16, i64 5
  store i8 6, ptr %50, align 1
  %51 = getelementptr inbounds nuw i8, ptr %_16, i64 6
  store i8 7, ptr %51, align 1
  %52 = getelementptr inbounds nuw i8, ptr %_16, i64 7
  store i8 8, ptr %52, align 1
  %53 = getelementptr inbounds nuw i8, ptr %_16, i64 8
  store i8 127, ptr %53, align 1
  call void @llvm.memcpy.p0.p0.i64(ptr align 1 %_15, ptr align 1 %_16, i64 9, i1 false)
  call void @llvm.lifetime.end.p0(ptr %_16)
  call void @llvm.lifetime.start.p0(ptr %23)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %23, ptr align 1 %_15, i64 9, i1 false)
  %54 = load { i64, i8 }, ptr %23, align 8
  call void @llvm.lifetime.end.p0(ptr %23)
  %55 = call { i64, i8 } @c_c9({ i64, i8 } %54) #2
  call void @llvm.lifetime.start.p0(ptr %22)
  store { i64, i8 } %55, ptr %22, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 1 %c, ptr align 8 %22, i64 9, i1 false)
  call void @llvm.lifetime.end.p0(ptr %22)
  call void @llvm.lifetime.end.p0(ptr %_15)
  %56 = getelementptr inbounds nuw i8, ptr %c, i64 8
  %_17 = load i8, ptr %56, align 1, !noundef !5
  %57 = getelementptr inbounds nuw double, ptr %out, i64 3
  %58 = sitofp i8 %_17 to double
  store double %58, ptr %57, align 8
  store i32 1, ptr %21, align 4
  %59 = getelementptr inbounds i8, ptr %21, i64 4
  store float 1.500000e+00, ptr %59, align 4
  call void @llvm.lifetime.start.p0(ptr %20)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %20, ptr align 4 %21, i64 8, i1 false)
  %60 = load i64, ptr %20, align 8
  call void @llvm.lifetime.end.p0(ptr %20)
  store i32 2, ptr %19, align 4
  %61 = getelementptr inbounds i8, ptr %19, i64 4
  store float 4.000000e+00, ptr %61, align 4
  call void @llvm.lifetime.start.p0(ptr %18)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %18, ptr align 4 %19, i64 8, i1 false)
  %62 = load i64, ptr %18, align 8
  call void @llvm.lifetime.end.p0(ptr %18)
  %63 = call i64 @c_intf(i64 %60, i64 %62) #2
  call void @llvm.lifetime.start.p0(ptr %17)
  call void @llvm.lifetime.start.p0(ptr %16)
  store i64 %63, ptr %16, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %17, ptr align 8 %16, i64 8, i1 false)
  call void @llvm.lifetime.end.p0(ptr %16)
  %d.0 = load i32, ptr %17, align 4, !noundef !5
  %64 = getelementptr inbounds i8, ptr %17, i64 4
  %d.1 = load float, ptr %64, align 4, !noundef !5
  call void @llvm.lifetime.end.p0(ptr %17)
  %65 = getelementptr inbounds nuw double, ptr %out, i64 4
  %66 = sitofp i32 %d.0 to double
  store double %66, ptr %65, align 8
  %67 = getelementptr inbounds nuw double, ptr %out, i64 5
  %68 = fpext float %d.1 to double
  store double %68, ptr %67, align 8
  call void @llvm.lifetime.start.p0(ptr %e)
  call void @llvm.lifetime.start.p0(ptr %_22)
  store i64 1, ptr %_22, align 8
  %69 = getelementptr inbounds i8, ptr %_22, i64 8
  store double 2.500000e+00, ptr %69, align 8
  %70 = getelementptr inbounds i8, ptr %_22, i64 16
  store i32 3, ptr %70, align 8
  call void @c_big(ptr noalias nofree noundef sret([24 x i8]) align 8 captures(address) dereferenceable(24) %e, i32 noundef 7, ptr noalias nofree noundef byval([24 x i8]) align 8 captures(address) dereferenceable(24) %_22) #2
  call void @llvm.lifetime.end.p0(ptr %_22)
  %_25 = load i64, ptr %e, align 8, !noundef !5
  %_24 = sitofp i64 %_25 to double
  %71 = getelementptr inbounds i8, ptr %e, i64 8
  %_27 = load double, ptr %71, align 8, !noundef !5
  %_26 = fmul double %_27, 1.000000e+02
  %_23 = fadd double %_24, %_26
  %72 = getelementptr inbounds i8, ptr %e, i64 16
  %_30 = load i32, ptr %72, align 8, !noundef !5
  %_29 = sitofp i32 %_30 to double
  %_28 = fmul double %_29, 1.000000e+04
  %73 = getelementptr inbounds nuw double, ptr %out, i64 6
  %74 = fadd double %_23, %_28
  store double %74, ptr %73, align 8
  store i64 1, ptr %15, align 8
  %75 = getelementptr inbounds i8, ptr %15, i64 8
  store double 1.000000e+00, ptr %75, align 8
  call void @llvm.lifetime.start.p0(ptr %14)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %14, ptr align 8 %15, i64 16, i1 false)
  %76 = load { i64, double }, ptr %14, align 8
  call void @llvm.lifetime.end.p0(ptr %14)
  store i64 2, ptr %13, align 8
  %77 = getelementptr inbounds i8, ptr %13, i64 8
  store double 2.000000e+00, ptr %77, align 8
  call void @llvm.lifetime.start.p0(ptr %12)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %12, ptr align 8 %13, i64 16, i1 false)
  %78 = load { i64, double }, ptr %12, align 8
  call void @llvm.lifetime.end.p0(ptr %12)
  store i64 3, ptr %11, align 8
  %79 = getelementptr inbounds i8, ptr %11, i64 8
  store double 3.000000e+00, ptr %79, align 8
  call void @llvm.lifetime.start.p0(ptr %10)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %10, ptr align 8 %11, i64 16, i1 false)
  %80 = load { i64, double }, ptr %10, align 8
  call void @llvm.lifetime.end.p0(ptr %10)
  store i64 4, ptr %9, align 8
  %81 = getelementptr inbounds i8, ptr %9, i64 8
  store double 4.000000e+00, ptr %81, align 8
  call void @llvm.lifetime.start.p0(ptr %8)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %8, ptr align 8 %9, i64 16, i1 false)
  %82 = load { i64, double }, ptr %8, align 8
  call void @llvm.lifetime.end.p0(ptr %8)
  %83 = call { i64, double } @c_s16({ i64, double } %76, { i64, double } %78, { i64, double } %80, { i64, double } %82) #2
  call void @llvm.lifetime.start.p0(ptr %7)
  call void @llvm.lifetime.start.p0(ptr %6)
  store { i64, double } %83, ptr %6, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %7, ptr align 8 %6, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %6)
  %f.0 = load i64, ptr %7, align 8, !noundef !5
  %84 = getelementptr inbounds i8, ptr %7, i64 8
  %f.1 = load double, ptr %84, align 8, !noundef !5
  call void @llvm.lifetime.end.p0(ptr %7)
  %85 = getelementptr inbounds nuw double, ptr %out, i64 7
  %86 = sitofp i64 %f.0 to double
  store double %86, ptr %85, align 8
  %87 = getelementptr inbounds nuw double, ptr %out, i64 8
  store double %f.1, ptr %87, align 8
  call void @llvm.lifetime.start.p0(ptr %_35)
  call void @llvm.lifetime.start.p0(ptr %_36)
  store i32 1084227584, ptr %_36, align 4
  call void @llvm.lifetime.start.p0(ptr %5)
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %5, ptr align 4 %_36, i64 4, i1 false)
  %88 = load float, ptr %5, align 4
  call void @llvm.lifetime.end.p0(ptr %5)
  %89 = call float @c_one(float %88) #2
  call void @llvm.lifetime.start.p0(ptr %4)
  store float %89, ptr %4, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_35, ptr align 4 %4, i64 4, i1 false)
  call void @llvm.lifetime.end.p0(ptr %4)
  call void @llvm.lifetime.end.p0(ptr %_36)
  %_34 = load float, ptr %_35, align 4, !noundef !5
  %90 = getelementptr inbounds nuw double, ptr %out, i64 9
  %91 = fpext float %_34 to double
  store double %91, ptr %90, align 8
  call void @llvm.lifetime.end.p0(ptr %_35)
  call void @llvm.lifetime.start.p0(ptr %h)
  call void @llvm.lifetime.start.p0(ptr %_38)
  call void @llvm.lifetime.start.p0(ptr %_39)
  store i32 1065353216, ptr %_39, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_38, ptr align 4 %_39, i64 4, i1 false)
  %92 = getelementptr inbounds i8, ptr %_38, i64 4
  store i32 2, ptr %92, align 4
  %93 = getelementptr inbounds i8, ptr %92, i64 4
  store float 3.000000e+00, ptr %93, align 4
  call void @llvm.lifetime.end.p0(ptr %_39)
  call void @llvm.lifetime.start.p0(ptr %3)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %3, ptr align 4 %_38, i64 12, i1 false)
  %94 = load { i64, float }, ptr %3, align 8
  call void @llvm.lifetime.end.p0(ptr %3)
  %95 = call { i64, float } @c_nest({ i64, float } %94) #2
  call void @llvm.lifetime.start.p0(ptr %2)
  store { i64, float } %95, ptr %2, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %h, ptr align 8 %2, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %2)
  call void @llvm.lifetime.end.p0(ptr %_38)
  %_42 = load float, ptr %h, align 4, !noundef !5
  %_41 = fpext float %_42 to double
  %_40 = fmul double %_41, 1.000000e+01
  %96 = getelementptr inbounds i8, ptr %h, i64 4
  %_44 = load i32, ptr %96, align 4, !noundef !5
  %_43 = sitofp i32 %_44 to double
  %97 = getelementptr inbounds nuw double, ptr %out, i64 10
  %98 = fadd double %_40, %_43
  store double %98, ptr %97, align 8
  call void @llvm.lifetime.start.p0(ptr %_46)
  call void @llvm.lifetime.start.p0(ptr %_47)
  store float 2.500000e+00, ptr %_47, align 4
  call void @llvm.lifetime.start.p0(ptr %1)
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %1, ptr align 4 %_47, i64 4, i1 false)
  %99 = load i32, ptr %1, align 4
  call void @llvm.lifetime.end.p0(ptr %1)
  %100 = call i32 @c_num(i32 %99, i32 noundef 1) #2
  call void @llvm.lifetime.start.p0(ptr %0)
  store i32 %100, ptr %0, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_46, ptr align 4 %0, i64 4, i1 false)
  call void @llvm.lifetime.end.p0(ptr %0)
  call void @llvm.lifetime.end.p0(ptr %_47)
  %_45 = load float, ptr %_46, align 4, !noundef !5
  %101 = getelementptr inbounds nuw double, ptr %out, i64 11
  %102 = fpext float %_45 to double
  store double %102, ptr %101, align 8
  call void @llvm.lifetime.end.p0(ptr %_46)
  call void @llvm.lifetime.end.p0(ptr %h)
  call void @llvm.lifetime.end.p0(ptr %e)
  call void @llvm.lifetime.end.p0(ptr %c)
  call void @llvm.lifetime.end.p0(ptr %a)
  ret void
}

; Function Attrs: nounwind nonlazybind uwtable
define void @x_big(ptr dead_on_unwind noalias nofree noundef writable sret([24 x i8]) align 8 captures(address) dereferenceable(24) %_0, i32 noundef %k, ptr noalias nofree noundef byval([24 x i8]) align 8 captures(address) dereferenceable(24) %a) unnamed_addr #0 !guid !6 {
start:
  %0 = getelementptr inbounds i8, ptr %a, i64 8
  %_3 = load double, ptr %0, align 8, !noundef !5
  %1 = getelementptr inbounds i8, ptr %a, i64 8
  %2 = fneg double %_3
  store double %2, ptr %1, align 8
  %_4 = mul i32 %k, 2
  call void @c_big(ptr noalias nofree noundef sret([24 x i8]) align 8 captures(address) dereferenceable(24) %_0, i32 noundef %_4, ptr noalias nofree noundef byval([24 x i8]) align 8 captures(address) dereferenceable(24) %a) #2
  ret void
}

; Function Attrs: nounwind nonlazybind uwtable
define { i64, i8 } @x_c9({ i64, i8 } %0) unnamed_addr #0 !guid !7 {
start:
  %1 = alloca [16 x i8], align 8
  %2 = alloca [16 x i8], align 8
  %3 = alloca [16 x i8], align 8
  %4 = alloca [16 x i8], align 8
  %_2 = alloca [9 x i8], align 1
  %_0 = alloca [16 x i8], align 1
  %5 = alloca [16 x i8], align 8
  %a = alloca [9 x i8], align 1
  call void @llvm.lifetime.start.p0(ptr %5)
  store { i64, i8 } %0, ptr %5, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 1 %a, ptr align 8 %5, i64 9, i1 false)
  call void @llvm.lifetime.end.p0(ptr %5)
  call void @llvm.lifetime.start.p0(ptr %_2)
  call void @llvm.lifetime.start.p0(ptr %4)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %4, ptr align 1 %a, i64 9, i1 false)
  %6 = load { i64, i8 }, ptr %4, align 8
  call void @llvm.lifetime.end.p0(ptr %4)
  %7 = call { i64, i8 } @c_c9({ i64, i8 } %6) #2
  call void @llvm.lifetime.start.p0(ptr %3)
  store { i64, i8 } %7, ptr %3, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 1 %_2, ptr align 8 %3, i64 9, i1 false)
  call void @llvm.lifetime.end.p0(ptr %3)
  call void @llvm.lifetime.start.p0(ptr %2)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %2, ptr align 1 %_2, i64 9, i1 false)
  %8 = load { i64, i8 }, ptr %2, align 8
  call void @llvm.lifetime.end.p0(ptr %2)
  %9 = call { i64, i8 } @c_c9({ i64, i8 } %8) #2
  call void @llvm.lifetime.start.p0(ptr %1)
  store { i64, i8 } %9, ptr %1, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 1 %_0, ptr align 8 %1, i64 9, i1 false)
  call void @llvm.lifetime.end.p0(ptr %1)
  call void @llvm.lifetime.end.p0(ptr %_2)
  %10 = load { i64, i8 }, ptr %_0, align 1
  ret { i64, i8 } %10
}

; Function Attrs: nounwind nonlazybind uwtable
define { double, float } @x_f3({ double, float } %0, i32 noundef %k) unnamed_addr #0 !guid !8 {
start:
  %1 = alloca [16 x i8], align 8
  %2 = alloca [16 x i8], align 8
  %_0 = alloca [16 x i8], align 4
  %3 = alloca [16 x i8], align 8
  %a = alloca [12 x i8], align 4
  call void @llvm.lifetime.start.p0(ptr %3)
  store { double, float } %0, ptr %3, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %a, ptr align 8 %3, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %3)
  %_3 = add i32 %k, 1
  call void @llvm.lifetime.start.p0(ptr %2)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %2, ptr align 4 %a, i64 12, i1 false)
  %4 = load { double, float }, ptr %2, align 8
  call void @llvm.lifetime.end.p0(ptr %2)
  %5 = call { double, float } @c_f3({ double, float } %4, i32 noundef %_3) #2
  call void @llvm.lifetime.start.p0(ptr %1)
  store { double, float } %5, ptr %1, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_0, ptr align 8 %1, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %1)
  %6 = load { double, float }, ptr %_0, align 4
  ret { double, float } %6
}

; Function Attrs: nounwind nonlazybind uwtable
define { i64, float } @x_nest({ i64, float } %0) unnamed_addr #0 !guid !9 {
start:
  %_0 = alloca [16 x i8], align 4
  %1 = alloca [16 x i8], align 8
  %n = alloca [12 x i8], align 4
  call void @llvm.lifetime.start.p0(ptr %1)
  store { i64, float } %0, ptr %1, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %n, ptr align 8 %1, i64 12, i1 false)
  call void @llvm.lifetime.end.p0(ptr %1)
  %2 = getelementptr inbounds i8, ptr %n, i64 4
  %3 = getelementptr inbounds i8, ptr %n, i64 4
  %4 = load i32, ptr %3, align 4, !noundef !5
  %5 = mul i32 %4, 2
  store i32 %5, ptr %2, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_0, ptr align 4 %n, i64 12, i1 false)
  %6 = load { i64, float }, ptr %_0, align 4
  ret { i64, float } %6
}

; Function Attrs: nounwind nonlazybind uwtable
define i32 @x_num(i32 %0, i32 noundef %f) unnamed_addr #0 !guid !10 {
start:
  %1 = alloca [4 x i8], align 4
  %2 = alloca [4 x i8], align 4
  %3 = alloca [4 x i8], align 4
  %4 = alloca [4 x i8], align 4
  %_3 = alloca [4 x i8], align 4
  %_0 = alloca [4 x i8], align 4
  %5 = alloca [4 x i8], align 4
  %u = alloca [4 x i8], align 4
  call void @llvm.lifetime.start.p0(ptr %5)
  store i32 %0, ptr %5, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %u, ptr align 4 %5, i64 4, i1 false)
  call void @llvm.lifetime.end.p0(ptr %5)
  call void @llvm.lifetime.start.p0(ptr %_3)
  call void @llvm.lifetime.start.p0(ptr %4)
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %4, ptr align 4 %u, i64 4, i1 false)
  %6 = load i32, ptr %4, align 4
  call void @llvm.lifetime.end.p0(ptr %4)
  %7 = call i32 @c_num(i32 %6, i32 noundef %f) #2
  call void @llvm.lifetime.start.p0(ptr %3)
  store i32 %7, ptr %3, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_3, ptr align 4 %3, i64 4, i1 false)
  call void @llvm.lifetime.end.p0(ptr %3)
  call void @llvm.lifetime.start.p0(ptr %2)
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %2, ptr align 4 %_3, i64 4, i1 false)
  %8 = load i32, ptr %2, align 4
  call void @llvm.lifetime.end.p0(ptr %2)
  %9 = call i32 @c_num(i32 %8, i32 noundef %f) #2
  call void @llvm.lifetime.start.p0(ptr %1)
  store i32 %9, ptr %1, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr align 4 %_0, ptr align 4 %1, i64 4, i1 false)
  call void @llvm.lifetime.end.p0(ptr %1)
  call void @llvm.lifetime.end.p0(ptr %_3)
  %10 = load i32, ptr %_0, align 4
  ret i32 %10
}

; Function Attrs: nounwind nonlazybind uwtable
define { i64, double } @x_s16({ i64, double } %0, { i64, double } %1, { i64, double } %2, { i64, double } %3) unnamed_addr #0 !guid !11 {
start:
  %4 = alloca [16 x i8], align 8
  %5 = alloca [16 x i8], align 8
  %6 = alloca [16 x i8], align 8
  %7 = alloca [16 x i8], align 8
  %8 = alloca [16 x i8], align 8
  %9 = alloca [16 x i8], align 8
  %10 = alloca [16 x i8], align 8
  %11 = alloca [16 x i8], align 8
  %12 = alloca [16 x i8], align 8
  %_0 = alloca [16 x i8], align 8
  %13 = alloca [16 x i8], align 8
  %d = alloca [16 x i8], align 8
  %14 = alloca [16 x i8], align 8
  %c = alloca [16 x i8], align 8
  %15 = alloca [16 x i8], align 8
  %b = alloca [16 x i8], align 8
  %16 = alloca [16 x i8], align 8
  %a = alloca [16 x i8], align 8
  call void @llvm.lifetime.start.p0(ptr %16)
  store { i64, double } %0, ptr %16, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %a, ptr align 8 %16, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %16)
  call void @llvm.lifetime.start.p0(ptr %15)
  store { i64, double } %1, ptr %15, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %b, ptr align 8 %15, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %15)
  call void @llvm.lifetime.start.p0(ptr %14)
  store { i64, double } %2, ptr %14, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %c, ptr align 8 %14, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %14)
  call void @llvm.lifetime.start.p0(ptr %13)
  store { i64, double } %3, ptr %13, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %d, ptr align 8 %13, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %13)
  %17 = load i64, ptr %d, align 8, !noundef !5
  %18 = getelementptr inbounds i8, ptr %d, i64 8
  %19 = load double, ptr %18, align 8, !noundef !5
  store i64 %17, ptr %12, align 8
  %20 = getelementptr inbounds i8, ptr %12, i64 8
  store double %19, ptr %20, align 8
  call void @llvm.lifetime.start.p0(ptr %11)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %11, ptr align 8 %12, i64 16, i1 false)
  %21 = load { i64, double }, ptr %11, align 8
  call void @llvm.lifetime.end.p0(ptr %11)
  %22 = load i64, ptr %c, align 8, !noundef !5
  %23 = getelementptr inbounds i8, ptr %c, i64 8
  %24 = load double, ptr %23, align 8, !noundef !5
  store i64 %22, ptr %10, align 8
  %25 = getelementptr inbounds i8, ptr %10, i64 8
  store double %24, ptr %25, align 8
  call void @llvm.lifetime.start.p0(ptr %9)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %9, ptr align 8 %10, i64 16, i1 false)
  %26 = load { i64, double }, ptr %9, align 8
  call void @llvm.lifetime.end.p0(ptr %9)
  %27 = load i64, ptr %b, align 8, !noundef !5
  %28 = getelementptr inbounds i8, ptr %b, i64 8
  %29 = load double, ptr %28, align 8, !noundef !5
  store i64 %27, ptr %8, align 8
  %30 = getelementptr inbounds i8, ptr %8, i64 8
  store double %29, ptr %30, align 8
  call void @llvm.lifetime.start.p0(ptr %7)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %7, ptr align 8 %8, i64 16, i1 false)
  %31 = load { i64, double }, ptr %7, align 8
  call void @llvm.lifetime.end.p0(ptr %7)
  %32 = load i64, ptr %a, align 8, !noundef !5
  %33 = getelementptr inbounds i8, ptr %a, i64 8
  %34 = load double, ptr %33, align 8, !noundef !5
  store i64 %32, ptr %6, align 8
  %35 = getelementptr inbounds i8, ptr %6, i64 8
  store double %34, ptr %35, align 8
  call void @llvm.lifetime.start.p0(ptr %5)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %5, ptr align 8 %6, i64 16, i1 false)
  %36 = load { i64, double }, ptr %5, align 8
  call void @llvm.lifetime.end.p0(ptr %5)
  %37 = call { i64, double } @c_s16({ i64, double } %21, { i64, double } %26, { i64, double } %31, { i64, double } %36) #2
  call void @llvm.lifetime.start.p0(ptr %4)
  store { i64, double } %37, ptr %4, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_0, ptr align 8 %4, i64 16, i1 false)
  call void @llvm.lifetime.end.p0(ptr %4)
  %38 = load { i64, double }, ptr %_0, align 8
  ret { i64, double } %38
}

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(ptr captures(none)) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #1

; Function Attrs: nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(ptr captures(none)) #1

; Function Attrs: nounwind nonlazybind uwtable
declare { double, float } @c_f3({ double, float }, i32 noundef) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare { double, double } @c_df(i8 noundef signext, { double, double }, float noundef) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare { i64, i8 } @c_c9({ i64, i8 }) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare i64 @c_intf(i64, i64) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare void @c_big(ptr dead_on_unwind noalias nofree noundef writable sret([24 x i8]) align 8 captures(address) dereferenceable(24), i32 noundef, ptr noalias nofree noundef byval([24 x i8]) align 8 captures(address) dereferenceable(24)) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare { i64, double } @c_s16({ i64, double }, { i64, double }, { i64, double }, { i64, double }) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare float @c_one(float) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare { i64, float } @c_nest({ i64, float }) unnamed_addr #0

; Function Attrs: nounwind nonlazybind uwtable
declare i32 @c_num(i32, i32 noundef) unnamed_addr #0

attributes #0 = { nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #1 = { nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #2 = { nounwind }

!llvm.module.flags = !{!0, !1, !2}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 2, !"RtLibUseGOT", i32 1}
!2 = !{i32 7, !"uwtable", i32 2}
!3 = !{!"rustc version 1.99.1 (58cf8f9c3 2026-10-13) (Alpine Linux Rust 1.99.1-r0)"}
!4 = !{i64 863923858743675314}
!5 = !{}
!6 = !{i64 3432374272405489751}
!7 = !{i64 4072894074125542180}
!8 = !{i64 -2592591818198277852}
!9 = !{i64 -7140564920706531741}
!10 = !{i64 -7873850601395718457}
!11 = !{i64 4053007873124544722}
