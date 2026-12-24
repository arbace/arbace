; verdict: valid
; rule: llvm/lib/AsmParser/LLParser.cpp: a constant getelementptr over the function's own blockaddress (our verifier crashed: the gep's source type taken for the function's state); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

define ptr @f(i1 %c) {
entry:
  br i1 %c, label %l, label %m
l:
  ret ptr getelementptr (i8, ptr blockaddress(@f, %l), i64 4)
m:
  ret ptr null
}
