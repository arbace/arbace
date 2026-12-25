; verdict: invalid
; rule: llvm/lib/AsmParser/LLLexer.cpp: `@"7"` a GlobalVar, `@7` a GlobalID: the name does not define the number; read from LLVM 23.1.5's source and opt 23.1.5's answer (llvm-module-asm-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@"7" = global i8 0
@b = global ptr @7
