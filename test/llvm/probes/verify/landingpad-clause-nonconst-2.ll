; verdict: invalid clause argument must be a constant
; rule: llvm/lib/AsmParser/LLParser.cpp:8758 parseLandingPad: a clause's value an instruction's; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @__gxx_personality_v0(...)
define void @thrower() { ret void }
define i32 @f(ptr %t) personality ptr @__gxx_personality_v0 {
entry:
  invoke void @thrower() to label %ok unwind label %lp
ok:
  ret i32 7
lp:
  %x = landingpad { ptr, i32 } catch ptr %t
  ret i32 8
}
define i32 @main() {
  %r = call i32 @f(ptr null)
  ret i32 %r
}
