; CR5-Q4 (a)'s protocol in the direct emission (queue 820, doc/core/SPEC.md §13.10): an invoke into a catch. An invoke whose
; callee returns takes its normal edge (its value through a phi); one whose callee throws takes its unwind edge (a phi on the
; landing pad's edges) to a landing pad whose first clause (B) does not take the exception and whose second (A) does, its
; selector A's llvm.eh.typeid.for.
; Each runs on ci and on CR3's evaluator (bin/core-kernel llvm-direct's fixtures, the direct emission linked with
; arbace/cpp/rt/eh.c.ae's fragment and musl's) and by the composed path (arbace.llvm.run's lowering, C++'s check route, linked
; with the same layer as a unit of its own); each run's status 0, its error output empty and its output its header's lines.
; The base (e5d00a606) refuses it (direct/unwind).
;   normal 42
;   caught A 7 from 2
;   after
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

@.normal = private constant [11 x i8] c"normal %d\0A\00"
@.caught = private constant [21 x i8] c"caught A %d from %d\0A\00"
@.notreached = private constant [12 x i8] c"not reached\00"
@.other = private constant [13 x i8] c"caught other\00"
@.after = private constant [6 x i8] c"after\00"

define i32 @twice(i32 %x) {
  %y = mul i32 %x, 2
  ret i32 %y
}

define i32 @main() personality ptr @__gxx_personality_v0 {
entry:
  %r = invoke i32 @twice(i32 21) to label %next unwind label %lpad
next:
  %r2 = phi i32 [ %r, %entry ]
  %c0 = call i32 (ptr, ...) @printf(ptr @.normal, i32 %r2)
  invoke void @thrower(ptr @ti.A, i32 7) to label %cont unwind label %lpad
cont:
  %c1 = call i32 @puts(ptr @.notreached)
  br label %done
lpad:
  %from = phi i32 [ 1, %entry ], [ 2, %next ]
  %p = landingpad { ptr, i32 } catch ptr @ti.B catch ptr @ti.A
  %sel = extractvalue { ptr, i32 } %p, 1
  %ida = call i32 @llvm.eh.typeid.for.p0(ptr @ti.A)
  %isa = icmp eq i32 %sel, %ida
  br i1 %isa, label %catchA, label %other
catchA:
  %x = extractvalue { ptr, i32 } %p, 0
  %obj = call ptr @__cxa_begin_catch(ptr %x)
  %v = load i32, ptr %obj
  %c2 = call i32 (ptr, ...) @printf(ptr @.caught, i32 %v, i32 %from)
  call void @__cxa_end_catch()
  br label %done
other:
  %c3 = call i32 @puts(ptr @.other)
  br label %done
done:
  %c4 = call i32 @puts(ptr @.after)
  ret i32 0
}
