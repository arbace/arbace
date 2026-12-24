; verdict: valid
; rule: llvm/lib/IR/Verifier.cpp:3224-3228 and Constants.cpp:667-677: a blockaddress of the entry block used only by metadata is no constant use; read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define ptr @f() {
entry:
  br label %next
next:
  ret ptr null
}

!llvm.named = !{!0}
!0 = !{ptr blockaddress(@f, %entry)}
