; verdict: invalid Invalid result type for LLVM function
; rule: llvm/lib/AsmParser/LLParser.cpp:8116-8117: invoke's short syntax, resolveFunctionType; read from LLVM 23.1.5's source (llvm-verify-1224's sixth pack: llvm-verify-2-1224, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare void @g()
declare i32 @p(...)
define void @f() personality ptr @p {
  %r = invoke label @g() to label %ok unwind label %bad
ok:
  ret void
bad:
  %l = landingpad { ptr, i32 } cleanup
  ret void
}
