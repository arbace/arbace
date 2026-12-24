; verdict: valid
; rule: llvm/lib/AsmParser/LLParser.cpp's t_APSInt: an integer literal past its type's width is truncated, ret i64 0 (opt 23.1.5); both roads lower it as 0; read from LLVM 23.1.5's source (llvm-verify-1224's fourth pack: opt 23.1.5's answers, on llvm-verify-main-1224)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
define i64 @f() {
  ret i64 18446744073709551616
}
