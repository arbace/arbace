; verdict: invalid floating-point constant underflowed type
; rule: llvm/lib/AsmParser/LLParser.cpp:4230 parseValID's floating-point constant: a nonzero decimal literal rounding to zero; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@g = global float 1.0e-300
define i32 @main() {
  %v = load float, ptr @g, align 4
  %i = fptosi float %v to i32
  ret i32 %i
}
