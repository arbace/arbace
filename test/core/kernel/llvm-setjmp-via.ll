; setjmp called other than directly on the direct emission (llvm-direct-real-1223, doc/core/SPEC.md §59.1; a reader's SJ2 and
; SJ3): through a load of a file-scope object initialized with setjmp (C's `static int (*sj)(jmp_buf) = setjmp;`, mir's
; new/setjmp2.c), which C's builder takes for a setjmp statement by its setjmp-aliases rule; and reached by an invoke (a frame
; with cleanups). The emitter made a setjmp statement only of a call naming setjmp, so each of these was a plain call and its
; longjmp found a frame that had returned (status 139). Each is now ci's setjmp statement, the invoke's statements (the call and
; its edges) inside it. The rows: the alias's setjmp, then a longjmp from two frames down with 6, then with 0 (setjmp returning
; 1); the invoke's with 9; each printing its value and how many times the statements before the setjmp ran (once). The expected
; output is lli's (LLVM 23.1.5 on arm64, the module without its target lines). bin/core-kernel llvm-direct runs it on ci and on
; CR3's evaluator, each run's status 0, its error output empty and its output
;   a 6 1
;   a 1 1
;   i 9 1

target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@buf = global [512 x i8] zeroinitializer, align 16
@fmt = private constant [10 x i8] c"%s %d %d\0A\00"
@na = private constant [2 x i8] c"a\00"
@ni = private constant [2 x i8] c"i\00"
@nu = private constant [2 x i8] c"u\00"
@depth = global i32 0
@side = global i32 0
@sjp = internal global ptr @setjmp

declare i32 @printf(ptr, ...)
declare i32 @setjmp(ptr) #0
declare void @longjmp(ptr, i32) #1
declare i32 @__gxx_personality_v0(...)

; two frames down, then back to @buf's setjmp with v
define void @deep(i32 %v) {
  %d = load i32, ptr @depth
  %d1 = add i32 %d, 1
  store i32 %d1, ptr @depth
  %c = icmp slt i32 %d1, 2
  br i1 %c, label %again, label %jump
again:
  call void @deep(i32 %v)
  ret void
jump:
  store i32 0, ptr @depth
  call void @longjmp(ptr @buf, i32 %v) #1
  unreachable
}

; SJ2: setjmp called through a load of a file-scope object initialized with it (C's `static int (*sj)(jmp_buf) = setjmp;`)
define void @alias(i32 %v) {
  %s0 = load i32, ptr @side
  %s1 = add i32 %s0, 1
  store i32 %s1, ptr @side
  %fp = load ptr, ptr @sjp
  %b = call i32 %fp(ptr @buf) #0
  %z = icmp ne i32 %b, 0
  br i1 %z, label %back, label %go
go:
  call void @deep(i32 %v)
  unreachable
back:
  %s = load i32, ptr @side
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @na, i32 %b, i32 %s)
  ret void
}

; SJ3: setjmp reached by an invoke (a frame with cleanups calls it so), its normal edge taken by both returns
define void @viainv(i32 %v) personality ptr @__gxx_personality_v0 {
  %s0 = load i32, ptr @side
  %s1 = add i32 %s0, 1
  store i32 %s1, ptr @side
  %r = invoke i32 @setjmp(ptr @buf) #0 to label %ok unwind label %lp
ok:
  %z = icmp ne i32 %r, 0
  br i1 %z, label %back, label %go
go:
  call void @deep(i32 %v)
  unreachable
back:
  %s = load i32, ptr @side
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @ni, i32 %r, i32 %s)
  ret void
lp:
  %l = landingpad { ptr, i32 } cleanup
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @nu, i32 0, i32 0)
  resume { ptr, i32 } %l
}

define i32 @main() {
  store i32 0, ptr @side
  call void @alias(i32 6)
  store i32 0, ptr @side
  call void @alias(i32 0)
  store i32 0, ptr @side
  call void @viainv(i32 9)
  ret i32 0
}

attributes #0 = { returns_twice }
attributes #1 = { noreturn }
