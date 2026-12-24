; verdict: invalid floating point constant invalid for type
; rule: llvm/lib/AsmParser/LLParser.cpp:6873 ConstantFP::isValueValidForType: a double past half's precision (1 + 2^-12); read from LLVM 23.1.5's source (llvm-verify-1224's second pack, after llvm-as 23.1.5 over test/core/kernel)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@h = global half 0x3FF0010000000000
define i32 @main() {
  ret i32 7
}
