; verdict: invalid constant bigger than 64 bits detected
; rule: llvm/lib/AsmParser/LLLexer.cpp:57-66: a value number past 64 bits is atoull's error before LexUIntID's; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i32 @f(i32) {
  %18446744073709551617 = add i32 %0, 1
  ret i32 %0
}
