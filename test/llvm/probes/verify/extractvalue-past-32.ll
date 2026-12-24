; verdict: invalid expected 32-bit integer (too large)
; rule: llvm/lib/AsmParser/LLParser.cpp:3164: parseIndexList's index by parseUInt32, before the type's indexes; read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: a656's reading of 6032d04b29, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i8 @f([2 x i8] %a) {
  %v = extractvalue [2 x i8] %a, 4294967296
  ret i8 %v
}
