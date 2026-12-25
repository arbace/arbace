; verdict: invalid
; rule: llvm/lib/AsmParser/LLParser.cpp:666: a property that is neither target_features nor target_cpu; read from LLVM 23.1.5's source and opt 23.1.5's answer (llvm-module-asm-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
module asm(target_cpu: "x86-64", target_triple: "x") "nop"
