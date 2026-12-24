; verdict: invalid vector_extract index must be a constant multiple of the result type's known minimum vector length.
; rule: llvm/lib/IR/Verifier.cpp:6830 visitIntrinsicCall's vector_extract: an index not a multiple of the result's length; LLVM 23.1.5 refuses it so (opt -passes=verify on amd64, llvm-verify-1224's pack)
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare <4 x i32> @llvm.vector.extract.v4i32.v8i32(<8 x i32>, i64)
define i32 @main() {
  %v = call <4 x i32> @llvm.vector.extract.v4i32.v8i32(<8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>, i64 1)
  %e = extractelement <4 x i32> %v, i64 1
  ret i32 %e
}
