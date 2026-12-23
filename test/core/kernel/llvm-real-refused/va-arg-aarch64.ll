; llvmi: refused (target): lower: a va_list of aarch64-unknown-linux-musl (the va_arg instruction): ci's is x86-64's
; AAPCS64's va_list made by hand, its general registers used up (gr_offs 0), the next argument 42 at its stack pointer: lli prints 42; llvmi before the refusal: a segmentation fault at 0x0 in first
target triple = "aarch64-unknown-linux-musl"
@fmt = private constant [5 x i8] c"%ld\0A\00"
@arg = global i64 42
declare i32 @printf(ptr, ...)
define i64 @first(ptr %ap) {
  %v = va_arg ptr %ap, i64
  ret i64 %v
}
define i32 @main() {
  %ap = alloca { ptr, ptr, ptr, i32, i32 }, align 8
  store ptr @arg, ptr %ap, align 8
  %p1 = getelementptr i8, ptr %ap, i64 8
  store ptr null, ptr %p1, align 8
  %p2 = getelementptr i8, ptr %ap, i64 16
  store ptr null, ptr %p2, align 8
  %p3 = getelementptr i8, ptr %ap, i64 24
  store i32 0, ptr %p3, align 8
  %p4 = getelementptr i8, ptr %ap, i64 28
  store i32 0, ptr %p4, align 4
  %v = call i64 @first(ptr %ap)
  %r = call i32 (ptr, ...) @printf(ptr @fmt, i64 %v)
  ret i32 0
}
