; verdict: invalid subvector operand of vector_insert would overrun the vector being inserted into.
; rule: llvm/lib/IR/Verifier.cpp:6809 visitIntrinsicCall's vector_insert: a subvector past the vector's end; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare <8 x i32> @llvm.vector.insert.v8i32.v4i32(<8 x i32>, <4 x i32>, i64)
define i32 @main() {
  %v = call <8 x i32> @llvm.vector.insert.v8i32.v4i32(<8 x i32> zeroinitializer, <4 x i32> <i32 7, i32 7, i32 7, i32 7>, i64 8)
  %e = extractelement <8 x i32> %v, i64 0
  ret i32 %e
}
