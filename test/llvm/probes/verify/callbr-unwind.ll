; verdict: invalid Unwinding from Callbr is not allowed
; rule: llvm/lib/IR/Verifier.cpp:3506 visitCallBase: a callbr's inline asm marked unwind; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  callbr void asm sideeffect unwind "", "!i"() to label %a [label %b]
a:
  ret i32 7
b:
  ret i32 8
}
