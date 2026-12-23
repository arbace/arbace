; native-runtime-1222 (doc/core/BACKEND-PILOT.md §34): a program linked with C++'s runtime (bin/core-kernel llvm-native --runtime): a
; std::runtime_error thrown three frames down and caught as std::exception by the real type_info's __do_catch, a cleanup run while it
; unwinds (a "destructor"), a clause of another type passed over, what() through the caught object's vtable; a static's guard
; (its initializer run once); a thread_local object's destructor (__cxa_thread_atexit) and a static's (__cxa_atexit), in their
; order at exit. Its controls: link:eh=drop-cleanup (the cleanup's line missing) and link:swap (the constructor that takes a
; std::string in place of the one that takes a char *).
;   init 1
;   destructor 5
;   caught boom
;   static 41
;   static 41
;   end
;   thread's destructor
;   static's destructor
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@_ZTISt13runtime_error = external constant ptr
@_ZTISt9exception = external constant ptr
@_ZTIi = external constant ptr
@__dso_handle = external hidden global i8
@guard = internal global i64 0, align 8
@st = internal global i32 0, align 4
@tl = internal thread_local global i32 0, align 4
@.boom = private constant [5 x i8] c"boom\00"
@.init = private constant [9 x i8] c"init %d\0A\00"
@.dtor = private constant [15 x i8] c"destructor %d\0A\00"
@.caught = private constant [11 x i8] c"caught %s\0A\00"
@.static = private constant [11 x i8] c"static %d\0A\00"
@.end = private constant [4 x i8] c"end\00"
@.tdtor = private constant [20 x i8] c"thread's destructor\00"
@.sdtor = private constant [20 x i8] c"static's destructor\00"

declare i32 @printf(ptr, ...) nounwind
declare i32 @puts(ptr) nounwind
declare ptr @__cxa_allocate_exception(i64) nounwind
declare void @_ZNSt13runtime_errorC1EPKc(ptr, ptr)
declare void @_ZNSt13runtime_errorD1Ev(ptr) nounwind
declare void @__cxa_throw(ptr, ptr, ptr)
declare ptr @__cxa_begin_catch(ptr) nounwind
declare void @__cxa_end_catch()
declare i32 @__cxa_guard_acquire(ptr) nounwind
declare void @__cxa_guard_release(ptr) nounwind
declare i32 @__cxa_atexit(ptr, ptr, ptr) nounwind
declare i32 @__cxa_thread_atexit(ptr, ptr, ptr) nounwind
declare i32 @__gxx_personality_v0(...)
declare i32 @llvm.eh.typeid.for.p0(ptr)
declare ptr @llvm.threadlocal.address.p0(ptr)

define internal void @raise() noinline {
  %e = call ptr @__cxa_allocate_exception(i64 16)
  call void @_ZNSt13runtime_errorC1EPKc(ptr %e, ptr @.boom)
  call void @__cxa_throw(ptr %e, ptr @_ZTISt13runtime_error, ptr @_ZNSt13runtime_errorD1Ev)
  unreachable
}

define internal void @middle(i32 %n) noinline personality ptr @__gxx_personality_v0 {
  invoke void @raise() to label %ok unwind label %pad
ok:
  ret void
pad:
  %lp = landingpad { ptr, i32 } cleanup catch ptr @_ZTIi
  %p = call i32 (ptr, ...) @printf(ptr @.dtor, i32 %n)
  %sel = extractvalue { ptr, i32 } %lp, 1
  %ti = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTIi)
  %m = icmp eq i32 %sel, %ti
  br i1 %m, label %wrong, label %on
wrong:
  %q = call i32 @puts(ptr @.end)
  br label %on
on:
  resume { ptr, i32 } %lp
}

define internal void @tl_dtor(ptr %p) nounwind {
  %q = call i32 @puts(ptr @.tdtor)
  ret void
}

define internal void @st_dtor(ptr %p) nounwind {
  %q = call i32 @puts(ptr @.sdtor)
  ret void
}

define internal i32 @once() noinline {
  %g = load atomic i8, ptr @guard acquire, align 8
  %z = icmp eq i8 %g, 0
  br i1 %z, label %check, label %have
check:
  %a = call i32 @__cxa_guard_acquire(ptr @guard)
  %t = icmp ne i32 %a, 0
  br i1 %t, label %make, label %have
make:
  %p = call i32 (ptr, ...) @printf(ptr @.init, i32 1)
  store i32 41, ptr @st
  %r = call i32 @__cxa_atexit(ptr @st_dtor, ptr @st, ptr @__dso_handle)
  call void @__cxa_guard_release(ptr @guard)
  br label %have
have:
  %v = load i32, ptr @st
  ret i32 %v
}

define i32 @main() personality ptr @__gxx_personality_v0 {
  %a = call i32 @once()
  %tp = call ptr @llvm.threadlocal.address.p0(ptr @tl)
  %r = call i32 @__cxa_thread_atexit(ptr @tl_dtor, ptr %tp, ptr @__dso_handle)
  invoke void @middle(i32 5) to label %no unwind label %pad
no:
  ret i32 1
pad:
  %lp = landingpad { ptr, i32 } catch ptr @_ZTIi catch ptr @_ZTISt9exception
  %sel = extractvalue { ptr, i32 } %lp, 1
  %ti = call i32 @llvm.eh.typeid.for.p0(ptr @_ZTISt9exception)
  %m = icmp eq i32 %sel, %ti
  br i1 %m, label %mine, label %other
other:
  resume { ptr, i32 } %lp
mine:
  %ex = extractvalue { ptr, i32 } %lp, 0
  %obj = call ptr @__cxa_begin_catch(ptr %ex)
  %vt = load ptr, ptr %obj
  %slot = getelementptr ptr, ptr %vt, i64 2
  %what = load ptr, ptr %slot
  %s = call ptr %what(ptr %obj)
  %p = call i32 (ptr, ...) @printf(ptr @.caught, ptr %s)
  call void @__cxa_end_catch()
  %b = call i32 @once()
  %p1 = call i32 (ptr, ...) @printf(ptr @.static, i32 %a)
  %p2 = call i32 (ptr, ...) @printf(ptr @.static, i32 %b)
  %p3 = call i32 @puts(ptr @.end)
  ret i32 0
}
