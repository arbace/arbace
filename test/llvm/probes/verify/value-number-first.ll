; verdict: invalid invalid value number (too large)
; rule: llvm/lib/AsmParser/LLLexer.cpp:384-386: %4294967296 wraps to %0, the argument's, and the parse fails with the lexer's error (opt 23.1.5); read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i32 @f(i32) {
  %4294967296 = add i32 %0, 1
  ret i32 %4294967296
}
