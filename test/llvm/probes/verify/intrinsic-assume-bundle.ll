; verdict: invalid Cannot take the address of an intrinsic!
; rule: llvm/lib/IR/Function.cpp:981-984 and llvm/lib/IR/Verifier.cpp:5725-5732: hasAddressTaken skips the calls of an assume-like intrinsic (IgnoreAssumeLikeCalls), but visitInstruction refuses an intrinsic as a bundle operand all the same (opt 23.1.5); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare void @llvm.trap()
declare void @llvm.assume(i1)
declare void @g()

define void @f() {
  call void @llvm.assume(i1 true) [ "nonnull"(ptr @llvm.trap) ]
  call void @g(), !callees !0
  ret void
}

!0 = !{ptr @llvm.trap}
