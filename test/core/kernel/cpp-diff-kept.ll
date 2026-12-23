; test/cpp/codegen/core-kept.cpp, forms bc16495a833ebdf0751d314c080e3a27f8d92a2437207501113277f1d8fc37be
source_filename = "core-kept.cpp"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"
%struct.__va_list_tag = type { i32, i32, ptr, ptr }
define i32 @_ZN3bf13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i8, align 1
  %t5 = alloca i8, align 1
  %t9 = alloca i32, align 4
  %t10 = alloca i8, align 1
  %t19 = alloca i8, align 1
  %t38 = alloca i32, align 4
  %t44 = alloca [4 x i8], align 4
  %t57 = alloca i8, align 1
  %t80 = alloca i8, align 1
  %t89 = alloca i8, align 1
  %t95 = alloca i8, align 1
  %t3 = icmp ne i32 1, 0
  %t4 = zext i1 %t3 to i8
  store i8 %t4, ptr %t2, align 1
  %t6 = load i8, ptr %t2, align 1
  %t7 = trunc i8 %t6 to i1
  %t8 = zext i1 %t7 to i8
  store i8 %t8, ptr %t5, align 1
  store i32 7, ptr %t9, align 4
  %t11 = icmp ne i32 0, 0
  %t12 = zext i1 %t11 to i8
  store i8 %t12, ptr %t10, align 1
  %t13 = load i8, ptr %t5, align 1
  %t14 = trunc i8 %t13 to i1
  %t15 = zext i1 %t14 to i8
  store i8 %t15, ptr %t10, align 1
  %t16 = load i8, ptr %t10, align 1
  %t17 = trunc i8 %t16 to i1
  %t18 = zext i1 %t17 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t18)
  store i8 0, ptr %t19, align 1
  %t20 = load i8, ptr %t5, align 1
  %t21 = trunc i8 %t20 to i1
  %t22 = zext i1 %t21 to i32
  %t23 = load i8, ptr %t19, align 1
  %t24 = trunc i8 %t23 to i1
  %t25 = zext i1 %t24 to i32
  %t26 = or i32 %t25, %t22
  %t27 = icmp ne i32 %t26, 0
  %t28 = zext i1 %t27 to i8
  store i8 %t28, ptr %t19, align 1
  %t29 = load i8, ptr %t19, align 1
  %t30 = trunc i8 %t29 to i1
  %t31 = zext i1 %t30 to i32
  %t32 = xor i32 %t31, 1
  %t33 = icmp ne i32 %t32, 0
  %t34 = zext i1 %t33 to i8
  store i8 %t34, ptr %t19, align 1
  %t35 = load i8, ptr %t19, align 1
  %t36 = trunc i8 %t35 to i1
  %t37 = zext i1 %t36 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t37)
  %t39 = load i32, ptr %t9, align 4
  store i32 %t39, ptr %t38, align 4
  %t40 = load i8, ptr %t5, align 1
  %t41 = trunc i8 %t40 to i1
  %t42 = zext i1 %t41 to i32
  store i32 %t42, ptr %t38, align 4
  %t43 = load i32, ptr %t38, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t43)
  %t45 = load i8, ptr %t5, align 1
  %t46 = trunc i8 %t45 to i1
  %t47 = zext i1 %t46 to i8
  %t48 = load i8, ptr %t44, align 1
  %t49 = and i8 %t47, 1
  %t50 = and i8 %t48, -2
  %t51 = or i8 %t50, %t49
  store i8 %t51, ptr %t44, align 1
  %t52 = load i32, ptr %t44, align 4
  %t53 = and i32 5, 7
  %t54 = shl i32 %t53, 1
  %t55 = and i32 %t52, -15
  %t56 = or i32 %t55, %t54
  store i32 %t56, ptr %t44, align 4
  %t58 = load i8, ptr %t44, align 1
  %t59 = and i8 %t58, 1
  %t60 = trunc i8 %t59 to i1
  %t61 = zext i1 %t60 to i8
  store i8 %t61, ptr %t57, align 1
  %t62 = load i8, ptr %t5, align 1
  %t63 = trunc i8 %t62 to i1
  %t64 = xor i1 %t63, true
  %t65 = zext i1 %t64 to i8
  %t66 = load i8, ptr %t44, align 1
  %t67 = and i8 %t65, 1
  %t68 = and i8 %t66, -2
  %t69 = or i8 %t68, %t67
  store i8 %t69, ptr %t44, align 1
  %t70 = load i8, ptr %t57, align 1
  %t71 = trunc i8 %t70 to i1
  %t72 = zext i1 %t71 to i32
  %t73 = load i8, ptr %t44, align 1
  %t74 = and i8 %t73, 1
  %t75 = trunc i8 %t74 to i1
  %t76 = zext i1 %t75 to i32
  %t77 = load i32, ptr %t44, align 4
  %t78 = lshr i32 %t77, 1
  %t79 = and i32 %t78, 7
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.1, i32 %t72, i32 %t76, i32 %t79)
  %t81 = icmp ne i32 0, 0
  %t82 = zext i1 %t81 to i8
  store i8 %t82, ptr %t80, align 1
  %t83 = load i32, ptr %t9, align 4
  %t84 = icmp ne i32 %t83, 0
  %t85 = zext i1 %t84 to i8
  store i8 %t85, ptr %t80, align 1
  %t86 = load i8, ptr %t80, align 1
  %t87 = trunc i8 %t86 to i1
  %t88 = zext i1 %t87 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t88)
  %t90 = load i8, ptr %t5, align 1
  %t91 = trunc i8 %t90 to i1
  %t92 = load i8, ptr %t5, align 1
  %t93 = trunc i8 %t92 to i1
  %t94 = zext i1 %t93 to i8
  store i8 %t94, ptr %t89, align 1
  %t99 = load i8, ptr %t5, align 1
  %t100 = trunc i8 %t99 to i1
  br i1 %t100, label %cond.true96, label %cond.false97

cond.true96:
  %t101 = load i8, ptr %t5, align 1
  %t102 = trunc i8 %t101 to i1
  br label %cond.end98

cond.false97:
  %t103 = load i8, ptr %t2, align 1
  %t104 = trunc i8 %t103 to i1
  br label %cond.end98

cond.end98:
  %t105 = phi i1 [ %t102, %cond.true96 ], [ %t104, %cond.false97 ]
  %t106 = zext i1 %t105 to i8
  store i8 %t106, ptr %t95, align 1
  %t107 = load i8, ptr %t5, align 1
  %t108 = trunc i8 %t107 to i1
  %t109 = zext i1 %t108 to i8
  store i8 %t109, ptr %t95, align 1
  %t110 = load i8, ptr %t95, align 1
  %t111 = trunc i8 %t110 to i1
  %t112 = zext i1 %t111 to i8
  store i8 %t112, ptr %t89, align 1
  %t113 = load i8, ptr %t89, align 1
  %t114 = trunc i8 %t113 to i1
  %t115 = zext i1 %t114 to i32
  %t116 = load i8, ptr %t95, align 1
  %t117 = trunc i8 %t116 to i1
  %t118 = zext i1 %t117 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.2, i32 %t115, i32 %t118)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t119 = load i32, ptr %t1, align 4
  ret i32 %t119
}

define internal void @_ZL3outPKcz(ptr %a0, ...) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca [256 x i8], align 1
  %t3 = alloca i32, align 4
  %t4 = alloca [1 x %struct.__va_list_tag], align 16
  %t5 = alloca [16 x i8], align 8
  %t37 = alloca i64, align 8
  %t82 = alloca i64, align 8
  store ptr %a0, ptr %t1, align 8
  store i32 0, ptr %t3, align 4
  call void @llvm.va_start.p0(ptr %t4) nounwind
  store ptr %t2, ptr %t5, align 8
  %t6 = getelementptr inbounds i8, ptr %t5, i64 8
  store ptr %t3, ptr %t6, align 8
  br label %for.cond7

for.cond7:
  %t11 = load ptr, ptr %t1, align 8
  %t12 = load i8, ptr %t11, align 1
  %t13 = icmp ne i8 %t12, 0
  br i1 %t13, label %for.body8, label %for.end10

for.body8:
  %t17 = load ptr, ptr %t1, align 8
  %t18 = load i8, ptr %t17, align 1
  %t19 = sext i8 %t18 to i32
  %t20 = sext i8 37 to i32
  %t21 = icmp ne i32 %t19, %t20
  br i1 %t21, label %if.then14, label %if.end16

if.then14:
  %t22 = load ptr, ptr %t1, align 8
  %t23 = load i8, ptr %t22, align 1
  %t24 = load i32, ptr %t3, align 4
  %t25 = add nsw i32 %t24, 1
  store i32 %t25, ptr %t3, align 4
  %t26 = sext i32 %t24 to i64
  %t27 = getelementptr inbounds i8, ptr %t2, i64 %t26
  store i8 %t23, ptr %t27, align 1
  br label %for.inc9

if.end16:
  %t28 = load ptr, ptr %t1, align 8
  %t29 = getelementptr inbounds i8, ptr %t28, i64 1
  store ptr %t29, ptr %t1, align 8
  %t30 = load ptr, ptr %t1, align 8
  %t31 = load i8, ptr %t30, align 1
  %t32 = sext i8 %t31 to i32
  switch i32 %t32, label %sw.end33 [
    i32 100, label %sw.bb34
    i32 120, label %sw.bb35
    i32 102, label %sw.bb36
  ]

sw.bb34:
  %t38 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 0
  %t39 = load i32, ptr %t38, align 4
  %t40 = icmp ule i32 %t39, 40
  br i1 %t40, label %vaarg.in_reg41, label %vaarg.in_mem42

vaarg.in_reg41:
  %t44 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 3
  %t45 = load ptr, ptr %t44, align 8
  %t46 = getelementptr i8, ptr %t45, i32 %t39
  %t47 = add i32 %t39, 8
  store i32 %t47, ptr %t38, align 4
  br label %vaarg.end43

vaarg.in_mem42:
  %t48 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 2
  %t49 = load ptr, ptr %t48, align 8
  %t50 = getelementptr i8, ptr %t49, i32 8
  store ptr %t50, ptr %t48, align 8
  br label %vaarg.end43

vaarg.end43:
  %t51 = phi ptr [ %t46, %vaarg.in_reg41 ], [ %t49, %vaarg.in_mem42 ]
  %t52 = load i32, ptr %t51, align 4
  %t53 = sext i32 %t52 to i64
  store i64 %t53, ptr %t37, align 8
  %t57 = load i64, ptr %t37, align 8
  %t58 = sext i32 0 to i64
  %t59 = icmp slt i64 %t57, %t58
  br i1 %t59, label %if.then54, label %if.end56

if.then54:
  %t60 = load i32, ptr %t3, align 4
  %t61 = add nsw i32 %t60, 1
  store i32 %t61, ptr %t3, align 4
  %t62 = sext i32 %t60 to i64
  %t63 = getelementptr inbounds i8, ptr %t2, i64 %t62
  store i8 45, ptr %t63, align 1
  %t64 = load i64, ptr %t37, align 8
  %t65 = sub nsw i64 0, %t64
  store i64 %t65, ptr %t37, align 8
  br label %if.end56

if.end56:
  %t66 = load i64, ptr %t37, align 8
  call void @_ZZL3outPKczENK3$_0clEyji(ptr %t5, i64 %t66, i32 10, i32 1)
  br label %sw.end33

sw.bb35:
  %t67 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 0
  %t68 = load i32, ptr %t67, align 4
  %t69 = icmp ule i32 %t68, 40
  br i1 %t69, label %vaarg.in_reg70, label %vaarg.in_mem71

vaarg.in_reg70:
  %t73 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 3
  %t74 = load ptr, ptr %t73, align 8
  %t75 = getelementptr i8, ptr %t74, i32 %t68
  %t76 = add i32 %t68, 8
  store i32 %t76, ptr %t67, align 4
  br label %vaarg.end72

vaarg.in_mem71:
  %t77 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 2
  %t78 = load ptr, ptr %t77, align 8
  %t79 = getelementptr i8, ptr %t78, i32 8
  store ptr %t79, ptr %t77, align 8
  br label %vaarg.end72

vaarg.end72:
  %t80 = phi ptr [ %t75, %vaarg.in_reg70 ], [ %t78, %vaarg.in_mem71 ]
  %t81 = load i64, ptr %t80, align 8
  call void @_ZZL3outPKczENK3$_0clEyji(ptr %t5, i64 %t81, i32 16, i32 1)
  br label %sw.end33

sw.bb36:
  %t83 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 1
  %t84 = load i32, ptr %t83, align 4
  %t85 = icmp ule i32 %t84, 160
  br i1 %t85, label %vaarg.in_reg86, label %vaarg.in_mem87

vaarg.in_reg86:
  %t89 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 3
  %t90 = load ptr, ptr %t89, align 8
  %t91 = getelementptr i8, ptr %t90, i32 %t84
  %t92 = add i32 %t84, 16
  store i32 %t92, ptr %t83, align 4
  br label %vaarg.end88

vaarg.in_mem87:
  %t93 = getelementptr inbounds nuw %struct.__va_list_tag, ptr %t4, i32 0, i32 2
  %t94 = load ptr, ptr %t93, align 8
  %t95 = getelementptr i8, ptr %t94, i32 8
  store ptr %t95, ptr %t93, align 8
  br label %vaarg.end88

vaarg.end88:
  %t96 = phi ptr [ %t91, %vaarg.in_reg86 ], [ %t94, %vaarg.in_mem87 ]
  %t97 = load double, ptr %t96, align 8
  %t98 = sitofp i32 100 to double
  %t99 = fmul double %t97, %t98
  %t100 = fadd double %t99, 0x3FE0000000000000
  %t101 = fptoui double %t100 to i64
  store i64 %t101, ptr %t82, align 8
  %t102 = load i64, ptr %t82, align 8
  %t103 = sext i32 100 to i64
  %t104 = udiv i64 %t102, %t103
  call void @_ZZL3outPKczENK3$_0clEyji(ptr %t5, i64 %t104, i32 10, i32 1)
  %t105 = load i32, ptr %t3, align 4
  %t106 = add nsw i32 %t105, 1
  store i32 %t106, ptr %t3, align 4
  %t107 = sext i32 %t105 to i64
  %t108 = getelementptr inbounds i8, ptr %t2, i64 %t107
  store i8 46, ptr %t108, align 1
  %t109 = load i64, ptr %t82, align 8
  %t110 = sext i32 100 to i64
  %t111 = urem i64 %t109, %t110
  call void @_ZZL3outPKczENK3$_0clEyji(ptr %t5, i64 %t111, i32 10, i32 2)
  br label %sw.end33

sw.end33:
  br label %for.inc9

for.inc9:
  %t112 = load ptr, ptr %t1, align 8
  %t113 = getelementptr inbounds i8, ptr %t112, i64 1
  store ptr %t113, ptr %t1, align 8
  br label %for.cond7

for.end10:
  call void @llvm.va_end.p0(ptr %t4) nounwind
  %t114 = load i32, ptr %t3, align 4
  %t115 = sext i32 %t114 to i64
  %t116 = call i64 @write(i32 1, ptr %t2, i64 %t115)
  br label %return

return:
  ret void
}

@.str = private unnamed_addr constant [4 x i8] c"%d\0A\00", align 1
@.str.1 = private unnamed_addr constant [10 x i8] c"%d %d %d\0A\00", align 1
@.str.2 = private unnamed_addr constant [7 x i8] c"%d %d\0A\00", align 1
define i32 @_ZN3dg13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [16 x i8], align 4
  %t6 = alloca [16 x i8], align 4
  %t15 = alloca [16 x i8], align 4
  %t24 = alloca [24 x i8], align 4
  store i32 2, ptr %t2, align 4
  %t3 = getelementptr inbounds i8, ptr %t2, i64 4
  store i32 5, ptr %t3, align 4
  %t4 = getelementptr inbounds i8, ptr %t2, i64 8
  call void @_ZN3dg11KC2Ei(ptr %t4, i32 1)
  %t5 = getelementptr inbounds i8, ptr %t2, i64 12
  store i32 1, ptr %t5, align 4
  store i32 1, ptr %t6, align 4
  %t7 = getelementptr inbounds i8, ptr %t6, i64 4
  store i32 5, ptr %t7, align 4
  %t8 = getelementptr inbounds i8, ptr %t6, i64 8
  call void @_ZN3dg11KC2Ei(ptr %t8, i32 1)
  %t9 = getelementptr inbounds i8, ptr %t6, i64 12
  %t10 = load i32, ptr %t6, align 4
  %t11 = mul nsw i32 %t10, 2
  %t12 = getelementptr inbounds i8, ptr %t6, i64 4
  %t13 = load i32, ptr %t12, align 4
  %t14 = add nsw i32 %t11, %t13
  store i32 %t14, ptr %t9, align 4
  store i32 0, ptr %t15, align 4
  %t16 = getelementptr inbounds i8, ptr %t15, i64 4
  store i32 7, ptr %t16, align 4
  %t17 = getelementptr inbounds i8, ptr %t15, i64 8
  call void @_ZN3dg11KC2Ei(ptr %t17, i32 1)
  %t18 = getelementptr inbounds i8, ptr %t15, i64 12
  %t19 = load i32, ptr %t15, align 4
  %t20 = mul nsw i32 %t19, 2
  %t21 = getelementptr inbounds i8, ptr %t15, i64 4
  %t22 = load i32, ptr %t21, align 4
  %t23 = add nsw i32 %t20, %t22
  store i32 %t23, ptr %t18, align 4
  store i32 3, ptr %t24, align 4
  %t25 = getelementptr inbounds i8, ptr %t24, i64 4
  store i32 2, ptr %t25, align 4
  %t26 = getelementptr inbounds i8, ptr %t24, i64 8
  store i32 4, ptr %t26, align 4
  %t27 = getelementptr inbounds i8, ptr %t26, i64 4
  store i32 5, ptr %t27, align 4
  %t28 = getelementptr inbounds i8, ptr %t26, i64 8
  call void @_ZN3dg11KC2Ei(ptr %t28, i32 1)
  %t29 = getelementptr inbounds i8, ptr %t26, i64 12
  store i32 1, ptr %t29, align 4
  %t30 = load i32, ptr %t2, align 4
  %t31 = getelementptr inbounds i8, ptr %t2, i64 4
  %t32 = load i32, ptr %t31, align 4
  %t33 = getelementptr inbounds i8, ptr %t2, i64 8
  %t34 = load i32, ptr %t33, align 4
  %t35 = getelementptr inbounds i8, ptr %t2, i64 12
  %t36 = load i32, ptr %t35, align 4
  %t37 = load i32, ptr %t6, align 4
  %t38 = getelementptr inbounds i8, ptr %t6, i64 4
  %t39 = load i32, ptr %t38, align 4
  %t40 = getelementptr inbounds i8, ptr %t6, i64 8
  %t41 = load i32, ptr %t40, align 4
  %t42 = getelementptr inbounds i8, ptr %t6, i64 12
  %t43 = load i32, ptr %t42, align 4
  %t44 = load i32, ptr %t15, align 4
  %t45 = getelementptr inbounds i8, ptr %t15, i64 4
  %t46 = load i32, ptr %t45, align 4
  %t47 = getelementptr inbounds i8, ptr %t15, i64 8
  %t48 = load i32, ptr %t47, align 4
  %t49 = getelementptr inbounds i8, ptr %t15, i64 12
  %t50 = load i32, ptr %t49, align 4
  %t51 = load i32, ptr %t24, align 4
  %t52 = getelementptr inbounds i8, ptr %t24, i64 4
  %t53 = load i32, ptr %t52, align 4
  %t54 = getelementptr inbounds i8, ptr %t24, i64 8
  %t55 = getelementptr inbounds i8, ptr %t54, i64 4
  %t56 = load i32, ptr %t55, align 4
  %t57 = getelementptr inbounds i8, ptr %t24, i64 8
  %t58 = getelementptr inbounds i8, ptr %t57, i64 8
  %t59 = load i32, ptr %t58, align 4
  %t60 = getelementptr inbounds i8, ptr %t24, i64 8
  %t61 = getelementptr inbounds i8, ptr %t60, i64 12
  %t62 = load i32, ptr %t61, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.3, i32 %t30, i32 %t32, i32 %t34, i32 %t36, i32 %t37, i32 %t39, i32 %t41, i32 %t43, i32 %t44, i32 %t46, i32 %t48, i32 %t50, i32 %t51, i32 %t53, i32 %t56, i32 %t59, i32 %t62)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t63 = load i32, ptr %t1, align 4
  ret i32 %t63
}

define linkonce_odr void @_ZN3dg11KC2Ei(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load i32, ptr %t2, align 4
  store i32 %t4, ptr %t3, align 4
  br label %return

return:
  ret void
}

@.str.3 = private unnamed_addr constant [58 x i8] c"%d %d %d %d | %d %d %d %d | %d %d %d %d | %d %d %d %d %d\0A\00", align 1
define i32 @_ZN3bi23runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [8 x i8], align 4
  %t3 = alloca [8 x i8], align 4
  %t12 = alloca [12 x i8], align 4
  %t15 = alloca [12 x i8], align 4
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr @__const._ZN3bi23runEv.p, i64 8, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t3, ptr %t2, i64 8, i1 false)
  store i32 4, ptr %t3, align 4
  %t4 = load i32, ptr %t3, align 4
  %t5 = getelementptr inbounds i8, ptr %t3, i64 4
  %t6 = sext i32 1 to i64
  %t7 = getelementptr inbounds i16, ptr %t5, i64 %t6
  %t8 = load i16, ptr %t7, align 2
  %t9 = sext i16 %t8 to i32
  %t10 = load i32, ptr %t2, align 4
  %t11 = trunc i64 4 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.4, i32 %t4, i32 %t9, i32 %t10, i32 %t11)
  call void @_ZN3bi21CC2Ei(ptr %t12, i32 1)
  %t13 = getelementptr inbounds i8, ptr %t12, i64 4
  call void @_ZN3bi21CC2Ei(ptr %t13, i32 2)
  %t14 = getelementptr inbounds i8, ptr %t13, i64 4
  call void @_ZN3bi21CC2Ei(ptr %t14, i32 3)
  call void @_ZN3bi21QC2ERKS0_(ptr %t15, ptr %t12)
  %t16 = load i32, ptr %t15, align 4
  %t17 = getelementptr inbounds i8, ptr %t15, i64 4
  %t18 = sext i32 1 to i64
  %t19 = getelementptr inbounds [4 x i8], ptr %t17, i64 %t18
  %t20 = load i32, ptr %t19, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.2, i32 %t16, i32 %t20)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t21 = load i32, ptr %t1, align 4
  ret i32 %t21
}

@__const._ZN3bi23runEv.p = private unnamed_addr constant <{ i32, i16, i16 }> <{ i32 1, i16 2, i16 3 }>, align 4
declare void @llvm.memcpy.p0.p0.i64(ptr, ptr, i64, i1)
@.str.4 = private unnamed_addr constant [13 x i8] c"%d %d %d %d\0A\00", align 1
define linkonce_odr void @_ZN3bi21CC2Ei(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load i32, ptr %t2, align 4
  store i32 %t4, ptr %t3, align 4
  br label %return

return:
  ret void
}

define linkonce_odr void @_ZN3bi21QC2ERKS0_(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t2, align 8
  call void @_ZN3bi21CC2ERKS0_(ptr %t3, ptr %t4)
  %t5 = getelementptr inbounds i8, ptr %t3, i64 4
  %t6 = load ptr, ptr %t2, align 8
  %t7 = getelementptr inbounds i8, ptr %t6, i64 4
  %t8 = getelementptr inbounds [4 x i8], ptr %t7, i64 0
  call void @_ZN3bi21CC2ERKS0_(ptr %t5, ptr %t8)
  %t9 = getelementptr inbounds i8, ptr %t5, i64 4
  %t10 = load ptr, ptr %t2, align 8
  %t11 = getelementptr inbounds i8, ptr %t10, i64 4
  %t12 = getelementptr inbounds [4 x i8], ptr %t11, i64 1
  call void @_ZN3bi21CC2ERKS0_(ptr %t9, ptr %t12)
  br label %return

return:
  ret void
}

define i32 @_ZN3op53runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [4 x i8], align 4
  %t4 = alloca [16 x i8], align 8
  %t3 = call i32 @_ZN3op5li2_nEy(i64 5)
  store i32 %t3, ptr %t4, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr %t4, i64 4, i1 false)
  %t5 = load i32, ptr %t2, align 4
  %t6 = call i32 @_ZN3op5li2_sEPKcm(ptr @.str.5, i64 2)
  %t7 = call i32 @_ZN3op5li2_sEPKcm(ptr @.str.6, i64 0)
  %t8 = call i32 @_ZN3op5li2_cIJLc52ELc51ELc50ELc49EEEEiv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.4, i32 %t5, i32 %t6, i32 %t7, i32 %t8)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t9 = load i32, ptr %t1, align 4
  ret i32 %t9
}

define linkonce_odr i32 @_ZN3op5li2_nEy(i64 %a0) {
entry:
  %t1 = alloca [4 x i8], align 4
  %t2 = alloca i64, align 8
  %t5 = alloca [16 x i8], align 8
  store i64 %a0, ptr %t2, align 8
  %t3 = load i64, ptr %t2, align 8
  %t4 = trunc i64 %t3 to i32
  store i32 %t4, ptr %t1, align 4
  br label %return

return:
  call void @llvm.memcpy.p0.p0.i64(ptr %t5, ptr %t1, i64 4, i1 false)
  %t6 = load i32, ptr %t5, align 8
  ret i32 %t6
}

define linkonce_odr i32 @_ZN3op5li2_sEPKcm(ptr %a0, i64 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i64, align 8
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i64 %a1, ptr %t2, align 8
  %t7 = load i64, ptr %t2, align 8
  %t8 = icmp ne i64 %t7, 0
  br i1 %t8, label %cond.true4, label %cond.false5

cond.true4:
  %t9 = load ptr, ptr %t1, align 8
  %t10 = sext i32 0 to i64
  %t11 = getelementptr inbounds i8, ptr %t9, i64 %t10
  %t12 = load i8, ptr %t11, align 1
  %t13 = sext i8 %t12 to i32
  %t14 = mul nsw i32 %t13, 4
  %t15 = load i64, ptr %t2, align 8
  %t16 = trunc i64 %t15 to i32
  %t17 = add nsw i32 %t14, %t16
  br label %cond.end6

cond.false5:
  %t18 = sub nsw i32 0, 1
  br label %cond.end6

cond.end6:
  %t19 = phi i32 [ %t17, %cond.true4 ], [ %t18, %cond.false5 ]
  store i32 %t19, ptr %t3, align 4
  br label %return

return:
  %t20 = load i32, ptr %t3, align 4
  ret i32 %t20
}

@.str.5 = private unnamed_addr constant [3 x i8] c"ab\00", align 1
@.str.6 = private unnamed_addr constant [1 x i8] c"\00", align 1
define linkonce_odr i32 @_ZN3op5li2_cIJLc52ELc51ELc50ELc49EEEEiv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = sext i8 52 to i32
  %t3 = sext i8 48 to i32
  %t4 = sub nsw i32 %t2, %t3
  %t5 = add nsw i32 0, %t4
  %t6 = sext i8 51 to i32
  %t7 = sext i8 48 to i32
  %t8 = sub nsw i32 %t6, %t7
  %t9 = add nsw i32 %t5, %t8
  %t10 = sext i8 50 to i32
  %t11 = sext i8 48 to i32
  %t12 = sub nsw i32 %t10, %t11
  %t13 = add nsw i32 %t9, %t12
  %t14 = sext i8 49 to i32
  %t15 = sext i8 48 to i32
  %t16 = sub nsw i32 %t14, %t15
  %t17 = add nsw i32 %t13, %t16
  store i32 %t17, ptr %t1, align 4
  br label %return

return:
  %t18 = load i32, ptr %t1, align 4
  ret i32 %t18
}

define i32 @_ZN3op63runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [4 x i8], align 4
  %t3 = alloca [4 x i8], align 4
  %t4 = alloca [4 x i8], align 4
  %t6 = alloca [16 x i8], align 8
  %t7 = alloca [4 x i8], align 4
  %t8 = alloca [4 x i8], align 4
  %t9 = alloca [4 x i8], align 4
  %t11 = alloca [16 x i8], align 8
  %t12 = alloca [16 x i8], align 8
  %t15 = alloca [16 x i8], align 8
  %t18 = alloca [4 x i8], align 4
  %t19 = alloca [4 x i8], align 4
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr @__const._ZN3op63runEv.a, i64 4, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t3, ptr @__const._ZN3op63runEv.b, i64 4, i1 false)
  %t5 = call i32 @_ZN3op61NppEi(ptr %t3, i32 0)
  store i32 %t5, ptr %t6, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t4, ptr %t6, i64 4, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr %t4, i64 4, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t8, ptr %t3, i64 4, i1 false)
  %t10 = call i32 @_ZNK3op61NngEv(ptr %t2)
  store i32 %t10, ptr %t11, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t9, ptr %t11, i64 4, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t12, ptr %t8, i64 4, i1 false)
  %t13 = load i32, ptr %t12, align 8
  %t14 = call i32 @_ZN3op6plENS_1NERKS0_(i32 %t13, ptr %t9)
  store i32 %t14, ptr %t15, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t7, ptr %t15, i64 4, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr %t7, i64 4, i1 false)
  %t16 = load i32, ptr %t2, align 4
  %t17 = load i32, ptr %t3, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.2, i32 %t16, i32 %t17)
  call void @llvm.memcpy.p0.p0.i64(ptr %t18, ptr %t2, i64 4, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t19, ptr %t3, i64 4, i1 false)
  %t20 = call ptr @_ZN3op61PptEv(ptr %t18)
  store i32 3, ptr %t20, align 4
  %t21 = call ptr @_ZN3op61QptEv(ptr %t19)
  %t22 = call ptr @_ZN3op61PptEv(ptr %t21)
  %t23 = load i32, ptr %t22, align 4
  %t24 = call ptr @_ZN3op61PdeEv(ptr %t18)
  %t25 = load i32, ptr %t24, align 4
  %t26 = add nsw i32 %t23, %t25
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t26)
  %t27 = call ptr @_ZN3op61PadEv(ptr %t18)
  store i32 4, ptr %t27, align 4
  %t28 = load i32, ptr %t18, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t28)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t29 = load i32, ptr %t1, align 4
  ret i32 %t29
}

@__const._ZN3op63runEv.a = private unnamed_addr constant <{ i32 }> <{ i32 1 }>, align 4
@__const._ZN3op63runEv.b = private unnamed_addr constant <{ i32 }> <{ i32 2 }>, align 4
define linkonce_odr i32 @_ZN3op61NppEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca [4 x i8], align 4
  %t2 = alloca ptr, align 8
  %t3 = alloca i32, align 4
  %t9 = alloca [16 x i8], align 8
  store ptr %a0, ptr %t2, align 8
  store i32 %a1, ptr %t3, align 4
  %t4 = load ptr, ptr %t2, align 8
  %t5 = load ptr, ptr %t2, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t1, ptr %t5, i64 4, i1 false)
  %t6 = load ptr, ptr %t2, align 8
  %t7 = load i32, ptr %t6, align 4
  %t8 = add nsw i32 %t7, 2
  store i32 %t8, ptr %t6, align 4
  br label %return

return:
  call void @llvm.memcpy.p0.p0.i64(ptr %t9, ptr %t1, i64 4, i1 false)
  %t10 = load i32, ptr %t9, align 8
  ret i32 %t10
}

define linkonce_odr i32 @_ZN3op6plENS_1NERKS0_(i32 %a0, ptr %a1) {
entry:
  %t1 = alloca [4 x i8], align 4
  %t2 = alloca [4 x i8], align 4
  %t3 = alloca [16 x i8], align 8
  %t4 = alloca ptr, align 8
  %t9 = alloca [16 x i8], align 8
  store i32 %a0, ptr %t3, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr %t3, i64 4, i1 false)
  store ptr %a1, ptr %t4, align 8
  %t5 = load ptr, ptr %t4, align 8
  %t6 = load i32, ptr %t5, align 4
  %t7 = load i32, ptr %t2, align 4
  %t8 = add nsw i32 %t7, %t6
  store i32 %t8, ptr %t2, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr %t1, ptr %t2, i64 4, i1 false)
  br label %return

return:
  call void @llvm.memcpy.p0.p0.i64(ptr %t9, ptr %t1, i64 4, i1 false)
  %t10 = load i32, ptr %t9, align 8
  ret i32 %t10
}

define linkonce_odr i32 @_ZNK3op61NngEv(ptr %a0) {
entry:
  %t1 = alloca [4 x i8], align 4
  %t2 = alloca ptr, align 8
  %t7 = alloca [16 x i8], align 8
  store ptr %a0, ptr %t2, align 8
  %t3 = load ptr, ptr %t2, align 8
  %t4 = load ptr, ptr %t2, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = sub nsw i32 0, %t5
  store i32 %t6, ptr %t1, align 4
  br label %return

return:
  call void @llvm.memcpy.p0.p0.i64(ptr %t7, ptr %t1, i64 4, i1 false)
  %t8 = load i32, ptr %t7, align 8
  ret i32 %t8
}

define linkonce_odr ptr @_ZN3op61PptEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  store ptr %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load ptr, ptr %t2, align 8
  ret ptr %t5
}

define linkonce_odr ptr @_ZN3op61QptEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  store ptr %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load ptr, ptr %t2, align 8
  ret ptr %t5
}

define linkonce_odr ptr @_ZN3op61PdeEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  store ptr %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load ptr, ptr %t2, align 8
  ret ptr %t5
}

define linkonce_odr ptr @_ZN3op61PadEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  store ptr %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load ptr, ptr %t2, align 8
  ret ptr %t5
}

define i32 @_ZN3mp13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [12 x i8], align 4
  %t5 = alloca ptr, align 8
  %t7 = alloca { i64, i64 }, align 8
  %t11 = alloca { i64, i64 }, align 8
  %t52 = alloca i64, align 8
  %t53 = alloca i64, align 8
  %t3 = getelementptr inbounds i8, ptr %t2, i64 4
  store i32 1, ptr %t3, align 4
  %t4 = getelementptr inbounds i8, ptr %t2, i64 8
  store i32 2, ptr %t4, align 4
  store i32 9, ptr %t2, align 4
  %t6 = getelementptr inbounds i8, ptr %t2, i64 4
  store ptr %t6, ptr %t5, align 8
  %t8 = ptrtoint ptr @_ZNK3mp11A1gEi to i64
  %t9 = insertvalue { i64, i64 } poison, i64 %t8, 0
  %t10 = insertvalue { i64, i64 } %t9, i64 0, 1
  store { i64, i64 } %t10, ptr %t7, align 8
  %t12 = load { i64, i64 }, ptr %t7, align 8
  %t13 = extractvalue { i64, i64 } %t12, 1
  %t14 = add i64 %t13, 4
  %t15 = insertvalue { i64, i64 } %t12, i64 %t14, 1
  store { i64, i64 } %t15, ptr %t11, align 8
  %t16 = load { i64, i64 }, ptr %t11, align 8
  %t17 = extractvalue { i64, i64 } %t16, 0
  %t18 = extractvalue { i64, i64 } %t16, 1
  %t19 = getelementptr inbounds i8, ptr %t2, i64 %t18
  %t20 = and i64 %t17, 1
  %t21 = icmp ne i64 %t20, 0
  br i1 %t21, label %memptr.virtual22, label %memptr.nonvirtual23

memptr.virtual22:
  %t25 = load ptr, ptr %t19, align 8
  %t26 = sub i64 %t17, 1
  %t27 = getelementptr i8, ptr %t25, i64 %t26
  %t28 = load ptr, ptr %t27, align 8
  br label %memptr.end24

memptr.nonvirtual23:
  %t29 = inttoptr i64 %t17 to ptr
  br label %memptr.end24

memptr.end24:
  %t30 = phi ptr [ %t28, %memptr.virtual22 ], [ %t29, %memptr.nonvirtual23 ]
  %t31 = call i32 %t30(ptr %t19, i32 1)
  %t32 = load ptr, ptr %t5, align 8
  %t33 = load { i64, i64 }, ptr %t11, align 8
  %t34 = extractvalue { i64, i64 } %t33, 1
  %t35 = add i64 %t34, -4
  %t36 = insertvalue { i64, i64 } %t33, i64 %t35, 1
  %t37 = extractvalue { i64, i64 } %t36, 0
  %t38 = extractvalue { i64, i64 } %t36, 1
  %t39 = getelementptr inbounds i8, ptr %t32, i64 %t38
  %t40 = and i64 %t37, 1
  %t41 = icmp ne i64 %t40, 0
  br i1 %t41, label %memptr.virtual42, label %memptr.nonvirtual43

memptr.virtual42:
  %t45 = load ptr, ptr %t39, align 8
  %t46 = sub i64 %t37, 1
  %t47 = getelementptr i8, ptr %t45, i64 %t46
  %t48 = load ptr, ptr %t47, align 8
  br label %memptr.end44

memptr.nonvirtual43:
  %t49 = inttoptr i64 %t37 to ptr
  br label %memptr.end44

memptr.end44:
  %t50 = phi ptr [ %t48, %memptr.virtual42 ], [ %t49, %memptr.nonvirtual43 ]
  %t51 = call i32 %t50(ptr %t39, i32 5)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.2, i32 %t31, i32 %t51)
  store i64 0, ptr %t52, align 8
  %t54 = load i64, ptr %t52, align 8
  %t55 = icmp eq i64 %t54, -1
  %t56 = add i64 %t54, 4
  %t57 = select i1 %t55, i64 -1, i64 %t56
  store i64 %t57, ptr %t53, align 8
  %t58 = load i64, ptr %t53, align 8
  %t59 = getelementptr inbounds i8, ptr %t2, i64 %t58
  %t60 = load i32, ptr %t59, align 4
  %t61 = load ptr, ptr %t5, align 8
  %t62 = load i64, ptr %t53, align 8
  %t63 = icmp eq i64 %t62, -1
  %t64 = add i64 %t62, -4
  %t65 = select i1 %t63, i64 -1, i64 %t64
  %t66 = getelementptr inbounds i8, ptr %t61, i64 %t65
  %t67 = load i32, ptr %t66, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.2, i32 %t60, i32 %t67)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t68 = load i32, ptr %t1, align 4
  ret i32 %t68
}

define linkonce_odr i32 @_ZNK3mp11A1gEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load ptr, ptr %t1, align 8
  %t6 = load i32, ptr %t5, align 4
  %t7 = load i32, ptr %t2, align 4
  %t8 = add nsw i32 %t6, %t7
  store i32 %t8, ptr %t3, align 4
  br label %return

return:
  %t9 = load i32, ptr %t3, align 4
  ret i32 %t9
}

define i32 @_ZN3bc93runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [24 x i8], align 8
  %t3 = alloca [24 x i8], align 8
  %t4 = alloca ptr, align 8
  %t5 = alloca [8 x i8], align 4
  %t7 = alloca ptr, align 8
  %t8 = alloca [8 x i8], align 4
  %t10 = alloca [8 x i8], align 4
  %t16 = alloca [40 x i8], align 8
  %t31 = alloca [16 x i8], align 4
  %t41 = alloca [24 x i8], align 8
  %t49 = alloca i32, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr @__const._ZN3bc93runEv.p, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t3, ptr %t2, i64 24, i1 false)
  store ptr %t2, ptr %t4, align 8
  call void @_ZN3bc91CC2Ei(ptr %t5, i32 5)
  %t6 = getelementptr inbounds i8, ptr %t5, i64 4
  store i32 6, ptr %t6, align 4
  store ptr %t5, ptr %t7, align 8
  store i32 7, ptr %t8, align 4
  %t9 = getelementptr inbounds i8, ptr %t8, i64 4
  store i32 8, ptr %t9, align 4
  %t11 = getelementptr inbounds i32, ptr %t8, i64 0
  %t12 = load i32, ptr %t11, align 4
  store i32 %t12, ptr %t10, align 4
  %t13 = getelementptr inbounds i8, ptr %t10, i64 4
  %t14 = getelementptr inbounds i32, ptr %t8, i64 1
  %t15 = load i32, ptr %t14, align 4
  store i32 %t15, ptr %t13, align 4
  %t17 = load i32, ptr %t3, align 4
  store i32 %t17, ptr %t16, align 4
  %t18 = getelementptr inbounds i8, ptr %t16, i64 8
  %t19 = getelementptr inbounds i8, ptr %t3, i64 8
  %t20 = load double, ptr %t19, align 8
  store double %t20, ptr %t18, align 8
  %t21 = getelementptr inbounds i8, ptr %t16, i64 16
  %t22 = getelementptr inbounds i8, ptr %t3, i64 16
  call void @llvm.memcpy.p0.p0.i64(ptr %t21, ptr %t22, i64 8, i1 false)
  %t23 = getelementptr inbounds i8, ptr %t16, i64 24
  %t24 = load ptr, ptr %t4, align 8
  store ptr %t24, ptr %t23, align 8
  %t25 = getelementptr inbounds i8, ptr %t16, i64 32
  %t26 = load ptr, ptr %t7, align 8
  call void @_ZN3bc91CC2ERKS0_(ptr %t25, ptr %t26)
  %t27 = getelementptr inbounds i8, ptr %t16, i64 36
  %t28 = load ptr, ptr %t7, align 8
  %t29 = getelementptr inbounds i8, ptr %t28, i64 4
  %t30 = load i32, ptr %t29, align 4
  store i32 %t30, ptr %t27, align 4
  %t32 = load i32, ptr %t3, align 4
  store i32 %t32, ptr %t31, align 4
  %t33 = getelementptr inbounds i8, ptr %t31, i64 4
  %t34 = load ptr, ptr %t4, align 8
  %t35 = load i32, ptr %t34, align 4
  store i32 %t35, ptr %t33, align 4
  %t36 = getelementptr inbounds i8, ptr %t31, i64 8
  %t37 = load ptr, ptr %t7, align 8
  call void @_ZN3bc91CC2ERKS0_(ptr %t36, ptr %t37)
  %t38 = getelementptr inbounds i8, ptr %t31, i64 12
  %t39 = getelementptr inbounds i32, ptr %t10, i64 0
  %t40 = load i32, ptr %t39, align 4
  store i32 %t40, ptr %t38, align 4
  %t42 = getelementptr inbounds i32, ptr %t10, i64 1
  store ptr %t42, ptr %t41, align 8
  %t43 = getelementptr inbounds i8, ptr %t41, i64 8
  %t44 = load ptr, ptr %t4, align 8
  %t45 = getelementptr inbounds i8, ptr %t44, i64 8
  store ptr %t45, ptr %t43, align 8
  %t46 = getelementptr inbounds i8, ptr %t41, i64 16
  %t47 = load ptr, ptr %t7, align 8
  %t48 = getelementptr inbounds i8, ptr %t47, i64 4
  store ptr %t48, ptr %t46, align 8
  store i32 40, ptr %t2, align 4
  %t50 = call i32 @_ZZN3bc93runEvEN3$_0clEi(ptr %t16, i32 2)
  store i32 %t50, ptr %t49, align 4
  %t51 = load i32, ptr %t49, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t51)
  %t52 = call i32 @_ZZN3bc93runEvEN3$_0clEi(ptr %t16, i32 3)
  store i32 %t52, ptr %t49, align 4
  %t53 = load i32, ptr %t49, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t53)
  %t54 = call i32 @_ZZN3bc93runEvENK3$_1clEv(ptr %t31)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t54)
  %t55 = call i32 @_ZZN3bc93runEvENK3$_2clEv(ptr %t41)
  store i32 %t55, ptr %t49, align 4
  %t56 = load i32, ptr %t49, align 4
  %t57 = load i32, ptr %t2, align 4
  %t58 = getelementptr inbounds i8, ptr %t2, i64 8
  %t59 = load double, ptr %t58, align 8
  %t60 = fptosi double %t59 to i32
  %t61 = getelementptr inbounds i32, ptr %t10, i64 1
  %t62 = load i32, ptr %t61, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.4, i32 %t56, i32 %t57, i32 %t60, i32 %t62)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t63 = load i32, ptr %t1, align 4
  ret i32 %t63
}

@__const._ZN3bc93runEv.p = private unnamed_addr constant <{ i32, [4 x i8], double, i32, i32 }> <{ i32 1, [4 x i8] zeroinitializer, double 0x4004000000000000, i32 3, i32 4 }>, align 8
define linkonce_odr void @_ZN3bc91CC2Ei(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load i32, ptr %t2, align 4
  store i32 %t4, ptr %t3, align 4
  br label %return

return:
  ret void
}

define linkonce_odr void @_ZN3bc91CC2ERKS0_(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t2, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = add nsw i32 %t5, 1
  store i32 %t6, ptr %t3, align 4
  br label %return

return:
  ret void
}

define internal i32 @_ZZN3bc93runEvEN3$_0clEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t2, align 4
  %t6 = load ptr, ptr %t1, align 8
  %t7 = load i32, ptr %t6, align 4
  %t8 = add nsw i32 %t7, %t5
  store i32 %t8, ptr %t6, align 4
  %t9 = load i32, ptr %t2, align 4
  %t10 = load ptr, ptr %t1, align 8
  %t11 = getelementptr inbounds i8, ptr %t10, i64 24
  %t12 = load ptr, ptr %t11, align 8
  %t13 = load i32, ptr %t12, align 4
  %t14 = add nsw i32 %t13, %t9
  store i32 %t14, ptr %t12, align 4
  %t15 = load ptr, ptr %t1, align 8
  %t16 = getelementptr inbounds i8, ptr %t15, i64 16
  %t17 = sext i32 1 to i64
  %t18 = getelementptr inbounds i32, ptr %t16, i64 %t17
  %t19 = load i32, ptr %t18, align 4
  %t20 = add nsw i32 %t19, 1
  store i32 %t20, ptr %t18, align 4
  %t21 = load ptr, ptr %t1, align 8
  %t22 = load i32, ptr %t21, align 4
  %t23 = load ptr, ptr %t1, align 8
  %t24 = getelementptr inbounds i8, ptr %t23, i64 8
  %t25 = load double, ptr %t24, align 8
  %t26 = fptosi double %t25 to i32
  %t27 = add nsw i32 %t22, %t26
  %t28 = load ptr, ptr %t1, align 8
  %t29 = getelementptr inbounds i8, ptr %t28, i64 16
  %t30 = sext i32 1 to i64
  %t31 = getelementptr inbounds i32, ptr %t29, i64 %t30
  %t32 = load i32, ptr %t31, align 4
  %t33 = add nsw i32 %t27, %t32
  %t34 = load ptr, ptr %t1, align 8
  %t35 = getelementptr inbounds i8, ptr %t34, i64 24
  %t36 = load ptr, ptr %t35, align 8
  %t37 = load i32, ptr %t36, align 4
  %t38 = add nsw i32 %t33, %t37
  %t39 = load ptr, ptr %t1, align 8
  %t40 = getelementptr inbounds i8, ptr %t39, i64 32
  %t41 = load i32, ptr %t40, align 4
  %t42 = add nsw i32 %t38, %t41
  %t43 = load ptr, ptr %t1, align 8
  %t44 = getelementptr inbounds i8, ptr %t43, i64 36
  %t45 = load i32, ptr %t44, align 4
  %t46 = add nsw i32 %t42, %t45
  store i32 %t46, ptr %t3, align 4
  br label %return

return:
  %t47 = load i32, ptr %t3, align 4
  ret i32 %t47
}

@.str.7 = private unnamed_addr constant [4 x i8] c"%d \00", align 1
define internal i32 @_ZZN3bc93runEvENK3$_1clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = load ptr, ptr %t1, align 8
  %t7 = getelementptr inbounds i8, ptr %t6, i64 4
  %t8 = load i32, ptr %t7, align 4
  %t9 = add nsw i32 %t5, %t8
  %t10 = load ptr, ptr %t1, align 8
  %t11 = getelementptr inbounds i8, ptr %t10, i64 8
  %t12 = load i32, ptr %t11, align 4
  %t13 = add nsw i32 %t9, %t12
  %t14 = load ptr, ptr %t1, align 8
  %t15 = getelementptr inbounds i8, ptr %t14, i64 12
  %t16 = load i32, ptr %t15, align 4
  %t17 = add nsw i32 %t13, %t16
  store i32 %t17, ptr %t2, align 4
  br label %return

return:
  %t18 = load i32, ptr %t2, align 4
  ret i32 %t18
}

define internal i32 @_ZZN3bc93runEvENK3$_2clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load ptr, ptr %t4, align 8
  %t6 = load i32, ptr %t5, align 4
  %t7 = add nsw i32 %t6, 1
  store i32 %t7, ptr %t5, align 4
  %t8 = sitofp i32 9 to double
  %t9 = load ptr, ptr %t1, align 8
  %t10 = getelementptr inbounds i8, ptr %t9, i64 8
  %t11 = load ptr, ptr %t10, align 8
  store double %t8, ptr %t11, align 8
  %t12 = load ptr, ptr %t1, align 8
  %t13 = getelementptr inbounds i8, ptr %t12, i64 16
  %t14 = load ptr, ptr %t13, align 8
  %t15 = load i32, ptr %t14, align 4
  %t16 = load ptr, ptr %t1, align 8
  %t17 = load ptr, ptr %t16, align 8
  %t18 = load i32, ptr %t17, align 4
  %t19 = add nsw i32 %t15, %t18
  store i32 %t19, ptr %t2, align 4
  br label %return

return:
  %t20 = load i32, ptr %t2, align 4
  ret i32 %t20
}

define i32 @_ZN3pk93runEv() {
entry:
  %t1 = alloca i32, align 4
  %t3 = alloca [4 x i8], align 4
  %t5 = alloca [4 x i8], align 4
  %t2 = call i32 @_ZN3pk91fIJEEEiDpT_()
  call void @_ZN3pk91CC2Ei(ptr %t3, i32 2)
  %t4 = call i32 @_ZN3pk91fIJiNS_1CEEEEiDpT_(i32 1, ptr %t3)
  call void @_ZN3pk91CC2Ei(ptr %t5, i32 5)
  %t6 = call i32 @_ZN3pk91fIJiiNS_1CEEEEiDpT_(i32 3, i32 4, ptr %t5)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.1, i32 %t2, i32 %t4, i32 %t6)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t7 = load i32, ptr %t1, align 4
  ret i32 %t7
}

define internal i32 @_ZN3pk91fIJEEEiDpT_() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [1 x i8], align 1
  %t3 = alloca [1 x i8], align 1
  %t4 = alloca [1 x i8], align 1
  %t5 = alloca [1 x i8], align 1
  %t6 = alloca [4 x i8], align 4
  %t18 = alloca [1 x i8], align 1
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr @__const._ZN3pk91fIJEEEiDpT_.l, i64 1, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t3, ptr @__const._ZN3pk91fIJEEEiDpT_.r, i64 1, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t4, ptr @__const._ZN3pk91fIJEEEiDpT_.a, i64 1, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t5, ptr @__const._ZN3pk91fIJEEEiDpT_.s, i64 1, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t6, ptr @__const._ZN3pk91fIJEEEiDpT_.h, i64 4, i1 false)
  %t7 = call i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_0clEi(ptr %t2, i32 1)
  %t8 = mul nsw i32 %t7, 1000
  %t9 = call i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_1clEv(ptr %t3)
  %t10 = mul nsw i32 %t9, 100
  %t11 = add nsw i32 %t8, %t10
  %t12 = call i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_2clEv(ptr %t4)
  %t13 = mul nsw i32 %t12, 10
  %t14 = add nsw i32 %t11, %t13
  %t15 = sext i32 %t14 to i64
  %t16 = call i64 @_ZZN3pk91fIJEEEiDpT_EN3$_3clEv(ptr %t5)
  %t17 = add i64 %t15, %t16
  %t19 = call i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_4clIZNS0_IJEEEiS2_E3$_5EEDaS1_(ptr %t6)
  %t20 = sext i32 %t19 to i64
  %t21 = add i64 %t17, %t20
  %t22 = trunc i64 %t21 to i32
  store i32 %t22, ptr %t1, align 4
  br label %return

return:
  %t23 = load i32, ptr %t1, align 4
  ret i32 %t23
}

define internal i32 @_ZN3pk91fIJiNS_1CEEEEiDpT_(i32 %a0, ptr %a1) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca [8 x i8], align 4
  %t6 = alloca [16 x i8], align 8
  %t8 = alloca [8 x i8], align 4
  %t11 = alloca [8 x i8], align 4
  %t14 = alloca [12 x i8], align 4
  %t29 = alloca [1 x i8], align 1
  store i32 %a0, ptr %t1, align 4
  %t4 = load i32, ptr %t1, align 4
  store i32 %t4, ptr %t3, align 4
  %t5 = getelementptr inbounds i8, ptr %t3, i64 4
  call void @_ZN3pk91CC2ERKS0_(ptr %t5, ptr %a1)
  store ptr %t1, ptr %t6, align 8
  %t7 = getelementptr inbounds i8, ptr %t6, i64 8
  store ptr %a1, ptr %t7, align 8
  %t9 = load i32, ptr %t1, align 4
  store i32 %t9, ptr %t8, align 4
  %t10 = getelementptr inbounds i8, ptr %t8, i64 4
  call void @_ZN3pk91CC2ERKS0_(ptr %t10, ptr %a1)
  %t12 = load i32, ptr %t1, align 4
  store i32 %t12, ptr %t11, align 4
  %t13 = getelementptr inbounds i8, ptr %t11, i64 4
  call void @_ZN3pk91CC2ERKS0_(ptr %t13, ptr %a1)
  store i32 3, ptr %t14, align 4
  %t15 = getelementptr inbounds i8, ptr %t14, i64 4
  %t16 = load i32, ptr %t1, align 4
  store i32 %t16, ptr %t15, align 4
  %t17 = getelementptr inbounds i8, ptr %t14, i64 8
  call void @_ZN3pk91CC2ERKS0_(ptr %t17, ptr %a1)
  %t18 = call i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_0clEi(ptr %t3, i32 1)
  %t19 = mul nsw i32 %t18, 1000
  %t20 = call i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_1clEv(ptr %t6)
  %t21 = mul nsw i32 %t20, 100
  %t22 = add nsw i32 %t19, %t21
  %t23 = call i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_2clEv(ptr %t8)
  %t24 = mul nsw i32 %t23, 10
  %t25 = add nsw i32 %t22, %t24
  %t26 = sext i32 %t25 to i64
  %t27 = call i64 @_ZZN3pk91fIJiNS_1CEEEEiDpT_EN3$_3clEv(ptr %t11)
  %t28 = add i64 %t26, %t27
  %t30 = call i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_4clIZNS0_IJiS1_EEEiS3_E3$_5EEDaS2_(ptr %t14)
  %t31 = sext i32 %t30 to i64
  %t32 = add i64 %t28, %t31
  %t33 = trunc i64 %t32 to i32
  store i32 %t33, ptr %t2, align 4
  br label %return

return:
  %t34 = load i32, ptr %t2, align 4
  ret i32 %t34
}

define linkonce_odr void @_ZN3pk91CC2Ei(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load i32, ptr %t2, align 4
  store i32 %t4, ptr %t3, align 4
  br label %return

return:
  ret void
}

define internal i32 @_ZN3pk91fIJiiNS_1CEEEEiDpT_(i32 %a0, i32 %a1, ptr %a2) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  %t4 = alloca [12 x i8], align 4
  %t9 = alloca [24 x i8], align 8
  %t12 = alloca [12 x i8], align 4
  %t17 = alloca [12 x i8], align 4
  %t22 = alloca [16 x i8], align 4
  %t39 = alloca [1 x i8], align 1
  store i32 %a0, ptr %t1, align 4
  store i32 %a1, ptr %t2, align 4
  %t5 = load i32, ptr %t1, align 4
  store i32 %t5, ptr %t4, align 4
  %t6 = getelementptr inbounds i8, ptr %t4, i64 4
  %t7 = load i32, ptr %t2, align 4
  store i32 %t7, ptr %t6, align 4
  %t8 = getelementptr inbounds i8, ptr %t4, i64 8
  call void @_ZN3pk91CC2ERKS0_(ptr %t8, ptr %a2)
  store ptr %t1, ptr %t9, align 8
  %t10 = getelementptr inbounds i8, ptr %t9, i64 8
  store ptr %t2, ptr %t10, align 8
  %t11 = getelementptr inbounds i8, ptr %t9, i64 16
  store ptr %a2, ptr %t11, align 8
  %t13 = load i32, ptr %t1, align 4
  store i32 %t13, ptr %t12, align 4
  %t14 = getelementptr inbounds i8, ptr %t12, i64 4
  %t15 = load i32, ptr %t2, align 4
  store i32 %t15, ptr %t14, align 4
  %t16 = getelementptr inbounds i8, ptr %t12, i64 8
  call void @_ZN3pk91CC2ERKS0_(ptr %t16, ptr %a2)
  %t18 = load i32, ptr %t1, align 4
  store i32 %t18, ptr %t17, align 4
  %t19 = getelementptr inbounds i8, ptr %t17, i64 4
  %t20 = load i32, ptr %t2, align 4
  store i32 %t20, ptr %t19, align 4
  %t21 = getelementptr inbounds i8, ptr %t17, i64 8
  call void @_ZN3pk91CC2ERKS0_(ptr %t21, ptr %a2)
  store i32 3, ptr %t22, align 4
  %t23 = getelementptr inbounds i8, ptr %t22, i64 4
  %t24 = load i32, ptr %t1, align 4
  store i32 %t24, ptr %t23, align 4
  %t25 = getelementptr inbounds i8, ptr %t22, i64 8
  %t26 = load i32, ptr %t2, align 4
  store i32 %t26, ptr %t25, align 4
  %t27 = getelementptr inbounds i8, ptr %t22, i64 12
  call void @_ZN3pk91CC2ERKS0_(ptr %t27, ptr %a2)
  %t28 = call i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_0clEi(ptr %t4, i32 1)
  %t29 = mul nsw i32 %t28, 1000
  %t30 = call i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_1clEv(ptr %t9)
  %t31 = mul nsw i32 %t30, 100
  %t32 = add nsw i32 %t29, %t31
  %t33 = call i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_2clEv(ptr %t12)
  %t34 = mul nsw i32 %t33, 10
  %t35 = add nsw i32 %t32, %t34
  %t36 = sext i32 %t35 to i64
  %t37 = call i64 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_EN3$_3clEv(ptr %t17)
  %t38 = add i64 %t36, %t37
  %t40 = call i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_4clIZNS0_IJiiS1_EEEiS3_E3$_5EEDaS2_(ptr %t22)
  %t41 = sext i32 %t40 to i64
  %t42 = add i64 %t38, %t41
  %t43 = trunc i64 %t42 to i32
  store i32 %t43, ptr %t3, align 4
  br label %return

return:
  %t44 = load i32, ptr %t3, align 4
  ret i32 %t44
}

define i32 @_ZN3bd33runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = trunc i64 1 to i32
  %t3 = call i32 @_ZN3bd32szIA5_cE1fEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.8, i32 501, i32 701, i32 %t2, i32 %t3, i32 1, i32 2)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t4 = load i32, ptr %t1, align 4
  ret i32 %t4
}

@.str.8 = private unnamed_addr constant [19 x i8] c"%d %d %d %d %d %d\0A\00", align 1
define linkonce_odr i32 @_ZN3bd32szIA5_cE1fEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = sext i32 10 to i64
  %t3 = mul i64 1, %t2
  %t4 = zext i8 5 to i32
  %t5 = sub nsw i32 %t4, 6
  %t6 = icmp slt i32 %t5, 0
  %t7 = zext i1 %t6 to i64
  %t8 = add i64 %t3, %t7
  %t9 = trunc i64 %t8 to i32
  store i32 %t9, ptr %t1, align 4
  br label %return

return:
  %t10 = load i32, ptr %t1, align 4
  ret i32 %t10
}

define i32 @_ZN3va23runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca ptr, align 8
  %t3 = alloca ptr, align 8
  %t5 = alloca [16 x i8], align 8
  %t7 = alloca [8 x i8], align 4
  %t9 = alloca [16 x i8], align 8
  %t12 = alloca [16 x i8], align 8
  %t16 = alloca [16 x i8], align 8
  %t20 = alloca [16 x i8], align 8
  %t33 = alloca [16 x i8], align 8
  %t37 = alloca [16 x i8], align 8
  %t39 = alloca [16 x i8], align 8
  %t42 = alloca [16 x i8], align 8
  store ptr @_ZN3va21fEiiiiiiiNS_1FENS_1GENS_1MENS_1LEd, ptr %t2, align 8
  store ptr @_ZN3va21kEdddddddddNS_1LENS_1FENS_1MEi, ptr %t3, align 8
  %t4 = load ptr, ptr %t2, align 8
  store double 0x3FF8000000000000, ptr %t5, align 8
  %t6 = getelementptr inbounds i8, ptr %t5, i64 8
  store double 0x4004000000000000, ptr %t6, align 8
  store float 0x400C000000000000, ptr %t7, align 4
  %t8 = getelementptr inbounds i8, ptr %t7, i64 4
  store float 0x4012000000000000, ptr %t8, align 4
  store double 0x4016000000000000, ptr %t9, align 8
  %t10 = getelementptr inbounds i8, ptr %t9, i64 8
  %t11 = sext i32 6 to i64
  store i64 %t11, ptr %t10, align 8
  %t13 = sext i32 7 to i64
  store i64 %t13, ptr %t12, align 8
  %t14 = getelementptr inbounds i8, ptr %t12, i64 8
  %t15 = sext i32 8 to i64
  store i64 %t15, ptr %t14, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t16, ptr %t5, i64 16, i1 false)
  %t17 = load double, ptr %t16, align 8
  %t18 = getelementptr inbounds i8, ptr %t16, i64 8
  %t19 = load double, ptr %t18, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t20, ptr %t7, i64 8, i1 false)
  %t21 = load double, ptr %t20, align 8
  %t22 = call double %t4(i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7, double %t17, double %t19, double %t21, ptr byval([16 x i8]) align 8 %t9, ptr byval([16 x i8]) align 8 %t12, double 0x4023000000000000)
  %t23 = load ptr, ptr %t3, align 8
  %t24 = sitofp i32 1 to double
  %t25 = sitofp i32 2 to double
  %t26 = sitofp i32 3 to double
  %t27 = sitofp i32 4 to double
  %t28 = sitofp i32 5 to double
  %t29 = sitofp i32 6 to double
  %t30 = sitofp i32 7 to double
  %t31 = sitofp i32 8 to double
  %t32 = sitofp i32 9 to double
  %t34 = sext i32 1 to i64
  store i64 %t34, ptr %t33, align 8
  %t35 = getelementptr inbounds i8, ptr %t33, i64 8
  %t36 = sext i32 2 to i64
  store i64 %t36, ptr %t35, align 8
  store double 0x400C000000000000, ptr %t37, align 8
  %t38 = getelementptr inbounds i8, ptr %t37, i64 8
  store double 0x4012000000000000, ptr %t38, align 8
  store double 0x4016000000000000, ptr %t39, align 8
  %t40 = getelementptr inbounds i8, ptr %t39, i64 8
  %t41 = sext i32 6 to i64
  store i64 %t41, ptr %t40, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t42, ptr %t33, i64 16, i1 false)
  %t43 = load i64, ptr %t42, align 8
  %t44 = getelementptr inbounds i8, ptr %t42, i64 8
  %t45 = load i64, ptr %t44, align 8
  %t46 = call double %t23(double %t24, double %t25, double %t26, double %t27, double %t28, double %t29, double %t30, double %t31, double %t32, i64 %t43, i64 %t45, ptr byval([16 x i8]) align 8 %t37, ptr byval([16 x i8]) align 8 %t39, i32 7)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.9, double %t22, double %t46)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t47 = load i32, ptr %t1, align 4
  ret i32 %t47
}

define internal double @_ZN3va21fEiiiiiiiNS_1FENS_1GENS_1MENS_1LEd(i32 %a0, i32 %a1, i32 %a2, i32 %a3, i32 %a4, i32 %a5, i32 %a6, double %a7, double %a8, double %a9, ptr byval([16 x i8]) align 8 %a10, ptr byval([16 x i8]) align 8 %a11, double %a12) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  %t4 = alloca i32, align 4
  %t5 = alloca i32, align 4
  %t6 = alloca i32, align 4
  %t7 = alloca i32, align 4
  %t8 = alloca [16 x i8], align 8
  %t9 = alloca [16 x i8], align 8
  %t11 = alloca [8 x i8], align 4
  %t12 = alloca [16 x i8], align 8
  %t13 = alloca double, align 8
  %t14 = alloca double, align 8
  store i32 %a0, ptr %t1, align 4
  store i32 %a1, ptr %t2, align 4
  store i32 %a2, ptr %t3, align 4
  store i32 %a3, ptr %t4, align 4
  store i32 %a4, ptr %t5, align 4
  store i32 %a5, ptr %t6, align 4
  store i32 %a6, ptr %t7, align 4
  store double %a7, ptr %t9, align 8
  %t10 = getelementptr inbounds i8, ptr %t9, i64 8
  store double %a8, ptr %t10, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t8, ptr %t9, i64 16, i1 false)
  store double %a9, ptr %t12, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t11, ptr %t12, i64 8, i1 false)
  store double %a12, ptr %t13, align 8
  %t15 = load i32, ptr %t1, align 4
  %t16 = load i32, ptr %t2, align 4
  %t17 = add nsw i32 %t15, %t16
  %t18 = load i32, ptr %t3, align 4
  %t19 = add nsw i32 %t17, %t18
  %t20 = load i32, ptr %t4, align 4
  %t21 = add nsw i32 %t19, %t20
  %t22 = load i32, ptr %t5, align 4
  %t23 = add nsw i32 %t21, %t22
  %t24 = load i32, ptr %t6, align 4
  %t25 = add nsw i32 %t23, %t24
  %t26 = load i32, ptr %t7, align 4
  %t27 = add nsw i32 %t25, %t26
  %t28 = sitofp i32 %t27 to double
  %t29 = load double, ptr %t8, align 8
  %t30 = sitofp i32 10 to double
  %t31 = fmul double %t29, %t30
  %t32 = fadd double %t28, %t31
  %t33 = getelementptr inbounds i8, ptr %t8, i64 8
  %t34 = load double, ptr %t33, align 8
  %t35 = sitofp i32 100 to double
  %t36 = fmul double %t34, %t35
  %t37 = fadd double %t32, %t36
  %t38 = load float, ptr %t11, align 4
  %t39 = sitofp i32 1000 to float
  %t40 = fmul float %t38, %t39
  %t41 = fpext float %t40 to double
  %t42 = fadd double %t37, %t41
  %t43 = getelementptr inbounds i8, ptr %t11, i64 4
  %t44 = load float, ptr %t43, align 4
  %t45 = fpext float %t44 to double
  %t46 = fadd double %t42, %t45
  %t47 = load double, ptr %a10, align 8
  %t48 = fadd double %t46, %t47
  %t49 = getelementptr inbounds i8, ptr %a10, i64 8
  %t50 = load i64, ptr %t49, align 8
  %t51 = sitofp i64 %t50 to double
  %t52 = fadd double %t48, %t51
  %t53 = load i64, ptr %a11, align 8
  %t54 = sitofp i64 %t53 to double
  %t55 = fadd double %t52, %t54
  %t56 = getelementptr inbounds i8, ptr %a11, i64 8
  %t57 = load i64, ptr %t56, align 8
  %t58 = sitofp i64 %t57 to double
  %t59 = fadd double %t55, %t58
  %t60 = load double, ptr %t13, align 8
  %t61 = fadd double %t59, %t60
  store double %t61, ptr %t14, align 8
  br label %return

return:
  %t62 = load double, ptr %t14, align 8
  ret double %t62
}

define internal double @_ZN3va21kEdddddddddNS_1LENS_1FENS_1MEi(double %a0, double %a1, double %a2, double %a3, double %a4, double %a5, double %a6, double %a7, double %a8, i64 %a9, i64 %a10, ptr byval([16 x i8]) align 8 %a11, ptr byval([16 x i8]) align 8 %a12, i32 %a13) {
entry:
  %t1 = alloca double, align 8
  %t2 = alloca double, align 8
  %t3 = alloca double, align 8
  %t4 = alloca double, align 8
  %t5 = alloca double, align 8
  %t6 = alloca double, align 8
  %t7 = alloca double, align 8
  %t8 = alloca double, align 8
  %t9 = alloca double, align 8
  %t10 = alloca [16 x i8], align 8
  %t11 = alloca [16 x i8], align 8
  %t13 = alloca i32, align 4
  %t14 = alloca double, align 8
  store double %a0, ptr %t1, align 8
  store double %a1, ptr %t2, align 8
  store double %a2, ptr %t3, align 8
  store double %a3, ptr %t4, align 8
  store double %a4, ptr %t5, align 8
  store double %a5, ptr %t6, align 8
  store double %a6, ptr %t7, align 8
  store double %a7, ptr %t8, align 8
  store double %a8, ptr %t9, align 8
  store i64 %a9, ptr %t11, align 8
  %t12 = getelementptr inbounds i8, ptr %t11, i64 8
  store i64 %a10, ptr %t12, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t10, ptr %t11, i64 16, i1 false)
  store i32 %a13, ptr %t13, align 4
  %t15 = load double, ptr %t1, align 8
  %t16 = load double, ptr %t2, align 8
  %t17 = fadd double %t15, %t16
  %t18 = load double, ptr %t3, align 8
  %t19 = fadd double %t17, %t18
  %t20 = load double, ptr %t4, align 8
  %t21 = fadd double %t19, %t20
  %t22 = load double, ptr %t5, align 8
  %t23 = fadd double %t21, %t22
  %t24 = load double, ptr %t6, align 8
  %t25 = fadd double %t23, %t24
  %t26 = load double, ptr %t7, align 8
  %t27 = fadd double %t25, %t26
  %t28 = load double, ptr %t8, align 8
  %t29 = fadd double %t27, %t28
  %t30 = load double, ptr %t9, align 8
  %t31 = fadd double %t29, %t30
  %t32 = load i64, ptr %t10, align 8
  %t33 = sext i32 10 to i64
  %t34 = mul nsw i64 %t32, %t33
  %t35 = sitofp i64 %t34 to double
  %t36 = fadd double %t31, %t35
  %t37 = getelementptr inbounds i8, ptr %t10, i64 8
  %t38 = load i64, ptr %t37, align 8
  %t39 = sext i32 100 to i64
  %t40 = mul nsw i64 %t38, %t39
  %t41 = sitofp i64 %t40 to double
  %t42 = fadd double %t36, %t41
  %t43 = load double, ptr %a11, align 8
  %t44 = fadd double %t42, %t43
  %t45 = getelementptr inbounds i8, ptr %a11, i64 8
  %t46 = load double, ptr %t45, align 8
  %t47 = fadd double %t44, %t46
  %t48 = load double, ptr %a12, align 8
  %t49 = fadd double %t47, %t48
  %t50 = getelementptr inbounds i8, ptr %a12, i64 8
  %t51 = load i64, ptr %t50, align 8
  %t52 = sext i32 1000 to i64
  %t53 = mul nsw i64 %t51, %t52
  %t54 = sitofp i64 %t53 to double
  %t55 = fadd double %t49, %t54
  %t56 = load i32, ptr %t13, align 4
  %t57 = sitofp i32 %t56 to double
  %t58 = fadd double %t55, %t57
  store double %t58, ptr %t14, align 8
  br label %return

return:
  %t59 = load double, ptr %t14, align 8
  ret double %t59
}

@.str.9 = private unnamed_addr constant [7 x i8] c"%f %f\0A\00", align 1
define i32 @_ZN3cv13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca [8 x i8], align 4
  %t5 = alloca [8 x i8], align 4
  %t10 = alloca [8 x i8], align 4
  %t12 = alloca [16 x i8], align 8
  store i32 1, ptr %t2, align 4
  %t4 = load i32, ptr %t2, align 4
  call void @llvm.memset.p0.i64(ptr %t3, i8 0, i64 8, i1 false)
  call void @_ZN3cv11BC2Ev(ptr %t3)
  call void @_ZN3cv11BC2Ev(ptr %t5)
  %t6 = load i32, ptr %t2, align 4
  store i32 9, ptr %t5, align 4
  %t7 = getelementptr inbounds i8, ptr %t3, i64 4
  %t8 = load i32, ptr %t7, align 4
  %t9 = trunc i64 8 to i32
  %t11 = load i32, ptr %t2, align 4
  call void @llvm.memcpy.p0.p0.i64(ptr %t10, ptr %t5, i64 8, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr %t12, ptr %t10, i64 8, i1 false)
  %t13 = load i64, ptr %t12, align 8
  %t14 = call i32 @_ZN3cv12szINS_1BEEEiT_(i64 %t13)
  %t15 = load i32, ptr %t5, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.4, i32 %t8, i32 %t9, i32 %t14, i32 %t15)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t16 = load i32, ptr %t1, align 4
  ret i32 %t16
}

declare void @llvm.memset.p0.i64(ptr, i8, i64, i1)
define linkonce_odr void @_ZN3cv11BC2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  store i32 3, ptr %t2, align 4
  %t3 = getelementptr inbounds i8, ptr %t2, i64 4
  store i32 4, ptr %t3, align 4
  br label %return

return:
  ret void
}

define linkonce_odr i32 @_ZN3cv12szINS_1BEEEiT_(i64 %a0) {
entry:
  %t1 = alloca [8 x i8], align 4
  %t2 = alloca [16 x i8], align 8
  %t3 = alloca i32, align 4
  store i64 %a0, ptr %t2, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t1, ptr %t2, i64 8, i1 false)
  %t4 = trunc i64 8 to i32
  store i32 %t4, ptr %t3, align 4
  br label %return

return:
  %t5 = load i32, ptr %t3, align 4
  ret i32 %t5
}

define i32 @_ZN3uc11fEy(i64 %a0) {
entry:
  %t1 = alloca i64, align 8
  %t2 = alloca i32, align 4
  store i64 %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11fEi(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11fEl(i64 %a0) {
entry:
  %t1 = alloca i64, align 8
  %t2 = alloca i32, align 4
  store i64 %a0, ptr %t1, align 8
  store i32 3, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11fEPKc(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 4, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11gEl(i64 %a0) {
entry:
  %t1 = alloca i64, align 8
  %t2 = alloca i32, align 4
  store i64 %a0, ptr %t1, align 8
  store i32 5, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11gEd(double %a0) {
entry:
  %t1 = alloca double, align 8
  %t2 = alloca i32, align 4
  store double %a0, ptr %t1, align 8
  store i32 6, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11hEi(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  store i32 7, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11hERKl(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 8, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11kEPv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 9, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11kEPNS_1AE(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 10, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3uc11kEb(i1 %a0) {
entry:
  %t1 = alloca i8, align 1
  %t3 = alloca i32, align 4
  %t2 = zext i1 %a0 to i8
  store i8 %t2, ptr %t1, align 1
  store i32 11, ptr %t3, align 4
  br label %return

return:
  %t4 = load i32, ptr %t3, align 4
  ret i32 %t4
}

define i32 @_ZN3uc13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [1 x i8], align 1
  %t3 = alloca [1 x i8], align 1
  %t4 = alloca [1 x i8], align 1
  %t5 = alloca [1 x i8], align 1
  %t6 = call i32 @_ZNK3uc11AcviEv(ptr %t2)
  %t7 = call i32 @_ZN3uc11fEi(i32 %t6)
  %t8 = call i32 @_ZNK3uc11AcviEv(ptr %t3)
  %t9 = call i32 @_ZN3uc11fEi(i32 %t8)
  %t10 = call i32 @_ZNK3uc11AcviEv(ptr %t2)
  %t11 = call i32 @_ZN3uc11hEi(i32 %t10)
  %t12 = call ptr @_ZN3uc11PcvPNS_1DEEv(ptr %t4)
  %t13 = call i32 @_ZN3uc11kEPNS_1AE(ptr %t12)
  %t14 = zext i1 false to i32
  %t15 = call i16 @_ZN3uc11BcvsEv(ptr %t5)
  %t16 = sext i16 %t15 to i32
  %t17 = call i32 @_ZN3uc11hEi(i32 %t16)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.8, i32 %t7, i32 %t9, i32 %t11, i32 %t13, i32 %t14, i32 %t17)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t18 = load i32, ptr %t1, align 4
  ret i32 %t18
}

define linkonce_odr i32 @_ZNK3uc11AcviEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define linkonce_odr ptr @_ZN3uc11PcvPNS_1DEEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store ptr @_ZZN3uc11PcvPNS_1DEEvE1d, ptr %t2, align 8
  br label %return

return:
  %t4 = load ptr, ptr %t2, align 8
  ret ptr %t4
}

define linkonce_odr i16 @_ZN3uc11BcvsEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i16, align 2
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = trunc i32 2 to i16
  store i16 %t4, ptr %t2, align 2
  br label %return

return:
  %t5 = load i16, ptr %t2, align 2
  ret i16 %t5
}

define i32 @_ZN3cm23runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = call i32 @_ZN3cm22foIJiiiEEEiDpT_(i32 1, i32 2, i32 3)
  %t3 = call i32 @_ZN3cm23fo2IJiiiEEEiDpT_(i32 1, i32 2, i32 3)
  %t4 = call i32 @_ZN3cm22c2IiiEEiT_T0_(i32 1, i32 2)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.1, i32 %t2, i32 %t3, i32 %t4)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t5 = load i32, ptr %t1, align 4
  ret i32 %t5
}

define internal i32 @_ZN3cm22foIJiiiEEEiDpT_(i32 %a0, i32 %a1, i32 %a2) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  %t4 = alloca i32, align 4
  %t5 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  store i32 %a1, ptr %t2, align 4
  store i32 %a2, ptr %t3, align 4
  store i32 0, ptr %t5, align 4
  %t6 = load i32, ptr %t5, align 4
  %t7 = mul nsw i32 %t6, 3
  %t8 = load i32, ptr %t1, align 4
  %t9 = call i32 @_ZN3cm22v1IiEEiT_(i32 %t8)
  %t10 = add nsw i32 %t7, %t9
  %t11 = and i32 %t10, 4095
  store i32 %t11, ptr %t5, align 4
  %t12 = load i32, ptr %t5, align 4
  %t13 = load i32, ptr %t5, align 4
  %t14 = mul nsw i32 %t13, 3
  %t15 = load i32, ptr %t2, align 4
  %t16 = call i32 @_ZN3cm22v1IiEEiT_(i32 %t15)
  %t17 = add nsw i32 %t14, %t16
  %t18 = and i32 %t17, 4095
  store i32 %t18, ptr %t5, align 4
  %t19 = load i32, ptr %t5, align 4
  %t20 = load i32, ptr %t5, align 4
  %t21 = mul nsw i32 %t20, 3
  %t22 = load i32, ptr %t3, align 4
  %t23 = call i32 @_ZN3cm22v1IiEEiT_(i32 %t22)
  %t24 = add nsw i32 %t21, %t23
  %t25 = and i32 %t24, 4095
  store i32 %t25, ptr %t5, align 4
  %t26 = load i32, ptr %t5, align 4
  %t27 = load i32, ptr %t1, align 4
  %t28 = add nsw i32 %t26, %t27
  %t29 = load i32, ptr %t2, align 4
  %t30 = add nsw i32 %t28, %t29
  %t31 = load i32, ptr %t3, align 4
  %t32 = add nsw i32 %t30, %t31
  %t37 = load i32, ptr %t1, align 4
  %t38 = icmp sgt i32 %t37, 0
  br i1 %t38, label %land.rhs35, label %land.end36

land.rhs35:
  %t39 = load i32, ptr %t2, align 4
  %t40 = icmp sgt i32 %t39, 0
  br label %land.end36

land.end36:
  %t41 = phi i1 [ false, %entry ], [ %t40, %land.rhs35 ]
  br i1 %t41, label %land.rhs33, label %land.end34

land.rhs33:
  %t42 = load i32, ptr %t3, align 4
  %t43 = icmp sgt i32 %t42, 0
  br label %land.end34

land.end34:
  %t44 = phi i1 [ false, %land.end36 ], [ %t43, %land.rhs33 ]
  %t45 = zext i1 %t44 to i32
  %t46 = add nsw i32 %t32, %t45
  %t47 = trunc i64 3 to i32
  %t48 = add nsw i32 %t46, %t47
  store i32 %t48, ptr %t4, align 4
  br label %return

return:
  %t49 = load i32, ptr %t4, align 4
  ret i32 %t49
}

define internal i32 @_ZN3cm23fo2IJiiiEEEiDpT_(i32 %a0, i32 %a1, i32 %a2) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  %t4 = alloca i32, align 4
  %t5 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  store i32 %a1, ptr %t2, align 4
  store i32 %a2, ptr %t3, align 4
  store i32 0, ptr %t5, align 4
  %t6 = load i32, ptr %t5, align 4
  %t7 = mul nsw i32 %t6, 3
  %t8 = load i32, ptr %t1, align 4
  %t9 = add nsw i32 %t7, %t8
  store i32 %t9, ptr %t5, align 4
  %t10 = load i32, ptr %t5, align 4
  %t11 = load i32, ptr %t5, align 4
  %t12 = mul nsw i32 %t11, 3
  %t13 = load i32, ptr %t2, align 4
  %t14 = add nsw i32 %t12, %t13
  store i32 %t14, ptr %t5, align 4
  %t15 = load i32, ptr %t5, align 4
  %t16 = load i32, ptr %t5, align 4
  %t17 = mul nsw i32 %t16, 3
  %t18 = load i32, ptr %t3, align 4
  %t19 = add nsw i32 %t17, %t18
  store i32 %t19, ptr %t5, align 4
  %t20 = load i32, ptr %t5, align 4
  store i32 %t20, ptr %t4, align 4
  br label %return

return:
  %t21 = load i32, ptr %t4, align 4
  ret i32 %t21
}

define internal i32 @_ZN3cm22c2IiiEEiT_T0_(i32 %a0, i32 %a1) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  store i32 %a1, ptr %t2, align 4
  %t4 = load i32, ptr %t2, align 4
  store i32 %t4, ptr %t1, align 4
  %t5 = load i32, ptr %t1, align 4
  %t6 = load i32, ptr %t1, align 4
  %t7 = add nsw i32 %t6, 1
  store i32 %t7, ptr %t3, align 4
  br label %return

return:
  %t8 = load i32, ptr %t3, align 4
  ret i32 %t8
}

define i32 @_ZN3tt13runEv() {
entry:
  %t1 = alloca i32, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.10, i32 302, i32 102, i32 205, i32 100, i32 102, i32 101, i32 307)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t2 = load i32, ptr %t1, align 4
  ret i32 %t2
}

@.str.10 = private unnamed_addr constant [22 x i8] c"%d %d %d %d %d %d %d\0A\00", align 1
define i32 @_ZN3sl23runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [24 x i8], align 8
  %t4 = alloca [8 x i8], align 4
  %t6 = alloca [12 x i8], align 4
  call void @_ZN3sl21DC2Ev(ptr %t2)
  %t3 = getelementptr inbounds i8, ptr %t2, i64 8
  store i32 8, ptr %t3, align 4
  %t5 = getelementptr inbounds i8, ptr %t2, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t4, ptr %t5, i64 8, i1 false)
  %t7 = getelementptr inbounds i8, ptr %t2, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t6, ptr %t7, i64 8, i1 false)
  %t8 = getelementptr inbounds i8, ptr %t6, i64 8
  store i32 4, ptr %t8, align 4
  %t9 = load i32, ptr %t4, align 4
  %t10 = load i32, ptr %t6, align 4
  %t11 = getelementptr inbounds i8, ptr %t6, i64 8
  %t12 = load i32, ptr %t11, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.1, i32 %t9, i32 %t10, i32 %t12)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t13 = load i32, ptr %t1, align 4
  ret i32 %t13
}

define linkonce_odr void @_ZN3sl21DC2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  call void @_ZN3sl21XC2Ev(ptr %t2)
  %t3 = getelementptr inbounds i8, ptr %t2, i64 8
  call void @_ZN3sl21AC2Ev(ptr %t3)
  %t4 = getelementptr inbounds i8, ptr %t2, i64 16
  store i32 9, ptr %t4, align 4
  br label %return

return:
  ret void
}

define i32 @_ZN3fc13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca float, align 4
  %t4 = alloca i32, align 4
  %t6 = alloca float, align 4
  %t23 = alloca float, align 4
  %t25 = alloca i32, align 4
  %t31 = alloca i32, align 4
  %t49 = alloca double, align 8
  %t3 = sitofp i32 5 to float
  store float %t3, ptr %t2, align 4
  %t5 = sub nsw i32 0, 8
  store i32 %t5, ptr %t4, align 4
  %t7 = load float, ptr %t2, align 4
  %t8 = load i32, ptr %t4, align 4
  %t9 = uitofp i32 %t8 to float
  %t10 = fmul float %t7, %t9
  store float %t10, ptr %t6, align 4
  %t11 = load float, ptr %t6, align 4
  %t12 = call i32 @_ZN3fc12tiIfEEiT_(float %t11)
  %t13 = load float, ptr %t6, align 4
  %t14 = sitofp i32 3 to float
  %t15 = fdiv float %t13, %t14
  %t16 = call i32 @_ZN3fc12tiIfEEiT_(float %t15)
  %t17 = load float, ptr %t6, align 4
  %t18 = call i32 @_ZN3fc12tjIfEEiT_(float %t17)
  %t19 = load float, ptr %t6, align 4
  %t20 = sitofp i32 3 to float
  %t21 = fdiv float %t19, %t20
  %t22 = call i32 @_ZN3fc12tjIfEEiT_(float %t21)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.4, i32 %t12, i32 %t16, i32 %t18, i32 %t22)
  %t24 = load float, ptr %t6, align 4
  store float %t24, ptr %t23, align 4
  %t26 = load float, ptr %t23, align 4
  %t27 = fpext float %t26 to double
  %t28 = fneg double 0x41CDCD6500000000
  %t29 = fcmp ogt double %t27, %t28
  %t30 = zext i1 %t29 to i32
  store i32 %t30, ptr %t25, align 4
  %t32 = load float, ptr %t23, align 4
  %t33 = fpext float %t32 to double
  %t34 = fcmp olt double %t33, 0x41CDCD6500000000
  %t35 = zext i1 %t34 to i32
  store i32 %t35, ptr %t31, align 4
  %t36 = load i32, ptr %t25, align 4
  %t37 = load i32, ptr %t31, align 4
  %t43 = load i32, ptr %t25, align 4
  %t44 = icmp ne i32 %t43, 0
  br i1 %t44, label %land.rhs41, label %land.end42

land.rhs41:
  %t45 = load i32, ptr %t31, align 4
  %t46 = icmp ne i32 %t45, 0
  br label %land.end42

land.end42:
  %t47 = phi i1 [ false, %entry ], [ %t46, %land.rhs41 ]
  br i1 %t47, label %cond.true38, label %cond.false39

cond.true38:
  br label %cond.end40

cond.false39:
  br label %cond.end40

cond.end40:
  %t48 = phi i32 [ 1, %cond.true38 ], [ 2, %cond.false39 ]
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.1, i32 %t36, i32 %t37, i32 %t48)
  %t50 = load float, ptr %t23, align 4
  %t51 = fpext float %t50 to double
  store double %t51, ptr %t49, align 8
  %t52 = load double, ptr %t49, align 8
  %t53 = fcmp olt double %t52, 0x41CDCD6500000000
  %t54 = zext i1 %t53 to i32
  %t55 = load float, ptr %t23, align 4
  %t56 = fpext float %t55 to double
  %t57 = fcmp ogt double 0x41CDCD6500000000, %t56
  %t58 = zext i1 %t57 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.2, i32 %t54, i32 %t58)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t59 = load i32, ptr %t1, align 4
  ret i32 %t59
}

define linkonce_odr i32 @_ZN3fc12tiIfEEiT_(float %a0) {
entry:
  %t1 = alloca float, align 4
  %t2 = alloca i32, align 4
  store float %a0, ptr %t1, align 4
  %t8 = load float, ptr %t1, align 4
  %t9 = fpext float %t8 to double
  %t10 = fneg double 0x41CDCD6500000000
  %t11 = fcmp ogt double %t9, %t10
  br i1 %t11, label %land.rhs6, label %land.end7

land.rhs6:
  %t12 = load float, ptr %t1, align 4
  %t13 = fpext float %t12 to double
  %t14 = fcmp olt double %t13, 0x41CDCD6500000000
  br label %land.end7

land.end7:
  %t15 = phi i1 [ false, %entry ], [ %t14, %land.rhs6 ]
  br i1 %t15, label %cond.true3, label %cond.false4

cond.true3:
  %t16 = load float, ptr %t1, align 4
  %t17 = fptosi float %t16 to i32
  br label %cond.end5

cond.false4:
  br label %cond.end5

cond.end5:
  %t18 = phi i32 [ %t17, %cond.true3 ], [ 7, %cond.false4 ]
  store i32 %t18, ptr %t2, align 4
  br label %return

return:
  %t19 = load i32, ptr %t2, align 4
  ret i32 %t19
}

define linkonce_odr i32 @_ZN3fc12tjIfEEiT_(float %a0) {
entry:
  %t1 = alloca float, align 4
  %t2 = alloca i32, align 4
  store float %a0, ptr %t1, align 4
  %t8 = load float, ptr %t1, align 4
  %t9 = fpext float %t8 to double
  %t10 = fneg double 0x41CDCD6500000000
  %t11 = fcmp ogt double %t9, %t10
  br i1 %t11, label %land.rhs6, label %land.end7

land.rhs6:
  %t12 = load float, ptr %t1, align 4
  %t13 = fpext float %t12 to double
  %t14 = fcmp olt double %t13, 0x41CDCD6500000000
  br label %land.end7

land.end7:
  %t15 = phi i1 [ false, %entry ], [ %t14, %land.rhs6 ]
  br i1 %t15, label %cond.true3, label %cond.false4

cond.true3:
  %t16 = load float, ptr %t1, align 4
  %t17 = fptosi float %t16 to i32
  br label %cond.end5

cond.false4:
  br label %cond.end5

cond.end5:
  %t18 = phi i32 [ %t17, %cond.true3 ], [ 7, %cond.false4 ]
  store i32 %t18, ptr %t2, align 4
  br label %return

return:
  %t19 = load i32, ptr %t2, align 4
  ret i32 %t19
}

define i32 @_ZN3da13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [4 x i8], align 4
  %t4 = alloca ptr, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t2, ptr @__const._ZN3da13runEv.p, i64 4, i1 false)
  %t3 = call ptr @_ZN3da11PadEv(ptr %t2)
  store i32 4, ptr %t3, align 4
  %t5 = call ptr @_ZN3da11PadEv(ptr %t2)
  store ptr %t5, ptr %t4, align 8
  %t6 = load i32, ptr %t2, align 4
  %t7 = load ptr, ptr %t4, align 8
  %t8 = load i32, ptr %t7, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.2, i32 %t6, i32 %t8)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t9 = load i32, ptr %t1, align 4
  ret i32 %t9
}

@__const._ZN3da13runEv.p = private unnamed_addr constant <{ i32 }> <{ i32 3 }>, align 4
define linkonce_odr ptr @_ZN3da11PadEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.34)
  %t4 = load ptr, ptr %t1, align 8
  store ptr %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load ptr, ptr %t2, align 8
  ret ptr %t5
}

define i32 @_ZN3cr11fERKi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11fEOi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11gERKNS_1SE(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11gEONS_1SE(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11hERKPKc(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11hEOPKc(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11kEOKi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11kEOi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11mEi(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11mEl(i64 %a0) {
entry:
  %t1 = alloca i64, align 8
  %t2 = alloca i32, align 4
  store i64 %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11nERKl(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11nEOi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11oERi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr11oERKi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr13runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca [1 x i8], align 1
  %t6 = alloca i32, align 4
  %t7 = alloca [1 x i8], align 1
  %t10 = alloca ptr, align 8
  %t11 = alloca [1 x i8], align 1
  %t14 = alloca [1 x i8], align 1
  %t17 = alloca i32, align 4
  %t18 = alloca [1 x i8], align 1
  %t21 = alloca i32, align 4
  %t22 = alloca [1 x i8], align 1
  %t26 = alloca [1 x i8], align 1
  %t27 = alloca [4 x i8], align 4
  %t28 = alloca i32, align 4
  %t30 = alloca i32, align 4
  %t31 = alloca [1 x i8], align 1
  %t4 = call i32 @_ZNK3cr11XcviEv(ptr %t3)
  store i32 %t4, ptr %t2, align 4
  %t5 = call i32 @_ZN3cr11fEOi(ptr %t2)
  %t8 = call i32 @_ZNK3cr11YcvNS_1SEEv(ptr %t7)
  store i32 %t8, ptr %t6, align 4
  %t9 = call i32 @_ZN3cr11gEONS_1SE(ptr %t6)
  %t12 = call ptr @_ZNK3cr11ZcvPKcEv(ptr %t11)
  store ptr %t12, ptr %t10, align 8
  %t13 = call i32 @_ZN3cr11hEOPKc(ptr %t10)
  %t15 = call i32 @_ZNK3cr11XcviEv(ptr %t14)
  %t16 = call i32 @_ZN3cr11mEi(i32 %t15)
  %t19 = call i32 @_ZNK3cr11XcviEv(ptr %t18)
  store i32 %t19, ptr %t17, align 4
  %t20 = call i32 @_ZN3cr11nEOi(ptr %t17)
  %t23 = call double @_ZNK3cr11DcvdEv(ptr %t22)
  %t24 = fptosi double %t23 to i32
  store i32 %t24, ptr %t21, align 4
  %t25 = call i32 @_ZN3cr11fEOi(ptr %t21)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.8, i32 %t5, i32 %t9, i32 %t13, i32 %t16, i32 %t20, i32 %t25)
  call void @_ZN3cr11VC2Ev(ptr %t27)
  %t29 = call i32 @_ZNK3cr11XcviEv(ptr %t26)
  store i32 %t29, ptr %t28, align 4
  call void @_ZN3cr11V4pushEOi(ptr %t27, ptr %t28)
  %t32 = call i32 @_ZNK3cr11XcviEv(ptr %t31)
  store i32 %t32, ptr %t30, align 4
  call void @_ZN3cr11V4pushEOi(ptr %t27, ptr %t30)
  %t33 = load i32, ptr %t27, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t33)
  call void @_ZN3cr13runINS_1XENS_1REEEvv()
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t34 = load i32, ptr %t1, align 4
  ret i32 %t34
}

define linkonce_odr i32 @_ZNK3cr11XcviEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 4, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define linkonce_odr i32 @_ZNK3cr11YcvNS_1SEEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define linkonce_odr ptr @_ZNK3cr11ZcvPKcEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store ptr @.str.35, ptr %t2, align 8
  br label %return

return:
  %t4 = load ptr, ptr %t2, align 8
  ret ptr %t4
}

define linkonce_odr double @_ZNK3cr11DcvdEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca double, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store double 0x3FF8000000000000, ptr %t2, align 8
  br label %return

return:
  %t4 = load double, ptr %t2, align 8
  ret double %t4
}

define linkonce_odr void @_ZN3cr11VC2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  store i32 0, ptr %t2, align 4
  br label %return

return:
  ret void
}

define linkonce_odr void @_ZN3cr11V4pushEOi(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = add nsw i32 %t5, 10
  store i32 %t6, ptr %t4, align 4
  br label %return

return:
  ret void
}

define linkonce_odr void @_ZN3cr13runINS_1XENS_1REEEvv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [1 x i8], align 1
  %t5 = alloca i32, align 4
  %t6 = alloca [1 x i8], align 1
  %t9 = alloca [1 x i8], align 1
  %t12 = alloca i32, align 4
  %t13 = alloca [1 x i8], align 1
  %t16 = alloca [4 x i8], align 4
  %t19 = alloca [4 x i8], align 4
  %t3 = call i32 @_ZNK3cr11XcviEv(ptr %t2)
  store i32 %t3, ptr %t1, align 4
  %t4 = call i32 @_ZN3cr11fEOi(ptr %t1)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t4)
  %t7 = call i32 @_ZNK3cr11XcviEv(ptr %t6)
  store i32 %t7, ptr %t5, align 4
  %t8 = call i32 @_ZN3cr11kEOi(ptr %t5)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t8)
  %t10 = call i32 @_ZNK3cr11XcviEv(ptr %t9)
  %t11 = call i32 @_ZN3cr11mEi(i32 %t10)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t11)
  %t14 = call i32 @_ZNK3cr11XcviEv(ptr %t13)
  store i32 %t14, ptr %t12, align 4
  %t15 = call i32 @_ZN3cr11nEOi(ptr %t12)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t15)
  call void @llvm.memset.p0.i64(ptr %t16, i8 0, i64 4, i1 false)
  call void @_ZN3cr11RC2Ev(ptr %t16)
  %t17 = call ptr @_ZN3cr11RcvRiEv(ptr %t16)
  %t18 = call i32 @_ZN3cr11oERi(ptr %t17)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t18)
  call void @_ZN3cr11RC2Ev(ptr %t19)
  %t20 = call ptr @_ZN3cr11RcvRiEv(ptr %t19)
  %t21 = call i32 @_ZN3cr11oERi(ptr %t20)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t21)
  %t22 = call ptr @_ZN3cr11RcvRiEv(ptr %t19)
  %t23 = call i32 @_ZN3cr11fERKi(ptr %t22)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t23)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.36)
  br label %return

return:
  ret void
}

define i32 @_ZN3cr22f0ERKi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22f0EOi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22f1ERKl(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22f1EOi(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i64 @_ZN3cr22g2Ev() {
entry:
  %t1 = alloca i64, align 8
  %t2 = alloca [8 x i8], align 8
  %t3 = alloca [4 x i8], align 4
  %t4 = alloca i32, align 4
  %t6 = alloca i32, align 4
  %t7 = alloca i32, align 4
  call void @_ZN3cr22V2IiEC2Ev(ptr %t2)
  call void @llvm.memcpy.p0.p0.i64(ptr %t3, ptr @__const._ZN3cr22g2Ev.a, i64 4, i1 false)
  %t5 = call i32 @_ZNK3cr23At2IiEcviEv(ptr %t3)
  store i32 %t5, ptr %t4, align 4
  call void @_ZN3cr22V2IiE9push_backEOi(ptr %t2, ptr %t4)
  store i32 4, ptr %t6, align 4
  call void @_ZN3cr22V2IiE9push_backEOi(ptr %t2, ptr %t6)
  store i32 5, ptr %t7, align 4
  call void @_ZN3cr22V2IiE9push_backERKi(ptr %t2, ptr %t7)
  %t8 = load i64, ptr %t2, align 8
  store i64 %t8, ptr %t1, align 8
  br label %return

return:
  %t9 = load i64, ptr %t1, align 8
  ret i64 %t9
}

define linkonce_odr void @_ZN3cr22V2IiEC2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  %t3 = sext i32 0 to i64
  store i64 %t3, ptr %t2, align 8
  br label %return

return:
  ret void
}

@__const._ZN3cr22g2Ev.a = private unnamed_addr constant <{ i32 }> <{ i32 3 }>, align 4
define linkonce_odr void @_ZN3cr22V2IiE9push_backEOi(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i64, ptr %t4, align 8
  %t6 = sext i32 100 to i64
  %t7 = mul nsw i64 %t5, %t6
  %t8 = load ptr, ptr %t2, align 8
  %t9 = load i32, ptr %t8, align 4
  %t10 = sext i32 %t9 to i64
  %t11 = add nsw i64 %t7, %t10
  %t12 = load ptr, ptr %t1, align 8
  store i64 %t11, ptr %t12, align 8
  br label %return

return:
  ret void
}

define linkonce_odr i32 @_ZNK3cr23At2IiEcviEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t4, align 4
  store i32 %t5, ptr %t2, align 4
  br label %return

return:
  %t6 = load i32, ptr %t2, align 4
  ret i32 %t6
}

define linkonce_odr void @_ZN3cr22V2IiE9push_backERKi(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i64, ptr %t4, align 8
  %t6 = sext i32 10 to i64
  %t7 = mul nsw i64 %t5, %t6
  %t8 = load ptr, ptr %t2, align 8
  %t9 = load i32, ptr %t8, align 4
  %t10 = sext i32 %t9 to i64
  %t11 = add nsw i64 %t7, %t10
  %t12 = load ptr, ptr %t1, align 8
  store i64 %t11, ptr %t12, align 8
  br label %return

return:
  ret void
}

define i32 @_ZN3cr22f3ERKNS_2S3E(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22f3EONS_2S3E(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i64 @_ZN3cr22g3Ev() {
entry:
  %t1 = alloca i64, align 8
  %t2 = alloca [1 x i8], align 1
  %t3 = alloca [4 x i8], align 4
  %t5 = alloca [16 x i8], align 8
  %t8 = alloca [4 x i8], align 4
  %t4 = call i32 @_ZNK3cr22Y3cvNS_2S3EEv(ptr %t2)
  store i32 %t4, ptr %t5, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t3, ptr %t5, i64 4, i1 false)
  %t6 = call i32 @_ZN3cr22f3EONS_2S3E(ptr %t3)
  %t7 = mul nsw i32 %t6, 10
  call void @_ZN3cr22S3C2EPKc(ptr %t8, ptr @.str.11)
  %t9 = call i32 @_ZN3cr22f3EONS_2S3E(ptr %t8)
  %t10 = add nsw i32 %t7, %t9
  %t11 = sext i32 %t10 to i64
  store i64 %t11, ptr %t1, align 8
  br label %return

return:
  %t12 = load i64, ptr %t1, align 8
  ret i64 %t12
}

define linkonce_odr i32 @_ZNK3cr22Y3cvNS_2S3EEv(ptr %a0) {
entry:
  %t1 = alloca [4 x i8], align 4
  %t2 = alloca ptr, align 8
  %t4 = alloca [16 x i8], align 8
  store ptr %a0, ptr %t2, align 8
  %t3 = load ptr, ptr %t2, align 8
  call void @_ZN3cr22S3C2EPKc(ptr %t1, ptr @.str.37)
  br label %return

return:
  call void @llvm.memcpy.p0.p0.i64(ptr %t4, ptr %t1, i64 4, i1 false)
  %t5 = load i32, ptr %t4, align 8
  ret i32 %t5
}

define linkonce_odr void @_ZN3cr22S3C2EPKc(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 1, ptr %t3, align 4
  br label %return

return:
  ret void
}

@.str.11 = private unnamed_addr constant [2 x i8] c"b\00", align 1
define i32 @_ZN3cr22f4ERKNS_2E4E(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22f4EONS_2E4E(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22f5ERKPKc(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22f5EOPKc(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define i32 @_ZN3cr22g6Ev() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca [4 x i8], align 4
  %t3 = alloca i8, align 1
  %t4 = alloca [1 x i8], align 1
  call void @_ZN3cr22V6C2Ev(ptr %t2)
  store i8 1, ptr %t4, align 1
  %t5 = call i1 @_ZNK3cr22Y6cvbEv(ptr %t4)
  %t6 = zext i1 %t5 to i8
  store i8 %t6, ptr %t3, align 1
  call void @_ZN3cr22V69push_backEOb(ptr %t2, ptr %t3)
  %t7 = load i32, ptr %t2, align 4
  store i32 %t7, ptr %t1, align 4
  br label %return

return:
  %t8 = load i32, ptr %t1, align 4
  ret i32 %t8
}

define linkonce_odr void @_ZN3cr22V6C2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  store i32 0, ptr %t2, align 4
  br label %return

return:
  ret void
}

define linkonce_odr void @_ZN3cr22V69push_backEOb(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t2, align 8
  %t5 = load i8, ptr %t4, align 1
  %t6 = trunc i8 %t5 to i1
  %t7 = zext i1 %t6 to i32
  %t8 = add nsw i32 10, %t7
  %t9 = load ptr, ptr %t1, align 8
  %t10 = load i32, ptr %t9, align 4
  %t11 = add nsw i32 %t10, %t8
  store i32 %t11, ptr %t9, align 4
  br label %return

return:
  ret void
}

define linkonce_odr i1 @_ZNK3cr22Y6cvbEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i8, align 1
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i8, ptr %t4, align 1
  %t6 = trunc i8 %t5 to i1
  %t7 = zext i1 %t6 to i8
  store i8 %t7, ptr %t2, align 1
  br label %return

return:
  %t8 = load i8, ptr %t2, align 1
  %t9 = trunc i8 %t8 to i1
  ret i1 %t9
}

define i32 @_ZN3cr23runEv() {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca [1 x i8], align 1
  %t6 = alloca i32, align 4
  %t7 = alloca [1 x i8], align 1
  %t14 = alloca i32, align 4
  %t15 = alloca [1 x i8], align 1
  %t18 = alloca ptr, align 8
  %t19 = alloca [1 x i8], align 1
  %t4 = call i32 @_ZNK3cr22X0cviEv(ptr %t3)
  store i32 %t4, ptr %t2, align 4
  %t5 = call i32 @_ZN3cr22f0EOi(ptr %t2)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t5)
  %t8 = call i32 @_ZNK3cr22X1cviEv(ptr %t7)
  store i32 %t8, ptr %t6, align 4
  %t9 = call i32 @_ZN3cr22f1EOi(ptr %t6)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t9)
  %t10 = call i64 @_ZN3cr22g2Ev()
  %t11 = trunc i64 %t10 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t11)
  %t12 = call i64 @_ZN3cr22g3Ev()
  %t13 = trunc i64 %t12 to i32
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t13)
  %t16 = call i32 @_ZNK3cr22Y4cvNS_2E4EEv(ptr %t15)
  store i32 %t16, ptr %t14, align 4
  %t17 = call i32 @_ZN3cr22f4EONS_2E4E(ptr %t14)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t17)
  %t20 = call ptr @_ZNK3cr22Y5cvPKcEv(ptr %t19)
  store ptr %t20, ptr %t18, align 8
  %t21 = call i32 @_ZN3cr22f5EOPKc(ptr %t18)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t21)
  %t22 = call i32 @_ZN3cr22g6Ev()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str, i32 %t22)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t23 = load i32, ptr %t1, align 4
  ret i32 %t23
}

define linkonce_odr i32 @_ZNK3cr22X0cviEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 4, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define linkonce_odr i32 @_ZNK3cr22X1cviEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 4, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define linkonce_odr i32 @_ZNK3cr22Y4cvNS_2E4EEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define linkonce_odr ptr @_ZNK3cr22Y5cvPKcEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store ptr @.str.37, ptr %t2, align 8
  br label %return

return:
  %t4 = load ptr, ptr %t2, align 8
  ret ptr %t4
}

define i32 @_ZN3se13runEv() {
entry:
  %t1 = alloca i32, align 4
  call void @_ZN3se13runIiNS_1OEEEvT_(i32 3)
  store i32 0, ptr %t1, align 4
  br label %return

return:
  %t2 = load i32, ptr %t1, align 4
  ret i32 %t2
}

define internal void @_ZN3se13runIiNS_1OEEEvT_(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  %t3 = alloca [12 x i8], align 4
  %t7 = alloca [8 x i8], align 4
  %t10 = alloca [16 x i8], align 8
  %t15 = alloca [8 x i8], align 4
  %t18 = alloca [8 x i8], align 4
  store i32 %a0, ptr %t1, align 4
  store i32 0, ptr %t2, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  store i32 0, ptr %t3, align 4
  %t4 = getelementptr inbounds i8, ptr %t3, i64 4
  store i32 1, ptr %t4, align 4
  %t5 = getelementptr inbounds i8, ptr %t3, i64 8
  store i32 0, ptr %t5, align 4
  %t6 = call i32 @_ZN3se11O1gERA3_Ki(ptr %t3)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t6)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  store i32 0, ptr %t7, align 4
  %t8 = getelementptr inbounds i8, ptr %t7, i64 4
  call void @llvm.memset.p0.i64(ptr %t8, i8 0, i64 4, i1 false)
  %t9 = call i32 @_ZN3se11O1hERA2_KNS_1SE(ptr %t7)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t9)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  %t11 = sext i32 1 to i64
  store i64 %t11, ptr %t10, align 8
  %t12 = getelementptr inbounds i8, ptr %t10, i64 8
  %t13 = sext i32 2 to i64
  store i64 %t13, ptr %t12, align 8
  %t14 = call i32 @_ZN3se11O1kERA2_Kl(ptr %t10)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t14)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  store i32 1, ptr %t15, align 4
  %t16 = getelementptr inbounds i8, ptr %t15, i64 4
  store i32 2, ptr %t16, align 4
  %t17 = call i32 @_ZN3se11O1mERA2_KNS_1PE(ptr %t15)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t17)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  store i32 1, ptr %t18, align 4
  %t19 = getelementptr inbounds i8, ptr %t18, i64 4
  call void @llvm.memset.p0.i64(ptr %t19, i8 0, i64 4, i1 false)
  %t20 = call i32 @_ZN3se11O1mERA2_KNS_1PE(ptr %t18)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t20)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.38)
  %t21 = call i32 @_ZN3se11O1nEi(i32 1)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.7, i32 %t21)
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.36)
  br label %return

return:
  ret void
}

define i32 @main() {
entry:
  %t1 = alloca i32, align 4
  %t22 = alloca i64, align 8
  %t23 = alloca i32, align 4
  store i32 0, ptr %t1, align 4
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.12)
  %t2 = call i32 @_ZN3bf13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.13)
  %t3 = call i32 @_ZN3dg13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.14)
  %t4 = call i32 @_ZN3bi23runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.15)
  %t5 = call i32 @_ZN3op53runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.16)
  %t6 = call i32 @_ZN3op63runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.17)
  %t7 = call i32 @_ZN3mp13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.18)
  %t8 = call i32 @_ZN3bc93runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.19)
  %t9 = call i32 @_ZN3pk93runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.20)
  %t10 = call i32 @_ZN3bd33runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.21)
  %t11 = call i32 @_ZN3va23runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.22)
  %t12 = call i32 @_ZN3cv13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.23)
  %t13 = call i32 @_ZN3uc13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.24)
  %t14 = call i32 @_ZN3cm23runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.25)
  %t15 = call i32 @_ZN3tt13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.26)
  %t16 = call i32 @_ZN3sl23runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.27)
  %t17 = call i32 @_ZN3fc13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.28)
  %t18 = call i32 @_ZN3da13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.29)
  %t19 = call i32 @_ZN3cr13runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.30)
  %t20 = call i32 @_ZN3cr23runEv()
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.31)
  %t21 = call i32 @_ZN3se13runEv()
  store i64 -3750763034362895579, ptr %t22, align 8
  store i32 0, ptr %t23, align 4
  br label %for.cond24

for.cond24:
  %t28 = load i32, ptr %t23, align 4
  %t29 = icmp slt i32 %t28, 9
  br i1 %t29, label %for.body25, label %for.end27

for.body25:
  %t30 = load i64, ptr %t22, align 8
  %t31 = load i32, ptr %t23, align 4
  %t32 = zext i32 %t31 to i64
  %t33 = xor i64 %t30, %t32
  %t34 = mul i64 %t33, 1099511628211
  store i64 %t34, ptr %t22, align 8
  br label %for.inc26

for.inc26:
  %t35 = load i32, ptr %t23, align 4
  %t36 = add nsw i32 %t35, 1
  store i32 %t36, ptr %t23, align 4
  br label %for.cond24

for.end27:
  %t37 = load i64, ptr %t22, align 8
  call void (ptr, ...) @_ZL3outPKcz(ptr @.str.32, i64 %t37)
  br label %return

return:
  %t38 = load i32, ptr %t1, align 4
  ret i32 %t38
}

@.str.12 = private unnamed_addr constant [5 x i8] c"bf1\0A\00", align 1
@.str.13 = private unnamed_addr constant [5 x i8] c"dg1\0A\00", align 1
@.str.14 = private unnamed_addr constant [5 x i8] c"bi2\0A\00", align 1
@.str.15 = private unnamed_addr constant [5 x i8] c"op5\0A\00", align 1
@.str.16 = private unnamed_addr constant [5 x i8] c"op6\0A\00", align 1
@.str.17 = private unnamed_addr constant [5 x i8] c"mp1\0A\00", align 1
@.str.18 = private unnamed_addr constant [5 x i8] c"bc9\0A\00", align 1
@.str.19 = private unnamed_addr constant [5 x i8] c"pk9\0A\00", align 1
@.str.20 = private unnamed_addr constant [5 x i8] c"bd3\0A\00", align 1
@.str.21 = private unnamed_addr constant [5 x i8] c"va2\0A\00", align 1
@.str.22 = private unnamed_addr constant [5 x i8] c"cv1\0A\00", align 1
@.str.23 = private unnamed_addr constant [5 x i8] c"uc1\0A\00", align 1
@.str.24 = private unnamed_addr constant [5 x i8] c"cm2\0A\00", align 1
@.str.25 = private unnamed_addr constant [5 x i8] c"tt1\0A\00", align 1
@.str.26 = private unnamed_addr constant [5 x i8] c"sl2\0A\00", align 1
@.str.27 = private unnamed_addr constant [5 x i8] c"fc1\0A\00", align 1
@.str.28 = private unnamed_addr constant [5 x i8] c"da1\0A\00", align 1
@.str.29 = private unnamed_addr constant [5 x i8] c"cr1\0A\00", align 1
@.str.30 = private unnamed_addr constant [5 x i8] c"cr2\0A\00", align 1
@.str.31 = private unnamed_addr constant [5 x i8] c"se1\0A\00", align 1
@.str.32 = private unnamed_addr constant [4 x i8] c"%x\0A\00", align 1
declare void @llvm.va_start.p0(ptr) nounwind
define internal void @_ZZL3outPKczENK3$_0clEyji(ptr %a0, i64 %a1, i32 %a2, i32 %a3) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i64, align 8
  %t3 = alloca i32, align 4
  %t4 = alloca i32, align 4
  %t6 = alloca [24 x i8], align 1
  %t7 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i64 %a1, ptr %t2, align 8
  store i32 %a2, ptr %t3, align 4
  store i32 %a3, ptr %t4, align 4
  %t5 = load ptr, ptr %t1, align 8
  store i32 0, ptr %t7, align 4
  br label %do.body8

do.body8:
  %t11 = load i64, ptr %t2, align 8
  %t12 = load i32, ptr %t3, align 4
  %t13 = zext i32 %t12 to i64
  %t14 = urem i64 %t11, %t13
  %t15 = getelementptr inbounds i8, ptr @.str.33, i64 %t14
  %t16 = load i8, ptr %t15, align 1
  %t17 = load i32, ptr %t7, align 4
  %t18 = add nsw i32 %t17, 1
  store i32 %t18, ptr %t7, align 4
  %t19 = sext i32 %t17 to i64
  %t20 = getelementptr inbounds i8, ptr %t6, i64 %t19
  store i8 %t16, ptr %t20, align 1
  br label %do.cond9

do.cond9:
  %t23 = load i32, ptr %t3, align 4
  %t24 = zext i32 %t23 to i64
  %t25 = load i64, ptr %t2, align 8
  %t26 = udiv i64 %t25, %t24
  store i64 %t26, ptr %t2, align 8
  %t27 = load i64, ptr %t2, align 8
  %t28 = icmp ne i64 %t27, 0
  br i1 %t28, label %lor.end22, label %lor.rhs21

lor.rhs21:
  %t29 = load i32, ptr %t7, align 4
  %t30 = load i32, ptr %t4, align 4
  %t31 = icmp slt i32 %t29, %t30
  br label %lor.end22

lor.end22:
  %t32 = phi i1 [ true, %do.cond9 ], [ %t31, %lor.rhs21 ]
  br i1 %t32, label %do.body8, label %do.end10

do.end10:
  br label %while.cond33

while.cond33:
  %t36 = load i32, ptr %t7, align 4
  %t37 = icmp ne i32 %t36, 0
  br i1 %t37, label %while.body34, label %while.end35

while.body34:
  %t38 = load i32, ptr %t7, align 4
  %t39 = sub nsw i32 %t38, 1
  store i32 %t39, ptr %t7, align 4
  %t40 = load i32, ptr %t7, align 4
  %t41 = sext i32 %t40 to i64
  %t42 = getelementptr inbounds i8, ptr %t6, i64 %t41
  %t43 = load i8, ptr %t42, align 1
  %t44 = load ptr, ptr %t1, align 8
  %t45 = load ptr, ptr %t44, align 8
  %t46 = load ptr, ptr %t1, align 8
  %t47 = getelementptr inbounds i8, ptr %t46, i64 8
  %t48 = load ptr, ptr %t47, align 8
  %t49 = load i32, ptr %t48, align 4
  %t50 = add nsw i32 %t49, 1
  store i32 %t50, ptr %t48, align 4
  %t51 = sext i32 %t49 to i64
  %t52 = getelementptr inbounds i8, ptr %t45, i64 %t51
  store i8 %t43, ptr %t52, align 1
  br label %while.cond33

while.end35:
  br label %return

return:
  ret void
}

declare void @llvm.va_end.p0(ptr) nounwind
declare i64 @write(i32, ptr, i64)
@.str.33 = private unnamed_addr constant [17 x i8] c"0123456789abcdef\00", align 1
define linkonce_odr void @_ZN3bi21CC2ERKS0_(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t2, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = add nsw i32 %t5, 1
  store i32 %t6, ptr %t3, align 4
  br label %return

return:
  ret void
}

@__const._ZN3pk91fIJEEEiDpT_.l = private unnamed_addr constant <{ [1 x i8] }> <{ [1 x i8] zeroinitializer }>, align 1
@__const._ZN3pk91fIJEEEiDpT_.r = private unnamed_addr constant <{ [1 x i8] }> <{ [1 x i8] zeroinitializer }>, align 1
@__const._ZN3pk91fIJEEEiDpT_.a = private unnamed_addr constant <{ [1 x i8] }> <{ [1 x i8] zeroinitializer }>, align 1
@__const._ZN3pk91fIJEEEiDpT_.s = private unnamed_addr constant <{ [1 x i8] }> <{ [1 x i8] zeroinitializer }>, align 1
@__const._ZN3pk91fIJEEEiDpT_.h = private unnamed_addr constant <{ i32 }> <{ i32 3 }>, align 4
define internal i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_0clEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t2, align 4
  store i32 %t5, ptr %t3, align 4
  br label %return

return:
  %t6 = load i32, ptr %t3, align 4
  ret i32 %t6
}

define internal i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_1clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 0, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define internal i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_2clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define internal i64 @_ZZN3pk91fIJEEEiDpT_EN3$_3clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i64, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = add i64 0, 0
  store i64 %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load i64, ptr %t2, align 8
  ret i64 %t5
}

define internal i32 @_ZZN3pk91fIJEEEiDpT_ENK3$_4clIZNS0_IJEEEiS2_E3$_5EEDaS1_(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca [1 x i8], align 1
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load ptr, ptr %t1, align 8
  %t6 = load i32, ptr %t5, align 4
  store i32 %t6, ptr %t3, align 4
  br label %return

return:
  %t7 = load i32, ptr %t3, align 4
  ret i32 %t7
}

define linkonce_odr void @_ZN3pk91CC2ERKS0_(ptr %a0, ptr %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  store ptr %a1, ptr %t2, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t2, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = add nsw i32 %t5, 1
  store i32 %t6, ptr %t3, align 4
  br label %return

return:
  ret void
}

define internal i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_0clEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t2, align 4
  %t6 = load ptr, ptr %t1, align 8
  %t7 = load i32, ptr %t6, align 4
  %t8 = call i32 @_ZN3pk93valEi(i32 %t7)
  %t9 = add nsw i32 %t5, %t8
  %t10 = load ptr, ptr %t1, align 8
  %t11 = getelementptr inbounds i8, ptr %t10, i64 4
  %t12 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t11)
  %t13 = add nsw i32 %t9, %t12
  store i32 %t13, ptr %t3, align 4
  br label %return

return:
  %t14 = load i32, ptr %t3, align 4
  ret i32 %t14
}

define internal i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_1clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load ptr, ptr %t4, align 8
  %t6 = load i32, ptr %t5, align 4
  %t7 = load ptr, ptr %t1, align 8
  %t8 = load ptr, ptr %t7, align 8
  store i32 %t6, ptr %t8, align 4
  %t9 = load i32, ptr %t8, align 4
  %t10 = load ptr, ptr %t1, align 8
  %t11 = getelementptr inbounds i8, ptr %t10, i64 8
  %t12 = load ptr, ptr %t11, align 8
  %t13 = load ptr, ptr %t1, align 8
  %t14 = getelementptr inbounds i8, ptr %t13, i64 8
  %t15 = load ptr, ptr %t14, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t15, ptr %t12, i64 4, i1 false)
  %t16 = load ptr, ptr %t1, align 8
  %t17 = load ptr, ptr %t16, align 8
  %t18 = load i32, ptr %t17, align 4
  %t19 = call i32 @_ZN3pk93valEi(i32 %t18)
  %t20 = add nsw i32 0, %t19
  %t21 = load ptr, ptr %t1, align 8
  %t22 = getelementptr inbounds i8, ptr %t21, i64 8
  %t23 = load ptr, ptr %t22, align 8
  %t24 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t23)
  %t25 = add nsw i32 %t20, %t24
  store i32 %t25, ptr %t2, align 4
  br label %return

return:
  %t26 = load i32, ptr %t2, align 4
  ret i32 %t26
}

define internal i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_2clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = call i32 @_ZN3pk93valEi(i32 %t5)
  %t7 = add nsw i32 1, %t6
  %t8 = load ptr, ptr %t1, align 8
  %t9 = getelementptr inbounds i8, ptr %t8, i64 4
  %t10 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t9)
  %t11 = add nsw i32 %t7, %t10
  store i32 %t11, ptr %t2, align 4
  br label %return

return:
  %t12 = load i32, ptr %t2, align 4
  ret i32 %t12
}

define internal i64 @_ZZN3pk91fIJiNS_1CEEEEiDpT_EN3$_3clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i64, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = add i64 2, 2
  store i64 %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load i64, ptr %t2, align 8
  ret i64 %t5
}

define internal i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_4clIZNS0_IJiS1_EEEiS3_E3$_5EEDaS2_(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca [1 x i8], align 1
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load ptr, ptr %t1, align 8
  %t6 = load i32, ptr %t5, align 4
  %t7 = load ptr, ptr %t1, align 8
  %t8 = getelementptr inbounds i8, ptr %t7, i64 4
  %t9 = load i32, ptr %t8, align 4
  %t10 = call i32 @_ZN3pk93valEi(i32 %t9)
  %t11 = call i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_5clEi(ptr %t2, i32 %t10)
  %t12 = add nsw i32 %t6, %t11
  %t13 = load ptr, ptr %t1, align 8
  %t14 = getelementptr inbounds i8, ptr %t13, i64 8
  %t15 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t14)
  %t16 = call i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_5clEi(ptr %t2, i32 %t15)
  %t17 = add nsw i32 %t12, %t16
  store i32 %t17, ptr %t3, align 4
  br label %return

return:
  %t18 = load i32, ptr %t3, align 4
  ret i32 %t18
}

define internal i32 @_ZN3pk93valEi(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  %t3 = load i32, ptr %t1, align 4
  store i32 %t3, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define internal i32 @_ZN3pk93valERKNS_1CE(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load i32, ptr %t3, align 4
  store i32 %t4, ptr %t2, align 4
  br label %return

return:
  %t5 = load i32, ptr %t2, align 4
  ret i32 %t5
}

define internal i32 @_ZZN3pk91fIJiNS_1CEEEEiDpT_ENK3$_5clEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t2, align 4
  %t6 = mul nsw i32 %t5, 2
  store i32 %t6, ptr %t3, align 4
  br label %return

return:
  %t7 = load i32, ptr %t3, align 4
  ret i32 %t7
}

define internal i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_0clEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t2, align 4
  %t6 = load ptr, ptr %t1, align 8
  %t7 = load i32, ptr %t6, align 4
  %t8 = call i32 @_ZN3pk93valEi(i32 %t7)
  %t9 = add nsw i32 %t5, %t8
  %t10 = load ptr, ptr %t1, align 8
  %t11 = getelementptr inbounds i8, ptr %t10, i64 4
  %t12 = load i32, ptr %t11, align 4
  %t13 = call i32 @_ZN3pk93valEi(i32 %t12)
  %t14 = add nsw i32 %t9, %t13
  %t15 = load ptr, ptr %t1, align 8
  %t16 = getelementptr inbounds i8, ptr %t15, i64 8
  %t17 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t16)
  %t18 = add nsw i32 %t14, %t17
  store i32 %t18, ptr %t3, align 4
  br label %return

return:
  %t19 = load i32, ptr %t3, align 4
  ret i32 %t19
}

define internal i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_1clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load ptr, ptr %t4, align 8
  %t6 = load i32, ptr %t5, align 4
  %t7 = load ptr, ptr %t1, align 8
  %t8 = load ptr, ptr %t7, align 8
  store i32 %t6, ptr %t8, align 4
  %t9 = load i32, ptr %t8, align 4
  %t10 = load ptr, ptr %t1, align 8
  %t11 = getelementptr inbounds i8, ptr %t10, i64 8
  %t12 = load ptr, ptr %t11, align 8
  %t13 = load i32, ptr %t12, align 4
  %t14 = load ptr, ptr %t1, align 8
  %t15 = getelementptr inbounds i8, ptr %t14, i64 8
  %t16 = load ptr, ptr %t15, align 8
  store i32 %t13, ptr %t16, align 4
  %t17 = load i32, ptr %t16, align 4
  %t18 = load ptr, ptr %t1, align 8
  %t19 = getelementptr inbounds i8, ptr %t18, i64 16
  %t20 = load ptr, ptr %t19, align 8
  %t21 = load ptr, ptr %t1, align 8
  %t22 = getelementptr inbounds i8, ptr %t21, i64 16
  %t23 = load ptr, ptr %t22, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr %t23, ptr %t20, i64 4, i1 false)
  %t24 = load ptr, ptr %t1, align 8
  %t25 = load ptr, ptr %t24, align 8
  %t26 = load i32, ptr %t25, align 4
  %t27 = call i32 @_ZN3pk93valEi(i32 %t26)
  %t28 = add nsw i32 0, %t27
  %t29 = load ptr, ptr %t1, align 8
  %t30 = getelementptr inbounds i8, ptr %t29, i64 8
  %t31 = load ptr, ptr %t30, align 8
  %t32 = load i32, ptr %t31, align 4
  %t33 = call i32 @_ZN3pk93valEi(i32 %t32)
  %t34 = add nsw i32 %t28, %t33
  %t35 = load ptr, ptr %t1, align 8
  %t36 = getelementptr inbounds i8, ptr %t35, i64 16
  %t37 = load ptr, ptr %t36, align 8
  %t38 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t37)
  %t39 = add nsw i32 %t34, %t38
  store i32 %t39, ptr %t2, align 4
  br label %return

return:
  %t40 = load i32, ptr %t2, align 4
  ret i32 %t40
}

define internal i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_2clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t4, align 4
  %t6 = call i32 @_ZN3pk93valEi(i32 %t5)
  %t7 = add nsw i32 1, %t6
  %t8 = load ptr, ptr %t1, align 8
  %t9 = getelementptr inbounds i8, ptr %t8, i64 4
  %t10 = load i32, ptr %t9, align 4
  %t11 = call i32 @_ZN3pk93valEi(i32 %t10)
  %t12 = add nsw i32 %t7, %t11
  %t13 = load ptr, ptr %t1, align 8
  %t14 = getelementptr inbounds i8, ptr %t13, i64 8
  %t15 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t14)
  %t16 = add nsw i32 %t12, %t15
  store i32 %t16, ptr %t2, align 4
  br label %return

return:
  %t17 = load i32, ptr %t2, align 4
  ret i32 %t17
}

define internal i64 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_EN3$_3clEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i64, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = add i64 3, 3
  store i64 %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load i64, ptr %t2, align 8
  ret i64 %t5
}

define internal i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_4clIZNS0_IJiiS1_EEEiS3_E3$_5EEDaS2_(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca [1 x i8], align 1
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load ptr, ptr %t1, align 8
  %t6 = load i32, ptr %t5, align 4
  %t7 = load ptr, ptr %t1, align 8
  %t8 = getelementptr inbounds i8, ptr %t7, i64 4
  %t9 = load i32, ptr %t8, align 4
  %t10 = call i32 @_ZN3pk93valEi(i32 %t9)
  %t11 = call i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_5clEi(ptr %t2, i32 %t10)
  %t12 = add nsw i32 %t6, %t11
  %t13 = load ptr, ptr %t1, align 8
  %t14 = getelementptr inbounds i8, ptr %t13, i64 8
  %t15 = load i32, ptr %t14, align 4
  %t16 = call i32 @_ZN3pk93valEi(i32 %t15)
  %t17 = call i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_5clEi(ptr %t2, i32 %t16)
  %t18 = add nsw i32 %t12, %t17
  %t19 = load ptr, ptr %t1, align 8
  %t20 = getelementptr inbounds i8, ptr %t19, i64 12
  %t21 = call i32 @_ZN3pk93valERKNS_1CE(ptr %t20)
  %t22 = call i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_5clEi(ptr %t2, i32 %t21)
  %t23 = add nsw i32 %t18, %t22
  store i32 %t23, ptr %t3, align 4
  br label %return

return:
  %t24 = load i32, ptr %t3, align 4
  ret i32 %t24
}

define internal i32 @_ZZN3pk91fIJiiNS_1CEEEEiDpT_ENK3$_5clEi(ptr %a0, i32 %a1) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  %t3 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 %a1, ptr %t2, align 4
  %t4 = load ptr, ptr %t1, align 8
  %t5 = load i32, ptr %t2, align 4
  %t6 = mul nsw i32 %t5, 2
  store i32 %t6, ptr %t3, align 4
  br label %return

return:
  %t7 = load i32, ptr %t3, align 4
  ret i32 %t7
}

@_ZZN3uc11PcvPNS_1DEEvE1d = linkonce_odr global [1 x i8] zeroinitializer, align 1
define internal i32 @_ZN3cm22v1IiEEiT_(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  %t3 = load i32, ptr %t1, align 4
  store i32 %t3, ptr %t2, align 4
  br label %return

return:
  %t4 = load i32, ptr %t2, align 4
  ret i32 %t4
}

define linkonce_odr void @_ZN3sl21XC2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  %t3 = sext i32 77 to i64
  store i64 %t3, ptr %t2, align 8
  br label %return

return:
  ret void
}

define linkonce_odr void @_ZN3sl21AC2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  store i32 5, ptr %t2, align 4
  %t3 = getelementptr inbounds i8, ptr %t2, i64 4
  store i32 6, ptr %t3, align 4
  br label %return

return:
  ret void
}

@.str.34 = private unnamed_addr constant [3 x i8] c"& \00", align 1
@.str.35 = private unnamed_addr constant [2 x i8] c"z\00", align 1
define linkonce_odr void @_ZN3cr11RC2Ev(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t2 = load ptr, ptr %t1, align 8
  store i32 5, ptr %t2, align 4
  br label %return

return:
  ret void
}

define linkonce_odr ptr @_ZN3cr11RcvRiEv(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca ptr, align 8
  store ptr %a0, ptr %t1, align 8
  %t3 = load ptr, ptr %t1, align 8
  %t4 = load ptr, ptr %t1, align 8
  store ptr %t4, ptr %t2, align 8
  br label %return

return:
  %t5 = load ptr, ptr %t2, align 8
  ret ptr %t5
}

@.str.36 = private unnamed_addr constant [2 x i8] c"\0A\00", align 1
@.str.37 = private unnamed_addr constant [2 x i8] c"a\00", align 1
@.str.38 = private unnamed_addr constant [3 x i8] c"- \00", align 1
define linkonce_odr i32 @_ZN3se11O1gERA3_Ki(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 1, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define linkonce_odr i32 @_ZN3se11O1hERA2_KNS_1SE(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 2, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define linkonce_odr i32 @_ZN3se11O1kERA2_Kl(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 3, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define linkonce_odr i32 @_ZN3se11O1mERA2_KNS_1PE(ptr %a0) {
entry:
  %t1 = alloca ptr, align 8
  %t2 = alloca i32, align 4
  store ptr %a0, ptr %t1, align 8
  store i32 4, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

define linkonce_odr i32 @_ZN3se11O1nEi(i32 %a0) {
entry:
  %t1 = alloca i32, align 4
  %t2 = alloca i32, align 4
  store i32 %a0, ptr %t1, align 4
  store i32 5, ptr %t2, align 4
  br label %return

return:
  %t3 = load i32, ptr %t2, align 4
  ret i32 %t3
}

