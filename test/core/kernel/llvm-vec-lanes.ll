; The elementwise intrinsics clang 23.1.5 writes in vector form for ordinary C (llvm-vec-elementwise-1225: 32 of llvm-ordinary-1225's
; 240 modules, at -O2, x86-64-v3's -O3 and arm64's -O2), each at two widths, the direct road's refusal (direct/vector) before: smax,
; smin, umax and umin, fabs, bswap and abs lane by lane by their scalar meaning (arbace.cpp.lower's lane-scalar, which both roads ask),
; minnum and maxnum (a NaN operand gives the other, two a NaN), lanes of i1 (signed: true is -1, so smax is and, umax or); abs of
; INT_MIN with the poison flag off is INT_MIN; llvm.vector.reduce.fadd ordered from its start value, lane 0 first (1.0e16 + 1 + 1 is
; 1.0e16 by ties to even, so the sum is 1; adding the 1s first gives 3), -0.0's sign kept, reassoc's any order (here exact);
; llvm.masked.load and llvm.vector.partial.reduce.add at widths besides llvm-partial-masked.ll's, llvm.vector.reduce.smax and umin
; (the direct emission had folded their accumulator as one node, doubled each lane). Expected lines by LangRef's
; definitions; bin/core-kernel llvm-composed, llvm-direct and llvm-native run it, its output
;   smax.v4i32 1 -3 2147483647 7
;   smax.v8i16 1 0 32767 32767 5 0 -7 100
;   smin.v4i32 -1 -5 0 -2147483648
;   smin.v16i8 -128 -128 -1 -1 -1 -2 3 3 5 5 7 7 9 9 11 11
;   umax.v4i32 2 4294967295 2147483648 5
;   umax.v8i16 2 65535 32768 0 10 21 30 40
;   umin.v2i64 5 3
;   umin.v16i8 0 0 127 127 1 2 3 4 5 6 6 5 4 3 2 1
;   fabs.v2f64 0 2.5
;   fabs.v4f32 1.5 3 0 1e+30
;   bswap.v4i32 44332211 ff000000 ffffffff 80
;   bswap.v8i16 2211 ff00 ffff 80 201 0 3412 cdab
;   abs.v4i32 5 5 -2147483648 0
;   abs.v8i16 1 1 32767 32767 0 100 100 2
;   smax.v4i1 1 0 0 0
;   umax.v4i1 1 1 1 0
;   minnum.v2f64 2 1
;   maxnum.v4f32 5 -1 3 nan
;   reduce.fadd 1 1 -0 10.5
;   masked.v2f64 -7 2.5
;   masked.v8i16 10 -2 30 -4 50 60 -7 -8
;   partial.v2i32 1035
;   reduce.minmax 17 7
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@dar = global [2 x double] [double 1.25, double 2.5], align 8
@har = global [8 x i16] [i16 10, i16 20, i16 30, i16 40, i16 50, i16 60, i16 70, i16 80], align 2
@.nl = private constant [2 x i8] c"\0A\00"
@.d = private constant [4 x i8] c" %d\00"
@.u = private constant [4 x i8] c" %u\00"
@.x = private constant [4 x i8] c" %x\00"
@.lu = private constant [5 x i8] c" %lu\00"
@.g = private constant [4 x i8] c" %g\00"
@.L_abs.v4i32 = private constant [10 x i8] c"abs.v4i32\00"
@.L_abs.v8i16 = private constant [10 x i8] c"abs.v8i16\00"
@.L_bswap.v4i32 = private constant [12 x i8] c"bswap.v4i32\00"
@.L_bswap.v8i16 = private constant [12 x i8] c"bswap.v8i16\00"
@.L_fabs.v2f64 = private constant [11 x i8] c"fabs.v2f64\00"
@.L_fabs.v4f32 = private constant [11 x i8] c"fabs.v4f32\00"
@.L_masked.v2f64 = private constant [13 x i8] c"masked.v2f64\00"
@.L_masked.v8i16 = private constant [13 x i8] c"masked.v8i16\00"
@.L_maxnum.v4f32 = private constant [13 x i8] c"maxnum.v4f32\00"
@.L_minnum.v2f64 = private constant [13 x i8] c"minnum.v2f64\00"
@.L_partial.v2i32 = private constant [14 x i8] c"partial.v2i32\00"
@.L_reduce.fadd = private constant [12 x i8] c"reduce.fadd\00"
@.L_smax.v4i1 = private constant [10 x i8] c"smax.v4i1\00"
@.L_smax.v4i32 = private constant [11 x i8] c"smax.v4i32\00"
@.L_smax.v8i16 = private constant [11 x i8] c"smax.v8i16\00"
@.L_smin.v16i8 = private constant [11 x i8] c"smin.v16i8\00"
@.L_smin.v4i32 = private constant [11 x i8] c"smin.v4i32\00"
@.L_umax.v4i1 = private constant [10 x i8] c"umax.v4i1\00"
@.L_umax.v4i32 = private constant [11 x i8] c"umax.v4i32\00"
@.L_umax.v8i16 = private constant [11 x i8] c"umax.v8i16\00"
@.L_umin.v16i8 = private constant [11 x i8] c"umin.v16i8\00"
@.L_umin.v2i64 = private constant [11 x i8] c"umin.v2i64\00"
@.L_reduce.minmax = private constant [14 x i8] c"reduce.minmax\00"

define void @show32(ptr %label, ptr %fmt, ptr %p, i32 %n) {
entry:
  %r = call i32 (ptr, ...) @printf(ptr %label)
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %i1, %body ]
  %c = icmp slt i32 %i, %n
  br i1 %c, label %body, label %done
body:
  %ix = sext i32 %i to i64
  %q = getelementptr inbounds i32, ptr %p, i64 %ix
  %v = load i32, ptr %q, align 4
  %r1 = call i32 (ptr, ...) @printf(ptr %fmt, i32 %v)
  %i1 = add i32 %i, 1
  br label %loop
done:
  %r2 = call i32 (ptr, ...) @printf(ptr @.nl)
  ret void
}

define void @show64(ptr %label, ptr %fmt, ptr %p, i32 %n) {
entry:
  %r = call i32 (ptr, ...) @printf(ptr %label)
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %i1, %body ]
  %c = icmp slt i32 %i, %n
  br i1 %c, label %body, label %done
body:
  %ix = sext i32 %i to i64
  %q = getelementptr inbounds i64, ptr %p, i64 %ix
  %v = load i64, ptr %q, align 8
  %r1 = call i32 (ptr, ...) @printf(ptr %fmt, i64 %v)
  %i1 = add i32 %i, 1
  br label %loop
done:
  %r2 = call i32 (ptr, ...) @printf(ptr @.nl)
  ret void
}

define void @showf(ptr %label, ptr %p, i32 %n) {
entry:
  %r = call i32 (ptr, ...) @printf(ptr %label)
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %i1, %body ]
  %c = icmp slt i32 %i, %n
  br i1 %c, label %body, label %done
body:
  %ix = sext i32 %i to i64
  %q = getelementptr inbounds double, ptr %p, i64 %ix
  %v = load double, ptr %q, align 8
  %r1 = call i32 (ptr, ...) @printf(ptr @.g, double %v)
  %i1 = add i32 %i, 1
  br label %loop
done:
  %r2 = call i32 (ptr, ...) @printf(ptr @.nl)
  ret void
}

define i32 @main() {
  %b = alloca [16 x i64], align 64
  ; smax, two widths
  %smax4 = call <4 x i32> @llvm.smax.v4i32(<4 x i32> <i32 1, i32 -5, i32 2147483647, i32 -2147483648>, <4 x i32> <i32 -1, i32 -3, i32 0, i32 7>)
  store <4 x i32> %smax4, ptr %b, align 64
  call void @show32(ptr @.L_smax.v4i32, ptr @.d, ptr %b, i32 4)
  %smax8 = call <8 x i16> @llvm.smax.v8i16(<8 x i16> <i16 1, i16 -1, i16 32767, i16 -32768, i16 5, i16 0, i16 -7, i16 100>, <8 x i16> <i16 0, i16 0, i16 -32768, i16 32767, i16 5, i16 -1, i16 -8, i16 -100>)
  %smax8w = sext <8 x i16> %smax8 to <8 x i32>
  store <8 x i32> %smax8w, ptr %b, align 64
  call void @show32(ptr @.L_smax.v8i16, ptr @.d, ptr %b, i32 8)
  ; smin
  %smin4 = call <4 x i32> @llvm.smin.v4i32(<4 x i32> <i32 1, i32 -5, i32 2147483647, i32 -2147483648>, <4 x i32> <i32 -1, i32 -3, i32 0, i32 7>)
  store <4 x i32> %smin4, ptr %b, align 64
  call void @show32(ptr @.L_smin.v4i32, ptr @.d, ptr %b, i32 4)
  %smin16 = call <16 x i8> @llvm.smin.v16i8(<16 x i8> <i8 -128, i8 127, i8 -1, i8 0, i8 1, i8 2, i8 3, i8 4, i8 5, i8 6, i8 7, i8 8, i8 9, i8 10, i8 11, i8 12>, <16 x i8> <i8 127, i8 -128, i8 0, i8 -1, i8 -1, i8 -2, i8 4, i8 3, i8 6, i8 5, i8 8, i8 7, i8 10, i8 9, i8 12, i8 11>)
  %smin16w = sext <16 x i8> %smin16 to <16 x i32>
  store <16 x i32> %smin16w, ptr %b, align 64
  call void @show32(ptr @.L_smin.v16i8, ptr @.d, ptr %b, i32 16)
  ; umax
  %umax4 = call <4 x i32> @llvm.umax.v4i32(<4 x i32> <i32 1, i32 -1, i32 -2147483648, i32 5>, <4 x i32> <i32 2, i32 0, i32 7, i32 5>)
  store <4 x i32> %umax4, ptr %b, align 64
  call void @show32(ptr @.L_umax.v4i32, ptr @.u, ptr %b, i32 4)
  %umax8 = call <8 x i16> @llvm.umax.v8i16(<8 x i16> <i16 1, i16 -1, i16 -32768, i16 0, i16 10, i16 20, i16 30, i16 40>, <8 x i16> <i16 2, i16 1, i16 32767, i16 0, i16 9, i16 21, i16 30, i16 39>)
  %umax8w = zext <8 x i16> %umax8 to <8 x i32>
  store <8 x i32> %umax8w, ptr %b, align 64
  call void @show32(ptr @.L_umax.v8i16, ptr @.d, ptr %b, i32 8)
  ; umin
  %umin2 = call <2 x i64> @llvm.umin.v2i64(<2 x i64> <i64 -1, i64 3>, <2 x i64> <i64 5, i64 -2>)
  store <2 x i64> %umin2, ptr %b, align 64
  call void @show64(ptr @.L_umin.v2i64, ptr @.lu, ptr %b, i32 2)
  %umin16 = call <16 x i8> @llvm.umin.v16i8(<16 x i8> <i8 -1, i8 0, i8 -128, i8 127, i8 1, i8 2, i8 3, i8 4, i8 5, i8 6, i8 7, i8 8, i8 9, i8 10, i8 11, i8 12>, <16 x i8> <i8 0, i8 -1, i8 127, i8 -128, i8 12, i8 11, i8 10, i8 9, i8 8, i8 7, i8 6, i8 5, i8 4, i8 3, i8 2, i8 1>)
  %umin16w = zext <16 x i8> %umin16 to <16 x i32>
  store <16 x i32> %umin16w, ptr %b, align 64
  call void @show32(ptr @.L_umin.v16i8, ptr @.d, ptr %b, i32 16)
  ; fabs
  %fabs2 = call <2 x double> @llvm.fabs.v2f64(<2 x double> <double -0.0, double -2.5>)
  store <2 x double> %fabs2, ptr %b, align 64
  call void @showf(ptr @.L_fabs.v2f64, ptr %b, i32 2)
  %fabs4 = call <4 x float> @llvm.fabs.v4f32(<4 x float> <float -1.5, float 3.0, float -0.0, float 0xC6293E5940000000>)
  %fabs4w = fpext <4 x float> %fabs4 to <4 x double>
  store <4 x double> %fabs4w, ptr %b, align 64
  call void @showf(ptr @.L_fabs.v4f32, ptr %b, i32 4)
  ; bswap
  %bs4 = call <4 x i32> @llvm.bswap.v4i32(<4 x i32> <i32 287454020, i32 255, i32 -1, i32 -2147483648>)
  store <4 x i32> %bs4, ptr %b, align 64
  call void @show32(ptr @.L_bswap.v4i32, ptr @.x, ptr %b, i32 4)
  %bs8 = call <8 x i16> @llvm.bswap.v8i16(<8 x i16> <i16 4386, i16 255, i16 -1, i16 -32768, i16 258, i16 0, i16 4660, i16 -21555>)
  %bs8w = zext <8 x i16> %bs8 to <8 x i32>
  store <8 x i32> %bs8w, ptr %b, align 64
  call void @show32(ptr @.L_bswap.v8i16, ptr @.x, ptr %b, i32 8)
  ; abs: INT_MIN with the poison flag off is INT_MIN
  %abs4 = call <4 x i32> @llvm.abs.v4i32(<4 x i32> <i32 -5, i32 5, i32 -2147483648, i32 0>, i1 false)
  store <4 x i32> %abs4, ptr %b, align 64
  call void @show32(ptr @.L_abs.v4i32, ptr @.d, ptr %b, i32 4)
  %abs8 = call <8 x i16> @llvm.abs.v8i16(<8 x i16> <i16 -1, i16 1, i16 -32767, i16 32767, i16 0, i16 -100, i16 100, i16 -2>, i1 true)
  %abs8w = sext <8 x i16> %abs8 to <8 x i32>
  store <8 x i32> %abs8w, ptr %b, align 64
  call void @show32(ptr @.L_abs.v8i16, ptr @.d, ptr %b, i32 8)
  ; i1 lanes: signed, true is -1
  %smax1 = call <4 x i1> @llvm.smax.v4i1(<4 x i1> <i1 true, i1 true, i1 false, i1 false>, <4 x i1> <i1 true, i1 false, i1 true, i1 false>)
  %smax1w = zext <4 x i1> %smax1 to <4 x i32>
  store <4 x i32> %smax1w, ptr %b, align 64
  call void @show32(ptr @.L_smax.v4i1, ptr @.d, ptr %b, i32 4)
  %umax1 = call <4 x i1> @llvm.umax.v4i1(<4 x i1> <i1 true, i1 true, i1 false, i1 false>, <4 x i1> <i1 true, i1 false, i1 true, i1 false>)
  %umax1w = zext <4 x i1> %umax1 to <4 x i32>
  store <4 x i32> %umax1w, ptr %b, align 64
  call void @show32(ptr @.L_umax.v4i1, ptr @.d, ptr %b, i32 4)
  ; minnum and maxnum: a NaN operand gives the other, two NaNs a NaN
  %minn = call <2 x double> @llvm.minnum.v2f64(<2 x double> <double 0x7FF8000000000000, double 1.0>, <2 x double> <double 2.0, double 0x7FF8000000000000>)
  store <2 x double> %minn, ptr %b, align 64
  call void @showf(ptr @.L_minnum.v2f64, ptr %b, i32 2)
  %maxn = call <4 x float> @llvm.maxnum.v4f32(<4 x float> <float 0x7FF8000000000000, float -1.0, float 3.0, float 0x7FF8000000000000>, <4 x float> <float 5.0, float 0x7FF8000000000000, float -3.0, float 0x7FF8000000000000>)
  %maxnw = fpext <4 x float> %maxn to <4 x double>
  store <4 x double> %maxnw, ptr %b, align 64
  call void @showf(ptr @.L_maxnum.v4f32, ptr %b, i32 4)
  ; vector.reduce.fadd: ordered from the start value, lane 0 first (an order that adds the 1s first gives 3)
  %rf4 = call double @llvm.vector.reduce.fadd.v4f64(double 1.0e16, <4 x double> <double 1.0, double 1.0, double -1.0e16, double 1.0>)
  %rf4f = call float @llvm.vector.reduce.fadd.v4f32(float 16777216.0, <4 x float> <float 1.0, float 1.0, float -16777216.0, float 1.0>)
  %rf4fw = fpext float %rf4f to double
  %rz = call double @llvm.vector.reduce.fadd.v2f64(double -0.0, <2 x double> <double -0.0, double -0.0>)
  %rr = call reassoc double @llvm.vector.reduce.fadd.v4f64(double 0.5, <4 x double> <double 1.0, double 2.0, double 3.0, double 4.0>)
  store double %rf4, ptr %b, align 64
  %b1 = getelementptr inbounds double, ptr %b, i64 1
  store double %rf4fw, ptr %b1, align 8
  %b2 = getelementptr inbounds double, ptr %b, i64 2
  store double %rz, ptr %b2, align 8
  %b3 = getelementptr inbounds double, ptr %b, i64 3
  store double %rr, ptr %b3, align 8
  call void @showf(ptr @.L_reduce.fadd, ptr %b, i32 4)
  ; masked.load at a second and third width: the inactive lanes the pass-through's
  %ml2 = call <2 x double> @llvm.masked.load.v2f64.p0(ptr align 8 @dar, <2 x i1> <i1 false, i1 true>, <2 x double> <double -7.0, double -7.0>)
  store <2 x double> %ml2, ptr %b, align 64
  call void @showf(ptr @.L_masked.v2f64, ptr %b, i32 2)
  %ml8 = call <8 x i16> @llvm.masked.load.v8i16.p0(ptr align 2 @har, <8 x i1> <i1 true, i1 false, i1 true, i1 false, i1 true, i1 true, i1 false, i1 false>, <8 x i16> <i16 -1, i16 -2, i16 -3, i16 -4, i16 -5, i16 -6, i16 -7, i16 -8>)
  %ml8w = sext <8 x i16> %ml8 to <8 x i32>
  store <8 x i32> %ml8w, ptr %b, align 64
  call void @show32(ptr @.L_masked.v8i16, ptr @.d, ptr %b, i32 8)
  ; partial.reduce.add at another width: only the whole sum is LangRef's
  %pr = call <2 x i32> @llvm.vector.partial.reduce.add.v2i32.v8i32(<2 x i32> <i32 1000, i32 -1>, <8 x i32> <i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, i32 8>)
  %prs = call i32 @llvm.vector.reduce.add.v2i32(<2 x i32> %pr)
  store i32 %prs, ptr %b, align 64
  call void @show32(ptr @.L_partial.v2i32, ptr @.d, ptr %b, i32 1)
  ; vector.reduce.smax and umin (the accumulator named twice a lane) over 16 and 8 lanes
  %rmx = call i32 @llvm.vector.reduce.smax.v16i32(<16 x i32> <i32 -5, i32 3, i32 -2147483648, i32 17, i32 0, i32 -1, i32 16, i32 2, i32 9, i32 -100, i32 11, i32 12, i32 13, i32 14, i32 15, i32 1>)
  %rmn = call i16 @llvm.vector.reduce.umin.v8i16(<8 x i16> <i16 -1, i16 -25536, i16 7, i16 300, i16 9, i16 -2, i16 8, i16 1000>)
  %rmnw = zext i16 %rmn to i32
  store i32 %rmx, ptr %b, align 64
  %b4 = getelementptr inbounds i32, ptr %b, i64 1
  store i32 %rmnw, ptr %b4, align 4
  call void @show32(ptr @.L_reduce.minmax, ptr @.d, ptr %b, i32 2)
  ret i32 0
}

declare i32 @printf(ptr, ...)
declare <4 x i32> @llvm.smax.v4i32(<4 x i32>, <4 x i32>)
declare <8 x i16> @llvm.smax.v8i16(<8 x i16>, <8 x i16>)
declare <4 x i32> @llvm.smin.v4i32(<4 x i32>, <4 x i32>)
declare <16 x i8> @llvm.smin.v16i8(<16 x i8>, <16 x i8>)
declare <4 x i32> @llvm.umax.v4i32(<4 x i32>, <4 x i32>)
declare <8 x i16> @llvm.umax.v8i16(<8 x i16>, <8 x i16>)
declare <2 x i64> @llvm.umin.v2i64(<2 x i64>, <2 x i64>)
declare <16 x i8> @llvm.umin.v16i8(<16 x i8>, <16 x i8>)
declare <2 x double> @llvm.fabs.v2f64(<2 x double>)
declare <4 x float> @llvm.fabs.v4f32(<4 x float>)
declare <4 x i32> @llvm.bswap.v4i32(<4 x i32>)
declare <8 x i16> @llvm.bswap.v8i16(<8 x i16>)
declare <4 x i32> @llvm.abs.v4i32(<4 x i32>, i1)
declare <8 x i16> @llvm.abs.v8i16(<8 x i16>, i1)
declare <4 x i1> @llvm.smax.v4i1(<4 x i1>, <4 x i1>)
declare <4 x i1> @llvm.umax.v4i1(<4 x i1>, <4 x i1>)
declare <2 x double> @llvm.minnum.v2f64(<2 x double>, <2 x double>)
declare <4 x float> @llvm.maxnum.v4f32(<4 x float>, <4 x float>)
declare double @llvm.vector.reduce.fadd.v4f64(double, <4 x double>)
declare float @llvm.vector.reduce.fadd.v4f32(float, <4 x float>)
declare double @llvm.vector.reduce.fadd.v2f64(double, <2 x double>)
declare <2 x double> @llvm.masked.load.v2f64.p0(ptr, <2 x i1>, <2 x double>)
declare <8 x i16> @llvm.masked.load.v8i16.p0(ptr, <8 x i1>, <8 x i16>)
declare <2 x i32> @llvm.vector.partial.reduce.add.v2i32.v8i32(<2 x i32>, <8 x i32>)
declare i32 @llvm.vector.reduce.add.v2i32(<2 x i32>)
declare i32 @llvm.vector.reduce.smax.v16i32(<16 x i32>)
declare i16 @llvm.vector.reduce.umin.v8i16(<8 x i16>)
