; verdict: invalid Invalid use of metadata!
; rule: llvm/lib/IR/Verifier.cpp:5685-5686: visitInstruction, a va_arg's metadata result (metadata first class, LLParser.cpp:8609); read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define void @f(ptr %ap) {
  %v = va_arg ptr %ap, metadata
  ret void
}
