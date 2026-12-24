; verdict: invalid float hex literal has incorrect number of bits
; rule: llvm/lib/AsmParser/LLParser.cpp:4240 parseValID's floating-point constant: a hex literal of another width than the type's; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define i32 @main() {
  %v = fadd float 0xH3C00, 0xH3C00
  %i = fptosi float %v to i32
  ret i32 %i
}
