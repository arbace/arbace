; verdict: invalid load operand must be a pointer to a first class type
; rule: llvm/lib/AsmParser/LLParser.cpp:8995-8996: a struct of type opaque is no first class type (Type.cpp:251-262); read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: built beside a656's, opt's record to confirm)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
%T = type opaque
define void @f(ptr %p) {
  %v = load %T, ptr %p
  ret void
}
