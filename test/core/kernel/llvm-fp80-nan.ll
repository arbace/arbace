; An x86_fp80's NaN constants keep their sign, their payload and their signaling bit (fault-classes-1223): every one had been
; __builtin_nanl(""), without a word. In an initializer and as an operand; its output
;   signaling 7fff a000000000000000
;   payload ffff c000000000000123
;   plain 7fff c000000000000000
;   operand ffff 8000000000000001
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@s = global x86_fp80 0xK7FFFA000000000000000, align 16
@p = global x86_fp80 0xKFFFFC000000000000123, align 16
@q = global x86_fp80 0xK7FFFC000000000000000, align 16
@o = global x86_fp80 0xK00000000000000000000, align 16
@.g = private constant [16 x i8] c"%s %04x %016lx\0A\00"
@.n0 = private constant [10 x i8] c"signaling\00"
@.n1 = private constant [8 x i8] c"payload\00"
@.n2 = private constant [6 x i8] c"plain\00"
@.n3 = private constant [8 x i8] c"operand\00"

declare i32 @printf(ptr, ...)

define void @show(ptr %n, ptr %x) {
  %m = load i64, ptr %x, align 8
  %h = getelementptr i8, ptr %x, i64 8
  %e = load i16, ptr %h, align 8
  %z = zext i16 %e to i32
  %r = call i32 (ptr, ...) @printf(ptr @.g, ptr %n, i32 %z, i64 %m)
  ret void
}

define i32 @main() {
  call void @show(ptr @.n0, ptr @s)
  call void @show(ptr @.n1, ptr @p)
  call void @show(ptr @.n2, ptr @q)
  store x86_fp80 0xKFFFF8000000000000001, ptr @o, align 16
  call void @show(ptr @.n3, ptr @o)
  ret i32 0
}
