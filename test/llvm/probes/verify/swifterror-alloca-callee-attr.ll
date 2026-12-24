; verdict: valid
; rule: llvm/lib/IR/Verifier.cpp:4629-4639 and Instructions.cpp:416-440: a swifterror alloca passed to a callee declaring swifterror; read from LLVM 23.1.5's source (llvm-verify-1224's third pack: a656's reading and the census)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
declare swiftcc void @callee(ptr swifterror)

define swiftcc i32 @g() {
entry:
  %errorslot = alloca swifterror ptr, align 8
  store ptr null, ptr %errorslot, align 8
  call swiftcc void @callee(ptr %errorslot)
  %e = load ptr, ptr %errorslot, align 8
  %z = icmp eq ptr %e, null
  %r = zext i1 %z to i32
  ret i32 %r
}
