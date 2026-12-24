; verdict: invalid Catch operand does not have pointer type!
; rule: llvm/lib/IR/Verifier.cpp:4891 visitLandingPadInst: a catch clause of integer type; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @__gxx_personality_v0(...)
define void @thrower() { ret void }
define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower() to label %ok unwind label %lp
ok:
  ret i32 7
lp:
  %x = landingpad { ptr, i32 } catch i32 0
  ret i32 8
}
