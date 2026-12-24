; verdict: invalid comdat global value has private linkage
; rule: llvm/lib/IR/Verifier.cpp:1780 visitComdat: in COFF, the comdat's global value private; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

target triple = "x86_64-pc-windows-msvc"
$c = comdat any
@c = private global i32 7, comdat
define i32 @main() {
  %v = load i32, ptr @c, align 4
  ret i32 %v
}
