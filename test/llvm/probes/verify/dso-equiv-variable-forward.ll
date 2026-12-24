; verdict: invalid expected a function, alias to function, or ifunc in dso_local_equivalent
; rule: llvm/lib/AsmParser/LLParser.cpp:293-297: a forward reference, resolved at the end of the module; read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@p = global ptr dso_local_equivalent @g
@g = global i32 0
define i32 @main() {
  ret i32 0
}
