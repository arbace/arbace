; verdict: invalid expected 32-bit integer (too large)
; rule: llvm/lib/AsmParser/LLParser.cpp:2432: cc N by parseUInt32 (1971-1976); read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: a656's reading of 6032d04b29, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define cc 4294967296 void @f() {
  ret void
}
