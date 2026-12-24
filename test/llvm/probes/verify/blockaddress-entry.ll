; verdict: invalid blockaddress may not be used with the entry block!
; rule: llvm/lib/IR/Verifier.cpp:3227 visitFunction: the entry block's address taken; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
entry:
  %p = alloca ptr, align 8
  store ptr blockaddress(@main, %entry), ptr %p, align 8
  ret i32 7
}
