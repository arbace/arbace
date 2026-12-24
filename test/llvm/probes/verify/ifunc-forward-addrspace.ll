; verdict: invalid forward reference and definition of alias have different types
; rule: llvm/lib/AsmParser/LLParser.cpp:1351-1355: an ifunc's forward reference, in the alias's words; read from LLVM 23.1.5's source (llvm-verify-1224's sixth pack: llvm-verify-2-1224, opt 23.1.5's answers on its modules)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@x = global i8 0
@g = global ptr addrspace(1) @a
@a = ifunc void (), ptr @r
define ptr @r() {
  ret ptr null
}
