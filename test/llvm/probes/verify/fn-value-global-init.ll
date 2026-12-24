; verdict: invalid functions are not values, refer to them as pointers
; rule: llvm/lib/AsmParser/LLParser.cpp:6829-6830: a global's initializer of a function type, parsed before the global's type check (1455-1462); read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare void @f()
@g = global void () @f
