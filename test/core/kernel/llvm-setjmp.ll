; setjmp and longjmp across frames on the direct emission (llvm-direct-real-1223, doc/core/SPEC.md §58.1): Lua's
; luaD_rawrunprotected calls setjmp (returns_twice) and its errors longjmp to it from frames below; the emitter called setjmp as a
; plain function, so the longjmp found a frame that had returned (flatrun: fault: longjmp to a frame that returned). A setjmp is
; now ci's setjmp statement (SjStmt) and its function's body an sjbody, as C's builder makes them. The rows: a setjmp then a call
; that longjmps from two frames down, its value read after either return (twice); setjmp's buffer taken again by _setjmp in a
; loop, a counter in memory carried across four longjmps; longjmp with 0, setjmp returning 1. The expected output is lli's (LLVM
; 23.1.5 on arm64, the module without its target lines, which lli runs on this host). bin/core-kernel llvm-direct runs it on ci
; and on CR3's evaluator, each run's status 0, its error output empty and its output
;   r 3 2
;   r 7 2
;   l 0 0
;   l 1 1
;   l 2 2
;   l 3 3
;   e 1 0
;   n 3 7

target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@buf = global [512 x i8] zeroinitializer, align 16
@b2 = global [512 x i8] zeroinitializer, align 16
@fmt = private constant [10 x i8] c"%s %d %d\0A\00"
@nr = private constant [2 x i8] c"r\00"
@nl = private constant [2 x i8] c"l\00"
@nn = private constant [2 x i8] c"n\00"
@ne = private constant [2 x i8] c"e\00"
@depth = global i32 0

declare i32 @printf(ptr, ...)
declare i32 @setjmp(ptr) #0
declare i32 @_setjmp(ptr) #0
declare void @longjmp(ptr, i32) #1

; two frames down, then back to the setjmp with v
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
  call void @longjmp(ptr @buf, i32 %v) #1
  unreachable
}

; Lua's shape (luaD_rawrunprotected): setjmp, then the call that may longjmp, the status read after either return
define i32 @protected(i32 %v) {
  %st = alloca i32, align 4
  store i32 0, ptr %st
  store i32 0, ptr @depth
  %r = call i32 @setjmp(ptr @buf) #0
  %z = icmp eq i32 %r, 0
  br i1 %z, label %first, label %back
first:
  call void @deep(i32 %v)
  store i32 -1, ptr %st
  br label %out
back:
  store i32 %r, ptr %st
  br label %out
out:
  %s = load i32, ptr %st
  %d = load i32, ptr @depth
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @nr, i32 %s, i32 %d)
  ret i32 %s
}

; a setjmp taken again and again in a loop: each longjmp returns to it with the count, a counter in memory, till 4
define void @loop() {
  %n = alloca i32, align 4
  store i32 0, ptr %n
  %r = call i32 @_setjmp(ptr @b2) #0
  %k = load i32, ptr %n
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @nl, i32 %r, i32 %k)
  %k1 = add i32 %k, 1
  store i32 %k1, ptr %n
  %c = icmp slt i32 %k1, 4
  br i1 %c, label %jump, label %done
jump:
  call void @longjmp(ptr @b2, i32 %k1) #1
  unreachable
done:
  ret void
}

; longjmp with 0 makes setjmp return 1
define void @zero() {
  %r = call i32 @setjmp(ptr @buf) #0
  %z = icmp eq i32 %r, 0
  br i1 %z, label %j, label %x
j:
  call void @longjmp(ptr @buf, i32 0) #1
  unreachable
x:
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @ne, i32 %r, i32 0)
  ret void
}

define i32 @main() {
  %a = call i32 @protected(i32 3)
  %b = call i32 @protected(i32 7)
  call void @loop()
  call void @zero()
  call i32 (ptr, ...) @printf(ptr @fmt, ptr @nn, i32 %a, i32 %b)
  ret i32 0
}

attributes #0 = { returns_twice }
attributes #1 = { noreturn }
