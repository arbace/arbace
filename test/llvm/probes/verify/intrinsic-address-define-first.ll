; verdict: invalid Cannot take the address of an intrinsic!
; rule: llvm/lib/IR/Verifier.cpp:5725-5732: the functions are verified in the module's order, so a definition before the intrinsic's declaration meets visitInstruction's check before hasAddressTaken's; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define void @f(ptr %p) {
  store ptr @llvm.trap, ptr %p
  ret void
}
declare void @llvm.trap()
