; verdict: valid
; rule: llvm/lib/IR/Verifier.cpp:3055, 3847: isIntrinsic, the name's llvm. prefix (llvm/include/llvm/IR/Function.h:251), known or not; read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare void @llvm.dbg.func.start(metadata)
define void @f() {
  call void @llvm.dbg.func.start(metadata !"foo")
  ret void
}
