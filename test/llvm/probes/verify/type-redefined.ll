; verdict: invalid redefinition of type
; rule: llvm/lib/AsmParser/LLParser.cpp:3726 parseNamedType: a type defined twice; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%t = type { i32 }
%t = type { i64 }
define i32 @main() {
  %p = alloca %t, align 4
  ret i32 7
}
