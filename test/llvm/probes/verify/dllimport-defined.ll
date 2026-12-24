; verdict: invalid Global is marked as dllimport, but not external
; rule: llvm/lib/IR/Verifier.cpp:672 visitGlobalValue: a dllimport definition; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@g = linkonce_odr dllimport global i32 7
define i32 @main() {
  %v = load i32, ptr @g, align 4
  ret i32 %v
}
