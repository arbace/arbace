; verdict: invalid incorrect alignment of the destination argument
; rule: llvm/lib/IR/Verifier.cpp:6262-6263 (the census); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare void @llvm.memcpy.element.unordered.atomic.p0.p0.i64(ptr, ptr, i64, i32)
define i32 @main() {
  %a = alloca [4 x i32], align 4
  %b = alloca [4 x i32], align 4
  call void @llvm.memcpy.element.unordered.atomic.p0.p0.i64(ptr align 2 %a, ptr align 4 %b, i64 16, i32 4)
  ret i32 0
}
