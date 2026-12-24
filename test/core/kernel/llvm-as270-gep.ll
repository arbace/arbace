; clang's own x86-64 data layout (the emission's expected one) gives address space 270 32-bit pointers, `p270:32:32` (clang's
; __ptr32 under -fms-extensions), whose index width is 32 too (a reader's AS1 on llvm-direct-real-1223): a getelementptr on
; `ptr addrspace(270)` computes its offset at 32 bits, the i64 index 4294967301 truncated to 5 (llubi 23.1.5 prints `a1 5`),
; where ci's pointers are all 64 bits wide. The emission checked the layout only when it was not the expected one and emitted
; it; it reads every address space the module names now and must refuse it, direct/datalayout (a pointer of 32 bits in address
; space 270), as llvm-as270-load.ll.
; llvm-composed-layout-1224: the composed path's lowering took it and printed `a1 4294967301` (61572c13c9), where llubi 23.1.5,
; lli's JIT and clang's executable of the same C (__ptr32) give 5; refused now on both roads, lower's space-differs (datalayout).
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@f = private constant [9 x i8] c"%s %lld\0A\00"
@big = global i64 4294967301
@n1 = private constant [3 x i8] c"a1\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %i = load volatile i64, ptr @big
  %b = inttoptr i64 0 to ptr addrspace(270)
  %p = getelementptr i8, ptr addrspace(270) %b, i64 %i
  %a = ptrtoint ptr addrspace(270) %p to i64
  call i32 (ptr, ...) @printf(ptr @f, ptr @n1, i64 %a)
  ret i32 0
}
