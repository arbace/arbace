; verdict: invalid attribute group has no attributes
; rule: llvm/lib/AsmParser/LLParser.cpp:1600 parseUnnamedAttrGrp: an empty group; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

attributes #0 = { }
define i32 @main() #0 {
  ret i32 7
}
