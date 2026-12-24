; verdict: invalid invariant_start parameter must be -1, 0 or a positive number
; rule: llvm/lib/IR/Verifier.cpp:6652-6658 (the census: the composed road lowered it); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare ptr @llvm.invariant.start.p0(i64, ptr)
define i32 @main() {
  %a = alloca i32, align 4
  %r = call ptr @llvm.invariant.start.p0(i64 -2, ptr %a)
  ret i32 0
}
