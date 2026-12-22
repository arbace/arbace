; CR5-Q4 (a)'s protocol in the direct emission (queue 820, doc/core/SPEC.md §13.10): nested invokes. deep's plain call of the
; thrower returns at the flag's test (its dummy value is never seen here: llvm-eh-rets.ll judges the dummies); inner's invoke
; of deep unwinds to a landing pad of B alone, which does not take A and returns with the flag set; mid's invoke of inner
; catches A and, inside that handler, invokes a thrower of B caught by a second landing pad; main's plain call of mid sees its
; value. A call whose flag is never tested (the control DIRECT_EH_MUTANT=no-flag-test) takes the normal edges and prints
; otherwise.
; Each runs on ci and on CR3's evaluator (bin/core-kernel llvm-direct's fixtures, the direct emission linked with
; arbace/cpp/rt/eh.c.ae's fragment and musl's) and by the composed path (arbace.llvm.run's lowering, C++'s check route, linked
; with the same layer as a unit of its own); each run's status 0, its error output empty and its output its header's lines.
; The base (e5d00a606) refuses it (direct/unwind).
;   mid caught A 3
;   mid caught B 4 inside A 3
;   mid 2
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

; the fixture's own Itanium ABI, as little of it as arbace/cpp/rt/eh.c.ae's layer asks (libsupc++'s header, x86-64: the
; exception's type at -112 from the thrown object, the adjusted pointer at -8 and the _Unwind_Exception at -32, its class
; "GNUCC++\0"; a type_info's first word its vtable, slot 2 __is_pointer_p, slot 4 __do_catch, here the same type alone).
; __cxa_throw and __cxa_rethrow end as libsupc++'s do (gcc-15.2.0/libstdc++-v3/libsupc++/eh_throw.cc, __cxa_throw and
; __cxa_rethrow, the pinned tarball of test/cpp/corpora.edn's :gcc-15.2.0): a raise that returns begins a catch and calls
; std::terminate, so a call of the raise whose flag is not tested prints "terminate" (status 3)
%ti = type { ptr }
@vt = private constant [5 x ptr] [ptr null, ptr null, ptr @ti_is_pointer, ptr null, ptr @ti_do_catch]
@ti.A = constant %ti { ptr @vt }
@ti.B = constant %ti { ptr @vt }
@caught = internal global ptr null
@.terminate = private constant [10 x i8] c"terminate\00"

declare ptr @calloc(i64, i64) nounwind
declare i32 @printf(ptr, ...) nounwind
declare i32 @puts(ptr) nounwind
declare void @exit(i32) nounwind
declare i32 @_Unwind_RaiseException(ptr)
declare i32 @_Unwind_Resume_or_Rethrow(ptr)
declare i32 @__gxx_personality_v0(...)
declare i32 @llvm.eh.typeid.for.p0(ptr)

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
  ; libsupc++'s __cxa_throw (eh_throw.cc): a raise that returns is an unwinding error, terminate a handler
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

define void @__cxa_rethrow() {
  %ue = load ptr, ptr @caught
  %none = icmp eq ptr %ue, null
  br i1 %none, label %term, label %raise
raise:
  %r = call i32 @_Unwind_Resume_or_Rethrow(ptr %ue)
  ; libsupc++'s __cxa_rethrow (eh_throw.cc): a raise that returns is an unwinding error, terminate a handler
  %b = call ptr @__cxa_begin_catch(ptr %ue)
  br label %term
term:
  call void @_ZSt9terminatev()
  unreachable
}

define void @_ZSt9terminatev() nounwind {
  %r = call i32 @puts(ptr @.terminate)
  call void @exit(i32 3)
  unreachable
}

define void @thrower(ptr %t, i32 %v) {
  %e = call ptr @__cxa_allocate_exception(i64 4)
  store i32 %v, ptr %e
  call void @__cxa_throw(ptr %e, ptr %t, ptr null)
  unreachable
}

@.wrong = private constant [20 x i8] c"wrong: inner caught\00"
@.wrongd = private constant [16 x i8] c"wrong: deep %d\0A\00"
@.cA = private constant [17 x i8] c"mid caught A %d\0A\00"
@.cB = private constant [29 x i8] c"mid caught B %d inside A %d\0A\00"
@.mid = private constant [8 x i8] c"mid %d\0A\00"

define i64 @deep() {
  call void @thrower(ptr @ti.A, i32 3)
  ret i64 99
}

define void @inner() personality ptr @__gxx_personality_v0 {
entry:
  %d = invoke i64 @deep() to label %ok unwind label %lp
ok:
  %c0 = call i32 (ptr, ...) @printf(ptr @.wrongd, i64 %d)
  ret void
lp:
  %p = landingpad { ptr, i32 } catch ptr @ti.B
  %c1 = call i32 @puts(ptr @.wrong)
  ret void
}

define i32 @mid() personality ptr @__gxx_personality_v0 {
entry:
  invoke void @inner() to label %ok unwind label %lp
ok:
  ret i32 1
lp:
  %p = landingpad { ptr, i32 } catch ptr @ti.A
  %x = extractvalue { ptr, i32 } %p, 0
  %o = call ptr @__cxa_begin_catch(ptr %x)
  %v = load i32, ptr %o
  %c0 = call i32 (ptr, ...) @printf(ptr @.cA, i32 %v)
  invoke void @thrower(ptr @ti.B, i32 4) to label %after unwind label %lp2
lp2:
  %q = landingpad { ptr, i32 } catch ptr @ti.B
  %y = extractvalue { ptr, i32 } %q, 0
  %o2 = call ptr @__cxa_begin_catch(ptr %y)
  %v2 = load i32, ptr %o2
  %c1 = call i32 (ptr, ...) @printf(ptr @.cB, i32 %v2, i32 %v)
  call void @__cxa_end_catch()
  br label %after
after:
  call void @__cxa_end_catch()
  ret i32 2
}

define i32 @main() {
  %r = call i32 @mid()
  %c = call i32 (ptr, ...) @printf(ptr @.mid, i32 %r)
  ret i32 0
}
