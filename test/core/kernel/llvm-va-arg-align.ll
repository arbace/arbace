; The va_arg instruction of an i128 after an i32 and a byval aligned at 32 (c-va-align-1224): each at the next multiple of
; its alignment (x86-64 psABI 3.5.7), where the caller put it and va_arg looks. bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator
; and by the composed path; its output (lli 23.1.5's; LLVM reads an i128 as two i64 of
; its registers, so a second i128, in memory, is not asked)
;   1 25 3 1 32 33 7
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%V = type { i32, i32, ptr, ptr }
%B = type { i64, [24 x i8] }

@f = private constant [24 x i8] c"%d %ld %d %d %ld %ld %d\00"
@n = private constant [2 x i8] c"\0A\00"
@b = private constant %B { i64 32, [24 x i8] c"!\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00" }, align 32

define void @g(i32 %z, ...) {
  %ap = alloca %V, align 16
  call void @llvm.va_start.p0(ptr %ap)
  %a = va_arg ptr %ap, i32
  %x = va_arg ptr %ap, i128
  %c = va_arg ptr %ap, i32
  %d = va_arg ptr %ap, i32
  %op = getelementptr i8, ptr %ap, i64 8
  %o = load ptr, ptr %op
  %oi = ptrtoint ptr %o to i64
  %o1 = add i64 %oi, 31
  %o2 = and i64 %o1, -32
  %p = inttoptr i64 %o2 to ptr
  %e = load i64, ptr %p
  %q = getelementptr i8, ptr %p, i64 8
  %h = load i64, ptr %q
  %r = getelementptr i8, ptr %p, i64 32
  store ptr %r, ptr %op
  %k = va_arg ptr %ap, i32
  call void @llvm.va_end.p0(ptr %ap)
  %x1 = trunc i128 %x to i64
  %s = call i32 (ptr, ...) @printf(ptr @f, i32 %a, i64 %x1, i32 %c, i32 %d, i64 %e, i64 %h, i32 %k)
  %t = call i32 (ptr, ...) @printf(ptr @n)
  ret void
}

define i32 @main() {
  call void (i32, ...) @g(i32 0, i32 1, i128 25, i32 3, i32 1, ptr byval(%B) align 32 @b, i32 7)
  ret i32 0
}

declare void @llvm.va_start.p0(ptr)
declare void @llvm.va_end.p0(ptr)
declare i32 @printf(ptr, ...)
