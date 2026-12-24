; verdict: invalid invalid forward reference to function 'f' with wrong type: expected 'ptr' but was 'ptr addrspace(1)'
; rule: llvm/lib/AsmParser/LLParser.cpp:7205-7214: a function's forward reference in another address space; read from LLVM 23.1.5's source (llvm-verify-1224's sixth pack: llvm-verify-2-1224, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@g = global ptr addrspace(1) @f
define void @f() {
  ret void
}
