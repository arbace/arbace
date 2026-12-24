; verdict: invalid Cannot allocate unsized type
; rule: llvm/lib/AsmParser/LLParser.cpp:8952-8953: a struct defined first holding one defined after the function is unsized too (isSized through its element); read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: built beside a656's, opt's record to confirm)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
%A = type { i32, %B }
define void @f() {
  %a = alloca %A
  ret void
}
%B = type { i64 }
