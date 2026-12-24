; A getelementptr whose source element type is `ptr` (address space 0, index width 32 under `p:64:64:64:32`) on a base in
; address space 1, whose index width is 64 (`p1:64:64:64:64`) (a reader's D2d on llvm-direct-real-1223): LLVM computes the
; offset in the base's address space, at 64 bits, 4294967301 elements of 8 bytes (llubi 23.1.5 prints `g1 34359738408`). The
; check read every pointer type among the gep's operands, the source element type's too, and refused it; it reads the base's
; now and emits it. bin/core-kernel llvm-direct runs it on ci and on CR3's evaluator, each run's status 0, its error output
; empty and its output
;   g1 34359738408

target datalayout = "e-m:e-p:64:64:64:32-p1:64:64:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@f = private constant [9 x i8] c"%s %lld\0A\00"
@big = global i64 4294967301
@n1 = private constant [3 x i8] c"g1\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %i = load volatile i64, ptr @big
  %b = inttoptr i64 4096 to ptr addrspace(1)
  %p = getelementptr ptr, ptr addrspace(1) %b, i64 %i
  %a = ptrtoint ptr addrspace(1) %p to i64
  %d = sub i64 %a, 4096
  call i32 (ptr, ...) @printf(ptr @f, ptr @n1, i64 %d)
  ret i32 0
}
