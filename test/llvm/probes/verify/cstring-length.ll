; verdict: invalid constant expression type mismatch: got type '[2 x i8]' but expected '[3 x i8]'
; rule: llvm/lib/AsmParser/LLParser.cpp:6944 convertValIDToValue's t_Constant: c"..." is a [N x i8] of its own bytes, no terminator added; read from LLVM 23.1.5's source (llvm-verify-1224's second pack, after llvm-as 23.1.5 over test/core/kernel)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@s = constant [3 x i8] c"ab"
define i32 @main() {
  ret i32 7
}
