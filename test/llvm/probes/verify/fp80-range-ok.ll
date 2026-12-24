; verdict: valid
; rule: llvm/lib/AsmParser/LLParser.cpp:4228 parseValID's FloatLiteral takes x86_fp80's values near its ends, a subnormal included; read from LLVM 23.1.5's source (llvm-verify-1224's second pack, after llvm-as 23.1.5 over test/core/kernel)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@a = global x86_fp80 1.18e4932
@b = global x86_fp80 4.0e-4951
@c = global x86_fp80 0.0e-99999
define i32 @main() {
  ret i32 7
}
