; verdict: invalid invalid empty array initializer
; rule: llvm/lib/AsmParser/LLParser.cpp:6919 convertValIDToValue: `[]` for an array of elements; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %p = alloca [2 x i32], align 4
  store [2 x i32] [], ptr %p, align 4
  ret i32 7
}
