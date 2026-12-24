; A data layout whose pointers are 64 bits wide and their index 32 (`p:64:64:64:32`), observed by a getelementptr (a300's D2 on
; llvm-direct-real-1223): LLVM computes the offset at the index width, the i64 index 4294967301 truncated to 5 and sign-extended
; (llubi 23.1.5 prints `gi 5`; opt -passes=instcombine makes it shl 32 then ashr 32; lli's interpreter, which ignores the index
; width, prints 4294967301, and its JIT refuses the layout on this host), where ci computes at 64 bits (4294967301). The direct
; emission must refuse it, direct/datalayout (a pointer's index width of 32 bits); llvm-dl32.ll, whose index is 32 bits wide
; too and which has no getelementptr, stays emitted.
; llvm-composed-layout-1224: the composed path's lowering took it and printed `gi 4294967301` (61572c13c9), where llubi 23.1.5
; gives 5; refused now on both roads, lower's space-differs (datalayout).
target datalayout = "e-m:e-p:64:64:64:32-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@f = private constant [9 x i8] c"%s %lld\0A\00"
@bytes = global [64 x i8] zeroinitializer
@big = global i64 4294967301
@n1 = private constant [3 x i8] c"gi\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %i = load volatile i64, ptr @big
  %p = getelementptr i8, ptr @bytes, i64 %i
  %a = ptrtoint ptr %p to i64
  %b = ptrtoint ptr @bytes to i64
  %d = sub i64 %a, %b
  call i32 (ptr, ...) @printf(ptr @f, ptr @n1, i64 %d)
  ret i32 0
}
