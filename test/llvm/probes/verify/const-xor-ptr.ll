; verdict: invalid constexpr requires integer or integer vector operands
; rule: llvm/lib/AsmParser/LLParser.cpp:4716 parseValID's binary constant expression: pointer operands; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@g = global i32 0
@h = global ptr xor (ptr @g, ptr @g)
define i32 @main() {
  ret i32 7
}
