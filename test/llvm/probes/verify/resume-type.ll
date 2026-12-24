; verdict: invalid The resume instruction should have a consistent result type inside a function.
; rule: llvm/lib/IR/Verifier.cpp:4905-4911 visitResumeInst (the census: the composed road lowered it); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare i32 @__gxx_personality_v0(...)
define void @f() personality ptr @__gxx_personality_v0 {
  br i1 true, label %a, label %b
a:
  resume { ptr, i32 } undef
b:
  resume { ptr, i64 } undef
}
define i32 @main() {
  ret i32 0
}
