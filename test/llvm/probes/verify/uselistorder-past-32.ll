; verdict: invalid expected 32-bit integer (too large)
; rule: llvm/lib/AsmParser/LLParser.cpp:9481: a use-list order's index by parseUInt32; read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: built beside a656's, opt's record to confirm)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@g = global i32 0
@a = global ptr @g
@b = global ptr @g
uselistorder ptr @g, { 4294967296, 0 }
