; verdict: invalid base element of getelementptr must be sized
; rule: llvm/lib/AsmParser/LLParser.cpp:4837-4838: a named struct used before its definition is the parser's opaque placeholder (getTypeRef), unsized; read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: a656's reading of 6032d04b29, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@x = global i32 0
@a = global ptr getelementptr (%S, ptr @x, i64 1)
%S = type { i64 }
