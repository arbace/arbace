; verdict: invalid
; rule: llvm/lib/AsmParser/LLParser.cpp:8799, 8858: CallLoc, the token after `call`; read from LLVM 23.1.5's source and opt 23.1.5's answer (llvm-module-asm-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define void @f() {
  %r = call fastcc i32 (i32) @g()
  ret void
}
declare i32 @g(i32)
