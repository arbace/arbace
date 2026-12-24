; verdict: invalid load operand must be a pointer to a first class type
; rule: llvm/lib/AsmParser/LLParser.cpp:8995-8996: an opaque struct is no first class type (Type.cpp:251-262), before the size's check; read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: a656's reading of 6032d04b29, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i64 @f(ptr %p) {
  %v = load %S, ptr %p
  %x = extractvalue %S %v, 0
  ret i64 %x
}
%S = type { i64 }
