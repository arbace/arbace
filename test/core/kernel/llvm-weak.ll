; An extern_weak name nothing defines is null, LLVM's own answer and gcc's (doc/core/SPEC.md §13.11, 833-5 (b)): a function's address
; compared with null, in a table and a structure of a static initializer, through a pointer, a call guarded by it, and an object's
; address; beside one the C library's start brings (exit), which is not null. bin/core-kernel llvm-direct runs it on ci, on CR3's
; evaluator and by the composed path, each run's status 0, its error output empty and its output
;   address 0 0
;   table 0 1 0
;   guarded -1 -1
;   object 0
;   exit 1
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@tab = global [2 x ptr] [ptr @weak_absent, ptr @here]
@st = constant { i32, ptr } { i32 1, ptr @weak_value }
@weak_object = extern_weak global i32
@.a = private constant [15 x i8] c"address %d %d\0A\00"
@.t = private constant [16 x i8] c"table %d %d %d\0A\00"
@.g = private constant [15 x i8] c"guarded %d %d\0A\00"
@.o = private constant [11 x i8] c"object %d\0A\00"
@.e = private constant [9 x i8] c"exit %d\0A\00"

declare extern_weak void @weak_absent()
declare extern_weak i32 @weak_value(i32)
declare extern_weak void @exit(i32)
declare i32 @printf(ptr, ...)

define i32 @here(i32 %x) {
  ret i32 %x
}

define i32 @through(ptr %f) {
entry:
  %n = icmp eq ptr %f, null
  br i1 %n, label %no, label %yes
yes:
  %r = call i32 %f(i32 3)
  ret i32 %r
no:
  ret i32 -1
}

define i32 @main() {
entry:
  %a = icmp ne ptr @weak_absent, null
  %a1 = zext i1 %a to i32
  %b = ptrtoint ptr @weak_value to i64
  %b1 = trunc i64 %b to i32
  %r1 = call i32 (ptr, ...) @printf(ptr @.a, i32 %a1, i32 %b1)
  %t0 = load ptr, ptr @tab
  %t0n = icmp ne ptr %t0, null
  %t0i = zext i1 %t0n to i32
  %t1p = getelementptr ptr, ptr @tab, i64 1
  %t1 = load ptr, ptr %t1p
  %t1n = icmp ne ptr %t1, null
  %t1i = zext i1 %t1n to i32
  %sp = getelementptr { i32, ptr }, ptr @st, i32 0, i32 1
  %s = load ptr, ptr %sp
  %sn = icmp ne ptr %s, null
  %si = zext i1 %sn to i32
  %r2 = call i32 (ptr, ...) @printf(ptr @.t, i32 %t0i, i32 %t1i, i32 %si)
  %has = icmp ne ptr @weak_value, null
  br i1 %has, label %call, label %skip
call:
  %v = call i32 @weak_value(i32 1)
  br label %skip
skip:
  %g = phi i32 [ -1, %entry ], [ %v, %call ]
  %g2 = call i32 @through(ptr @weak_value)
  %r3 = call i32 (ptr, ...) @printf(ptr @.g, i32 %g, i32 %g2)
  %o = icmp ne ptr @weak_object, null
  %o1 = zext i1 %o to i32
  %r4 = call i32 (ptr, ...) @printf(ptr @.o, i32 %o1)
  %e = icmp ne ptr @exit, null
  %e1 = zext i1 %e to i32
  %r5 = call i32 (ptr, ...) @printf(ptr @.e, i32 %e1)
  ret i32 0
}
