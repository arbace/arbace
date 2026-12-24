; verdict: invalid Aliasee should be either GlobalValue or ConstantExpr
; rule: llvm/lib/IR/Verifier.cpp:891 visitGlobalAlias: an aliasee neither a global value nor a constant expression (null); LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@a = alias i32, ptr null
define i32 @main() {
  ret i32 7
}
