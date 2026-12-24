; verdict: valid
; rule: llvm/lib/AsmParser/LLLexer.cpp:1133-1135 and 1314-1416: LexFloatStr's HexFPLiteral, 0x1.8p+1 and -0x1.0p-3; read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@a = global double 0x1.8p+1
@b = global double -0x1.0p-3
@c = global float 0x1.0p-149
define i32 @main() {
  ret i32 0
}
