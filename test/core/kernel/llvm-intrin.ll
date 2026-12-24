; The intrinsics queue 867 adds to the direct emission (doc/core/SPEC.md §13.13): llvm.frexp and llvm.is.fpclass (C++'s
; runtime library, cpp.runtime.library, 820-eh-7), llvm.returnaddress (torture's 20010122-1, 20030811-1) and the saturating add
; and sub (torture's pr80421 at -O2). The base's emission refuses the module (direct/intrinsic). Each value is a constant or a
; bit pattern (x86_fp80's by bitcast of an i80), every operation at run time. is.fpclass is asked each of LangRef's ten classes
; alone (the mask printed as the bits that answered 1: 1 signaling NaN, 2 quiet NaN, 4 -inf, 8 -normal, 10 -subnormal, 20 -0,
; 40 +0, 80 +subnormal, 100 +normal, 200 +inf) and four unions (bit 0 finite, 504; 1 NaN, 3; 2 infinite, 516; 3 every class,
; 1023): a float's class is its own format's (2^-149 is a float's subnormal, a double's normal), x86_fp80's x87's (a subnormal,
; a signaling NaN, the largest normal, none a double can hold), and a float's signaling NaN as a constant argument, by a load
; and by a select (llvm-direct-cures-1223). The saturating results are LangRef's; returnaddress is compared
; with itself from one call site. bin/core-kernel llvm-direct runs it on ci and on CR3's evaluator, each run's status 0, its error
; output empty and its output
;   frexp 0.5 4
;   frexp -0.75 2
;   frexp 0.5 -1033
;   frexp 0.625 4
;   frexp 0 0
;   d 40 9
;   d 20 9
;   d 100 9
;   d 8 9
;   d 200 c
;   d 4 c
;   d 2 a
;   d 2 a
;   d 1 a
;   d 80 9
;   d 10 9
;   d 100 9
;   f 100 9
;   f 20 9
;   f 80 9
;   f 10 9
;   f 100 9
;   f 200 c
;   f 2 a
;   f 1 a
;   f 1 a
;   f 1 a
;   x 100 9
;   x 20 9
;   x 4 c
;   x 2 a
;   x 1 a
;   x 80 9
;   x 100 9
;   x 40 9
;   sat -1 255
;   sat 50 50
;   sat 0 0
;   sat 2 2
;   sat 127 127
;   sat -128 128
;   sat -50 206
;   sat -32768 32768
;   sat 32767 32767
;   sat -5 65531
;   sat64 18446744073709551615 -1
;   sat64 0 0
;   sat64 9223372036854775807 9223372036854775807
;   sat64 9223372036854775808 -9223372036854775808
;   sat64 18446744073709551614 -2
;   ra same 1
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.fx = private constant [13 x i8] c"frexp %g %d\0A\00"
@.cl = private constant [10 x i8] c"%s %x %x\0A\00"
@.sd = private constant [11 x i8] c"sat %d %d\0A\00"
@.su = private constant [17 x i8] c"sat64 %llu %lld\0A\00"
@.ra = private constant [12 x i8] c"ra same %d\0A\00"
@.f = private constant [2 x i8] c"f\00"
@.d = private constant [2 x i8] c"d\00"
@.x = private constant [2 x i8] c"x\00"
@fsnan = global float 0x7FF4000000000000

declare i32 @printf(ptr, ...)
declare { float, i32 } @llvm.frexp.f32.i32(float)
declare { double, i32 } @llvm.frexp.f64.i32(double)
declare { x86_fp80, i32 } @llvm.frexp.f80.i32(x86_fp80)
declare i1 @llvm.is.fpclass.f32(float, i32 immarg)
declare i1 @llvm.is.fpclass.f64(double, i32 immarg)
declare i1 @llvm.is.fpclass.f80(x86_fp80, i32 immarg)
declare ptr @llvm.returnaddress(i32 immarg)
declare i8 @llvm.uadd.sat.i8(i8, i8)
declare i32 @llvm.usub.sat.i32(i32, i32)
declare i8 @llvm.sadd.sat.i8(i8, i8)
declare i16 @llvm.ssub.sat.i16(i16, i16)
declare i64 @llvm.uadd.sat.i64(i64, i64)
declare i64 @llvm.usub.sat.i64(i64, i64)
declare i64 @llvm.sadd.sat.i64(i64, i64)
declare i64 @llvm.ssub.sat.i64(i64, i64)

define i32 @cd(double %x) {
  %c0 = call i1 @llvm.is.fpclass.f64(double %x, i32 1)
  %z0 = zext i1 %c0 to i32
  %s0 = shl i32 %z0, 0
  %a0 = or i32 0, %s0
  %c1 = call i1 @llvm.is.fpclass.f64(double %x, i32 2)
  %z1 = zext i1 %c1 to i32
  %s1 = shl i32 %z1, 1
  %a1 = or i32 %a0, %s1
  %c2 = call i1 @llvm.is.fpclass.f64(double %x, i32 4)
  %z2 = zext i1 %c2 to i32
  %s2 = shl i32 %z2, 2
  %a2 = or i32 %a1, %s2
  %c3 = call i1 @llvm.is.fpclass.f64(double %x, i32 8)
  %z3 = zext i1 %c3 to i32
  %s3 = shl i32 %z3, 3
  %a3 = or i32 %a2, %s3
  %c4 = call i1 @llvm.is.fpclass.f64(double %x, i32 16)
  %z4 = zext i1 %c4 to i32
  %s4 = shl i32 %z4, 4
  %a4 = or i32 %a3, %s4
  %c5 = call i1 @llvm.is.fpclass.f64(double %x, i32 32)
  %z5 = zext i1 %c5 to i32
  %s5 = shl i32 %z5, 5
  %a5 = or i32 %a4, %s5
  %c6 = call i1 @llvm.is.fpclass.f64(double %x, i32 64)
  %z6 = zext i1 %c6 to i32
  %s6 = shl i32 %z6, 6
  %a6 = or i32 %a5, %s6
  %c7 = call i1 @llvm.is.fpclass.f64(double %x, i32 128)
  %z7 = zext i1 %c7 to i32
  %s7 = shl i32 %z7, 7
  %a7 = or i32 %a6, %s7
  %c8 = call i1 @llvm.is.fpclass.f64(double %x, i32 256)
  %z8 = zext i1 %c8 to i32
  %s8 = shl i32 %z8, 8
  %a8 = or i32 %a7, %s8
  %c9 = call i1 @llvm.is.fpclass.f64(double %x, i32 512)
  %z9 = zext i1 %c9 to i32
  %s9 = shl i32 %z9, 9
  %a9 = or i32 %a8, %s9
  ret i32 %a9
}
define i32 @cdu(double %x) {
  %c0 = call i1 @llvm.is.fpclass.f64(double %x, i32 504)
  %z0 = zext i1 %c0 to i32
  %s0 = shl i32 %z0, 0
  %a0 = or i32 0, %s0
  %c1 = call i1 @llvm.is.fpclass.f64(double %x, i32 3)
  %z1 = zext i1 %c1 to i32
  %s1 = shl i32 %z1, 1
  %a1 = or i32 %a0, %s1
  %c2 = call i1 @llvm.is.fpclass.f64(double %x, i32 516)
  %z2 = zext i1 %c2 to i32
  %s2 = shl i32 %z2, 2
  %a2 = or i32 %a1, %s2
  %c3 = call i1 @llvm.is.fpclass.f64(double %x, i32 1023)
  %z3 = zext i1 %c3 to i32
  %s3 = shl i32 %z3, 3
  %a3 = or i32 %a2, %s3
  ret i32 %a3
}
define void @cdp(ptr %tag, double %x) {
  %m = call i32 @cd(double %x)
  %u = call i32 @cdu(double %x)
  %r = call i32 (ptr, ...) @printf(ptr @.cl, ptr %tag, i32 %m, i32 %u)
  ret void
}
define i32 @cf(float %x) {
  %c0 = call i1 @llvm.is.fpclass.f32(float %x, i32 1)
  %z0 = zext i1 %c0 to i32
  %s0 = shl i32 %z0, 0
  %a0 = or i32 0, %s0
  %c1 = call i1 @llvm.is.fpclass.f32(float %x, i32 2)
  %z1 = zext i1 %c1 to i32
  %s1 = shl i32 %z1, 1
  %a1 = or i32 %a0, %s1
  %c2 = call i1 @llvm.is.fpclass.f32(float %x, i32 4)
  %z2 = zext i1 %c2 to i32
  %s2 = shl i32 %z2, 2
  %a2 = or i32 %a1, %s2
  %c3 = call i1 @llvm.is.fpclass.f32(float %x, i32 8)
  %z3 = zext i1 %c3 to i32
  %s3 = shl i32 %z3, 3
  %a3 = or i32 %a2, %s3
  %c4 = call i1 @llvm.is.fpclass.f32(float %x, i32 16)
  %z4 = zext i1 %c4 to i32
  %s4 = shl i32 %z4, 4
  %a4 = or i32 %a3, %s4
  %c5 = call i1 @llvm.is.fpclass.f32(float %x, i32 32)
  %z5 = zext i1 %c5 to i32
  %s5 = shl i32 %z5, 5
  %a5 = or i32 %a4, %s5
  %c6 = call i1 @llvm.is.fpclass.f32(float %x, i32 64)
  %z6 = zext i1 %c6 to i32
  %s6 = shl i32 %z6, 6
  %a6 = or i32 %a5, %s6
  %c7 = call i1 @llvm.is.fpclass.f32(float %x, i32 128)
  %z7 = zext i1 %c7 to i32
  %s7 = shl i32 %z7, 7
  %a7 = or i32 %a6, %s7
  %c8 = call i1 @llvm.is.fpclass.f32(float %x, i32 256)
  %z8 = zext i1 %c8 to i32
  %s8 = shl i32 %z8, 8
  %a8 = or i32 %a7, %s8
  %c9 = call i1 @llvm.is.fpclass.f32(float %x, i32 512)
  %z9 = zext i1 %c9 to i32
  %s9 = shl i32 %z9, 9
  %a9 = or i32 %a8, %s9
  ret i32 %a9
}
define i32 @cfu(float %x) {
  %c0 = call i1 @llvm.is.fpclass.f32(float %x, i32 504)
  %z0 = zext i1 %c0 to i32
  %s0 = shl i32 %z0, 0
  %a0 = or i32 0, %s0
  %c1 = call i1 @llvm.is.fpclass.f32(float %x, i32 3)
  %z1 = zext i1 %c1 to i32
  %s1 = shl i32 %z1, 1
  %a1 = or i32 %a0, %s1
  %c2 = call i1 @llvm.is.fpclass.f32(float %x, i32 516)
  %z2 = zext i1 %c2 to i32
  %s2 = shl i32 %z2, 2
  %a2 = or i32 %a1, %s2
  %c3 = call i1 @llvm.is.fpclass.f32(float %x, i32 1023)
  %z3 = zext i1 %c3 to i32
  %s3 = shl i32 %z3, 3
  %a3 = or i32 %a2, %s3
  ret i32 %a3
}
define void @cfp(ptr %tag, float %x) {
  %m = call i32 @cf(float %x)
  %u = call i32 @cfu(float %x)
  %r = call i32 (ptr, ...) @printf(ptr @.cl, ptr %tag, i32 %m, i32 %u)
  ret void
}
define i32 @cx(x86_fp80 %x) {
  %c0 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 1)
  %z0 = zext i1 %c0 to i32
  %s0 = shl i32 %z0, 0
  %a0 = or i32 0, %s0
  %c1 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 2)
  %z1 = zext i1 %c1 to i32
  %s1 = shl i32 %z1, 1
  %a1 = or i32 %a0, %s1
  %c2 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 4)
  %z2 = zext i1 %c2 to i32
  %s2 = shl i32 %z2, 2
  %a2 = or i32 %a1, %s2
  %c3 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 8)
  %z3 = zext i1 %c3 to i32
  %s3 = shl i32 %z3, 3
  %a3 = or i32 %a2, %s3
  %c4 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 16)
  %z4 = zext i1 %c4 to i32
  %s4 = shl i32 %z4, 4
  %a4 = or i32 %a3, %s4
  %c5 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 32)
  %z5 = zext i1 %c5 to i32
  %s5 = shl i32 %z5, 5
  %a5 = or i32 %a4, %s5
  %c6 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 64)
  %z6 = zext i1 %c6 to i32
  %s6 = shl i32 %z6, 6
  %a6 = or i32 %a5, %s6
  %c7 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 128)
  %z7 = zext i1 %c7 to i32
  %s7 = shl i32 %z7, 7
  %a7 = or i32 %a6, %s7
  %c8 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 256)
  %z8 = zext i1 %c8 to i32
  %s8 = shl i32 %z8, 8
  %a8 = or i32 %a7, %s8
  %c9 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 512)
  %z9 = zext i1 %c9 to i32
  %s9 = shl i32 %z9, 9
  %a9 = or i32 %a8, %s9
  ret i32 %a9
}
define i32 @cxu(x86_fp80 %x) {
  %c0 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 504)
  %z0 = zext i1 %c0 to i32
  %s0 = shl i32 %z0, 0
  %a0 = or i32 0, %s0
  %c1 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 3)
  %z1 = zext i1 %c1 to i32
  %s1 = shl i32 %z1, 1
  %a1 = or i32 %a0, %s1
  %c2 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 516)
  %z2 = zext i1 %c2 to i32
  %s2 = shl i32 %z2, 2
  %a2 = or i32 %a1, %s2
  %c3 = call i1 @llvm.is.fpclass.f80(x86_fp80 %x, i32 1023)
  %z3 = zext i1 %c3 to i32
  %s3 = shl i32 %z3, 3
  %a3 = or i32 %a2, %s3
  ret i32 %a3
}
define void @cxp(ptr %tag, x86_fp80 %x) {
  %m = call i32 @cx(x86_fp80 %x)
  %u = call i32 @cxu(x86_fp80 %x)
  %r = call i32 (ptr, ...) @printf(ptr @.cl, ptr %tag, i32 %m, i32 %u)
  ret void
}
define ptr @ra() noinline {
  %a = call ptr @llvm.returnaddress(i32 0)
  ret ptr %a
}
define ptr @ra2() noinline {
  %a = call ptr @ra()
  ret ptr %a
}
define i32 @main() {
  %t1 = call { double, i32 } @llvm.frexp.f64.i32(double 8.0)
  %t2 = extractvalue { double, i32 } %t1, 0
  %t3 = extractvalue { double, i32 } %t1, 1
  %t4 = call i32 (ptr, ...) @printf(ptr @.fx, double %t2, i32 %t3)
  %t5 = call { float, i32 } @llvm.frexp.f32.i32(float -3.0)
  %t6 = extractvalue { float, i32 } %t5, 0
  %t7 = extractvalue { float, i32 } %t5, 1
  %t8 = fpext float %t6 to double
  %t9 = call i32 (ptr, ...) @printf(ptr @.fx, double %t8, i32 %t7)
  %t10 = call { double, i32 } @llvm.frexp.f64.i32(double 0x0000010000000000)
  %t11 = extractvalue { double, i32 } %t10, 0
  %t12 = extractvalue { double, i32 } %t10, 1
  %t13 = call i32 (ptr, ...) @printf(ptr @.fx, double %t11, i32 %t12)
  %t14 = fpext double 10.0 to x86_fp80
  %t15 = call { x86_fp80, i32 } @llvm.frexp.f80.i32(x86_fp80 %t14)
  %t16 = extractvalue { x86_fp80, i32 } %t15, 0
  %t17 = extractvalue { x86_fp80, i32 } %t15, 1
  %t18 = fptrunc x86_fp80 %t16 to double
  %t19 = call i32 (ptr, ...) @printf(ptr @.fx, double %t18, i32 %t17)
  %t20 = fpext double 0.0 to x86_fp80
  %t21 = call { x86_fp80, i32 } @llvm.frexp.f80.i32(x86_fp80 %t20)
  %t22 = extractvalue { x86_fp80, i32 } %t21, 0
  %t23 = extractvalue { x86_fp80, i32 } %t21, 1
  %t24 = fptrunc x86_fp80 %t22 to double
  %t25 = call i32 (ptr, ...) @printf(ptr @.fx, double %t24, i32 %t23)
  call void @cdp(ptr @.d, double 0x0000000000000000)
  call void @cdp(ptr @.d, double 0x8000000000000000)
  call void @cdp(ptr @.d, double 0x3FF0000000000000)
  call void @cdp(ptr @.d, double 0xC000000000000000)
  call void @cdp(ptr @.d, double 0x7FF0000000000000)
  call void @cdp(ptr @.d, double 0xFFF0000000000000)
  call void @cdp(ptr @.d, double 0x7FF8000000000000)
  call void @cdp(ptr @.d, double 0xFFF8000000000000)
  call void @cdp(ptr @.d, double 0x7FF0000000000001)
  call void @cdp(ptr @.d, double 0x0000000000000001)
  call void @cdp(ptr @.d, double 0x8000000000000001)
  call void @cdp(ptr @.d, double 0x0010000000000000)
  call void @cfp(ptr @.f, float 0x3FF8000000000000)
  call void @cfp(ptr @.f, float 0x8000000000000000)
  call void @cfp(ptr @.f, float 0x36A0000000000000)
  call void @cfp(ptr @.f, float 0xB6A0000000000000)
  call void @cfp(ptr @.f, float 0x3810000000000000)
  call void @cfp(ptr @.f, float 0x7FF0000000000000)
  call void @cfp(ptr @.f, float 0x7FF8000000000000)
  ; a float signaling NaN (llvm-direct-cures-1223): a constant argument, a load and a select (the control fpclass-quiets)
  call void @cfp(ptr @.f, float 0x7FF4000000000000)
  %sn = load volatile float, ptr @fsnan
  call void @cfp(ptr @.f, float %sn)
  %snb = bitcast float %sn to i32
  %snt = icmp ne i32 %snb, 0
  %sns = select i1 %snt, float %sn, float 1.0
  call void @cfp(ptr @.f, float %sns)
  %t26 = bitcast i80 302222231531620438900736 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t26)
  %t27 = bitcast i80 -604462909807314587353088 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t27)
  %t28 = bitcast i80 -9223372036854775808 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t28)
  %t29 = bitcast i80 604458298121296159965184 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t29)
  %t30 = bitcast i80 604453686435277732577281 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t30)
  %t31 = bitcast i80 1 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t31)
  %t32 = bitcast i80 604444463063240877801471 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t32)
  %t33 = bitcast i80 0 to x86_fp80
  call void @cxp(ptr @.x, x86_fp80 %t33)
  %t34 = call i8 @llvm.uadd.sat.i8(i8 -56, i8 100)
  %t35 = sext i8 %t34 to i32
  %t36 = zext i8 %t34 to i32
  %t37 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t35, i32 %t36)
  %t38 = call i8 @llvm.uadd.sat.i8(i8 20, i8 30)
  %t39 = sext i8 %t38 to i32
  %t40 = zext i8 %t38 to i32
  %t41 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t39, i32 %t40)
  %t42 = call i32 @llvm.usub.sat.i32(i32 5, i32 7)
  %t43 = sext i32 %t42 to i32
  %t44 = zext i32 %t42 to i32
  %t45 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t43, i32 %t44)
  %t46 = call i32 @llvm.usub.sat.i32(i32 7, i32 5)
  %t47 = sext i32 %t46 to i32
  %t48 = zext i32 %t46 to i32
  %t49 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t47, i32 %t48)
  %t50 = call i8 @llvm.sadd.sat.i8(i8 100, i8 100)
  %t51 = sext i8 %t50 to i32
  %t52 = zext i8 %t50 to i32
  %t53 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t51, i32 %t52)
  %t54 = call i8 @llvm.sadd.sat.i8(i8 -100, i8 -100)
  %t55 = sext i8 %t54 to i32
  %t56 = zext i8 %t54 to i32
  %t57 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t55, i32 %t56)
  %t58 = call i8 @llvm.sadd.sat.i8(i8 -100, i8 50)
  %t59 = sext i8 %t58 to i32
  %t60 = zext i8 %t58 to i32
  %t61 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t59, i32 %t60)
  %t62 = call i16 @llvm.ssub.sat.i16(i16 -30000, i16 10000)
  %t63 = sext i16 %t62 to i32
  %t64 = zext i16 %t62 to i32
  %t65 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t63, i32 %t64)
  %t66 = call i16 @llvm.ssub.sat.i16(i16 30000, i16 -10000)
  %t67 = sext i16 %t66 to i32
  %t68 = zext i16 %t66 to i32
  %t69 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t67, i32 %t68)
  %t70 = call i16 @llvm.ssub.sat.i16(i16 5, i16 10)
  %t71 = sext i16 %t70 to i32
  %t72 = zext i16 %t70 to i32
  %t73 = call i32 (ptr, ...) @printf(ptr @.sd, i32 %t71, i32 %t72)
  %t74 = call i64 @llvm.uadd.sat.i64(i64 -1, i64 1)
  %t75 = call i32 (ptr, ...) @printf(ptr @.su, i64 %t74, i64 %t74)
  %t76 = call i64 @llvm.usub.sat.i64(i64 0, i64 1)
  %t77 = call i32 (ptr, ...) @printf(ptr @.su, i64 %t76, i64 %t76)
  %t78 = call i64 @llvm.sadd.sat.i64(i64 9223372036854775807, i64 1)
  %t79 = call i32 (ptr, ...) @printf(ptr @.su, i64 %t78, i64 %t78)
  %t80 = call i64 @llvm.ssub.sat.i64(i64 -9223372036854775808, i64 1)
  %t81 = call i32 (ptr, ...) @printf(ptr @.su, i64 %t80, i64 %t80)
  %t82 = call i64 @llvm.sadd.sat.i64(i64 -5, i64 3)
  %t83 = call i32 (ptr, ...) @printf(ptr @.su, i64 %t82, i64 %t82)
  %ra1 = call ptr @ra2()
  %ra2 = call ptr @ra2()
  %rq = icmp eq ptr %ra1, %ra2
  %rz = zext i1 %rq to i32
  %rp = call i32 (ptr, ...) @printf(ptr @.ra, i32 %rz)
  ret i32 0
}
