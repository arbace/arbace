; verdict: valid
; rule: llvm/lib/AsmParser/LLParser.cpp:1474-1478: an empty quoted name numbered, NumberedVals.getNext(); read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@0 = global i8 0
@"" = global i8 1
declare ptr @""(ptr)
define void @f(ptr %p) {
  store ptr @1, ptr %p
  %q = call ptr @2(ptr %p)
  ret void
}
