; verdict: invalid atomic load cannot use Release ordering
; rule: llvm/lib/AsmParser/LLParser.cpp:8999-9001: the parser's own words, before the Verifier's (the census); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i32 @main() {
  %a = alloca i32, align 4
  %v = load atomic i32, ptr %a release, align 4
  ret i32 0
}
