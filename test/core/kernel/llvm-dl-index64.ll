; A data layout that gives address space 0's pointer spec twice, `p0:64:64:64:32` then `p:64:64:64:64` (a reader's D2b on
; llvm-direct-real-1223): LLVM takes the later spec, an index of 64 bits, so the i64 index 4294967301 stays whole (llubi 23.1.5
; prints `gi 4294967301`). The emission read the first spec (32) and refused it; it takes the last now and emits it.
; bin/core-kernel llvm-direct runs it on ci and on CR3's evaluator, each run's status 0, its error output empty and its output
;   gi 4294967301

target datalayout = "e-m:e-p0:64:64:64:32-p:64:64:64:64-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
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
