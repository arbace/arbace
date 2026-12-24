; verdict: valid
; rule: llvm/lib/IR/AutoUpgrade.cpp:1450-1455, 5341-5345: a two-argument coro.end upgraded, its token appended; read from LLVM 23.1.5's source (llvm-verify-1224's seventh pack: llvm-verify-3-1224, opt 23.1.5's answers on its modules to confirm them)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare void @llvm.coro.end(ptr, i1)
define void @f(ptr %h) {
  call void @llvm.coro.end(ptr %h, i1 false)
  ret void
}
