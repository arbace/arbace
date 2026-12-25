; verdict: valid
; rule: llvm/lib/AsmParser/LLParser.cpp:4711-4716: a binary constant expression's types compared resolved (a type alias defined before); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
%myi = type i64
@x = global i32 0
@a = global i64 add (%myi ptrtoint (ptr @x to i64), i64 2)
