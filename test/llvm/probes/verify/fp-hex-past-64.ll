; verdict: invalid constant bigger than 64 bits detected
; opt: valid the lexer drops the literal's extra digits
; rule: llvm/lib/AsmParser/LLLexer.cpp:71-82: opt 23.1.5 takes 0x14000000000000000 as 2.0 (its low bits; another overflow gives 0); ours refuses it, main's rule of 2026-12-24; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define double @f() {
  ret double 0x14000000000000000
}
