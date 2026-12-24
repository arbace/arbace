; verdict: valid
; rule: llvm/lib/AsmParser/LLParser.cpp:9437-9455: sortUseListOrder over the value's uses (V->getNumUses()), a phi's incoming block none (PHINode keeps its blocks apart); read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i32 @f(i1 %c) {
entry:
  br i1 %c, label %loop, label %exit
loop:
  %x = phi i32 [ 0, %entry ], [ %y, %loop ]
  %y = add i32 %x, 1
  %d = icmp slt i32 %y, 10
  br i1 %d, label %loop, label %exit
exit:
  ret i32 0
  uselistorder label %loop, { 1, 0 }
}
