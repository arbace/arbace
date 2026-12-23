; native-runtime-1222 (doc/core/BACKEND-PILOT.md §34): a program linked with C++'s runtime (bin/core-kernel llvm-native --runtime): a
; stack restored (llvm.stackrestore) in a module that unwinds: a loop's VLA, an exception thrown while one is live, taken by its
; function's landing pad, which restores and goes on, and one that leaves the function through its landing pad and is caught by
; main. 20000 turns of 4096 bytes: 80 MB if a restore gave nothing back. arbace/llvm/rt/dyn.c.ae's chain; without it (the
; pending-flag layer alone) the emitter refuses the function (direct/unwind).
;   caught 7
;   sum 199990000
;   left 8
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@_ZTIi = external constant ptr
@.sum = private constant [9 x i8] c"sum %ld\0A\00"
@.caught = private constant [11 x i8] c"caught %d\0A\00"
@.left = private constant [9 x i8] c"left %d\0A\00"

declare i32 @printf(ptr, ...) nounwind
declare ptr @__cxa_allocate_exception(i64) nounwind
declare void @__cxa_throw(ptr, ptr, ptr)
declare ptr @__cxa_begin_catch(ptr) nounwind
declare void @__cxa_end_catch()
declare i32 @__gxx_personality_v0(...)
declare i32 @llvm.eh.typeid.for.p0(ptr)
declare ptr @llvm.stacksave.p0()
declare void @llvm.stackrestore.p0(ptr)

define internal void @throw(i32 %v) noinline {
  %e = call ptr @__cxa_allocate_exception(i64 4)
  store i32 %v, ptr %e
  call void @__cxa_throw(ptr %e, ptr @_ZTIi, ptr null)
  unreachable
}

; the loop's VLA at each turn, its first and last words written and read; at turn 100 a throw while it is live
define internal i64 @loop(i64 %n) noinline personality ptr @__gxx_personality_v0 {
entry:
  br label %head
head:
  %i = phi i64 [ 0, %entry ], [ %i1, %next ]
  %s = phi i64 [ 0, %entry ], [ %s1, %next ]
  %sp = call ptr @llvm.stacksave.p0()
  %words = add i64 512, 0
  %v = alloca i64, i64 %words, align 16
  %last = getelementptr i64, ptr %v, i64 511
  store i64 %i, ptr %v
  store i64 1, ptr %last
  %is = icmp eq i64 %i, 100
  br i1 %is, label %raise, label %plain
raise:
  invoke void @throw(i32 7) to label %plain unwind label %pad
pad:
  %lp = landingpad { ptr, i32 } catch ptr @_ZTIi
  %ex = extractvalue { ptr, i32 } %lp, 0
  %obj = call ptr @__cxa_begin_catch(ptr %ex)
  %val = load i32, ptr %obj
  %p = call i32 (ptr, ...) @printf(ptr @.caught, i32 %val)
  call void @__cxa_end_catch()
  br label %next
plain:
  br label %next
next:
  %a = load i64, ptr %v
  %s1 = add i64 %s, %a
  call void @llvm.stackrestore.p0(ptr %sp)
  %i1 = add i64 %i, 1
  %more = icmp slt i64 %i1, %n
  br i1 %more, label %head, label %done
done:
  ret i64 %s1
}

; a VLA live when an exception leaves the function
define internal void @leaves(i64 %n) noinline personality ptr @__gxx_personality_v0 {
  %sp = call ptr @llvm.stacksave.p0()
  %v = alloca i8, i64 %n, align 16
  store i8 1, ptr %v
  invoke void @throw(i32 8) to label %ok unwind label %pad
ok:
  call void @llvm.stackrestore.p0(ptr %sp)
  ret void
pad:
  %lp = landingpad { ptr, i32 } cleanup
  call void @llvm.stackrestore.p0(ptr %sp)
  resume { ptr, i32 } %lp
}

define i32 @main() personality ptr @__gxx_personality_v0 {
  %s = call i64 @loop(i64 20000)
  %p = call i32 (ptr, ...) @printf(ptr @.sum, i64 %s)
  invoke void @leaves(i64 4096) to label %no unwind label %pad
no:
  ret i32 1
pad:
  %lp = landingpad { ptr, i32 } catch ptr @_ZTIi
  %ex = extractvalue { ptr, i32 } %lp, 0
  %obj = call ptr @__cxa_begin_catch(ptr %ex)
  %val = load i32, ptr %obj
  %q = call i32 (ptr, ...) @printf(ptr @.left, i32 %val)
  call void @__cxa_end_catch()
  ret i32 0
}
