; verdict: valid
; rule: llvm/lib/AsmParser/LLParser.cpp:8611 parseVAArg takes a first class type, and label is one: LLVM 23.1.5 takes the module (opt -passes=verify exit 0 on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %p = alloca ptr, align 8
  %v = va_arg ptr %p, label
  ret i32 7
}
