; verdict: invalid Invalid result type for LLVM function
; rule: llvm/lib/AsmParser/LLParser.cpp:8430-8431: callbr's short syntax, resolveFunctionType; read from LLVM 23.1.5's source (llvm-verify-1224's sixth pack: llvm-verify-2-1224, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare void @g()
define void @f() {
  %r = callbr label @g() to label %ok []
ok:
  ret void
}
