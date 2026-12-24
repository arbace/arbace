; verdict: invalid indirectbr address must have pointer type
; rule: llvm/lib/AsmParser/LLParser.cpp:8033 parseIndirectBr: an integer address; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %p = alloca i8, align 1
  %x = ptrtoint ptr %p to i64
  indirectbr i64 %x, [label %a]
a:
  ret i32 7
}
