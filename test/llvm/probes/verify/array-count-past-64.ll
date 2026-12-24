; verdict: invalid expected number in address space
; rule: llvm/lib/AsmParser/LLParser.cpp:3832-3834: an element count past 64 bits, in its words (opt 23.1.5); read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@a = global [18446744073709551618 x i8] zeroinitializer
