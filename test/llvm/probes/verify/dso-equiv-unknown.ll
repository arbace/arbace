; verdict: invalid unknown function 'nowhere' referenced by dso_local_equivalent
; rule: llvm/lib/AsmParser/LLParser.cpp:292 validateEndOfModule: dso_local_equivalent of a function the module never declares; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@g = global ptr dso_local_equivalent @nowhere
define i32 @main() {
  ret i32 7
}
