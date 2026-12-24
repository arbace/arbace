; verdict: invalid members of llvm.compiler.used must be named
; rule: llvm/lib/IR/Verifier.cpp:788 visitGlobalVariable: a member of llvm.used or llvm.compiler.used without a name; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@llvm.compiler.used = appending global [1 x ptr] [ptr @0], section "llvm.metadata"
@0 = internal global i32 7
define i32 @main() {
  ret i32 7
}
