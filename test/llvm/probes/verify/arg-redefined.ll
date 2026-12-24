; verdict: invalid redefinition of argument '%x'
; rule: llvm/lib/AsmParser/LLParser.cpp:7287 parseFunctionHeader: two arguments of one name; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define internal i32 @f(i32 %x, i32 %x) {
  ret i32 %x
}
define i32 @main() {
  %r = call i32 @f(i32 3, i32 7)
  ret i32 %r
}
