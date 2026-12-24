; verdict: invalid array element #1 is not of type 'i8
; rule: llvm/lib/AsmParser/LLParser.cpp:4345 parseValID's array constant: an element of another type than the first; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %p = alloca [2 x i8], align 1
  store [2 x i8] [i8 1, i16 2], ptr %p, align 1
  ret i32 7
}
