; verdict: invalid invalid value number (too large)
; opt: valid the lexer wraps the number
; rule: llvm/lib/AsmParser/LLLexer.cpp:486, 384-386: an attribute group number of 2^32 is LexUIntID's error; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define void @f() #4294967296 {
  ret void
}
attributes #4294967296 = { nounwind }
