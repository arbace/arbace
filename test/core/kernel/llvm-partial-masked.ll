; Two vector intrinsics clang 23.1.5 writes for ordinary C (llvm-ordinary-1225): llvm.vector.partial.reduce.add, arm64's -O3 dot
; products and sums of widened lanes (02-dot-product.c, 44-insertion-sort.c of the round's programs), and llvm.masked.load, x86-64-v3's
; -O3 for a fully unrolled loop with a hole in its lanes (59-poly-unroll.c). The composed road refused both (intrinsic). A partial
; reduction's lanes are LangRef's to choose, so only its whole sum is printed: the accumulator's lanes plus the input's. A masked
; load reads the lanes its mask names and gives the pass-through's for the others; the last load's inactive lanes lie past the end of
; @arr, so a lowering that read them anyway would read outside the object. bin/core-kernel llvm-composed runs it by llvmi, its output
;   partial 370 109 4
;   masked 11 9 33 44 9
;   tail 33 44 55 7 7
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@arr = global [5 x i32] [i32 11, i32 22, i32 33, i32 44, i32 55], align 4
@in8 = global <8 x i32> <i32 10, i32 20, i32 30, i32 40, i32 50, i32 60, i32 70, i32 80>, align 32
@.p = private constant [19 x i8] c"partial %d %ld %d\0A\00"
@.m = private constant [23 x i8] c"masked %d %d %d %d %d\0A\00"
@.t = private constant [21 x i8] c"tail %d %d %d %d %d\0A\00"

declare i32 @printf(ptr, ...)
declare <4 x i32> @llvm.vector.partial.reduce.add.v4i32.v8i32(<4 x i32>, <8 x i32>)
declare <2 x i64> @llvm.vector.partial.reduce.add.v2i64.v4i64(<2 x i64>, <4 x i64>)
declare <4 x i8> @llvm.vector.partial.reduce.add.v4i8.v16i8(<4 x i8>, <16 x i8>)
declare i32 @llvm.vector.reduce.add.v4i32(<4 x i32>)
declare i64 @llvm.vector.reduce.add.v2i64(<2 x i64>)
declare i8 @llvm.vector.reduce.add.v4i8(<4 x i8>)
declare <5 x i32> @llvm.masked.load.v5i32.p0(ptr, <5 x i1>, <5 x i32>)

define i32 @main() {
  %in = load <8 x i32>, ptr @in8, align 32
  %p1 = call <4 x i32> @llvm.vector.partial.reduce.add.v4i32.v8i32(<4 x i32> <i32 1, i32 2, i32 3, i32 4>, <8 x i32> %in)
  %s1 = call i32 @llvm.vector.reduce.add.v4i32(<4 x i32> %p1)
  %w = sext <4 x i32> <i32 1, i32 2, i32 3, i32 4> to <4 x i64>
  %p2 = call <2 x i64> @llvm.vector.partial.reduce.add.v2i64.v4i64(<2 x i64> <i64 100, i64 -1>, <4 x i64> %w)
  %s2 = call i64 @llvm.vector.reduce.add.v2i64(<2 x i64> %p2)
  %p3 = call <4 x i8> @llvm.vector.partial.reduce.add.v4i8.v16i8(<4 x i8> <i8 1, i8 1, i8 1, i8 1>, <16 x i8> <i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16, i8 -16>)
  %s3 = call i8 @llvm.vector.reduce.add.v4i8(<4 x i8> %p3)
  %s3w = sext i8 %s3 to i32
  %r0 = call i32 (ptr, ...) @printf(ptr @.p, i32 %s1, i64 %s2, i32 %s3w)
  %m = call <5 x i32> @llvm.masked.load.v5i32.p0(ptr align 4 @arr, <5 x i1> <i1 true, i1 false, i1 true, i1 true, i1 false>, <5 x i32> <i32 9, i32 9, i32 9, i32 9, i32 9>)
  %m0 = extractelement <5 x i32> %m, i32 0
  %m1 = extractelement <5 x i32> %m, i32 1
  %m2 = extractelement <5 x i32> %m, i32 2
  %m3 = extractelement <5 x i32> %m, i32 3
  %m4 = extractelement <5 x i32> %m, i32 4
  %r1 = call i32 (ptr, ...) @printf(ptr @.m, i32 %m0, i32 %m1, i32 %m2, i32 %m3, i32 %m4)
  %tp = getelementptr inbounds [5 x i32], ptr @arr, i64 0, i64 2
  %t = call <5 x i32> @llvm.masked.load.v5i32.p0(ptr align 4 %tp, <5 x i1> <i1 true, i1 true, i1 true, i1 false, i1 false>, <5 x i32> <i32 7, i32 7, i32 7, i32 7, i32 7>)
  %t0 = extractelement <5 x i32> %t, i32 0
  %t1 = extractelement <5 x i32> %t, i32 1
  %t2 = extractelement <5 x i32> %t, i32 2
  %t3 = extractelement <5 x i32> %t, i32 3
  %t4 = extractelement <5 x i32> %t, i32 4
  %r2 = call i32 (ptr, ...) @printf(ptr @.t, i32 %t0, i32 %t1, i32 %t2, i32 %t3, i32 %t4)
  ret i32 0
}
