; A va_list of AArch64's procedure call standard (llvm-ordinary-1225: 35-varargs.c at arm64's -O3; the round's programs): clang
; expands va_arg inline over %struct.__va_list { stack, gr_top, vr_top, gr_offs, vr_offs }, reading gr_offs at 24 and gr_top at 8.
; ci's va_start writes x86-64's 24 bytes, so the IR would read bytes nobody wrote. The composed road refused it (target: "a va_list
; of aarch64-... : ci's is x86-64's", since llvm-real-1223), but the direct emission took it, and each of its runs ended by a fault
; in sum_ints. Both refuse it now by the same rule: bin/core-kernel llvm-direct requires direct/target. On AArch64 its output would be
;   sum 6
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i8:8:32-i16:16:32-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "aarch64-unknown-linux-gnu"

%struct.__va_list = type { ptr, ptr, ptr, i32, i32 }

@.s = private constant [8 x i8] c"sum %d\0A\00"

declare i32 @printf(ptr, ...)
declare void @llvm.va_start.p0(ptr)
declare void @llvm.va_end.p0(ptr)

define i32 @sum_ints(i32 %n, ...) {
entry:
  %ap = alloca %struct.__va_list, align 8
  call void @llvm.va_start.p0(ptr %ap)
  %gr_offs_p = getelementptr inbounds i8, ptr %ap, i64 24
  %reg_top_p = getelementptr inbounds i8, ptr %ap, i64 8
  br label %loop

loop:
  %i = phi i32 [ 0, %entry ], [ %i1, %next ]
  %s = phi i32 [ 0, %entry ], [ %s1, %next ]
  %done = icmp eq i32 %i, %n
  br i1 %done, label %exit, label %body

body:
  %offs = load i32, ptr %gr_offs_p, align 8
  %inreg = icmp slt i32 %offs, 0
  br i1 %inreg, label %reg, label %stack

reg:
  %offs8 = add i32 %offs, 8
  store i32 %offs8, ptr %gr_offs_p, align 8
  %top = load ptr, ptr %reg_top_p, align 8
  %o64 = sext i32 %offs to i64
  %ra = getelementptr inbounds i8, ptr %top, i64 %o64
  br label %next

stack:
  %sp = load ptr, ptr %ap, align 8
  %sp8 = getelementptr inbounds i8, ptr %sp, i64 8
  store ptr %sp8, ptr %ap, align 8
  br label %next

next:
  %a = phi ptr [ %ra, %reg ], [ %sp, %stack ]
  %v = load i32, ptr %a, align 4
  %s1 = add i32 %s, %v
  %i1 = add i32 %i, 1
  br label %loop

exit:
  call void @llvm.va_end.p0(ptr %ap)
  ret i32 %s
}

define i32 @main() {
  %r = call i32 (i32, ...) @sum_ints(i32 3, i32 1, i32 2, i32 3)
  %p = call i32 (ptr, ...) @printf(ptr @.s, i32 %r)
  ret i32 0
}
