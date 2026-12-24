; verdict: invalid array element #1 is not of type 'i32
; rule: llvm/lib/AsmParser/LLParser.cpp:4345 parseValID's array constant: an element of another type than the first; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@g = global [2 x i32] [i32 1, i64 7]
define i32 @main() {
  %p = getelementptr [2 x i32], ptr @g, i64 0, i64 1
  %v = load i32, ptr %p, align 4
  ret i32 %v
}
