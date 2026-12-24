; verdict: invalid invalid type for null constant
; rule: llvm/lib/AsmParser/LLParser.cpp:6924-6925: zeroinitializer of a struct defined after the global; read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: a656's reading of 6032d04b29, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@g = global %S zeroinitializer
%S = type { i64 }
