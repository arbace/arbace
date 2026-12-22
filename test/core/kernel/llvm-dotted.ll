; CR5's direct emission, external names C does not take (after-tag 44, queue 833; doc/core/SPEC.md §13.11): a global, a function
; and an object's relocations named with a dot. The emitter keys an external global by its asm name (ti.A, the link's), the C
; builder by the C name the lowering gives it (g$ti$_A, its asm label kept); the bar keys both sides by the builder's, so each
; object's bytes (tab's and fp's relocations among them) and each function compare byte for byte. The base (390f780ff) gave
; the bar 8 problems ("object \"ti.A\": only the direct emission's", ...). bin/core-kernel llvm-sample checks the bar and its
; control (the emitted fragment's map from asm names dropped); bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator
; and by the composed path, each run's status 0, its error output empty and its output
;   ti.A 7 vt 11 22
;   ext.B 5
;   f.dot 42
;   tab 7 5
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@vt.x = private constant [2 x i64] [i64 11, i64 22]
@ti.A = constant { ptr, i32 } { ptr @vt.x, i32 7 }
@ext.B = global i32 5
@tab = constant [2 x ptr] [ptr @ti.A, ptr @ext.B]
@fp = global ptr @f.dot
@.a = private constant [19 x i8] c"ti.A %d vt %d %d\0A\00"
@.b = private constant [10 x i8] c"ext.B %d\0A\00"
@.c = private constant [10 x i8] c"f.dot %d\0A\00"
@.d = private constant [12 x i8] c"tab %d %d\0A\00"

declare i32 @printf(ptr, ...)

define i32 @f.dot(i32 %x) {
  %y = add i32 %x, 41
  ret i32 %y
}

define i32 @main() {
  %pa = getelementptr { ptr, i32 }, ptr @ti.A, i32 0, i32 1
  %a = load i32, ptr %pa
  %v = load ptr, ptr @ti.A
  %v0 = load i64, ptr %v
  %v1p = getelementptr i64, ptr %v, i64 1
  %v1 = load i64, ptr %v1p
  %r1 = call i32 (ptr, ...) @printf(ptr @.a, i32 %a, i64 %v0, i64 %v1)
  %b = load i32, ptr @ext.B
  %r2 = call i32 (ptr, ...) @printf(ptr @.b, i32 %b)
  %f = load ptr, ptr @fp
  %c = call i32 %f(i32 1)
  %r3 = call i32 (ptr, ...) @printf(ptr @.c, i32 %c)
  %t0 = load ptr, ptr @tab
  %t0a = getelementptr { ptr, i32 }, ptr %t0, i32 0, i32 1
  %x0 = load i32, ptr %t0a
  %t1p = getelementptr ptr, ptr @tab, i64 1
  %t1 = load ptr, ptr %t1p
  %x1 = load i32, ptr %t1
  %r4 = call i32 (ptr, ...) @printf(ptr @.d, i32 %x0, i32 %x1)
  ret i32 0
}
