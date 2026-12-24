; A data layout whose address space 1 has a 32-bit index, `p1:64:64:64:32`, and a getelementptr on `ptr addrspace(1)` (a reader's
; D2c on llvm-direct-real-1223): LLVM computes that gep's offset at 32 bits, the i64 index 4294967301 truncated to 5 (llubi
; 23.1.5 prints `a1 5`), where ci computes at 64 bits. The emission read address space 0's spec alone and emitted it; it reads
; the spec of each address space a getelementptr or a ptrtoaddr uses now and must refuse it, direct/datalayout (a pointer's
; index width of 32 bits in address space 1).
; llvm-composed-layout-1224: the composed path's lowering took it and printed `a1 4294967301` (61572c13c9), where llubi 23.1.5
; gives 5; refused now on both roads, lower's space-differs (datalayout).
target datalayout = "e-m:e-p1:64:64:64:32-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@f = private constant [9 x i8] c"%s %lld\0A\00"
@big = global i64 4294967301
@n1 = private constant [3 x i8] c"a1\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %i = load volatile i64, ptr @big
  %b = inttoptr i64 4096 to ptr addrspace(1)
  %p = getelementptr i8, ptr addrspace(1) %b, i64 %i
  %a = ptrtoint ptr addrspace(1) %p to i64
  %d = sub i64 %a, 4096
  call i32 (ptr, ...) @printf(ptr @f, ptr @n1, i64 %d)
  ret i32 0
}
