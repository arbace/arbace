; unwind-arm64-1224: a throw through frames that a machine unwinder would find hard (doc/core/SPEC.md §13.10's protocol on the
; native path, BACKEND-PILOT.md §26): values of the catching loop (an i64 and a double, each changed every iteration) live across
; the throwing invoke; frames with a dynamic alloca, a fixed array past 4 KiB and one past 32 KiB, filled; a throw from the
; third frame down through a second whose cleanup reads its own values and resumes; the catch reads its loop's values, its own
; dynamic allocation and its 36 KiB array after the landing. Each value is printed, so a lost one shows.
;   start
;   normal 0 deep 3699 acc 3699 dacc 0.00
;   cleanup 1 x 1007 d 1.50 dyn 101 arr 1999
;   caught 1 from mid 1 acc 11098 dacc 1.00 buf 77 big 9
;   normal 2 deep 4699 acc 37995 dacc 2.50 sum 4103
;   cleanup 3 x 3007 d 4.50 dyn 103 arr 3999
;   caught 3 from mid 3 acc 113988 dacc 4.25 buf 77 big 9
;   end acc 113988 dacc 4.25 buf 77 big 9
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

; the fixture's own Itanium ABI, as llvm-eh-catch.ll's
%ti = type { ptr }
@vt = private constant [5 x ptr] [ptr null, ptr null, ptr @ti_is_pointer, ptr null, ptr @ti_do_catch]
@ti.A = constant %ti { ptr @vt }
@caught = internal global ptr null
@.terminate = private constant [10 x i8] c"terminate\00"

declare ptr @calloc(i64, i64) nounwind
declare i32 @printf(ptr, ...) nounwind
declare i32 @puts(ptr) nounwind
declare void @exit(i32) nounwind
declare i32 @_Unwind_RaiseException(ptr)
declare i32 @__gxx_personality_v0(...)
declare i32 @llvm.eh.typeid.for.p0(ptr)
declare void @llvm.memset.p0.i64(ptr, i8, i64, i1)

define internal zeroext i1 @ti_is_pointer(ptr %t) nounwind {
  ret i1 false
}
define internal zeroext i1 @ti_do_catch(ptr %t, ptr %thrown, ptr %pp, i32 %outer) nounwind {
  %eq = icmp eq ptr %t, %thrown
  ret i1 %eq
}
define ptr @__cxa_allocate_exception(i64 %n) nounwind {
  %sz = add i64 %n, 112
  %h = call ptr @calloc(i64 1, i64 %sz)
  %o = getelementptr i8, ptr %h, i64 112
  ret ptr %o
}
define void @__cxa_throw(ptr %o, ptr %t, ptr %dtor) {
  %h = getelementptr i8, ptr %o, i64 -112
  store ptr %t, ptr %h
  %ue = getelementptr i8, ptr %o, i64 -32
  store i64 5138137972254386944, ptr %ue
  %r = call i32 @_Unwind_RaiseException(ptr %ue)
  %b = call ptr @__cxa_begin_catch(ptr %ue)
  call void @_ZSt9terminatev()
  unreachable
}
define ptr @__cxa_begin_catch(ptr %ue) nounwind {
  store ptr %ue, ptr @caught
  %a = getelementptr i8, ptr %ue, i64 -8
  %p = load ptr, ptr %a
  ret ptr %p
}
define void @__cxa_end_catch() nounwind {
  ret void
}
define void @_ZSt9terminatev() nounwind {
  %r = call i32 @puts(ptr @.terminate)
  call void @exit(i32 3)
  unreachable
}
define void @thrower(i32 %v) {
  %e = call ptr @__cxa_allocate_exception(i64 4)
  store i32 %v, ptr %e
  call void @__cxa_throw(ptr %e, ptr @ti.A, ptr null)
  unreachable
}

@.normal = private constant [45 x i8] c"normal %d deep %ld acc %ld dacc %.2f sum %d\0A\00"
@.normal0 = private constant [38 x i8] c"normal %d deep %ld acc %ld dacc %.2f\0A\00"
@.cleanup = private constant [41 x i8] c"cleanup %d x %ld d %.2f dyn %ld arr %ld\0A\00"
@.caught = private constant [56 x i8] c"caught %d from mid %d acc %ld dacc %.2f buf %ld big %d\0A\00"
@.start = private constant [6 x i8] c"start\00"
@.end = private constant [38 x i8] c"end acc %ld dacc %.2f buf %ld big %d\0A\00"

; the third frame: a 40000-byte and a 6000-byte array and k+1 i64s of dynamic allocation, filled; k odd throws k, else returns
; a byte of each array plus its allocation's first word (3699 + 500 k)
define i64 @deep(i32 %k) {
entry:
  %big = alloca [40000 x i8], align 16
  %mid = alloca [6000 x i8], align 16
  %n = add i32 %k, 1
  %n64 = zext i32 %n to i64
  %dyn = alloca i64, i64 %n64, align 16
  call void @llvm.memset.p0.i64(ptr %big, i8 7, i64 40000, i1 false)
  call void @llvm.memset.p0.i64(ptr %mid, i8 5, i64 6000, i1 false)
  %k64 = sext i32 %k to i64
  %w = mul i64 %k64, 500
  %w2 = add i64 %w, 3687
  store i64 %w2, ptr %dyn
  %odd = and i32 %k, 1
  %t = icmp ne i32 %odd, 0
  br i1 %t, label %throw, label %ret
throw:
  call void @thrower(i32 %k)
  unreachable
ret:
  %b = getelementptr i8, ptr %big, i64 39999
  %bv = load i8, ptr %b
  %m = getelementptr i8, ptr %mid, i64 5999
  %mv = load i8, ptr %m
  %dv = load i64, ptr %dyn
  %b64 = zext i8 %bv to i64
  %m64 = zext i8 %mv to i64
  %s1 = add i64 %b64, %m64
  %s2 = add i64 %s1, %dv
  ret i64 %s2
}

; the second frame: k+3 i64s of dynamic allocation, an 8000-byte array of i64s, an i64 and a double, live across the invoke of
; deep; its cleanup prints them and resumes
define i64 @mid(i32 %k) personality ptr @__gxx_personality_v0 {
entry:
  %arr = alloca [1000 x i64], align 16
  %n = add i32 %k, 3
  %n64 = zext i32 %n to i64
  %dyn = alloca i64, i64 %n64, align 16
  %k64 = sext i32 %k to i64
  %dv = add i64 %k64, 100
  store i64 %dv, ptr %dyn
  %last = getelementptr i64, ptr %arr, i64 999
  %lv = mul i64 %k64, 1000
  %lv2 = add i64 %lv, 999
  store i64 %lv2, ptr %last
  %x0 = mul i64 %k64, 1000
  %x = add i64 %x0, 7
  %kd = sitofp i32 %k to double
  %d = fmul double %kd, 1.5
  %r = invoke i64 @deep(i32 %k) to label %ok unwind label %clean
ok:
  %s = add i64 %r, %x
  %s2 = sub i64 %s, %x
  ret i64 %s2
clean:
  %p = landingpad { ptr, i32 } cleanup
  %dy = load i64, ptr %dyn
  %la = load i64, ptr %last
  %c = call i32 (ptr, ...) @printf(ptr @.cleanup, i32 %k, i64 %x, double %d, i64 %dy, i64 %la)
  resume { ptr, i32 } %p
}

define i32 @three() {
  ret i32 3
}

define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  %big = alloca [36000 x i8], align 16
  %cnt = call i32 @three()
  %c64 = zext i32 %cnt to i64
  %buf = alloca i64, i64 %c64, align 16
  store i64 77, ptr %buf
  call void @llvm.memset.p0.i64(ptr %big, i8 9, i64 36000, i1 false)
  %cs = call i32 @puts(ptr @.start)
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %i2, %p0 ], [ %i2, %p1 ], [ %i2c, %endcatch ]
  %acc = phi i64 [ 0, %entry ], [ %acc3, %p0 ], [ %acc3, %p1 ], [ %accn, %endcatch ]
  %dacc = phi double [ 0.0, %entry ], [ %dacc3, %p0 ], [ %dacc3, %p1 ], [ %daccn, %endcatch ]
  %done = icmp sge i32 %i, 4
  br i1 %done, label %out, label %body
body:
  %a1 = mul i64 %acc, 3
  %i64 = sext i32 %i to i64
  %accn = add i64 %a1, %i64
  %dh = fmul double %dacc, 5.000000e-01
  %di = sitofp i32 %i to double
  %daccn = fadd double %dh, %di
  %r = invoke i64 @mid(i32 %i) to label %next unwind label %lpad
next:
  %acc3 = add i64 %accn, %r
  %dacc3 = fadd double %daccn, 0.0
  %i2 = add i32 %i, 1
  %bb0 = getelementptr i8, ptr %big, i64 35999
  %bg0 = load i8, ptr %bb0
  %bg032 = zext i8 %bg0 to i32
  %sum = add i32 %bg032, 4094
  %isz = icmp eq i32 %i, 0
  br i1 %isz, label %p0, label %p1
p0:
  %c0 = call i32 (ptr, ...) @printf(ptr @.normal0, i32 %i, i64 %r, i64 %acc3, double %dacc3)
  br label %loop
p1:
  %c1 = call i32 (ptr, ...) @printf(ptr @.normal, i32 %i, i64 %r, i64 %acc3, double %dacc3, i32 %sum)
  br label %loop
lpad:
  %p = landingpad { ptr, i32 } catch ptr @ti.A
  %x = extractvalue { ptr, i32 } %p, 0
  %obj = call ptr @__cxa_begin_catch(ptr %x)
  %v = load i32, ptr %obj
  %bv = load i64, ptr %buf
  %bb = getelementptr i8, ptr %big, i64 35999
  %bg = load i8, ptr %bb
  %bg32 = zext i8 %bg to i32
  %c2 = call i32 (ptr, ...) @printf(ptr @.caught, i32 %v, i32 %i, i64 %accn, double %daccn, i64 %bv, i32 %bg32)
  call void @__cxa_end_catch()
  br label %endcatch
endcatch:
  %i2c = add i32 %i, 1
  br label %loop
out:
  %bve = load i64, ptr %buf
  %bbe = getelementptr i8, ptr %big, i64 35999
  %bge = load i8, ptr %bbe
  %bge32 = zext i8 %bge to i32
  %ce = call i32 (ptr, ...) @printf(ptr @.end, i64 %acc, double %dacc, i64 %bve, i32 %bge32)
  ret i32 0
}
