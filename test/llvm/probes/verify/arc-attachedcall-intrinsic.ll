; verdict: valid
; rule: llvm/lib/IR/Verifier.cpp:3280-3284 and Function.cpp:987-992: hasAddressTaken skips a clang.arc.attachedcall bundle's operand (clang's ObjC ARC on arm64 Apple); read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare ptr @objc_msgSend(ptr, ptr, ...)
declare ptr @llvm.objc.retainAutoreleasedReturnValue(ptr)
declare void @llvm.objc.clang.arc.noop.use(...)
declare void @llvm.objc.release(ptr)

define ptr @f(ptr noundef %o, ptr noundef %sel) {
entry:
  %call = call ptr @objc_msgSend(ptr noundef %o, ptr noundef %sel) [ "clang.arc.attachedcall"(ptr @llvm.objc.retainAutoreleasedReturnValue) ]
  call void (...) @llvm.objc.clang.arc.noop.use(ptr %call)
  ret ptr %call
}
