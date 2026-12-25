; verdict: invalid Instruction returns a non-scalar type!
; rule: llvm/lib/IR/Verifier.cpp:5680-5681: visitInstruction, a call's result an opaque struct (Type.cpp:251-262); read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
%T = type opaque
declare %T @g()
define void @f() {
  %r = call %T @g()
  ret void
}
