; verdict: invalid swifterror value when used in a callsite should be marked with swifterror attribute
; rule: llvm/lib/IR/Verifier.cpp:4634 verifySwiftErrorCall: a swifterror value passed to a parameter without swifterror; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define void @g(ptr %p) { ret void }
define i32 @main() {
  %e = alloca swifterror ptr, align 8
  store ptr null, ptr %e, align 8
  call void @g(ptr %e)
  ret i32 7
}
