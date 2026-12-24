; verdict: invalid An alias or ifunc must have pointer type
; rule: llvm/lib/AsmParser/LLParser.cpp:1268-1287: a keyword's aliasee typed by itself, no type expected; read from LLVM 23.1.5's source (llvm-verify-1224's sixth pack: llvm-verify-2-1224, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@x = global i8 0
@a = alias i8, bitcast (i32 0 to i32)
