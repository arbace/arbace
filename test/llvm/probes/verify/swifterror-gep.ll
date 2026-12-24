; verdict: invalid swifterror value can only be loaded and stored from, or as a swifterror argument!
; rule: llvm/lib/IR/Verifier.cpp:4647 verifySwiftErrorValue: a getelementptr of a swifterror value; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %e = alloca swifterror ptr, align 8
  %q = getelementptr i8, ptr %e, i64 0
  store ptr null, ptr %q, align 8
  ret i32 7
}
