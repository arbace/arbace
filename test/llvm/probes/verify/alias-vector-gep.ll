; verdict: invalid An alias or ifunc must have pointer type
; rule: llvm/lib/AsmParser/LLParser.cpp:1284-1287: a vector getelementptr's type a vector (GetElementPtrInst::getGEPReturnType); read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@g = global i8 0
@a = alias i8, getelementptr (i8, <2 x ptr> <ptr @g, ptr @g>, <2 x i64> <i64 0, i64 1>)
