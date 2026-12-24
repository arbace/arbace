; clang's own x86-64 data layout gives address space 270 32-bit pointers, `p270:32:32` (a reader's AS1 on
; llvm-direct-real-1223): a load of a `ptr addrspace(270)` reads 4 bytes, 7 of [7, 9] (llubi 23.1.5 prints `ld 7`), where ci
; sizes every pointer as 8 bytes. No getelementptr: the address space named anywhere is enough. The emission must refuse it,
; direct/datalayout (a pointer of 32 bits in address space 270).
; llvm-composed-layout-1224: the composed path's lowering took it and printed `ld 38654705671` (61572c13c9), where llubi
; 23.1.5 gives `ld 7`; refused now on both roads, lower's space-differs (datalayout).
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@f = private constant [9 x i8] c"%s %lld\0A\00"
@slot = global [2 x i32] [i32 7, i32 9]
@n1 = private constant [3 x i8] c"ld\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %p = load volatile ptr addrspace(270), ptr @slot
  %a = ptrtoint ptr addrspace(270) %p to i64
  call i32 (ptr, ...) @printf(ptr @f, ptr @n1, i64 %a)
  ret i32 0
}
