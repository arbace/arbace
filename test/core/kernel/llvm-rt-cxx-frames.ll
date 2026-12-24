; unwind-arm64-1224: test/core/kernel/llvm-rt-cxx-frames.cpp (a throw through frames with dynamic allocation, arrays past 4 and
; 32 KiB, a destructor run by the unwinding, nine integer and eight double locals live across the throwing calls, the catch reading
; them after the landing) as Arbace's own front end gives it (arbace.cpp.codegen gen-batch, c++23, at fae40f21c9), its header lines
; worked by hand; linked with C++'s lowered runtime (bin/core-kernel llvm-native --runtime).
;   mid 0 x 7 d 0.00 dyn 100 arr 999
;   guard 0
;   normal 0 r 3699 acc 3699 dacc 0.00
;   ints 5 11 13 17 24 34 42 48 61
;   dbls 0.5000 1.8750 2.5000 4.0000 5.8750 9.0000 3.8750 11.8750
;   guard 1
;   caught 1 w 4187 d 0.25 acc 11098 dacc 1.00 buf 77 big 9
;   ints 6 10 15 16 30 44 57 64 91
;   dbls 1.5000 2.8125 2.2500 5.5000 8.6875 11.2500 1.9375 13.8125
;   mid 2 x 2007 d 3.00 dyn 102 arr 2999
;   guard 2
;   normal 2 r 4699 acc 37995 dacc 2.50
;   ints 8 8 19 14 38 52 76 78 129
;   dbls 3.5000 4.2188 2.0000 9.0000 12.9062 13.2500 0.9688 14.7812
;   guard 3
;   caught 3 w 5187 d 0.75 acc 113988 dacc 4.25 buf 77 big 9
;   ints 11 11 25 11 49 63 101 89 178
;   dbls 6.5000 6.3281 1.7500 15.5000 19.2344 15.0000 0.4844 15.2656
;   end acc 113988 dacc 4.25 seen 6
source_filename = "eh-frames.cpp"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"
define i64 @_Z4deepi(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i64, align 8
  %t3 = alloca [40000 x i8], align 1
  %t4 = alloca [6000 x i8], align 1
  %t5 = alloca ptr, align 8
  %t11 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  %t6 = load i32, ptr %t1, align 4
  %t7 = add nsw i32 %t6, 1
  %t8 = sext i32 %t7 to i64
  %t9 = mul i64 8, %t8
  %t10 = alloca i8, i64 %t9, align 16
  store ptr %t10, ptr %t5, align 8
  store i32 0, ptr %t11, align 4
  br label %for.cond12

for.cond12:
  %t16 = load i32, ptr %t11, align 4
  %t17 = icmp slt i32 %t16, 40000
  br i1 %t17, label %for.body13, label %for.end15

for.body13:
  %t18 = trunc i32 7 to i8
  %t19 = load i32, ptr %t11, align 4
  %t20 = sext i32 %t19 to i64
  %t21 = getelementptr inbounds i8, ptr %t3, i64 %t20
  store i8 %t18, ptr %t21, align 1
  br label %for.inc14

for.inc14:
  %t22 = load i32, ptr %t11, align 4
  %t23 = add nsw i32 %t22, 997
  store i32 %t23, ptr %t11, align 4
  br label %for.cond12

for.end15:
  %t24 = trunc i32 7 to i8
  %t25 = sext i32 39999 to i64
  %t26 = getelementptr inbounds i8, ptr %t3, i64 %t25
  store i8 %t24, ptr %t26, align 1
  %t27 = trunc i32 5 to i8
  %t28 = sext i32 5999 to i64
  %t29 = getelementptr inbounds i8, ptr %t4, i64 %t28
  store i8 %t27, ptr %t29, align 1
  %t30 = sext i32 3687 to i64
  %t31 = load i32, ptr %t1, align 4
  %t32 = sext i32 %t31 to i64
  %t33 = mul nsw i64 500, %t32
  %t34 = add nsw i64 %t30, %t33
  %t35 = load ptr, ptr %t5, align 8
  %t36 = sext i32 0 to i64
  %t37 = getelementptr inbounds i64, ptr %t35, i64 %t36
  store i64 %t34, ptr %t37, align 8
  %t41 = load i32, ptr %t1, align 4
  %t42 = and i32 %t41, 1
  %t43 = icmp ne i32 %t42, 0
  br i1 %t43, label %if.then38, label %if.end40

if.then38:
  %t44 = call ptr @__cxa_allocate_exception(i64 24) nounwind
  %t45 = load i32, ptr %t1, align 4
  store i32 %t45, ptr %t44, align 4
  %t46 = getelementptr inbounds i8, ptr %t44, i64 8
  %t47 = load ptr, ptr %t5, align 8
  %t48 = sext i32 0 to i64
  %t49 = getelementptr inbounds i64, ptr %t47, i64 %t48
  %t50 = load i64, ptr %t49, align 8
  store i64 %t50, ptr %t46, align 8
  %t51 = getelementptr inbounds i8, ptr %t44, i64 16
  %t52 = load i32, ptr %t1, align 4
  %t53 = sitofp i32 %t52 to double
  %t54 = fmul double %t53, 0x3FD0000000000000
  store double %t54, ptr %t51, align 8
  call void @__cxa_throw(ptr %t44, ptr @_ZTI1E, ptr null)
  unreachable

if.end40:
  %t55 = sext i32 39999 to i64
  %t56 = getelementptr inbounds i8, ptr %t3, i64 %t55
  %t57 = load i8, ptr %t56, align 1
  %t58 = sext i8 %t57 to i32
  %t59 = sext i32 5999 to i64
  %t60 = getelementptr inbounds i8, ptr %t4, i64 %t59
  %t61 = load i8, ptr %t60, align 1
  %t62 = sext i8 %t61 to i32
  %t63 = add nsw i32 %t58, %t62
  %t64 = sext i32 %t63 to i64
  %t65 = load ptr, ptr %t5, align 8
  %t66 = sext i32 0 to i64
  %t67 = getelementptr inbounds i64, ptr %t65, i64 %t66
  %t68 = load i64, ptr %t67, align 8
  %t69 = add nsw i64 %t64, %t68
  store i64 %t69, ptr %t2, align 8
  br label %return

return:
  %t70 = load i64, ptr %t2, align 8
  ret i64 %t70
}

declare ptr @__cxa_allocate_exception(i64) nounwind
declare void @__cxa_throw(ptr, ptr, ptr)
@_ZTS1E = linkonce_odr constant [3 x i8] c"1E\00", align 1
@_ZTVN10__cxxabiv117__class_type_infoE = external global [0 x ptr]
@_ZTI1E = linkonce_odr constant { ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv117__class_type_infoE, i64 2), ptr @_ZTS1E }, align 8
define i64 @_Z4midfi(i32 %a0) personality ptr @__gxx_personality_v0 {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i64, align 8
  %t3 = alloca [8000 x i8], align 8
  %t11 = alloca ptr, align 8
  %t23 = alloca i64, align 8
  %t29 = alloca double, align 8
  %t33 = alloca [16 x i8], align 8
  %t36 = alloca i64, align 8
  %t39 = alloca ptr, align 8
  %t40 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  %t4 = load i32, ptr %t1, align 4
  %t5 = sext i32 %t4 to i64
  %t6 = mul nsw i64 1000, %t5
  %t7 = sext i32 999 to i64
  %t8 = add nsw i64 %t6, %t7
  %t9 = sext i32 999 to i64
  %t10 = getelementptr inbounds i64, ptr %t3, i64 %t9
  store i64 %t8, ptr %t10, align 8
  %t12 = load i32, ptr %t1, align 4
  %t13 = add nsw i32 %t12, 3
  %t14 = sext i32 %t13 to i64
  %t15 = mul i64 8, %t14
  %t16 = alloca i8, i64 %t15, align 16
  store ptr %t16, ptr %t11, align 8
  %t17 = load i32, ptr %t1, align 4
  %t18 = add nsw i32 %t17, 100
  %t19 = sext i32 %t18 to i64
  %t20 = load ptr, ptr %t11, align 8
  %t21 = sext i32 0 to i64
  %t22 = getelementptr inbounds i64, ptr %t20, i64 %t21
  store i64 %t19, ptr %t22, align 8
  %t24 = load i32, ptr %t1, align 4
  %t25 = sext i32 %t24 to i64
  %t26 = mul nsw i64 1000, %t25
  %t27 = sext i32 7 to i64
  %t28 = add nsw i64 %t26, %t27
  store i64 %t28, ptr %t23, align 8
  %t30 = load i32, ptr %t1, align 4
  %t31 = sitofp i32 %t30 to double
  %t32 = fmul double %t31, 0x3FF8000000000000
  store double %t32, ptr %t29, align 8
  %t34 = load i32, ptr %t1, align 4
  store i32 %t34, ptr %t33, align 4
  %t35 = getelementptr inbounds i8, ptr %t33, i64 8
  store ptr @_ZL4seen, ptr %t35, align 8
  %t37 = load i32, ptr %t1, align 4
  %t49 = invoke i64 @_Z4deepi(i32 %t37)
          to label %invoke.cont48 unwind label %lpad38

invoke.cont48:
  store i64 %t49, ptr %t36, align 8
  %t50 = load i32, ptr %t1, align 4
  %t51 = load i64, ptr %t23, align 8
  %t52 = load double, ptr %t29, align 8
  %t53 = load ptr, ptr %t11, align 8
  %t54 = sext i32 0 to i64
  %t55 = getelementptr inbounds i64, ptr %t53, i64 %t54
  %t56 = load i64, ptr %t55, align 8
  %t57 = sext i32 999 to i64
  %t58 = getelementptr inbounds i64, ptr %t3, i64 %t57
  %t59 = load i64, ptr %t58, align 8
  %t61 = invoke i32 (ptr, ...) @printf(ptr @.str, i32 %t50, i64 %t51, double %t52, i64 %t56, i64 %t59)
          to label %invoke.cont60 unwind label %lpad38

invoke.cont60:
  %t62 = load i64, ptr %t36, align 8
  %t63 = load i64, ptr %t23, align 8
  %t64 = add nsw i64 %t62, %t63
  %t65 = load i64, ptr %t23, align 8
  %t66 = sub nsw i64 %t64, %t65
  store i64 %t66, ptr %t2, align 8
  call void @_ZN5GuardD2Ev(ptr %t33) nounwind
  br label %return

return:
  %t67 = load i64, ptr %t2, align 8
  ret i64 %t67

lpad38:
  %t41 = landingpad { ptr, i32 }
          cleanup
  %t42 = extractvalue { ptr, i32 } %t41, 0
  store ptr %t42, ptr %t39, align 8
  %t43 = extractvalue { ptr, i32 } %t41, 1
  store i32 %t43, ptr %t40, align 4
  call void @_ZN5GuardD2Ev(ptr %t33) nounwind
  %t44 = load ptr, ptr %t39, align 8
  %t45 = load i32, ptr %t40, align 4
  %t46 = insertvalue { ptr, i32 } poison, ptr %t44, 0
  %t47 = insertvalue { ptr, i32 } %t46, i32 %t45, 1
  resume { ptr, i32 } %t47
}

@_ZL4seen = internal global i64 0, align 8
declare i32 @__gxx_personality_v0(...)
define linkonce_odr void @_ZN5GuardD2Ev(ptr %a0) nounwind personality ptr @__gxx_personality_v0 {
entry:
  %t1 = alloca ptr, align 8
  %t14 = alloca ptr, align 8
  %t15 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load i32, ptr %t3, align 4
  %t5 = sext i32 %t4 to i64
  %t6 = load ptr, ptr %t1, align 8
  %t7 = getelementptr inbounds i8, ptr %t6, i64 8
  %t8 = load ptr, ptr %t7, align 8
  %t9 = load i64, ptr %t8, align 8
  %t10 = add nsw i64 %t9, %t5
  store i64 %t10, ptr %t8, align 8
  %t11 = load ptr, ptr %t1, align 8
  %t12 = load i32, ptr %t11, align 4
  %t21 = invoke i32 (ptr, ...) @printf(ptr @.str.6, i32 %t12)
          to label %invoke.cont20 unwind label %lpad13

invoke.cont20:
  br label %return

return:
  ret void

lpad13:
  %t16 = landingpad { ptr, i32 }
          catch ptr null
  %t17 = extractvalue { ptr, i32 } %t16, 0
  store ptr %t17, ptr %t14, align 8
  %t18 = extractvalue { ptr, i32 } %t16, 1
  store i32 %t18, ptr %t15, align 4
  %t19 = load ptr, ptr %t14, align 8
  call void @__clang_call_terminate(ptr %t19) noreturn nounwind
  unreachable
}

declare i32 @printf(ptr, ...)
@.str = private unnamed_addr constant [37 x i8] c"mid %d x %ld d %.2f dyn %ld arr %ld\0A\00", align 1
define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [36000 x i8], align 1
  %t6 = alloca ptr, align 8
  %t14 = alloca i64, align 8
  %t16 = alloca double, align 8
  %t18 = alloca i64, align 8
  %t20 = alloca i64, align 8
  %t22 = alloca i64, align 8
  %t24 = alloca i64, align 8
  %t26 = alloca i64, align 8
  %t28 = alloca i64, align 8
  %t30 = alloca i64, align 8
  %t32 = alloca i64, align 8
  %t34 = alloca i64, align 8
  %t36 = alloca double, align 8
  %t37 = alloca double, align 8
  %t38 = alloca double, align 8
  %t39 = alloca double, align 8
  %t40 = alloca double, align 8
  %t41 = alloca double, align 8
  %t42 = alloca double, align 8
  %t43 = alloca double, align 8
  %t44 = alloca i32, align 4
  %t118 = alloca i64, align 8
  %t121 = alloca ptr, align 8
  %t122 = alloca i32, align 4
  %t147 = alloca ptr, align 8
  store i32 0, ptr %t1, align 4
  %t3 = trunc i32 9 to i8
  %t4 = sext i32 35999 to i64
  %t5 = getelementptr inbounds i8, ptr %t2, i64 %t4
  store i8 %t3, ptr %t5, align 1
  %t7 = sext i32 3 to i64
  %t8 = mul i64 8, %t7
  %t9 = alloca i8, i64 %t8, align 16
  store ptr %t9, ptr %t6, align 8
  %t10 = sext i32 77 to i64
  %t11 = load ptr, ptr %t6, align 8
  %t12 = sext i32 0 to i64
  %t13 = getelementptr inbounds i64, ptr %t11, i64 %t12
  store i64 %t10, ptr %t13, align 8
  %t15 = sext i32 0 to i64
  store i64 %t15, ptr %t14, align 8
  %t17 = sitofp i32 0 to double
  store double %t17, ptr %t16, align 8
  %t19 = sext i32 5 to i64
  store i64 %t19, ptr %t18, align 8
  %t21 = sext i32 11 to i64
  store i64 %t21, ptr %t20, align 8
  %t23 = sext i32 13 to i64
  store i64 %t23, ptr %t22, align 8
  %t25 = sext i32 17 to i64
  store i64 %t25, ptr %t24, align 8
  %t27 = sext i32 19 to i64
  store i64 %t27, ptr %t26, align 8
  %t29 = sext i32 23 to i64
  store i64 %t29, ptr %t28, align 8
  %t31 = sext i32 29 to i64
  store i64 %t31, ptr %t30, align 8
  %t33 = sext i32 31 to i64
  store i64 %t33, ptr %t32, align 8
  %t35 = sext i32 37 to i64
  store i64 %t35, ptr %t34, align 8
  store double 0x3FE0000000000000, ptr %t36, align 8
  store double 0x3FF4000000000000, ptr %t37, align 8
  store double 0x4006000000000000, ptr %t38, align 8
  store double 0x400C000000000000, ptr %t39, align 8
  store double 0x4010000000000000, ptr %t40, align 8
  store double 0x401A000000000000, ptr %t41, align 8
  store double 0x401F000000000000, ptr %t42, align 8
  store double 0x4020000000000000, ptr %t43, align 8
  store i32 0, ptr %t44, align 4
  br label %for.cond45

for.cond45:
  %t49 = load i32, ptr %t44, align 4
  %t50 = icmp slt i32 %t49, 4
  br i1 %t50, label %for.body46, label %for.end48

for.body46:
  %t51 = load i64, ptr %t14, align 8
  %t52 = sext i32 3 to i64
  %t53 = mul nsw i64 %t51, %t52
  %t54 = load i32, ptr %t44, align 4
  %t55 = sext i32 %t54 to i64
  %t56 = add nsw i64 %t53, %t55
  store i64 %t56, ptr %t14, align 8
  %t57 = load double, ptr %t16, align 8
  %t58 = fmul double %t57, 0x3FE0000000000000
  %t59 = load i32, ptr %t44, align 4
  %t60 = sitofp i32 %t59 to double
  %t61 = fadd double %t58, %t60
  store double %t61, ptr %t16, align 8
  %t62 = load i32, ptr %t44, align 4
  %t63 = sext i32 %t62 to i64
  %t64 = load i64, ptr %t18, align 8
  %t65 = add nsw i64 %t64, %t63
  store i64 %t65, ptr %t18, align 8
  %t66 = load i32, ptr %t44, align 4
  %t67 = sext i32 %t66 to i64
  %t68 = load i64, ptr %t20, align 8
  %t69 = xor i64 %t68, %t67
  store i64 %t69, ptr %t20, align 8
  %t70 = load i32, ptr %t44, align 4
  %t71 = mul nsw i32 2, %t70
  %t72 = sext i32 %t71 to i64
  %t73 = load i64, ptr %t22, align 8
  %t74 = add nsw i64 %t73, %t72
  store i64 %t74, ptr %t22, align 8
  %t75 = load i32, ptr %t44, align 4
  %t76 = sext i32 %t75 to i64
  %t77 = load i64, ptr %t24, align 8
  %t78 = sub nsw i64 %t77, %t76
  store i64 %t78, ptr %t24, align 8
  %t79 = load i64, ptr %t18, align 8
  %t80 = load i64, ptr %t26, align 8
  %t81 = add nsw i64 %t80, %t79
  store i64 %t81, ptr %t26, align 8
  %t82 = load i64, ptr %t20, align 8
  %t83 = load i64, ptr %t28, align 8
  %t84 = add nsw i64 %t83, %t82
  store i64 %t84, ptr %t28, align 8
  %t85 = load i64, ptr %t22, align 8
  %t86 = load i64, ptr %t30, align 8
  %t87 = add nsw i64 %t86, %t85
  store i64 %t87, ptr %t30, align 8
  %t88 = load i64, ptr %t24, align 8
  %t89 = load i64, ptr %t32, align 8
  %t90 = add nsw i64 %t89, %t88
  store i64 %t90, ptr %t32, align 8
  %t91 = load i64, ptr %t26, align 8
  %t92 = load i64, ptr %t34, align 8
  %t93 = add nsw i64 %t92, %t91
  store i64 %t93, ptr %t34, align 8
  %t94 = load i32, ptr %t44, align 4
  %t95 = sitofp i32 %t94 to double
  %t96 = load double, ptr %t36, align 8
  %t97 = fadd double %t96, %t95
  store double %t97, ptr %t36, align 8
  %t98 = load double, ptr %t37, align 8
  %t99 = fmul double %t98, 0x3FF8000000000000
  store double %t99, ptr %t37, align 8
  %t100 = load double, ptr %t38, align 8
  %t101 = fsub double %t100, 0x3FD0000000000000
  store double %t101, ptr %t38, align 8
  %t102 = load double, ptr %t36, align 8
  %t103 = load double, ptr %t39, align 8
  %t104 = fadd double %t103, %t102
  store double %t104, ptr %t39, align 8
  %t105 = load double, ptr %t37, align 8
  %t106 = load double, ptr %t40, align 8
  %t107 = fadd double %t106, %t105
  store double %t107, ptr %t40, align 8
  %t108 = load double, ptr %t38, align 8
  %t109 = load double, ptr %t41, align 8
  %t110 = fadd double %t109, %t108
  store double %t110, ptr %t41, align 8
  %t111 = load double, ptr %t42, align 8
  %t112 = fmul double %t111, 0x3FE0000000000000
  store double %t112, ptr %t42, align 8
  %t113 = load double, ptr %t42, align 8
  %t114 = load double, ptr %t43, align 8
  %t115 = fadd double %t114, %t113
  store double %t115, ptr %t43, align 8
  %t119 = load i32, ptr %t44, align 4
  %t135 = invoke i64 @_Z4midfi(i32 %t119)
          to label %invoke.cont134 unwind label %lpad120

invoke.cont134:
  store i64 %t135, ptr %t118, align 8
  %t136 = load i64, ptr %t118, align 8
  %t137 = load i64, ptr %t14, align 8
  %t138 = add nsw i64 %t137, %t136
  store i64 %t138, ptr %t14, align 8
  %t139 = load i32, ptr %t44, align 4
  %t140 = load i64, ptr %t118, align 8
  %t141 = load i64, ptr %t14, align 8
  %t142 = load double, ptr %t16, align 8
  %t144 = invoke i32 (ptr, ...) @printf(ptr @.str.1, i32 %t139, i64 %t140, i64 %t141, double %t142)
          to label %invoke.cont143 unwind label %lpad120

invoke.cont143:
  br label %try.cont116

catch117:
  %t145 = load ptr, ptr %t121, align 8
  %t146 = call ptr @__cxa_begin_catch(ptr %t145) nounwind
  store ptr %t146, ptr %t147, align 8
  %t148 = load ptr, ptr %t147, align 8
  %t149 = load i32, ptr %t148, align 4
  %t150 = load ptr, ptr %t147, align 8
  %t151 = getelementptr inbounds i8, ptr %t150, i64 8
  %t152 = load i64, ptr %t151, align 8
  %t153 = load ptr, ptr %t147, align 8
  %t154 = getelementptr inbounds i8, ptr %t153, i64 16
  %t155 = load double, ptr %t154, align 8
  %t156 = load i64, ptr %t14, align 8
  %t157 = load double, ptr %t16, align 8
  %t158 = load ptr, ptr %t6, align 8
  %t159 = sext i32 0 to i64
  %t160 = getelementptr inbounds i64, ptr %t158, i64 %t159
  %t161 = load i64, ptr %t160, align 8
  %t162 = sext i32 35999 to i64
  %t163 = getelementptr inbounds i8, ptr %t2, i64 %t162
  %t164 = load i8, ptr %t163, align 1
  %t165 = sext i8 %t164 to i32
  %t179 = invoke i32 (ptr, ...) @printf(ptr @.str.2, i32 %t149, i64 %t152, double %t155, i64 %t156, double %t157, i64 %t161, i32 %t165)
          to label %invoke.cont178 unwind label %lpad166

invoke.cont178:
  call void @__cxa_end_catch()
  br label %try.cont116

try.cont116:
  %t180 = load i64, ptr %t18, align 8
  %t181 = load i64, ptr %t20, align 8
  %t182 = load i64, ptr %t22, align 8
  %t183 = load i64, ptr %t24, align 8
  %t184 = load i64, ptr %t26, align 8
  %t185 = load i64, ptr %t28, align 8
  %t186 = load i64, ptr %t30, align 8
  %t187 = load i64, ptr %t32, align 8
  %t188 = load i64, ptr %t34, align 8
  %t189 = call i32 (ptr, ...) @printf(ptr @.str.3, i64 %t180, i64 %t181, i64 %t182, i64 %t183, i64 %t184, i64 %t185, i64 %t186, i64 %t187, i64 %t188)
  %t190 = load double, ptr %t36, align 8
  %t191 = load double, ptr %t37, align 8
  %t192 = load double, ptr %t38, align 8
  %t193 = load double, ptr %t39, align 8
  %t194 = load double, ptr %t40, align 8
  %t195 = load double, ptr %t41, align 8
  %t196 = load double, ptr %t42, align 8
  %t197 = load double, ptr %t43, align 8
  %t198 = call i32 (ptr, ...) @printf(ptr @.str.4, double %t190, double %t191, double %t192, double %t193, double %t194, double %t195, double %t196, double %t197)
  br label %for.inc47

for.inc47:
  %t199 = load i32, ptr %t44, align 4
  %t200 = add nsw i32 %t199, 1
  store i32 %t200, ptr %t44, align 4
  br label %for.cond45

for.end48:
  %t201 = load i64, ptr %t14, align 8
  %t202 = load double, ptr %t16, align 8
  %t203 = load i64, ptr @_ZL4seen, align 8
  %t204 = call i32 (ptr, ...) @printf(ptr @.str.5, i64 %t201, double %t202, i64 %t203)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t205 = load i32, ptr %t1, align 4
  ret i32 %t205

lpad120:
  %t123 = landingpad { ptr, i32 }
          catch ptr @_ZTI1E
  %t124 = extractvalue { ptr, i32 } %t123, 0
  store ptr %t124, ptr %t121, align 8
  %t125 = extractvalue { ptr, i32 } %t123, 1
  store i32 %t125, ptr %t122, align 4
  %t126 = load i32, ptr %t122, align 4
  %t127 = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTI1E) nounwind
  %t128 = icmp eq i32 %t126, %t127
  br i1 %t128, label %catch117, label %catch.next129

catch.next129:
  %t130 = load ptr, ptr %t121, align 8
  %t131 = load i32, ptr %t122, align 4
  %t132 = insertvalue { ptr, i32 } poison, ptr %t130, 0
  %t133 = insertvalue { ptr, i32 } %t132, i32 %t131, 1
  resume { ptr, i32 } %t133

lpad166:
  %t167 = landingpad { ptr, i32 }
          cleanup
  %t168 = extractvalue { ptr, i32 } %t167, 0
  store ptr %t168, ptr %t121, align 8
  %t169 = extractvalue { ptr, i32 } %t167, 1
  store i32 %t169, ptr %t122, align 4
  invoke void @__cxa_end_catch()
          to label %invoke.cont171 unwind label %terminate.lpad170

terminate.lpad170:
  %t172 = landingpad { ptr, i32 }
          catch ptr null
  %t173 = extractvalue { ptr, i32 } %t172, 0
  call void @__clang_call_terminate(ptr %t173) noreturn nounwind
  unreachable

invoke.cont171:
  %t174 = load ptr, ptr %t121, align 8
  %t175 = load i32, ptr %t122, align 4
  %t176 = insertvalue { ptr, i32 } poison, ptr %t174, 0
  %t177 = insertvalue { ptr, i32 } %t176, i32 %t175, 1
  resume { ptr, i32 } %t177
}

declare i32 @llvm.eh.typeid.for.p0(ptr) nounwind
@.str.1 = private unnamed_addr constant [35 x i8] c"normal %d r %ld acc %ld dacc %.2f\0A\00", align 1
declare ptr @__cxa_begin_catch(ptr) nounwind
@.str.2 = private unnamed_addr constant [57 x i8] c"caught %d w %ld d %.2f acc %ld dacc %.2f buf %ld big %d\0A\00", align 1
declare void @__cxa_end_catch()
define linkonce_odr hidden void @__clang_call_terminate(ptr %a0) noinline noreturn nounwind {
  %t1 = call ptr @__cxa_begin_catch(ptr %a0) nounwind
  call void @_ZSt9terminatev() noreturn nounwind
  unreachable
}

declare void @_ZSt9terminatev() nounwind
@.str.3 = private unnamed_addr constant [42 x i8] c"ints %ld %ld %ld %ld %ld %ld %ld %ld %ld\0A\00", align 1
@.str.4 = private unnamed_addr constant [46 x i8] c"dbls %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\0A\00", align 1
@.str.5 = private unnamed_addr constant [32 x i8] c"end acc %ld dacc %.2f seen %ld\0A\00", align 1
@.str.6 = private unnamed_addr constant [10 x i8] c"guard %d\0A\00", align 1
