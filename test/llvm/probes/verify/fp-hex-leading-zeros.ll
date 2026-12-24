; verdict: valid
; rule: llvm/lib/AsmParser/LLLexer.cpp:71-82: a plain 0x of 20 digits whose value holds in 64 bits is no overflow; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define double @f() {
  ret double 0x00000000000000000001
}
