; verdict: invalid huge 'byref' arguments are unsupported
; rule: llvm/lib/IR/Verifier.cpp:2185 verifyParameterAttrs: a byref type of 2^32 bytes or more; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define internal i32 @f(ptr byref([2305843009213693952 x i8]) %p) {
  ret i32 7
}
define i32 @main() {
  %a = alloca i32, align 4
  %r = call i32 @f(ptr %a)
  ret i32 %r
}
