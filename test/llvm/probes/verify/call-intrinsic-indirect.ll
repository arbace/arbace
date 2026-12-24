; verdict: invalid Invalid user of intrinsic instruction!
; rule: llvm/lib/IR/Verifier.cpp:3284 visitFunction: an intrinsic's address taken (hasAddressTaken); LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @llvm.smax.i32(i32, i32)
define i32 @main() {
  %p = alloca ptr, align 8
  store ptr @llvm.smax.i32, ptr %p, align 8
  %f = load ptr, ptr %p, align 8
  %r = call i32 %f(i32 3, i32 7)
  ret i32 %r
}
