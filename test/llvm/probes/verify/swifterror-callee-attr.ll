; verdict: valid
; rule: llvm/lib/IR/Verifier.cpp:4629-4639 and Instructions.cpp:416-440: paramHasAttr reads the callee's own swifterror; read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare swiftcc void @callee(ptr swiftself, ptr noalias nocapture swifterror dereferenceable(8))

define swiftcc void @f(ptr swiftself %ctx, ptr noalias nocapture swifterror dereferenceable(8) %err) {
entry:
  call swiftcc void @callee(ptr swiftself %ctx, ptr %err)
  ret void
}
