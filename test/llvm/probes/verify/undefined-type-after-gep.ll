; verdict: invalid base element of getelementptr must be sized
; rule: llvm/lib/AsmParser/LLParser.cpp:327: undefined types are reported in validateEndOfModule, after every other parse error (CodeGen/DirectX/ResourceAccess/load-cbuffer-dynamic-struct.ll's shape); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define ptr @f(ptr %p) {
  %q = getelementptr %struct.S, ptr %p, i32 1
  ret ptr %q
}
