; verdict: invalid floating-point constant overflowed type
; rule: llvm/lib/AsmParser/LLParser.cpp:4228 parseValID's FloatLiteral: half's largest is 65504, 65520 rounds to its infinity; read from LLVM 23.1.5's source (llvm-verify-1224's second pack, after llvm-as 23.1.5 over test/core/kernel)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@h = global half 65520.0
define i32 @main() {
  ret i32 7
}
