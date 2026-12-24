; verdict: invalid forward references to non-struct type
; rule: llvm/lib/AsmParser/LLParser.cpp:3747-3749: a type name used before its definition as a non-struct type (the constant expression's types resolved first, as LLParser compares them); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@x = global i32 0
@a = global i64 add (%myi ptrtoint (ptr @x to i64), i64 2)
%myi = type i64
