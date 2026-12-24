; A data layout that gives address space 0's pointer spec twice, `p:64:64:64:64` then `p0:64:64:64:32` (a reader's D2a on
; llvm-direct-real-1223): LLVM takes the later spec, an index of 32 bits, so the i64 index 4294967301 is truncated to 5 (llubi
; 23.1.5 prints `gi 5`), where ci computes at 64 bits. The emission read the first spec (64) and emitted it; it takes the last
; now and must refuse it, direct/datalayout (a pointer's index width of 32 bits), as llvm-dl-index32.ll.
; llvm-composed-layout-1224: the composed path's lowering took it and printed `gi 4294967301` (61572c13c9); refused now on
; both roads, lower's space-differs (datalayout).
target datalayout = "e-m:e-p:64:64:64:64-p0:64:64:64:32-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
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
