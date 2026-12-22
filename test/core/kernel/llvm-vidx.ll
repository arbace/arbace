; CR5's direct emission, a vector index past the vector (queue 800's review, M1; doc/core/SPEC.md §13.9): LLVM's result is poison
; (an extractelement any value of the lane type, an insertelement a poison vector) and nothing outside the vector is read or
; written. The emitter clamps the index into the vector (LLVM's backend's clampDynamicVectorIndex): a constant to lane n-1, a
; variable by `and n-1` for 4 lanes and to n-1 when not below n for 3. Each function prints only values LLVM defines: the
; unrelated vectors beside the poisoned one, lanes an in-range index wrote or read, and a guard's select that drops the
; speculated extract (clang -O2's shape). bin/core-kernel llvm-direct runs it on ci and on CR3's evaluator, direct only: each
; run's status 0, its error output empty and its output
;   keep 1 2 3 4
;   sel -1 2
;   keep3 5 6 7
;   sel3 -1 7
;   in3 5 42 7
;   kconst 1 2 3 4
;   sum 10
; (39eebd08d's emitter wrote lane 3 of the unrelated vector, `keep 1 2 3 99`, and faulted on the speculated extract). The
; composed path shares the fault (arbace.cpp.lower's LL5 indexes the same way: main's after-tag item 10), so its run is not
; taken here.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.s4 = private unnamed_addr constant [16 x i8] c"%s %d %d %d %d\0A\00", align 1
@.s3 = private unnamed_addr constant [13 x i8] c"%s %d %d %d\0A\00", align 1
@.s2 = private unnamed_addr constant [10 x i8] c"%s %d %d\0A\00", align 1
@.s1 = private unnamed_addr constant [7 x i8] c"%s %d\0A\00", align 1
@n.keep = private constant [5 x i8] c"keep\00"
@n.sel = private constant [4 x i8] c"sel\00"
@n.keep3 = private constant [6 x i8] c"keep3\00"
@n.sel3 = private constant [5 x i8] c"sel3\00"
@n.in3 = private constant [4 x i8] c"in3\00"
@n.kconst = private constant [7 x i8] c"kconst\00"
@n.sum = private constant [4 x i8] c"sum\00"

declare i32 @printf(ptr noundef, ...)

; an insert at -1 and at 4 (4 lanes: `and 3`), its neighbour %w printed whole
define void @four(i32 %k, i32 %j) {
  %w = add <4 x i32> <i32 1, i32 2, i32 3, i32 4>, zeroinitializer
  %r = insertelement <4 x i32> <i32 10, i32 20, i32 30, i32 40>, i32 99, i32 %k
  %u = insertelement <4 x i32> <i32 50, i32 60, i32 70, i32 80>, i32 77, i32 %j
  %w0 = extractelement <4 x i32> %w, i64 0
  %w1 = extractelement <4 x i32> %w, i64 1
  %w2 = extractelement <4 x i32> %w, i64 2
  %w3 = extractelement <4 x i32> %w, i64 3
  %p = call i32 (ptr, ...) @printf(ptr @.s4, ptr @n.keep, i32 %w0, i32 %w1, i32 %w2, i32 %w3)
  ret void
}

; the extract speculated above its guard (an index of 10^9, then one in range)
define void @sel(i32 %k, i32 %i) {
  %v = add <4 x i32> <i32 1, i32 2, i32 3, i32 4>, zeroinitializer
  %e = extractelement <4 x i32> %v, i32 %k
  %ok = icmp ult i32 %k, 4
  %r = select i1 %ok, i32 %e, i32 -1
  %f = extractelement <4 x i32> %v, i32 %i
  %ok2 = icmp ult i32 %i, 4
  %s = select i1 %ok2, i32 %f, i32 -1
  %p = call i32 (ptr, ...) @printf(ptr @.s2, ptr @n.sel, i32 %r, i32 %s)
  ret void
}

; 3 lanes (not a power of two: the index clamped to 2): an insert at 5 and at -1, its neighbour printed; an extract at 7 under
; its guard and at 2; an insert at 1 in range
define void @three(i32 %k, i32 %m, i32 %x, i32 %i, i32 %one) {
  %w = add <3 x i32> <i32 5, i32 6, i32 7>, zeroinitializer
  %r = insertelement <3 x i32> <i32 10, i32 20, i32 30>, i32 99, i32 %k
  %t = insertelement <3 x i32> <i32 11, i32 21, i32 31>, i32 98, i32 %m
  %w0 = extractelement <3 x i32> %w, i64 0
  %w1 = extractelement <3 x i32> %w, i64 1
  %w2 = extractelement <3 x i32> %w, i64 2
  %p1 = call i32 (ptr, ...) @printf(ptr @.s3, ptr @n.keep3, i32 %w0, i32 %w1, i32 %w2)
  %e = extractelement <3 x i32> %w, i32 %x
  %ok = icmp ult i32 %x, 3
  %s = select i1 %ok, i32 %e, i32 -1
  %f = extractelement <3 x i32> %w, i32 %i
  %p2 = call i32 (ptr, ...) @printf(ptr @.s2, ptr @n.sel3, i32 %s, i32 %f)
  %y = insertelement <3 x i32> %w, i32 42, i32 %one
  %y0 = extractelement <3 x i32> %y, i64 0
  %y1 = extractelement <3 x i32> %y, i32 %one
  %y2 = extractelement <3 x i32> %y, i64 2
  %p3 = call i32 (ptr, ...) @printf(ptr @.s3, ptr @n.in3, i32 %y0, i32 %y1, i32 %y2)
  ret void
}

; constant indices past the vector: an insert at 7 and an extract at 5 (poison, unused), the neighbour printed
define void @kconst() {
  %w = add <4 x i32> <i32 1, i32 2, i32 3, i32 4>, zeroinitializer
  %r = insertelement <4 x i32> <i32 10, i32 20, i32 30, i32 40>, i32 99, i32 7
  %e = extractelement <4 x i32> %r, i32 5
  %w0 = extractelement <4 x i32> %w, i64 0
  %w1 = extractelement <4 x i32> %w, i64 1
  %w2 = extractelement <4 x i32> %w, i64 2
  %w3 = extractelement <4 x i32> %w, i64 3
  %p = call i32 (ptr, ...) @printf(ptr @.s4, ptr @n.kconst, i32 %w0, i32 %w1, i32 %w2, i32 %w3)
  ret void
}

; a reduction over an in-range variable insert's result: the clamp does not move an index in range
define void @sum(i32 %k) {
  %v = insertelement <4 x i32> <i32 1, i32 2, i32 0, i32 4>, i32 3, i32 %k
  %s = call i32 @llvm.vector.reduce.add.v4i32(<4 x i32> %v)
  %p = call i32 (ptr, ...) @printf(ptr @.s1, ptr @n.sum, i32 %s)
  ret void
}

declare i32 @llvm.vector.reduce.add.v4i32(<4 x i32>)

define i32 @main() {
  call void @four(i32 -1, i32 4)
  call void @sel(i32 1000000000, i32 1)
  call void @three(i32 5, i32 -1, i32 7, i32 2, i32 1)
  call void @kconst()
  call void @sum(i32 2)
  ret i32 0
}
