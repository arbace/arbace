; verdict: invalid swifterror alloca must have pointer type
; rule: llvm/lib/IR/Verifier.cpp:4681-4682 (the census: both roads lowered it); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i32 @main() {
  %a = alloca swifterror i32, align 4
  ret i32 0
}
