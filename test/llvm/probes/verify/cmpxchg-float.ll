; verdict: invalid cmpxchg operand must have integer or pointer type
; rule: llvm/lib/IR/Verifier.cpp:4697 visitAtomicCmpXchgInst: a float operand; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %p = alloca float, align 4
  store float 1.0, ptr %p, align 4
  %r = cmpxchg ptr %p, float 1.0, float 2.0 seq_cst seq_cst
  %ok = extractvalue {float, i1} %r, 1
  %z = zext i1 %ok to i32
  ret i32 %z
}
