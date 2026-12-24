; The floating exceptions of a program that asks for them (fp-flags-1224, doc/core/SPEC.md §12): clang's IR says nothing of them, so
; the mark is the link's, which finds fetestexcept named, and each operation of double and float then raises what x86-64's
; raises, on the composed road, the evaluator and the image. The operands are volatile, so every operation is at run time.
;   none 0
;   1/3 20
;   1/0 4
;   0/0 1
;   max*2 28
;   min*0.3 30
;   (float) 20
;   nan < 1 1
;   (int)2.5 20
target triple = "x86_64-unknown-linux-gnu"

@d = global [6 x double] [double 1.0, double 3.0, double 0.0, double 0x7FEFFFFFFFFFFFFF, double 0x0010000000000000, double 0x7FF8000000000000]
@sink = global double 0.0
@fs = global float 0.0
@is = global i32 0
@s0 = constant [9 x i8] c"none %x\0A\00"
@s1 = constant [8 x i8] c"1/3 %x\0A\00"
@s2 = constant [8 x i8] c"1/0 %x\0A\00"
@s3 = constant [8 x i8] c"0/0 %x\0A\00"
@s4 = constant [10 x i8] c"max*2 %x\0A\00"
@s5 = constant [12 x i8] c"min*0.3 %x\0A\00"
@s6 = constant [12 x i8] c"(float) %x\0A\00"
@s7 = constant [12 x i8] c"nan < 1 %x\0A\00"
@s8 = constant [13 x i8] c"(int)2.5 %x\0A\00"

declare i32 @printf(ptr, ...)
declare i32 @fetestexcept(i32)
declare i32 @feclearexcept(i32)

define double @at(i64 %i) {
  %p = getelementptr [6 x double], ptr @d, i64 0, i64 %i
  %v = load volatile double, ptr %p
  ret double %v
}

define void @say(ptr %f) {
  %x = call i32 @fetestexcept(i32 63)
  %r = call i32 (ptr, ...) @printf(ptr %f, i32 %x)
  %c = call i32 @feclearexcept(i32 63)
  ret void
}

define i32 @main() {
  %one = call double @at(i64 0)
  %three = call double @at(i64 1)
  %zero = call double @at(i64 2)
  %max = call double @at(i64 3)
  %min = call double @at(i64 4)
  %nan = call double @at(i64 5)
  %c = call i32 @feclearexcept(i32 63)
  call void @say(ptr @s0)
  %a = fdiv double %one, %three
  store volatile double %a, ptr @sink
  call void @say(ptr @s1)
  %b = fdiv double %one, %zero
  store volatile double %b, ptr @sink
  call void @say(ptr @s2)
  %e = fdiv double %zero, %zero
  store volatile double %e, ptr @sink
  call void @say(ptr @s3)
  %f = fmul double %max, 2.0
  store volatile double %f, ptr @sink
  call void @say(ptr @s4)
  %g = fmul double %min, 0x3FD3333333333333
  store volatile double %g, ptr @sink
  call void @say(ptr @s5)
  %h = fptrunc double %a to float
  store volatile float %h, ptr @fs
  call void @say(ptr @s6)
  %i = fcmp olt double %nan, 1.0
  %j = zext i1 %i to i32
  store volatile i32 %j, ptr @is
  call void @say(ptr @s7)
  %k = fdiv double %one, 0x3FD999999999999A
  %l = call i32 @feclearexcept(i32 63)
  %m = fptosi double %k to i32
  store volatile i32 %m, ptr @is
  call void @say(ptr @s8)
  ret i32 0
}
