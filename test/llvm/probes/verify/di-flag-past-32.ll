; verdict: invalid expected 32-bit integer (too large)
; rule: llvm/lib/AsmParser/LLParser.cpp:5484: a DIFlagField's integer by parseUInt32; read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: built beside a656's, opt's record to confirm)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
!named = !{!0}
!0 = !DIBasicType(name: "int", size: 32, flags: 4294967296)
