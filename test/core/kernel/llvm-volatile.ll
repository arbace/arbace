; c-volatile-1222 (doc/core/SPEC.md §12.10): LLVM IR's volatile loads and stores, each an access of the flat dialect with its mark
; (vol) on both paths; the plain ones beside them with none. bin/core-kernel llvm-sample holds the direct emission's functions to
; the composed path's byte for byte and counts the marks, 11; main returns 42.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-alpine-linux-musl"

@i = global i32 5, align 4
@b = global i8 7, align 1
@d = global double 2.5, align 8
@w = global i128 11, align 16
@p = global ptr @i, align 8
@n = global i32 0, align 4

define i32 @ints(ptr %x) {
  %a = load volatile i32, ptr @i, align 4
  %c = load i32, ptr @i, align 4
  %e = load volatile i8, ptr @b, align 1
  %z = zext i8 %e to i32
  store volatile i32 %z, ptr %x, align 4
  store i32 %c, ptr @n, align 4
  store volatile i8 1, ptr @b, align 1
  %s = add i32 %a, %z
  ret i32 %s
}

define double @reals() {
  %a = load volatile double, ptr @d, align 8
  %c = fadd double %a, 1.5
  store volatile double %c, ptr @d, align 8
  ret double %c
}

define i32 @wide() {
  %a = load volatile i128, ptr @w, align 16
  %c = add i128 %a, 1
  store volatile i128 %c, ptr @w, align 16
  %t = trunc i128 %c to i32
  ret i32 %t
}

define i32 @through() {
  %q = load volatile ptr, ptr @p, align 8
  %a = load volatile i32, ptr %q, align 4
  %u = load volatile i32, ptr %q, align 4
  %s = add i32 %a, %u
  ret i32 %s
}

define i32 @main() {
  %x = alloca i32, align 4
  %a = call i32 @ints(ptr %x)
  %r = call double @reals()
  %f = fptosi double %r to i32
  %w = call i32 @wide()
  %t = call i32 @through()
  %l = load i32, ptr %x, align 4
  %s0 = add i32 %a, %f
  %s1 = add i32 %s0, %w
  %s2 = add i32 %s1, %t
  %s3 = add i32 %s2, %l
  %s4 = add i32 %s3, -3
  ret i32 %s4
}
