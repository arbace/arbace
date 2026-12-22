; Variadic functions in the direct emission (queue 867, doc/core/SPEC.md §13.12): llvm.va_start, llvm.va_copy, llvm.va_end and
; the va_arg instruction over x86-64's va_list, and a va_list passed to libc's vprintf. The base's emission refuses the module
; (direct/va). The emission keeps the IR's SysV va_list as arbace.cpp.lower keeps it for ci (gp_offset 48, fp_offset 176,
; overflow_arg_area ci's own va_list), so va_arg reads each argument from ci's variadic slots and vprintf is given the
; overflow_arg_area. bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator and by the composed path, each run's status
; 0, its error output empty and its output
;   sum 10
;   two 7 -5000000000 -5000000000 2.5
;   vp 42 str 0.5
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%struct.__va_list_tag = type { i32, i32, ptr, ptr }

@.sum = private constant [8 x i8] c"sum %d\0A\00"
@.two = private constant [23 x i8] c"two %d %lld %lld %g\0A\00\00\00"
@.vp = private constant [13 x i8] c"vp %d %s %g\0A\00"
@.str = private constant [4 x i8] c"str\00"

declare i32 @printf(ptr, ...)
declare i32 @vprintf(ptr, ptr)
declare void @llvm.va_start.p0(ptr)
declare void @llvm.va_end.p0(ptr)
declare void @llvm.va_copy.p0(ptr, ptr)

; n i32 arguments summed by the va_arg instruction
define i32 @sum(i32 %n, ...) {
entry:
  %ap = alloca [1 x %struct.__va_list_tag], align 16
  call void @llvm.va_start.p0(ptr %ap)
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %i1, %loop ]
  %s = phi i32 [ 0, %entry ], [ %s1, %loop ]
  %v = va_arg ptr %ap, i32
  %s1 = add i32 %s, %v
  %i1 = add i32 %i, 1
  %c = icmp slt i32 %i1, %n
  br i1 %c, label %loop, label %done
done:
  call void @llvm.va_end.p0(ptr %ap)
  ret i32 %s1
}

; an i32, then a copy of the va_list, each of the two reading the same i64 next, then a double
define void @two(i32 %n, ...) {
  %ap = alloca [1 x %struct.__va_list_tag], align 16
  %aq = alloca [1 x %struct.__va_list_tag], align 16
  call void @llvm.va_start.p0(ptr %ap)
  %a = va_arg ptr %ap, i32
  call void @llvm.va_copy.p0(ptr %aq, ptr %ap)
  %b = va_arg ptr %ap, i64
  %c = va_arg ptr %aq, i64
  %d = va_arg ptr %ap, double
  call void @llvm.va_end.p0(ptr %aq)
  call void @llvm.va_end.p0(ptr %ap)
  %r = call i32 (ptr, ...) @printf(ptr @.two, i32 %a, i64 %b, i64 %c, double %d)
  ret void
}

; the va_list given to vprintf
define void @vp(ptr %fmt, ...) {
  %ap = alloca [1 x %struct.__va_list_tag], align 16
  call void @llvm.va_start.p0(ptr %ap)
  %r = call i32 @vprintf(ptr %fmt, ptr %ap)
  call void @llvm.va_end.p0(ptr %ap)
  ret void
}

define i32 @main() {
  %s = call i32 (i32, ...) @sum(i32 4, i32 1, i32 2, i32 3, i32 4)
  %r = call i32 (ptr, ...) @printf(ptr @.sum, i32 %s)
  call void (i32, ...) @two(i32 0, i32 7, i64 -5000000000, double 2.5)
  call void (ptr, ...) @vp(ptr @.vp, i32 42, ptr @.str, double 5.000000e-01)
  ret i32 0
}
