; verdict: invalid invalid value number (too large)
; opt: valid the lexer wraps the number
; rule: llvm/lib/AsmParser/LLLexer.cpp:384-386: opt 23.1.5 takes @4294967296 as @0; ours refuses it, main's rule of 2026-12-24; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@4294967296 = global i32 7
define ptr @f() {
  ret ptr @4294967296
}
