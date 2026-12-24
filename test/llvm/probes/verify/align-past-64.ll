; verdict: invalid alignment is not a power of two
; rule: llvm/lib/AsmParser/LLParser.cpp:1984-1990, 2518-2525: parseUInt64 takes an alignment past 64 bits as 2^64-1 (getLimitedValue), no power of two (opt 23.1.5); ours crashed; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i32 @f(ptr %p) {
  %v = load i32, ptr %p, align 18446744073709551620
  ret i32 %v
}
