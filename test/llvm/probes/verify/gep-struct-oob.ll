; verdict: invalid invalid getelementptr indices
; rule: llvm/lib/AsmParser/LLParser.cpp:9351 parseGetElementPtr: a struct index past the struct's fields; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %p = alloca {i32, i32}, align 8
  %q = getelementptr {i32, i32}, ptr %p, i32 0, i32 5
  ret i32 7
}
