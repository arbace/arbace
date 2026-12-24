; verdict: valid
; rule: llvm/lib/AsmParser/LLLexer.cpp:126-144: UnEscapeLexed, a backslash before no two hex digits kept; read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define void @f() {
  call void asm sideeffect "nop \n nop", ""()
  ret void
}
