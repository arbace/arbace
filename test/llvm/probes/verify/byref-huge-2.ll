; verdict: invalid huge 'inalloca' arguments are unsupported
; rule: llvm/lib/IR/Verifier.cpp:2193 verifyParameterAttrs: an inalloca type of 2^32 bytes or more; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define internal i32 @f(ptr inalloca([2305843009213693952 x i8]) %p) {
  ret i32 7
}
define i32 @main() {
  ret i32 7
}
